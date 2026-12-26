#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "WavetableVoice.h"

#include <algorithm>
#include <mutex>
#include <cmath>

// If the shared CrashReporter is installed, launch it once per process (on the
// first plugin instance) so it can scan and upload any crash from last session.
static void launchCrashReporterOnce()
{
    static std::once_flag flag;
    std::call_once (flag, []
    {
       #if JUCE_MAC
        juce::File app ("/Library/Application Support/Rabien Software/Crash Reporter/CrashReporter.app");
       #elif JUCE_WINDOWS
        auto app = juce::File::getSpecialLocation (juce::File::globalApplicationsDirectory)
                       .getChildFile ("Rabien Software").getChildFile ("Crash Reporter").getChildFile ("CrashReporter.exe");
       #else
        juce::File app;
       #endif

        if (app.exists())
            juce::Process::openDocument (app.getFullPathName(), {});
    });
}

// Builds a conversion function for a choice parameter: the value is an index into
// names, and typed text maps back to the index of the matching name
static gin::Parameter::ConversionFunction choicesConversion (juce::StringArray names)
{
    return [names] (const gin::Parameter&, const std::variant<float, juce::String>& in) -> std::variant<float, juce::String>
    {
        if (auto v = std::get_if<float> (&in))
        {
            auto idx = int (*v);
            if (juce::isPositiveAndBelow (idx, names.size()))
                return names[idx];

            jassertfalse;
            return juce::String();
        }

        auto t = std::get<juce::String> (in).trim();
        for (int i = 0; i < names.size(); i++)
            if (t.equalsIgnoreCase (names[i]))
                return float (i);
        return t.getFloatValue();
    };
}

static gin::Parameter::ConversionFunction subTextFunction()
{
    return choicesConversion ({ "Sine", "Triangle", "Saw", "Pulse 50%", "Pulse 25%", "Pulse 12%" });
}

static gin::Parameter::ConversionFunction noiseTextFunction()
{
    return choicesConversion ({ "White", "Pink" });
}

static gin::Parameter::ConversionFunction lfoTextFunction()
{
    // Indexed by gin::LFO::WaveShape
    return choicesConversion ({ "None", "Sine", "Triangle", "Saw Up", "Saw Down", "Square", "Square+",
                                "S&H", "Noise", "Step Up 3", "Step Up 4", "Step Up 8",
                                "Step Down 3", "Step Down 4", "Step Down 8",
                                "Pyramid 3", "Pyramid 5", "Pyramid 9" });
}

static std::variant<float, juce::String> enableTextFunction (const gin::Parameter&, const std::variant<float, juce::String>& in)
{
    if (auto v = std::get_if<float> (&in))
        return juce::String (*v > 0.0f ? "On" : "Off");

    auto t = std::get<juce::String> (in).trim();
    if (t.equalsIgnoreCase ("On"))  return 1.0f;
    if (t.equalsIgnoreCase ("Off")) return 0.0f;
    return t.getFloatValue();
}

static std::variant<float, juce::String> durationTextFunction (const gin::Parameter&, const std::variant<float, juce::String>& in)
{
    auto& durations = gin::NoteDuration::getNoteDurations();

    if (auto v = std::get_if<float> (&in))
        return durations[size_t (*v)].getName();

    auto t = std::get<juce::String> (in).trim();
    for (size_t i = 0; i < durations.size(); i++)
        if (t.equalsIgnoreCase (durations[i].getName()))
            return float (i);
    return t.getFloatValue();
}

static std::variant<float, juce::String> distortionAmountTextFunction (const gin::Parameter&, const std::variant<float, juce::String>& in)
{
    if (auto v = std::get_if<float> (&in))
        return juce::String (*v * 5.0f - 1.0f, 1);

    return (std::get<juce::String> (in).getFloatValue() + 1.0f) / 5.0f;
}

static gin::Parameter::ConversionFunction filterTextFunction()
{
    return choicesConversion ({ "LP 12", "LP 24", "HP 12", "HP 24", "BP 12", "BP 24", "NT 12", "NT 24" });
}

static std::variant<float, juce::String> freqTextFunction (const gin::Parameter&, const std::variant<float, juce::String>& in)
{
    if (auto v = std::get_if<float> (&in))
        return juce::String (int (gin::getMidiNoteInHertz (*v)));

    return gin::getMidiNoteFromHertz (std::get<juce::String> (in).getFloatValue());
}

static gin::Parameter::ConversionFunction glideModeTextFunction()
{
    return choicesConversion ({ "Off", "Glissando", "Portamento" });
}

//==============================================================================
void WavetableAudioProcessor::OSCParams::setup (WavetableAudioProcessor& p, int idx)
{
    juce::String id = "osc" + juce::String (idx + 1);
    juce::String nm = "OSC" + juce::String (idx + 1) + " ";

    enable     = p.addIntParam (id + "enable",     nm + "Enable",      "Enable",    "", { 0.0, 1.0, 1.0, 1.0 }, idx == 0 ? 1.0f : 0.0f, 0.0f);
    retrig     = p.addIntParam (id + "retrig",     nm + "Retrig",      "Retrig",    "", { 0.0, 1.0, 1.0, 1.0 }, 0.0, 0.0f, enableTextFunction);
    voices     = p.addIntParam (id + "unison",     nm + "Unison",      "Unison",    "", { 1.0, 8.0, 1.0, 1.0 }, 1.0, 0.0f);
    tune       = p.addExtParam (id + "tune",       nm + "Tune",        "Tune",      "st", { -36.0, 36.0, 1.0, 1.0 }, 0.0, 0.0f);
    finetune   = p.addExtParam (id + "finetune",   nm + "Fine Tune",   "Fine",      "ct", { -100.0, 100.0, 0.0, 1.0 }, 0.0, 0.0f);
    level      = p.addExtParam (id + "level",      nm + "Level",       "Level",     "db", { -100.0, 0.0, 1.0, 4.0 }, 0.0, 0.0f);
    pos        = p.addExtParam (id + "pos",        nm + "Pos",         "Pos",       "%", { 0.0, 100.0, 0.0, 1.0 }, 00.0, 0.0f);
    detune     = p.addExtParam (id + "detune",     nm + "Detune",      "Detune",    "", { 0.0, 0.5, 0.0, 1.0 }, 0.0, 0.0f);
    spread     = p.addExtParam (id + "spread",     nm + "Spread",      "Spread",    "%", { -100.0, 100.0, 0.0, 1.0 }, 0.0, 0.0f);
    pan        = p.addExtParam (id + "pan",        nm + "Pan",         "Pan",       "", { -1.0, 1.0, 0.0, 1.0 }, 0.0, 0.0f);
    formant    = p.addExtParam (id + "formant",    nm + "Formant",     "Formant",   "", { -1.0, 1.0, 0.0, 1.0 }, 0.0, 0.0f);
    bend       = p.addExtParam (id + "bend",       nm + "Bend",        "Bend",      "", { -1.0, 1.0, 0.0, 1.0 }, 0.0, 0.0f);

    level->conversionFunction = [] (float in)   { return juce::Decibels::decibelsToGain (in); };
}

//==============================================================================
void WavetableAudioProcessor::SubParams::setup (WavetableAudioProcessor& p)
{
    juce::String id = "sub";
    juce::String nm = "SUB ";

    enable     = p.addIntParam (id + "enable",     nm + "Enable",      "Enable",    "", { 0.0, 1.0, 1.0, 1.0 }, 0.0f, 0.0f, enableTextFunction);
    retrig     = p.addIntParam (id + "retrig",     nm + "Retrig",      "Retrig",    "", { 0.0, 1.0, 1.0, 1.0 }, 0.0, 0.0f, enableTextFunction);
    wave       = p.addIntParam (id + "wave",       nm + "Wave",        "Wave",      "", { 0.0, 5.0, 1.0, 1.0 }, 1.0, 0.0f, subTextFunction());
    tune       = p.addExtParam (id + "tune",       nm + "Tune",        "Tune",      "st", { -36.0, 36.0, 1.0, 1.0 }, 0.0, 0.0f);
    level      = p.addExtParam (id + "level",      nm + "Level",       "Level",     "db", { -100.0, 0.0, 1.0, 4.0 }, 0.0, 0.0f);
    pan        = p.addExtParam (id + "pan",        nm + "Pan",         "Pan",       "", { -1.0, 1.0, 0.0, 1.0 }, 0.0, 0.0f);

    level->conversionFunction = [] (float in)   { return juce::Decibels::decibelsToGain (in); };
}

//==============================================================================
void WavetableAudioProcessor::NoiseParams::setup (WavetableAudioProcessor& p)
{
    juce::String id = "noise";
    juce::String nm = "Noise ";

    enable     = p.addIntParam (id + "enable",     nm + "Enable",      "Enable",    "", { 0.0, 1.0, 1.0, 1.0 }, 0.0f, 0.0f);
    type       = p.addIntParam (id + "type",       nm + "Type",        "Type",      "", { 0.0, 1.0, 1.0, 1.0 }, 0.0, 0.0f, noiseTextFunction());
    level      = p.addExtParam (id + "level",      nm + "Level",       "Level",     "db", { -100.0, 0.0, 1.0, 4.0 }, 0.0, 0.0f);
    pan        = p.addExtParam (id + "pan",        nm + "Pan",         "Pan",       "", { -1.0, 1.0, 0.0, 1.0 }, 0.0, 0.0f);

    level->conversionFunction = [] (float in)   { return juce::Decibels::decibelsToGain (in); };
}

//==============================================================================
void WavetableAudioProcessor::FilterParams::setup (WavetableAudioProcessor& p)
{
    juce::String id = "flt";
    juce::String nm = "FLT ";

    float maxFreq = float (gin::getMidiNoteFromHertz (20000.0));

    enable           = p.addIntParam (id + "enable",  nm + "Enable",  "",           "", { 0.0, 1.0, 1.0, 1.0 }, 1.0f, 0.0f);
    retrig           = p.addIntParam (id + "retrig",  nm + "Retrig",   "Retrig",    "", { 0.0, 1.0, 1.0, 1.0 }, 1.0, 0.0f, enableTextFunction);
    type             = p.addIntParam (id + "type",    nm + "Type",    "Type",       "", { 0.0, 7.0, 1.0, 1.0 }, 0.0, 0.0f, filterTextFunction());
    keyTracking      = p.addExtParam (id + "key",     nm + "Key",     "Key",        "%", { 0.0, 100.0, 0.0, 1.0 }, 0.0, 0.0f);
    velocityTracking = p.addExtParam (id + "vel",     nm + "Vel",     "Vel",        "%", { 0.0, 100.0, 0.0, 1.0 }, 0.0, 0.0f);
    frequency        = p.addExtParam (id + "freq",    nm + "Freq",    "Freq",       "Hz", { 0.0, maxFreq, 0.0, 1.0 }, 64.0, 0.0f, freqTextFunction);
    resonance        = p.addExtParam (id + "res",     nm + "Res",     "Res",        "", { 0.0, 100.0, 0.0, 1.0 }, 0.0, 0.0f);
    amount           = p.addExtParam (id + "amount",  nm + "Amount",  "Amnt",       "", { -1.0, 1.0, 0.0, 1.0 }, 0.0, 0.0f);
    attack           = p.addExtParam (id + "attack",  nm + "Attack",  "A",          "s", { 0.0, 60.0, 0.0, 0.2f }, 0.1f, 0.0f);
    decay            = p.addExtParam (id + "decay",   nm + "Decay",   "D",          "s", { 0.0, 60.0, 0.0, 0.2f }, 0.1f, 0.0f);
    sustain          = p.addExtParam (id + "sustain", nm + "Sustain", "S",          "%", { 0.0, 100.0, 0.0, 1.0 }, 80.0f, 0.0f);
    release          = p.addExtParam (id + "release", nm + "Release", "R",          "s", { 0.0, 60.0, 0.0, 0.2f }, 0.1f, 0.0f);
    wt1              = p.addIntParam (id + "wt1",     nm + "WT1",     "",           "", { 0.0, 1.0, 1.0, 1.0f }, 1.0f, 0.0f);
    wt2              = p.addIntParam (id + "wt2",     nm + "WT2",     "",           "", { 0.0, 1.0, 1.0, 1.0f }, 1.0f, 0.0f);
    sub              = p.addIntParam (id + "sub",     nm + "sub",     "",           "", { 0.0, 1.0, 1.0, 1.0f }, 1.0f, 0.0f);
    noise            = p.addIntParam (id + "noise",   nm + "noise",   "",           "", { 0.0, 1.0, 1.0, 1.0f }, 1.0f, 0.0f);

    sustain->conversionFunction          = [] (float in) { return in / 100.0f; };
    velocityTracking->conversionFunction = [] (float in) { return in / 100.0f; };
    keyTracking->conversionFunction      = [] (float in) { return in / 100.0f; };
}

//==============================================================================
void WavetableAudioProcessor::EnvParams::setup (WavetableAudioProcessor& p, int idx)
{
    juce::String id = "env" + juce::String (idx + 1);
    juce::String nm = "ENV" + juce::String (idx + 1) + " ";

    enable           = p.addIntParam (id + "enable",  nm + "Enable",  "Enable", "", { 0.0, 1.0, 1.0, 1.0 }, 0.0, 0.0f, enableTextFunction);
    retrig           = p.addIntParam (id + "retrig",  nm + "Retrig",  "Retrig", "", { 0.0, 1.0, 1.0, 1.0 }, 1.0, 0.0f, enableTextFunction);
    attack           = p.addExtParam (id + "attack",  nm + "Attack",  "A",     "s", { 0.0, 60.0, 0.0, 0.2f }, 0.1f, 0.0f);
    decay            = p.addExtParam (id + "decay",   nm + "Decay",   "D",     "s", { 0.0, 60.0, 0.0, 0.2f }, 0.1f, 0.0f);
    sustain          = p.addExtParam (id + "sustain", nm + "Sustain", "S",     "%", { 0.0, 100.0, 0.0, 1.0 }, 80.0f, 0.0f);
    release          = p.addExtParam (id + "release", nm + "Release", "R",     "s", { 0.0, 60.0, 0.0, 0.2f }, 0.1f, 0.0f);

    sustain->conversionFunction = [] (float in) { return in / 100.0f; };
}

//==============================================================================
void WavetableAudioProcessor::LFOParams::setup (WavetableAudioProcessor& p, int idx)
{
    juce::String id = "lfo" + juce::String (idx + 1);
    juce::String nm = "LFO" + juce::String (idx + 1) + " ";

    auto notes = gin::NoteDuration::getNoteDurations();

    enable           = p.addIntParam (id + "enable",  nm + "Enable",  "Enable", "", { 0.0, 1.0, 1.0, 1.0 }, 0.0f, 0.0f, enableTextFunction);
    sync             = p.addIntParam (id + "sync",    nm + "Sync",    "Sync",   "", { 0.0, 1.0, 1.0, 1.0 }, 0.0, 0.0f, enableTextFunction);
    retrig           = p.addIntParam (id + "retrig",  nm + "Retrig",  "Retrig", "", { 0.0, 1.0, 1.0, 1.0 }, 1.0, 0.0f, enableTextFunction);
    wave             = p.addIntParam (id + "wave",    nm + "Wave",    "Wave",   "", { 1.0, 17.0, 1.0, 1.0 }, 1.0, 0.0f, lfoTextFunction());
    rate             = p.addExtParam (id + "rate",    nm + "Rate",    "Rate",   "Hz", { 0.0, 50.0, 0.0, 0.3f }, 10.0, 0.0f);
    beat             = p.addIntParam (id + "beat",    nm + "Beat",    "Beat",   "", { 0.0, float (notes.size() - 1), 1.0, 1.0 }, 13.0, 0.0f, durationTextFunction);
    depth            = p.addExtParam (id + "depth",   nm + "Depth",   "Depth",  "", { -1.0, 1.0, 0.0, 1.0 }, 1.0, 0.0f);
    phase            = p.addExtParam (id + "phase",   nm + "Phase",   "Phase",  "", { -1.0, 1.0, 0.0, 1.0 }, 0.0, 0.0f);
    offset           = p.addExtParam (id + "offset",  nm + "Offset",  "Offset", "", { -1.0, 1.0, 0.0, 1.0 }, 0.0, 0.0f);
    fade             = p.addExtParam (id + "fade",    nm + "Fade",    "Fade",   "s", { -60.0, 60.0, 0.0, 0.2f, true }, 0.0f, 0.0f);
    delay            = p.addExtParam (id + "delay",   nm + "Delay",   "Delay",  "s", { 0.0, 60.0, 0.0, 0.2f }, 0.0f, 0.0f);
    xgrid            = p.addIntParam (id + "xgrid",   nm + "XGrid",   "XGrid",   "", { 2.0, 32.0, 1.0, 1.0 }, 8.0, 0.0f);
    ygrid            = p.addIntParam (id + "ygrid",   nm + "YGrid",   "YGrid",   "", { 2.0, 32.0, 1.0, 1.0 }, 2.0, 0.0f);
}

//==============================================================================
void WavetableAudioProcessor::StepLFOParams::setup (WavetableAudioProcessor& p)
{
    juce::String id = "slfo";
    juce::String nm = "Step LFO";

    auto notes = gin::NoteDuration::getNoteDurations();

    enable           = p.addIntParam (id + "enable",  nm + "Enable",  "Enable", "", { 0.0, 1.0, 1.0, 1.0 }, 0.0f, 0.0f, enableTextFunction);
    beat             = p.addIntParam (id + "beat",    nm + "Beat",    "Beat",   "", { 0.0, float (notes.size() - 1), 1.0, 1.0 }, 13.0, 0.0f, durationTextFunction);
    length           = p.addIntParam (id + "length",  nm + "Length",  "Length", "", { 2.0, 32.0, 1.0, 1.0f }, 8.0f, 0.0f);
    retrig           = p.addIntParam (id + "retrig",  nm + "Retrig",  "Retrig", "", { 0.0, 1.0, 1.0, 1.0 }, 1.0, 0.0f, enableTextFunction);

    for (int i = 0; i < Cfg::numStepLFOSteps; i++)
    {
        auto num = juce::String (i + 1);
        level[i] = p.addIntParam (id + "step" + num,  nm + "Step " + num, "", "", { -1.0, 1.0, 0.0, 1.0f }, 0.0f, 0.0f);
    }
}

//==============================================================================
void WavetableAudioProcessor::GateParams::setup (WavetableAudioProcessor& p)
{
    juce::String id = "gate";
    juce::String nm = "Gate";

    auto notes = gin::NoteDuration::getNoteDurations();

    enable           = p.addIntParam (id + "enable",  nm + "Enable",  "Enable", "", { 0.0, 1.0, 1.0, 1.0 }, 0.0f, 0.0f, enableTextFunction);
    beat             = p.addIntParam (id + "beat",    nm + "Beat",    "Beat",   "", { 0.0, float (notes.size() - 1), 1.0, 1.0 }, 7.0, 0.0f, durationTextFunction);
    length           = p.addIntParam (id + "length",  nm + "Length",  "Length", "", { 2.0, Cfg::numGateSteps, 1.0, 1.0f }, 8.0f, 0.0f);
    attack           = p.addExtParam (id + "attack",  nm + "Attack",  "A",     "s", { 0.0, 1.0, 0.0, 0.2f }, 0.1f, 0.0f);
    release          = p.addExtParam (id + "release", nm + "Release", "R",     "s", { 0.0, 1.0, 0.0, 0.2f }, 0.1f, 0.0f);

    for (int i = 0; i < Cfg::numGateSteps; i++)
    {
        auto num = juce::String (i + 1);
        l[i]     = p.addIntParam (id + "l" + num,  nm + "L " + num, "", "", { 0.0, 1.0, 1.0, 1.0f }, (i % 2 == 0 || i % 5 == 0) ? 1.0f : 0.0f, 0.0f);
        r[i]     = p.addIntParam (id + "r" + num,  nm + "R " + num, "", "", { 0.0, 1.0, 1.0, 1.0f }, (i % 2 == 0 || i % 5 == 0) ? 1.0f : 0.0f, 0.0f);
    }
}

//==============================================================================
void WavetableAudioProcessor::ADSRParams::setup (WavetableAudioProcessor& p)
{
    retrig           = p.addIntParam ("retrig",  "Retrig",  "Retrig","", { 0.0, 1.0, 1.0, 1.0 },     1.0f, 0.0f, enableTextFunction);
    velocityTracking = p.addExtParam ("vel",     "Vel",     "Vel",   "", { 0.0, 100.0, 0.0, 1.0 }, 100.0f, 0.0f);
    attack           = p.addExtParam ("attack",  "Attack",  "A",     "s", { 0.0, 60.0, 0.0, 0.2f },  0.1f, 0.0f);
    decay            = p.addExtParam ("decay",   "Decay",   "D",     "s", { 0.0, 60.0, 0.0, 0.2f },  0.1f, 0.0f);
    sustain          = p.addExtParam ("sustain", "Sustain", "S",     "%", { 0.0, 100.0, 0.0, 1.0 }, 80.0f, 0.0f);
    release          = p.addExtParam ("release", "Release", "R",     "s", { 0.0, 60.0, 0.0, 0.2f },  0.1f, 0.0f);

    sustain->conversionFunction          = [] (float in) { return in / 100.0f; };
    velocityTracking->conversionFunction = [] (float in) { return in / 100.0f; };
}

//==============================================================================
void WavetableAudioProcessor::GlobalParams::setup (WavetableAudioProcessor& p)
{
    mono        = p.addIntParam ("mono",        "Mono",       "",         "",   { 0.0, 1.0, 0.0, 1.0 }, 0.0, 0.0f, enableTextFunction);
    glideMode   = p.addIntParam ("gMode",       "Glide Mode", "Glide",    "",   { 0.0, 2.0, 0.0, 1.0 }, 0.0f, 0.0f, glideModeTextFunction());
    glideRate   = p.addExtParam ("gRate",       "Glide Time", "Time",     "s",  { 0.001f, 20.0, 0.0, 0.2f }, 0.3f, 0.0f);
    legato      = p.addIntParam ("legato",      "Legato",     "",         "",   { 0.0, 1.0, 0.0, 1.0 }, 0.0, 0.0f, enableTextFunction);
    level       = p.addExtParam ("level",       "Level",      "",         "db", { -100.0, 0.0, 1.0, 4.0f }, 0.0, 0.0f);
    voices      = p.addIntParam ("voices",      "Voices",     "",         "",   { 2.0, 40.0, 1.0, 1.0 }, 40.0f, 0.0f);
    mpe         = p.addIntParam ("mpe",         "MPE",        "",         "",   { 0.0, 1.0, 1.0, 1.0 }, 0.0f, 0.0f, enableTextFunction);
    pitchBend   = p.addIntParam ("pitchbend",   "Pitch Bend", "PB Range", "",   { 0.0, 48.0, 1.0, 1.0 }, 2.0f, 0.0f);

    level->conversionFunction     = [] (float in) { return juce::Decibels::decibelsToGain (in); };

	if (auto props = p.getSettings())
		mpe->setUserValue (props->getBoolValue ("mpe", false) ? 1.0f : 0.0f);
}

//==============================================================================
void WavetableAudioProcessor::UIParams::setup (WavetableAudioProcessor& p)
{
    activeLFO   = p.addIntParam ("uiLFO",   "LFO", "", "",   { 0.0, 2.0, 0.0, 1.0 }, 0.0, 0.0f);
    activeENV   = p.addIntParam ("uiENV",   "ENV", "", "",   { 0.0, 2.0, 0.0, 1.0 }, 0.0f, 0.0f);
    activeMOD   = p.addIntParam ("uiMOD",   "MOD", "", "",   { 0.0, 1.0, 0.0, 1.0 }, 0.0f, 0.0f);
}

//==============================================================================
void WavetableAudioProcessor::ChorusParams::setup (WavetableAudioProcessor& p)
{
    enable = p.addIntParam ("chEnable",    "Enable",  "",   "",   { 0.0, 1.0, 1.0, 1.0 }, 0.0f, 0.0f, enableTextFunction);
    delay  = p.addExtParam ("chDelay",     "Delay",   "",   "ms", {0.1f, 30.0f, 0.0f, 1.0f}, 1.0f, 0.0f);
    depth  = p.addExtParam ("chDepth",     "Depth",   "",   "ms", {0.1f, 20.0f, 0.0f, 1.0f}, 1.0f, 0.0f);
    rate   = p.addExtParam ("chSpeed",     "Speed",   "",   "Hz", {0.1f, 10.0f, 0.0f, 1.0f}, 3.0f, 0.0f);
    width  = p.addExtParam ("chWidth",     "Width",   "",   "",   {0.0f, 1.0f,  0.0f, 1.0f}, 0.5f, 0.0f);
    mix    = p.addExtParam ("chMix",       "Mix",     "",   "",   {0.0f, 1.0f,  0.0f, 1.0f}, 0.5f, 0.0f);

    delay->conversionFunction = [] (float in) { return in / 1000.0f; };
    depth->conversionFunction = [] (float in) { return in / 1000.0f; };
}

//==============================================================================
void WavetableAudioProcessor::DistortionParams::setup (WavetableAudioProcessor& p)
{
    enable   = p.addIntParam ("dsEnable",   "Enable",     "",   "", { 0.0, 1.0, 1.0, 1.0 }, 0.0f, 0.0f, enableTextFunction);
    amount   = p.addExtParam ("dsAmount",   "Amount",     "",   "", { 0.0, 1.0, 0.0, 1.0 }, 0.2f, 0.0f, distortionAmountTextFunction);
}

//==============================================================================
void WavetableAudioProcessor::DelayParams::setup (WavetableAudioProcessor& p)
{
    enable = p.addIntParam ("dlEnable",    "Enable",     "",   "", { 0.0, 1.0, 1.0, 1.0 }, 0.0f, 0.0f, enableTextFunction);

    float mxd = float (gin::NoteDuration::getNoteDurations().size()) - 1.0f;

    sync  = p.addExtParam ("dlSync",  "Sync",      "", "",   {   0.0f,   1.0f, 1.0f, 1.0f},    0.0f, 0.0f, enableTextFunction);
    time  = p.addExtParam ("dlTime",  "Delay",     "", "",   {   0.0f, 120.0f, 0.0f, 0.3f},    1.0f, 0.0f);
    beat  = p.addExtParam ("dlBeat",  "Delay",     "", "",   {   0.0f,    mxd, 1.0f, 1.0f},   13.0f, 0.0f, durationTextFunction);
    fb    = p.addExtParam ("dlFb",    "FB",        "", "dB", {-100.0f,   0.0f, 0.0f, 5.0f},  -10.0f, 0.0f);
    cf    = p.addExtParam ("dlCf",    "CF",        "", "dB", {-100.0f,   0.0f, 0.0f, 5.0f}, -100.0f, 0.0f);
    mix   = p.addExtParam ("dlMix",   "Mix",       "", "%",  {   0.0f, 100.0f, 0.0f, 1.0f},    0.5f, 0.0f);

    delay = p.addIntParam ("dlDelay", "Delay",     "", "",   {   0.0f, 120.0f, 0.0f, 1.0f},    1.0f, 0.0f);

    fb->conversionFunction  = [] (float in) { return juce::Decibels::decibelsToGain (in); };
    cf->conversionFunction  = [] (float in) { return juce::Decibels::decibelsToGain (in); };
    mix->conversionFunction = [] (float in) { return in / 100.0f; };
}

//==============================================================================
void WavetableAudioProcessor::ReverbParams::setup (WavetableAudioProcessor& p)
{
    enable     = p.addIntParam ("rvEnable",   "Enable",  "",   "", { 0.0, 1.0, 1.0, 1.0 }, 0.0, 0.0f);

    size        = p.addExtParam ("rvbSize",     "Size",     "",   "", {0.0f, 1.0f,    0.0f, 2.0f}, 0.0f, 0.0f);
    decay       = p.addExtParam ("rvbDecay",    "Decay",    "",   "", {0.0f, 1.0f,    0.0f, 1.0f}, 0.0f, 0.0f);
    lowpass     = p.addExtParam ("rvbLowpass",  "Lowpass",  "",   "", {16.0f, 20000.0f, 0.0f, 0.3f}, 10000.0f, 0.0f);
    damping     = p.addExtParam ("rvbDamping",  "Damping",  "",   "", {16.0f, 20000.0f, 0.0f, 0.3f}, 10000.0f, 0.0f);
    predelay    = p.addExtParam ("rvbPredelay", "Predelay", "",   "", {0.0f, 0.1f,    0.0f, 1.0f}, 0.0f, 0.0f);
    mix         = p.addExtParam ("rvbMix",      "Mix",      "",   "", {0.0f, 1.0f,    0.0f, 1.0f}, 0.0f, 0.0f);
}

void WavetableAudioProcessor::EQParams::setup (WavetableAudioProcessor& p)
{
    low  = p.addExtParam ("eqLow",  "EQ Low",  "Low",  "dB", { -12.0f, 12.0f, 0.0f, 0.5f }, 0.0f, 0.0f);
    mid  = p.addExtParam ("eqMid",  "EQ Mid",  "Mid",  "dB", { -12.0f, 12.0f, 0.0f, 0.5f }, 0.0f, 0.0f);
    high = p.addExtParam ("eqHigh", "EQ High", "High", "dB", { -12.0f, 12.0f, 0.0f, 0.5f }, 0.0f, 0.0f);
}

void WavetableAudioProcessor::SidechainParams::setup (WavetableAudioProcessor& p)
{
    enable    = p.addIntParam ("scEnable", "Sidechain", "SC", "", { 0.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0.0f);
    amount    = p.addExtParam ("scAmount", "Duck Amount", "Amount", "%", { 0.0f, 100.0f, 0.0f, 1.0f }, 50.0f, 0.0f);
    threshold = p.addExtParam ("scThreshold", "SC Threshold", "Threshold", "dB", { -60.0f, 0.0f, 0.0f, 0.5f }, -24.0f, 0.0f);
    release   = p.addExtParam ("scRelease", "SC Release", "Release", "ms", { 10.0f, 2000.0f, 0.0f, 1.0f }, 180.0f, 0.0f);
    amount->conversionFunction = [] (float in) { return in / 100.0f; };
    threshold->conversionFunction = [] (float in) { return juce::Decibels::decibelsToGain (in); };
    release->conversionFunction = [] (float in) { return in / 1000.0f; };
}

//==============================================================================
void WavetableAudioProcessor::FXParams::setup (WavetableAudioProcessor& p)
{
    fx1         = p.addIntParam ("fxOrder1",   "FX1",       "",   "", { 0.0, 4.0, 1.0, 1.0 }, fxGate,    0.0f);
    fx2         = p.addIntParam ("fxOrder2",   "FX2",       "",   "", { 0.0, 4.0, 1.0, 1.0 }, fxChorus,  0.0f);
    fx3         = p.addIntParam ("fxOrder3",   "FX3",       "",   "", { 0.0, 4.0, 1.0, 1.0 }, fxDistort, 0.0f);
    fx4         = p.addIntParam ("fxOrder4",   "FX4",       "",   "", { 0.0, 4.0, 1.0, 1.0 }, fxDelay,   0.0f);
    fx5         = p.addIntParam ("fxOrder5",   "FX5",       "",   "", { 0.0, 4.0, 1.0, 1.0 }, fxReverb,  0.0f);
    distMode    = p.addIntParam ("distMode",   "Dist Mode", "",   "", { 0.0, 3.0, 1.0, 1.0 }, 0,  0.0f);
}

//==============================================================================
void WavetableAudioProcessor::BitCrusherParams::setup (WavetableAudioProcessor& p)
{
    juce::String id = "crush";
    juce::String nm = "Crush ";

    rate = p.addExtParam (id + "rate",  nm + "Rate",  "Rate",    "", { 0.0, 1.0, 0.0, 1.0f }, 0.5f, 0.0f);
    rez  = p.addExtParam (id + "rez",   nm + "Rez",   "Rez",     "", { 0.0, 1.0, 0.0, 1.0f }, 0.5f, 0.0f);
    hard = p.addExtParam (id + "hard",  nm + "Hard",  "Hard",    "", { 0.0, 1.0, 0.0, 1.0f }, 0.8f, 0.0f);
    mix  = p.addExtParam (id + "mix",   nm + "Mix",   "Mix",     "", { 0.0, 1.0, 0.0, 1.0f }, 1.0f, 0.0f);
}

//==============================================================================
void WavetableAudioProcessor::FireAmpParams::setup (WavetableAudioProcessor& p)
{
    juce::String id = "fire";
    juce::String nm = "Fire ";

    gain   = p.addExtParam (id + "gain",   nm + "Gain",   "Gain",    "", { 0.0, 1.0, 0.0, 1.0f }, 0.5f, 0.0f);
    tone   = p.addExtParam (id + "tone",   nm + "Tone",   "Tone",    "", { 0.0, 1.0, 0.0, 1.0f }, 0.5f, 0.0f);
    output = p.addExtParam (id + "output", nm + "Output", "Output",  "", { 0.0, 1.0, 0.0, 1.0f }, 0.8f, 0.0f);
    mix    = p.addExtParam (id + "mix",    nm + "Mix",    "Mix",     "", { 0.0, 1.0, 0.0, 1.0f }, 1.0f, 0.0f);
}

//==============================================================================
void WavetableAudioProcessor::GrindAmpParams::setup (WavetableAudioProcessor& p)
{
    juce::String id = "grind";
    juce::String nm = "Grind ";

    gain   = p.addExtParam (id + "gain",   nm + "Gain",   "Gain",    "", { 0.0, 1.0, 0.0, 1.0f }, 0.5f, 0.0f);
    tone   = p.addExtParam (id + "tone",   nm + "Tone",   "Tone",    "", { 0.0, 1.0, 0.0, 1.0f }, 0.5f, 0.0f);
    output = p.addExtParam (id + "output", nm + "Output", "Output",  "", { 0.0, 1.0, 0.0, 1.0f }, 0.8f, 0.0f);
    mix    = p.addExtParam (id + "mix",    nm + "Mix",    "Mix",     "", { 0.0, 1.0, 0.0, 1.0f }, 1.0f, 0.0f);
}

#if 0
void convertWavetables()
{
    auto src = juce::File (__FILE__).getChildFile ("../../Resources/Wavetables");
    if (! src.isDirectory())
        return;

    auto files = src.findChildFiles (juce::File::findFiles, true, "*.wav");
    for (auto srcFile : files)
    {
        int sz = gin::getWavetableSize (srcFile);
        jassert (sz > 0);

        auto path = srcFile.withFileExtension (".wt" + juce::String (sz)).getFullPathName().replace ("Wavetables", "WavetablesFLAC");
        auto dstFile = juce::File (path);

        dstFile.deleteFile();
        dstFile.getParentDirectory().createDirectory();

        if (auto is = srcFile.createInputStream())
        {
            if (auto reader = std::unique_ptr<juce::AudioFormatReader> (juce::WavAudioFormat().createReaderFor (is.release(), true)))
            {
                juce::AudioSampleBuffer buffer (1, int (reader->lengthInSamples));
                reader->read (&buffer, 0, int (reader->lengthInSamples), 0, true, false);

                if (auto writer = std::unique_ptr<juce::AudioFormatWriter> (juce::FlacAudioFormat().createWriterFor (dstFile.createOutputStream().release(), reader->sampleRate, 1, 16, {}, 8)))
                {
                    writer->writeFromAudioReader (*reader, 0, reader->lengthInSamples);
                }
            }
        }
    }
}

void extractWavetables()
{
    auto save = [] (const juce::File& dst, const juce::String& name, const juce::MemoryBlock& mb)
    {
        auto sz = gin::getWavetableSize (mb);
        jassert (sz > 0);
        if (sz <= 0)
            return;

        auto f = dst.getChildFile (name + ".wav");

        f.replaceWithData (mb.getData(), mb.getSize());
    };

	auto src = juce::File ("/Users/rrabien/Downloads/HavenSteps");
    auto dst = juce::File ("/Users/rrabien/Downloads/HavenSteps_out");

    for (auto f : src.findChildFiles (juce::File::findFiles, false, "*.xml"))
    {
        auto preset = juce::ValueTree::fromXml (f.loadFileAsString());
        auto state = preset.getChildWithName ("state");

        auto name1 = state.getProperty ("wt1");
        auto name2 = state.getProperty ("wt2");

        juce::MemoryBlock mb1;
        juce::MemoryBlock mb2;

        mb1.fromBase64Encoding (state.getProperty ("wt1Data").toString());
        mb2.fromBase64Encoding (state.getProperty ("wt1Data").toString());

        auto changed = false;
        if (mb1.getSize() > 0)
        {
            save (dst, name1, mb1);

            mb1.reset();
            state.setProperty ("wt1Data", mb1.toBase64Encoding(), nullptr);
            changed = true;
        }

        if (mb2.getSize() > 0)
        {
            save (dst, name2, mb2);

            mb2.reset();
            state.setProperty ("wt2Data", mb2.toBase64Encoding(), nullptr);
            changed = true;
        }

        if (changed)
            dst.getChildFile (f.getFileName()).replaceWithText (preset.toXmlString());
        else
            f.copyFileTo (dst.getChildFile (f.getFileName()));
    }
}
#endif

//==============================================================================
namespace
{
    juce::File userResourceRoot()
    {
       #if JUCE_MAC
        return juce::File::getSpecialLocation (juce::File::userHomeDirectory)
                  .getChildFile ("Library/Audio/Presets/AudioTools/PatchLab");
       #elif JUCE_WINDOWS
        return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                  .getChildFile ("AudioTools/PatchLab");
       #else
        return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                  .getChildFile ("AudioTools/PatchLab");
       #endif
    }

    juce::File systemResourceRoot()
    {
       #if JUCE_MAC
        return juce::File ("/Library/Audio/Presets/AudioTools/PatchLab");
       #elif JUCE_WINDOWS
        return juce::File::getSpecialLocation (juce::File::commonApplicationDataDirectory)
                  .getChildFile ("AudioTools/PatchLab");
       #else
        return juce::File ("/usr/share/AudioTools/PatchLab");
       #endif
    }

    // Pre-installer location used when factory presets were embedded and gin's
    // default getProgramDirectory() chose a "programs" folder under devId.
    juce::File legacyUserProgramDirectory()
    {
       #if JUCE_MAC
        return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                  .getChildFile ("Application Support/com.audiotools/PatchLab/programs");
       #else
        return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                  .getChildFile ("com.audiotools/PatchLab/programs");
       #endif
    }
}

//==============================================================================
static gin::ProcessorOptions createProcessorOptions()
{
    return gin::ProcessorOptions()
        .withMidiLearn();
}

WavetableAudioProcessor::WavetableAudioProcessor()
  : gin::Processor (juce::AudioProcessor::BusesProperties()
        .withInput ("Sidechain", juce::AudioChannelSet::stereo(), false)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true), false, createProcessorOptions()),
    bitcrusher (FXBaseCallback ([this] { return gin::Processor::getSampleRate(); })),
    fireAmp (FXBaseCallback ([this] { return gin::Processor::getSampleRate(); })),
    grindAmp (FXBaseCallback ([this] { return gin::Processor::getSampleRate(); }))
{
    launchCrashReporterOnce();

    // One-time migration of any user presets from the pre-installer location.
    // Factory presets now live in systemResourceRoot()/Presets and are surfaced
    // via getFactoryProgramDirectories(). User saves go to userResourceRoot()/Presets.
    {
        auto oldDir = legacyUserProgramDirectory();
        auto newDir = userResourceRoot().getChildFile ("Presets");
        if (oldDir.isDirectory()
            && newDir.findChildFiles (juce::File::findFiles, false, "*.xml").isEmpty())
        {
            if (! newDir.isDirectory())
                newDir.createDirectory();
            for (auto f : oldDir.findChildFiles (juce::File::findFiles, false, "*.xml"))
                f.copyFileTo (newDir.getChildFile (f.getFileName()));
        }
    }

	mtsClient = MTS_RegisterClient();
    enableLegacyMode();
    setVoiceStealingEnabled (true);

    osc1Table = "Analog PWM Square 01";
    osc2Table = "Analog PWM Saw 01";

    reloadWavetables();

    for (int i = 0; i < juce::numElementsInArray (oscParams); i++)
        oscParams[i].setup (*this, i);

    subParams.setup (*this);
    noiseParams.setup (*this);
    filterParams.setup (*this);

    for (int i = 0; i < juce::numElementsInArray (envParams); i++)
        envParams[i].setup (*this, i);

    for (int i = 0; i < juce::numElementsInArray (lfoParams); i++)
        lfoParams[i].setup (*this, i);

    stepLfoParams.setup (*this);
    adsrParams.setup (*this);

    globalParams.setup (*this);
    uiParams.setup (*this);
    gateParams.setup (*this);
    chorusParams.setup (*this);
    distortionParams.setup (*this);
    delayParams.setup (*this);
    reverbParams.setup (*this);
    eqParams.setup (*this);
    sidechainParams.setup (*this);
    fxParams.setup (*this);

    versionHint++;
    bitcrusherParams.setup (*this);
    fireAmpParams.setup (*this);
    grindAmpParams.setup (*this);

    for (int i = 0; i < 50; i++)
    {
        auto voice = new WavetableVoice (*this);
        modMatrix.addVoice (voice);
        addVoice (voice);
    }

    setupModMatrix();
    init();

    lastMono = globalParams.mono->isOn();

	reset();
}

WavetableAudioProcessor::~WavetableAudioProcessor()
{
	referenceLoadRequestId.fetch_add (1, std::memory_order_relaxed);
	for (auto& requestId : wavetableImportRequestIds)
		requestId.fetch_add (1, std::memory_order_relaxed);
	referenceFileJobs.removeAllJobs (true, -1);
	MTS_DeregisterClient (mtsClient);
	mtsClient = nullptr;
}

void WavetableAudioProcessor::loadReferenceFileAsync (const juce::File& file)
{
    stopReferencePreview();
    const auto requestId = referenceLoadRequestId.fetch_add (1, std::memory_order_relaxed) + 1;

    ReferenceFileInfo loading;
    loading.state = ReferenceFileInfo::LoadState::loading;
    loading.fileName = file.getFileName();
    loading.fullPath = file.getFullPathName();
    loading.message = "Opening WAV…";
    setReferenceFileInfo (loading, requestId);

    referenceFileJobs.addJob ([this, file, requestId]
    {
        ReferenceFileInfo result;
        result.fileName = file.getFileName();
        result.fullPath = file.getFullPathName();

        if (! file.hasFileExtension ("wav") && ! file.hasFileExtension ("wave"))
        {
            result.state = ReferenceFileInfo::LoadState::failed;
            result.message = "Choose an uncompressed WAV file.";
        }
        else if (! file.existsAsFile())
        {
            result.state = ReferenceFileInfo::LoadState::failed;
            result.message = "The selected WAV file cannot be found.";
        }
        else
        {
            juce::AudioFormatManager formats;
            formats.registerBasicFormats();
            std::unique_ptr<juce::AudioFormatReader> reader (formats.createReaderFor (file));

            if (reader == nullptr)
            {
                result.state = ReferenceFileInfo::LoadState::failed;
                result.message = "This WAV encoding could not be opened.";
            }
            else
            {
            result.sampleRate = reader->sampleRate;
                result.lengthInSamples = reader->lengthInSamples;
                result.channels = int (reader->numChannels);

                const auto duration = result.getDurationSeconds();
            if (reader->lengthInSamples <= 0 || ! std::isfinite (reader->sampleRate)
                || reader->sampleRate < 8000.0 || reader->sampleRate > 384000.0)
                {
                    result.state = ReferenceFileInfo::LoadState::failed;
                    result.message = "The WAV header has an invalid sample rate or length.";
                }
                else if (result.channels < 1 || result.channels > 2)
                {
                    result.state = ReferenceFileInfo::LoadState::failed;
                    result.message = "Reference analysis currently accepts mono or stereo WAV files.";
                }
                else if (duration > 600.0)
                {
                    result.state = ReferenceFileInfo::LoadState::failed;
                    result.message = "Choose a WAV under 10 minutes, or trim a shorter reference segment.";
                }
                else
                {
                result.state = ReferenceFileInfo::LoadState::loading;
                result.trimStartSeconds = 0.0;
                result.trimEndSeconds = duration;
                result.message = "Scanning waveform, silence and clipping…";
                setReferenceFileInfo (result, requestId);

                constexpr int readBlockSize = 8192;
                juce::AudioBuffer<float> audio (result.channels, readBlockSize);
                int64_t silentFrames = 0;
                int64_t clippedSamples = 0;
                float peak = 0.0f;
                bool readFailed = false;

                for (int64_t position = 0; position < result.lengthInSamples;)
                {
                    if (requestId != referenceLoadRequestId.load (std::memory_order_relaxed))
                        return;

                    const auto frames = int (std::min<int64_t> (readBlockSize, result.lengthInSamples - position));
                    audio.clear();
                    if (! reader->read (&audio, 0, frames, position, true, result.channels > 1))
                    {
                        readFailed = true;
                        break;
                    }

                    double blockSquare = 0.0;
                    int64_t blockClipped = 0;
                    for (int frame = 0; frame < frames; ++frame)
                    {
                        float framePeak = 0.0f;
                        for (int channel = 0; channel < result.channels; ++channel)
                        {
                            const auto sample = audio.getSample (channel, frame);
                            if (! std::isfinite (sample))
                            {
                                readFailed = true;
                                break;
                            }

                            const auto magnitude = std::abs (sample);
                            framePeak = std::max (framePeak, magnitude);
                            peak = std::max (peak, magnitude);
                            blockSquare += double (sample) * double (sample);
                            if (magnitude >= 0.999f)
                                ++blockClipped;
                        }
                        if (readFailed)
                            break;

                        const auto bin = juce::jlimit (0, ReferenceFileInfo::waveformPointCount - 1,
                            int ((position + frame) * ReferenceFileInfo::waveformPointCount / result.lengthInSamples));
                        result.waveform[size_t (bin)] = std::max (result.waveform[size_t (bin)], framePeak);
                    }

                    if (readFailed)
                        break;

                    clippedSamples += blockClipped;
                    const auto blockRms = std::sqrt (blockSquare / double (frames * result.channels));
                    if (blockRms < 0.0001)
                        silentFrames += frames;

                    position += frames;
                    result.progress = double (position) / double (result.lengthInSamples);

                    if ((position / readBlockSize) % 4 == 0 || position == result.lengthInSamples)
                    {
                        result.message = "Scanning waveform… " + juce::String (int (result.progress * 100.0)) + "%";
                        setReferenceFileInfo (result, requestId);
                    }
                }

                if (readFailed)
                {
                    result.state = ReferenceFileInfo::LoadState::failed;
                    result.message = "The WAV contains unreadable or non-finite audio samples.";
                }
                else
                {
                    const auto totalSamples = result.lengthInSamples * result.channels;
                    result.peakDb = juce::Decibels::gainToDecibels (peak, -100.0f);
                    result.silentPercent = 100.0 * double (silentFrames) / double (result.lengthInSamples);
                    result.clippedPercent = 100.0 * double (clippedSamples) / double (totalSamples);
                    result.progress = 1.0;
                    result.state = ReferenceFileInfo::LoadState::ready;
                    result.message = "Scan complete. Silence/clipping are indicators only; deep pitch and spectrum analysis follows.";
                }
                }
            }
        }

        setReferenceFileInfo (result, requestId);
    });
}

void WavetableAudioProcessor::cancelReferenceFileLoad()
{
    const juce::ScopedLock lock (referenceFileInfoLock);
    if (referenceFileInfo.state == ReferenceFileInfo::LoadState::loading)
    {
        referenceLoadRequestId.fetch_add (1, std::memory_order_relaxed);
        referenceFileInfo.state = ReferenceFileInfo::LoadState::failed;
        referenceFileInfo.message = "WAV scan cancelled.";
    }
    else if (referenceFileInfo.analysisState == ReferenceFileInfo::AnalysisState::running)
    {
        referenceLoadRequestId.fetch_add (1, std::memory_order_relaxed);
        referenceFileInfo.analysisState = ReferenceFileInfo::AnalysisState::failed;
        referenceFileInfo.analysisMessage = "Deep analysis cancelled.";
    }
}

void WavetableAudioProcessor::analyzeReferenceFileAsync()
{
    stopReferencePreview();
    juce::File file;
    double trimStart = 0.0;
    double trimEnd = 0.0;
    uint64_t requestId = 0;

    {
        const juce::ScopedLock lock (referenceFileInfoLock);
        if (referenceFileInfo.state != ReferenceFileInfo::LoadState::ready || referenceFileInfo.fullPath.isEmpty())
            return;

        requestId = referenceLoadRequestId.fetch_add (1, std::memory_order_relaxed) + 1;
        file = juce::File (referenceFileInfo.fullPath);
        trimStart = referenceFileInfo.trimStartSeconds;
        trimEnd = referenceFileInfo.trimEndSeconds;
        referenceFileInfo.analysisState = ReferenceFileInfo::AnalysisState::running;
        referenceFileInfo.analysisProgress = 0.0;
        referenceFileInfo.analysisMessage = "Analyzing pitch, envelope and spectrum…";
        referenceFileInfo.analysis = {};
        referenceFileInfo.preview.reset();
    }

    referenceFileJobs.addJob ([this, file, trimStart, trimEnd, requestId]
    {
        juce::AudioFormatManager formats;
        formats.registerBasicFormats();
        std::unique_ptr<juce::AudioFormatReader> reader (formats.createReaderFor (file));

        if (reader == nullptr)
        {
            const juce::ScopedLock lock (referenceFileInfoLock);
            if (requestId == referenceLoadRequestId.load (std::memory_order_relaxed))
            {
                referenceFileInfo.analysisState = ReferenceFileInfo::AnalysisState::failed;
                referenceFileInfo.analysisMessage = "The reference WAV is no longer readable.";
            }
            return;
        }

        auto result = ReferenceAnalyzer::analyze (*reader, trimStart, trimEnd,
            [this, requestId] (double progress) { setReferenceAnalysisProgress (progress, requestId); },
            [this, requestId] { return requestId != referenceLoadRequestId.load (std::memory_order_relaxed); });

        if (requestId != referenceLoadRequestId.load (std::memory_order_relaxed))
            return;

        std::shared_ptr<ReferenceFileInfo::Preview> preview;
        if (result.valid)
        {
            const auto sampleRate = reader->sampleRate;
            const auto start = int64_t (std::floor (juce::jlimit (0.0, double (reader->lengthInSamples) / sampleRate,
                                                                  trimStart) * sampleRate));
            const auto end = int64_t (std::floor (juce::jlimit (double (start) / sampleRate,
                                                                double (reader->lengthInSamples) / sampleRate,
                                                                trimEnd) * sampleRate));
            const auto channels = int (reader->numChannels);
            const auto memoryFrameCap = channels > 0
                ? int64_t (32 * 1024 * 1024) / (int64_t (channels) * int64_t (sizeof (float))) : int64_t (0);
            const auto previewFrames = int (juce::jmin<int64_t> (end - start,
                juce::jmin<int64_t> (int64_t (sampleRate * 30.0), memoryFrameCap)));
            if (previewFrames > 0 && channels >= 1 && channels <= 2)
            {
                preview = std::make_shared<ReferenceFileInfo::Preview>();
                preview->sampleRate = sampleRate;
                preview->samples.setSize (channels, previewFrames);
                if (! reader->read (&preview->samples, 0, previewFrames, start, true, channels > 1))
                    preview.reset();
                else
                    for (int channel = 0; channel < channels && preview != nullptr; ++channel)
                        for (int frame = 0; frame < previewFrames; ++frame)
                            if (! std::isfinite (preview->samples.getSample (channel, frame)))
                            {
                                preview.reset();
                                break;
                            }
            }
        }

        const juce::ScopedLock lock (referenceFileInfoLock);
        if (requestId == referenceLoadRequestId.load (std::memory_order_relaxed))
        {
            referenceFileInfo.analysis = result;
            referenceFileInfo.preview = preview;
            referenceFileInfo.analysisState = result.valid ? ReferenceFileInfo::AnalysisState::ready
                                                           : ReferenceFileInfo::AnalysisState::failed;
            referenceFileInfo.analysisProgress = result.valid ? 1.0 : referenceFileInfo.analysisProgress;
            referenceFileInfo.analysisMessage = result.message;
            if (result.valid)
            {
                // Keep estimated values distinct from values the user has confirmed.
                referenceFileInfo.confirmedRootMidiNote = -1;
                referenceFileInfo.confirmedOscillatorLayers = 0;
            }
        }
    });
}

juce::String WavetableAudioProcessor::applyReferenceAnalysisPatch()
{
    const auto info = getReferenceFileInfo();
    if (info.analysisState != ReferenceFileInfo::AnalysisState::ready || ! info.analysis.valid)
        return "Run a successful WAV analysis before generating a patch.";
    // Observe current imports without canceling them. A generated patch only
    // supersedes in-flight imports after its replacement tables are ready.
    std::array<uint64_t, Cfg::numOSCs> patchTableRequestIds {};
    {
        const juce::ScopedLock stateLock (generatedTableStateLock);
        for (int osc = 0; osc < Cfg::numOSCs; ++osc)
            patchTableRequestIds[size_t (osc)] =
                wavetableImportRequestIds[size_t (osc)].load (std::memory_order_relaxed);
    }

    const auto rootNote = info.confirmedRootMidiNote >= 0
                        ? info.confirmedRootMidiNote : info.analysis.rootMidiNote;
    const auto layersWereConfirmed = info.confirmedOscillatorLayers > 0;
    const auto requestedLayers = info.confirmedOscillatorLayers > 0
                               ? info.confirmedOscillatorLayers : 1;
    const auto activeOscillators = juce::jlimit (1, Cfg::numOSCs, requestedLayers);
    // Keep the root inside the OSC tune range and report the actual MIDI key used for audition.
    const auto tuningFromC3 = juce::jlimit (-36, 36, rootNote - 60);
    const auto auditionMidiNote = rootNote - tuningFromC3;
    const auto perOscillatorLevel = activeOscillators > 1
                                  ? float (-10.0 * std::log10 (double (activeOscillators))) : 0.0f;

    auto wavetableExtracted = false;
    auto newerTableSelectionWon = false;
    if (info.analysis.hasSourceFrames && info.analysis.sourceFrameCount > 0
        && info.analysis.sourceFrameCount <= ReferenceAnalysis::maxSourceFrames)
    {
        juce::MemoryBlock wavetableData;
        std::unique_ptr<juce::OutputStream> stream = std::make_unique<juce::MemoryOutputStream> (wavetableData, false);
        juce::WavAudioFormat wavFormat;
        const auto wavetableSampleRate = double (ReferenceAnalysis::wavetableSize)
                                      * info.analysis.sourceCycleFrequencyHz;
        const auto writerOptions = juce::AudioFormatWriterOptions().withSampleRate (wavetableSampleRate)
                                  .withNumChannels (1).withBitsPerSample (32);
        auto writer = wavFormat.createWriterFor (stream, writerOptions);
        if (writer == nullptr)
            return "Could not create the extracted WAV wavetable.";

        const auto sourceSampleCount = info.analysis.sourceFrameCount * ReferenceAnalysis::wavetableSize;
        juce::AudioBuffer<float> frameBank (1, sourceSampleCount);
        for (int frame = 0; frame < info.analysis.sourceFrameCount; ++frame)
            frameBank.copyFrom (0, frame * ReferenceAnalysis::wavetableSize,
                                info.analysis.sourceFrames.data() + frame * ReferenceAnalysis::wavetableSize,
                                ReferenceAnalysis::wavetableSize);
        if (! writer->writeFromAudioSampleBuffer (frameBank, 0, sourceSampleCount))
            return "Could not write the extracted WAV wavetable.";
        writer.reset();

        const auto processorRate = gin::Processor::getSampleRate();
        const auto playbackRate = processorRate > 0.0 ? processorRate : 44100.0;
        gin::Wavetable firstTable, secondTable;
        if (! loadWaveTable (firstTable, playbackRate, wavetableData, "wav", ReferenceAnalysis::wavetableSize,
                             ReferenceAnalysis::maxSourceFrames)
            || ! loadWaveTable (secondTable, playbackRate, wavetableData, "wav", ReferenceAnalysis::wavetableSize,
                                ReferenceAnalysis::maxSourceFrames))
            return "Could not build band-limited tables from the analyzed WAV.";

        juce::MemoryBlock savedTable1 (wavetableData);
        juce::MemoryBlock savedTable2 (wavetableData);
        const auto tableName = "PatchLabRef_" + juce::String (juce::Time::getCurrentTime().toMilliseconds());
        {
            const juce::ScopedLock stateLock (generatedTableStateLock);
            auto requestsMatch = true;
            for (int osc = 0; osc < Cfg::numOSCs; ++osc)
                requestsMatch = requestsMatch
                             && wavetableImportRequestIds[size_t (osc)].load (std::memory_order_relaxed)
                                == patchTableRequestIds[size_t (osc)];

            if (requestsMatch)
            {
                // Reserve the table state only once a complete replacement has
                // been built. Failed generation must not cancel a WAV import.
                for (int osc = 0; osc < Cfg::numOSCs; ++osc)
                    wavetableImportRequestIds[size_t (osc)].fetch_add (1, std::memory_order_relaxed);

                const juce::ScopedLock audioLock (dspLock);
                std::swap (osc1Tables, firstTable);
                std::swap (osc2Tables, secondTable);
                userTable1.swapWith (savedTable1);
                userTable2.swapWith (savedTable2);
                osc1Size = osc2Size = ReferenceAnalysis::wavetableSize;
                osc1Table = tableName;
                osc2Table = tableName;
                curTables[0] = { tableName, playbackRate };
                curTables[1] = { tableName, playbackRate };
                wavetableExtracted = true;
                wavetableRestoreStatus.clear();
            }
            else
                newerTableSelectionWon = true;
        }
    }

    for (int i = 0; i < Cfg::numOSCs; ++i)
    {
        oscParams[i].enable->setUserValueAsUserAction (i < activeOscillators ? 1.0f : 0.0f);
        oscParams[i].tune->setUserValueAsUserAction (float (tuningFromC3));
        oscParams[i].level->setUserValueAsUserAction (i < activeOscillators ? perOscillatorLevel : -100.0f);
        oscParams[i].pos->setUserValueAsUserAction (0.0f);
    }

    adsrParams.attack->setUserValueAsUserAction (float (juce::jlimit (0.0, 60.0, info.analysis.attackSeconds)));
    adsrParams.decay->setUserValueAsUserAction (float (juce::jlimit (0.0, 60.0, info.analysis.decaySeconds)));
    adsrParams.sustain->setUserValueAsUserAction (float (juce::jlimit (0.0, 100.0, info.analysis.sustainPercent)));
    const auto releaseEstimate = info.analysis.releaseTailObserved ? info.analysis.releaseSeconds : 0.1;
    adsrParams.release->setUserValueAsUserAction (float (juce::jlimit (0.0, 60.0, releaseEstimate)));

    const auto rootName = juce::MidiMessage::getMidiNoteName (rootNote, true, true, 3);
    const auto auditionName = juce::MidiMessage::getMidiNoteName (auditionMidiNote, true, true, 3);
    auto status = "Patch generated: root " + rootName + " plays at MIDI " + auditionName
                + " (transpose " + juce::String (tuningFromC3) + " st); ADSR macros applied; "
                + juce::String (activeOscillators) + " of " + juce::String (Cfg::numOSCs) + " engine oscillators active.";
    if (wavetableExtracted)
        status += " " + juce::String (info.analysis.sourceFrameCount) + " phase-aligned source frame(s) are loaded into each active OSC."
                + (info.analysis.sourceFrameCount > 1
                   ? " Adjust OSC Position or route an envelope/LFO to scan the timbre bank; OSC banks are shared, not separated source layers."
                   : " Only one source frame was stable enough for wavetable extraction.");
    else if (newerTableSelectionWon)
        status += " A newer wavetable request superseded this generated table; the current table remains unchanged.";
    else
        status += " No stable source cycle was found; the current wavetable is retained.";
    if (requestedLayers > Cfg::numOSCs)
        status += " You requested "
                + juce::String (requestedLayers) + " layers; this engine has two editable OSC slots.";
    if (! layersWereConfirmed && info.analysis.candidateOscillatorLayers > 1)
        status += " The analyzer found " + juce::String (info.analysis.candidateOscillatorLayers)
                + " spectral groups, but did not identify separate source oscillators; OSC 2 stays off until you confirm a layer count.";
    status += " Spectral/time motion is not fully reconstructed; estimates are heuristic.";
    return status;
}

WavetableAudioProcessor::ReferenceFileInfo WavetableAudioProcessor::getReferenceFileInfo() const
{
    const juce::ScopedLock lock (referenceFileInfoLock);
    return referenceFileInfo;
}

juce::String WavetableAudioProcessor::getWavetableRestoreStatus() const
{
    const juce::ScopedLock lock (generatedTableStateLock);
    return wavetableRestoreStatus;
}

void WavetableAudioProcessor::setReferenceTrimPoints (double startSeconds, double endSeconds)
{
    const juce::ScopedLock lock (referenceFileInfoLock);
    if (referenceFileInfo.state != ReferenceFileInfo::LoadState::ready)
        return;

    const auto duration = referenceFileInfo.getDurationSeconds();
    const auto newStart = juce::jlimit (0.0, duration, startSeconds);
    const auto newEnd = juce::jlimit (newStart, duration, endSeconds);
    if (! juce::approximatelyEqual (newStart, referenceFileInfo.trimStartSeconds)
        || ! juce::approximatelyEqual (newEnd, referenceFileInfo.trimEndSeconds))
    {
        if (referenceFileInfo.analysisState == ReferenceFileInfo::AnalysisState::running)
            referenceLoadRequestId.fetch_add (1, std::memory_order_relaxed);

        referenceFileInfo.trimStartSeconds = newStart;
        referenceFileInfo.trimEndSeconds = newEnd;
        referenceFileInfo.analysisState = ReferenceFileInfo::AnalysisState::notRun;
        referenceFileInfo.analysisProgress = 0.0;
        referenceFileInfo.analysisMessage = "Trim changed; run analysis again.";
        referenceFileInfo.analysis = {};
        referenceFileInfo.confirmedRootMidiNote = -1;
        referenceFileInfo.confirmedOscillatorLayers = 0;
        referenceFileInfo.preview.reset();
        const juce::ScopedLock dspLockGuard (dspLock);
        referencePreviewPlaying.store (false, std::memory_order_relaxed);
        referencePreview.reset();
        referencePreviewPosition = 0;
    }
}

bool WavetableAudioProcessor::startReferencePreview()
{
    const auto info = getReferenceFileInfo();
    if (info.preview == nullptr || info.preview->samples.getNumSamples() == 0
        || ! std::isfinite (info.preview->sampleRate) || info.preview->sampleRate <= 0.0)
        return false;

    const juce::ScopedLock dspLockGuard (dspLock);
    referencePreview = info.preview;
    referencePreviewPosition = 0;
    referencePreviewPlaying.store (true, std::memory_order_release);
    return true;
}

void WavetableAudioProcessor::stopReferencePreview()
{
    const juce::ScopedLock dspLockGuard (dspLock);
    referencePreviewPlaying.store (false, std::memory_order_release);
    referencePreviewPosition = 0;
    referencePreview.reset();
}

void WavetableAudioProcessor::setReferenceAnalysisOverrides (int rootMidiNote, int oscillatorLayers)
{
    const juce::ScopedLock lock (referenceFileInfoLock);
    if (referenceFileInfo.analysisState != ReferenceFileInfo::AnalysisState::ready)
        return;

    if (rootMidiNote >= 0)
        referenceFileInfo.confirmedRootMidiNote = juce::jlimit (0, 127, rootMidiNote);
    if (oscillatorLayers > 0)
        referenceFileInfo.confirmedOscillatorLayers = juce::jlimit (1, Cfg::numOSCs, oscillatorLayers);
}

void WavetableAudioProcessor::setReferenceFileInfo (const ReferenceFileInfo& info, uint64_t requestId)
{
    if (requestId != referenceLoadRequestId.load (std::memory_order_relaxed))
        return;

    const juce::ScopedLock lock (referenceFileInfoLock);
    if (requestId == referenceLoadRequestId.load (std::memory_order_relaxed))
        referenceFileInfo = info;
}

void WavetableAudioProcessor::setReferenceAnalysisProgress (double progress, uint64_t requestId)
{
    if (requestId != referenceLoadRequestId.load (std::memory_order_relaxed))
        return;

    const juce::ScopedLock lock (referenceFileInfoLock);
    if (requestId == referenceLoadRequestId.load (std::memory_order_relaxed))
        referenceFileInfo.analysisProgress = juce::jlimit (0.0, 1.0, progress);
}

void WavetableAudioProcessor::reloadWavetables()
{
    auto loadMemory = [&] (const juce::String& name) -> juce::MemoryBlock
    {
        auto wtDir = systemResourceRoot().getChildFile ("Wavetables");
        if (wtDir.isDirectory())
        {
            for (auto& file : wtDir.findChildFiles (juce::File::findFiles, true, name + ".wt2048"))
            {
                juce::MemoryBlock mb;
                if (file.loadFileAsData (mb))
                    return mb;
            }
        }
        return {};
    };

    auto sr = gin::Processor::getSampleRate();
    if (sr == 0)
        return;
    const juce::ScopedLock stateLock (generatedTableStateLock);

    juce::String tableNames[2];
    juce::MemoryBlock userTables[2];
    int tableSizes[2] {};
    tableNames[0] = osc1Table.toString();
    tableNames[1] = osc2Table.toString();
    userTables[0] = userTable1;
    userTables[1] = userTable2;
    tableSizes[0] = osc1Size;
    tableSizes[1] = osc2Size;

    auto needsLoad = [&] (int osc, const juce::String& name, double sr)
    {
        const auto& v = curTables[osc];
        if (v.name == name && juce::exactlyEqual (v.sampleRate, sr))
            return false;
        return true;
    };

    auto failAndFallback = [&] (int osc, const juce::String& reason)
    {
        const auto fallbackName = osc == 0 ? juce::String ("Analog PWM Square 01")
                                           : juce::String ("Analog PWM Saw 01");
        auto fallbackData = loadMemory (fallbackName);
        gin::Wavetable fallbackTable;
        const auto fallbackLoaded = fallbackData.getSize() > 0
                                 && loadWaveTable (fallbackTable, sr, fallbackData, "flac", -1)
                                 && fallbackTable.getNumTables() > 0;

        {
            const juce::ScopedLock audioLock (dspLock);
            auto& destination = osc == 0 ? osc1Tables : osc2Tables;
            if (fallbackLoaded)
                std::swap (destination, fallbackTable);
            else
                destination.clear();
        }

        if (osc == 0)
        {
            userTable1.reset();
            osc1Table = fallbackName;
            osc1Size = -1;
        }
        else
        {
            userTable2.reset();
            osc2Table = fallbackName;
            osc2Size = -1;
        }
        curTables[osc] = fallbackLoaded ? CurTable { fallbackName, sr } : CurTable {};

        if (wavetableRestoreStatus.isNotEmpty())
            wavetableRestoreStatus += "\n";
        wavetableRestoreStatus += "OSC " + juce::String (osc + 1) + ": " + reason
                               + (fallbackLoaded ? " Loaded the default fallback wavetable."
                                                 : " No fallback wavetable was available; the oscillator table was cleared.");
    };

    auto loadAndSwap = [&] (int osc, const juce::String& name, const juce::MemoryBlock& data,
                            const juce::String& format, int size)
    {
        if (! needsLoad (osc, name, sr))
            return;

        if (data.getSize() <= 0)
        {
            failAndFallback (osc, "the saved wavetable data is missing.");
            return;
        }

        gin::Wavetable newTable;
        const auto maximumUserTableCount = format == "wav" ? 64 : 0;
        if (! loadWaveTable (newTable, sr, data, format, size, maximumUserTableCount))
        {
            failAndFallback (osc, "the saved wavetable failed validation.");
            return;
        }

        const juce::ScopedLock audioLock (dspLock);
        auto& destination = osc == 0 ? osc1Tables : osc2Tables;
        std::swap (destination, newTable);
        curTables[osc] = { name, sr };
    };

    if (userTables[0].getSize() > 0)
    {
        loadAndSwap (0, tableNames[0], userTables[0], "wav", tableSizes[0]);
    }
    else if (auto mb = loadMemory (tableNames[0]); mb.getSize() > 0)
    {
        loadAndSwap (0, tableNames[0], mb, "flac", tableSizes[0]);
    }
    else
    {
        failAndFallback (0, "the saved wavetable asset was not found.");
    }

    if (userTables[1].getSize() > 0)
    {
        loadAndSwap (1, tableNames[1], userTables[1], "wav", tableSizes[1]);
    }
    else if (auto mb = loadMemory (tableNames[1]); mb.getSize() > 0)
    {
        loadAndSwap (1, tableNames[1], mb, "flac", tableSizes[1]);
    }
    else
    {
        failAndFallback (1, "the saved wavetable asset was not found.");
    }
}

void WavetableAudioProcessor::incWavetable (int osc, int delta)
{
    if (! juce::isPositiveAndBelow (osc, Cfg::numOSCs))
        return;

    auto tables = getWavetableNames();
    if (tables.isEmpty())
        return;

    juce::String currentName;
    {
        const juce::ScopedLock lock (generatedTableStateLock);
        currentName = (osc == 0 ? osc1Table : osc2Table).toString();
    }

    auto idx = tables.indexOf (currentName);

    idx += delta;
    if (idx < 0) idx = tables.size() - 1;
    if (idx >= tables.size()) idx = 0;

    {
        const juce::ScopedLock lock (generatedTableStateLock);
        wavetableRestoreStatus.clear();
        wavetableImportRequestIds[size_t (osc)].fetch_add (1, std::memory_order_relaxed);
        if (osc == 0)
        {
            userTable1.reset();
            osc1Table = tables[idx];
            osc1Size = -1;
        }
        else
        {
            userTable2.reset();
            osc2Table = tables[idx];
            osc2Size = -1;
        }
        curTables[osc].name.clear();
    }

    reloadWavetables();
}

void WavetableAudioProcessor::selectWavetable (int osc, const juce::String& tableName)
{
    if (! juce::isPositiveAndBelow (osc, Cfg::numOSCs))
        return;

    {
        const juce::ScopedLock lock (generatedTableStateLock);
        wavetableRestoreStatus.clear();
        wavetableImportRequestIds[size_t (osc)].fetch_add (1, std::memory_order_relaxed);
        if (osc == 0)
        {
            userTable1.reset();
            osc1Table = tableName;
            osc1Size = -1;
            curTables[osc].name.clear();
        }
        else
        {
            userTable2.reset();
            osc2Table = tableName;
            osc2Size = -1;
            curTables[osc].name.clear();
        }
    }

    reloadWavetables();
}

void WavetableAudioProcessor::inspectUserWavetableAsync (int osc, const juce::File& file,
                                                         WavetableInspectionCallback callback)
{
    if (! juce::isPositiveAndBelow (osc, Cfg::numOSCs))
        return;

    uint64_t requestId = 0;
    {
        const juce::ScopedLock lock (generatedTableStateLock);
        requestId = wavetableImportRequestIds[size_t (osc)].fetch_add (1, std::memory_order_relaxed) + 1;
    }
    referenceFileJobs.addJob ([this, osc, file, requestId, callback = std::move (callback)] () mutable
    {
        constexpr int64_t maximumImportBytes = 32 * 1024 * 1024;
        constexpr int chunkBytes = 256 * 1024;
        const auto fileBytes = file.getSize();
        if (fileBytes <= 0 || fileBytes > maximumImportBytes)
        {
            if (callback != nullptr)
                juce::MessageManager::callAsync ([callback = std::move (callback), requestId] () mutable
                {
                    callback (requestId, {}, 0, "Choose a non-empty WAV smaller than 32 MB.");
                });
            return;
        }

        auto input = file.createInputStream();
        if (input == nullptr)
        {
            if (callback != nullptr)
                juce::MessageManager::callAsync ([callback = std::move (callback), requestId] () mutable
                {
                    callback (requestId, {}, 0, "Could not open the selected WAV.");
                });
            return;
        }

        juce::MemoryBlock wavData { size_t (fileBytes) };
        auto offset = int64_t (0);
        while (offset < fileBytes)
        {
            if (wavetableImportRequestIds[size_t (osc)].load (std::memory_order_relaxed) != requestId)
                return;

            const auto bytesToRead = int (std::min<int64_t> (chunkBytes, fileBytes - offset));
            const auto bytesRead = input->read (static_cast<uint8_t*> (wavData.getData()) + offset, bytesToRead);
            if (bytesRead <= 0)
            {
                if (callback != nullptr)
                    juce::MessageManager::callAsync ([callback = std::move (callback), requestId] () mutable
                    {
                        callback (requestId, {}, 0, "Could not read the selected WAV.");
                    });
                return;
            }
            offset += bytesRead;
        }

        if (wavetableImportRequestIds[size_t (osc)].load (std::memory_order_relaxed) != requestId)
            return;

        const auto detectedSize = gin::getWavetableSize (wavData);
        const auto validDetectedSize = detectedSize == 0 || detectedSize == 256 || detectedSize == 512
                                    || detectedSize == 1024 || detectedSize == 2048;
        if (callback != nullptr)
            juce::MessageManager::callAsync ([callback = std::move (callback), requestId,
                                              wavData = std::move (wavData), detectedSize,
                                              validDetectedSize] () mutable
            {
                callback (requestId, std::move (wavData), detectedSize,
                          validDetectedSize ? juce::String() : juce::String ("Unsupported wavetable size metadata; supported sizes are 256, 512, 1024 and 2048 samples."));
            });
    });
}

bool WavetableAudioProcessor::isUserWavetableRequestCurrent (int osc, uint64_t requestId) const
{
    return juce::isPositiveAndBelow (osc, Cfg::numOSCs)
        && wavetableImportRequestIds[size_t (osc)].load (std::memory_order_relaxed) == requestId;
}

void WavetableAudioProcessor::loadUserWavetableAsync (int osc, uint64_t requestId, juce::MemoryBlock wavData,
                                                       juce::String tableName, int size,
                                                       WavetableImportCallback callback)
{
    if (! juce::isPositiveAndBelow (osc, Cfg::numOSCs))
        return;

    referenceFileJobs.addJob ([this, osc, requestId, wavData = std::move (wavData),
                               tableName = std::move (tableName), size,
                               callback = std::move (callback)] () mutable
    {
        auto success = false;
        auto message = juce::String();
        const auto isCurrent = [this, osc, requestId]
        {
            return isUserWavetableRequestCurrent (osc, requestId);
        };
        if (isCurrent())
            success = loadUserWavetable (osc, wavData, tableName, size, isCurrent, message);

        if (callback != nullptr && isCurrent())
            juce::MessageManager::callAsync ([callback = std::move (callback), success,
                                              message = std::move (message)] () mutable
            {
                callback (success, std::move (message));
            });
    });
}

bool WavetableAudioProcessor::loadUserWavetable (int osc, const juce::MemoryBlock& raw,
                                                  const juce::String& tableName, int sz,
                                                  const std::function<bool()>& shouldCancel,
                                                  juce::String& errorMessage)
{
    const auto validSize = sz == 256 || sz == 512 || sz == 1024 || sz == 2048;
    if (! juce::isPositiveAndBelow (osc, Cfg::numOSCs) || raw.isEmpty() || ! validSize)
    {
        errorMessage = "The selected WAV or wavetable size is invalid; use 256, 512, 1024 or 2048 samples per table.";
        return false;
    }

    const auto sampleRate = gin::Processor::getSampleRate();
    if (sampleRate <= 0.0)
    {
        errorMessage = "The synth is not ready to load a wavetable.";
        return false;
    }

    const auto newCacheEntry = CurTable { tableName, sampleRate };

    gin::Wavetable newTable;
    constexpr int maximumUserWavetableCycles = 64;
    if (! loadWaveTable (newTable, sampleRate, raw, "wav", sz, maximumUserWavetableCycles))
    {
        errorMessage = "The WAV could not be converted safely. Use 1–64 exact cycles at 256, 512, 1024 or 2048 samples per cycle, with finite samples within ±16.";
        return false;
    }

    if (shouldCancel && shouldCancel())
        return false;

    // Allocate/copy the serialized source before the audio transaction; only
    // swap the completed block while the shared table state is locked.
    juce::MemoryBlock savedBytes (raw);
    const juce::ScopedLock stateLock (generatedTableStateLock);
    if (shouldCancel && shouldCancel())
        return false;
    const juce::ScopedLock audioLock (dspLock);
    wavetableRestoreStatus.clear();
    auto& destination = osc == 0 ? osc1Tables : osc2Tables;
    std::swap (destination, newTable);
    auto& memory = osc == 0 ? userTable1 : userTable2;
    auto& name = osc == 0 ? osc1Table : osc2Table;
    auto& tableSize = osc == 0 ? osc1Size : osc2Size;
    memory.swapWith (savedBytes);
    name = tableName;
    tableSize = sz;
    curTables[osc] = newCacheEntry;
    return true;
}

//==============================================================================
void WavetableAudioProcessor::stateUpdated()
{
    modMatrix.stateUpdated (state);

    {
        const juce::ScopedLock lock (generatedTableStateLock);
        constexpr size_t maximumUserTableBytes = size_t (32 * 1024 * 1024);
        constexpr size_t maximumEncodedChars = ((maximumUserTableBytes + 2) / 3) * 4;
        wavetableRestoreStatus.clear();
        // Older states can omit the wavetable identifiers; preserve constructor defaults.
        osc1Table = state.getProperty ("wt1", "Analog PWM Square 01");
        osc2Table = state.getProperty ("wt2", "Analog PWM Saw 01");
        osc1Size = state.getProperty ("wt1Size", -1);
        osc2Size = state.getProperty ("wt2Size", -1);
        userTable1.reset();
        userTable2.reset();

        auto appendRestoreError = [this] (const juce::String& error)
        {
            if (wavetableRestoreStatus.isNotEmpty())
                wavetableRestoreStatus += "\n";
            wavetableRestoreStatus += error;
        };
        auto decodeStoredTable = [&] (const juce::Identifier& property, juce::MemoryBlock& destination,
                                      int oscillator)
        {
            const auto encoded = state.getProperty (property).toString();
            if (encoded.isEmpty())
                return true;

            if (size_t (encoded.length()) > maximumEncodedChars)
            {
                appendRestoreError ("OSC " + juce::String (oscillator + 1) + " saved wavetable exceeds the 32 MiB limit.");
                destination.reset();
                return false;
            }

            if (! destination.fromBase64Encoding (encoded) || destination.getSize() > maximumUserTableBytes)
            {
                appendRestoreError ("OSC " + juce::String (oscillator + 1) + " saved wavetable data is malformed or oversized.");
                destination.reset();
                return false;
            }
            return true;
        };

        if (! decodeStoredTable ("wt1Data", userTable1, 0))
        {
            osc1Table = "Analog PWM Square 01";
            osc1Size = -1;
        }
        if (! decodeStoredTable ("wt2Data", userTable2, 1))
        {
            osc2Table = "Analog PWM Saw 01";
            osc2Size = -1;
        }
        curTables[0].name.clear();
        curTables[1].name.clear();
        for (auto& requestId : wavetableImportRequestIds)
            requestId.fetch_add (1, std::memory_order_relaxed);
    }

    reloadWavetables();
    presetLoaded = true;
    lastMono = globalParams.mono->isOn();
}

void WavetableAudioProcessor::updateState()
{
    modMatrix.updateState (state);

    juce::String table1Name, table2Name;
    int table1Size = -1, table2Size = -1;
    juce::MemoryBlock table1Data, table2Data;
    {
        const juce::ScopedLock lock (generatedTableStateLock);
        table1Name = osc1Table.toString();
        table2Name = osc2Table.toString();
        table1Size = osc1Size;
        table2Size = osc2Size;
        table1Data = userTable1;
        table2Data = userTable2;
    }

    state.setProperty ("wt1", table1Name, nullptr);
    state.setProperty ("wt2", table2Name, nullptr);
    state.setProperty ("wt1Size", table1Size, nullptr);
    state.setProperty ("wt2Size", table2Size, nullptr);
    state.setProperty ("wt1Data", table1Data.toBase64Encoding(), nullptr);
    state.setProperty ("wt2Data", table2Data.toBase64Encoding(), nullptr);
}

//==============================================================================
juce::File WavetableAudioProcessor::getProgramDirectory()
{
    auto dir = userResourceRoot().getChildFile ("Presets");

    if (! dir.isDirectory())
        dir.createDirectory();

    return dir;
}

juce::Array<juce::File> WavetableAudioProcessor::getFactoryProgramDirectories()
{
    return { systemResourceRoot().getChildFile ("Presets") };
}

juce::StringArray WavetableAudioProcessor::getWavetableNames() const
{
    juce::StringArray tables;
    for (auto& f : getWavetableFiles())
        tables.add (f.getFileNameWithoutExtension());

    tables.sortNatural();
    return tables;
}

juce::Array<juce::File> WavetableAudioProcessor::getWavetableFiles() const
{
    juce::Array<juce::File> files;
    auto wtDir = systemResourceRoot().getChildFile ("Wavetables");
    if (wtDir.isDirectory())
        files = wtDir.findChildFiles (juce::File::findFiles, true, "*.wt2048");

    struct Sorter
    {
        static int compareElements (const juce::File& a, const juce::File& b)
        {
            auto categoryCmp = a.getParentDirectory().getFileName()
                                .compareNatural (b.getParentDirectory().getFileName());
            if (categoryCmp != 0)
                return categoryCmp;
            return a.getFileNameWithoutExtension()
                    .compareNatural (b.getFileNameWithoutExtension());
        }
    };
    Sorter sorter;
    files.sort (sorter);

    return files;
}

//==============================================================================
void WavetableAudioProcessor::setupModMatrix()
{
    modSrcPressure  = modMatrix.addPolyModSource ("mpep", "MPE Pressure", false);
    modSrcTimbre    = modMatrix.addPolyModSource ("mpet", "MPE Timbre", false);
    modSrcPitchbend = modMatrix.addPolyModSource ("mpebp", "MPE Pitch Bend", true);

    modScrPitchBend = modMatrix.addMonoModSource ("pb", "Pitch Bend", true);

    modSrcNote      = modMatrix.addPolyModSource ("note", "MIDI Note Number", false);
    modSrcVelocity  = modMatrix.addPolyModSource ("vel", "MIDI Velocity", false);

    for (int i = 0; i < Cfg::numLFOs; i++)
        modSrcMonoLFO.add (modMatrix.addMonoModSource (juce::String::formatted ("mlfo%d", i + 1), juce::String::formatted ("LFO %d (Mono)", i + 1), true));

    for (int i = 0; i < Cfg::numLFOs; i++)
        modSrcLFO.add (modMatrix.addPolyModSource (juce::String::formatted ("lfo%d", i + 1), juce::String::formatted ("LFO %d", i + 1), true));

    modSrcMonoStep = modMatrix.addMonoModSource ("mstep", "Step LFO (Mono)", true);
    modSrcStep     = modMatrix.addPolyModSource ("step", "Step LFO", true);
    modSrcFilter   = modMatrix.addPolyModSource ("fenv", "Filter Envelope", false);

    for (int i = 0; i < Cfg::numENVs; i++)
        modSrcEnv.add (modMatrix.addPolyModSource (juce::String::formatted ("env%d", i + 1), juce::String::formatted ("Envelope %d", i + 1), false));

    for (int i = 0; i <= 119; i++)
    {
        juce::String name = juce::MidiMessage::getControllerName (i);
        if (name.isEmpty())
            modSrcCC.add (modMatrix.addMonoModSource (juce::String::formatted ("cc%d", i), juce::String::formatted ("CC %d", i), false));
        else
            modSrcCC.add (modMatrix.addMonoModSource (juce::String::formatted ("cc%d", i), juce::String::formatted ("CC %d ", i) + name, false));
    }
    
    auto firstMonoParam = globalParams.mono;
    bool polyParam = true;
    for (auto pp : getPluginParameters())
    {
        if (pp == firstMonoParam)
            polyParam = false;

        if (! pp->isInternal() || pp == delayParams.delay)
            modMatrix.addParameter (pp, polyParam, getSmoothingTime (pp));
    }

    modMatrix.build();
}

bool WavetableAudioProcessor::isParamLocked (gin::Parameter* p)
{
    if (p == uiParams.activeMOD) return true;
    if (p == uiParams.activeLFO) return true;
    if (p == uiParams.activeENV) return true;

    return false;
}

float WavetableAudioProcessor::getSmoothingTime (gin::Parameter*)
{
    return 0.02f;
}

void WavetableAudioProcessor::reset()
{
    Processor::reset();

    gate.reset();
    chorus.reset();
    stereoDelay.reset();
    reverb.reset();
	bitcrusher.reset();
	fireAmp.reset();
	grindAmp.reset();

    for (auto& l : modLFOs)
        l.reset();

    modStepLFO.reset();

    reloadWavetables();
}

void WavetableAudioProcessor::prepareToPlay (double newSampleRate, int newSamplesPerBlock)
{
    Processor::prepareToPlay (newSampleRate, newSamplesPerBlock);

    setCurrentPlaybackSampleRate (newSampleRate);

    modMatrix.setSampleRate (newSampleRate);

    gate.setSampleRate (newSampleRate);
    chorus.setSampleRate (newSampleRate);
    stereoDelay.setSampleRate (newSampleRate);
    reverb.setSampleRate (float (newSampleRate));
    for (auto& band : eqFilters)
        for (auto& filter : band)
            filter.reset();
    sidechainEnvelope = 0.0f;

    for (auto& l : modLFOs)
        l.setSampleRate (newSampleRate);

    modStepLFO.setSampleRate (newSampleRate);

    reloadWavetables();
    analogTables.setSampleRate (newSampleRate);
}

void WavetableAudioProcessor::releaseResources()
{
}

bool WavetableAudioProcessor::isBusesLayoutSupported (const BusesLayout& layout) const
{
    if (layout.inputBuses.size() > 1 || layout.outputBuses.size() != 1)
        return false;

    if (layout.outputBuses[0] != juce::AudioChannelSet::stereo())
        return false;

    if (layout.inputBuses.size() == 1 && ! layout.inputBuses[0].isDisabled()
        && layout.inputBuses[0] != juce::AudioChannelSet::mono()
        && layout.inputBuses[0] != juce::AudioChannelSet::stereo())
        return false;

    return true;
}

void WavetableAudioProcessor::renderReferencePreview (juce::AudioBuffer<float>& buffer)
{
    if (! referencePreviewPlaying.load (std::memory_order_acquire))
        return;

    const auto& preview = referencePreview;
    const auto outputRate = juce::AudioProcessor::getSampleRate();
    if (preview == nullptr || ! std::isfinite (outputRate) || outputRate <= 0.0
        || ! std::isfinite (preview->sampleRate) || preview->sampleRate <= 0.0
        || preview->samples.getNumSamples() <= 0)
    {
        referencePreviewPlaying.store (false, std::memory_order_release);
        return;
    }

    buffer.clear();
    const auto sourceChannels = preview->samples.getNumChannels();
    const auto sourceLength = preview->samples.getNumSamples();
    auto outputPosition = referencePreviewPosition;
    const auto rateRatio = preview->sampleRate / outputRate;
    auto ended = false;

    for (int frame = 0; frame < buffer.getNumSamples(); ++frame, ++outputPosition)
    {
        const auto sourcePosition = double (outputPosition) * rateRatio;
        if (sourcePosition >= double (sourceLength))
        {
            ended = true;
            break;
        }

        const auto sourceIndex = int (sourcePosition);
        const auto nextIndex = juce::jmin (sourceLength - 1, sourceIndex + 1);
        const auto fraction = float (sourcePosition - double (sourceIndex));
        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        {
            const auto sourceChannel = sourceChannels == 1 ? 0 : juce::jmin (channel, sourceChannels - 1);
            const auto first = preview->samples.getSample (sourceChannel, sourceIndex);
            const auto second = preview->samples.getSample (sourceChannel, nextIndex);
            buffer.setSample (channel, frame, first + fraction * (second - first));
        }
    }

    referencePreviewPosition = outputPosition;
    if (ended || double (outputPosition) * rateRatio >= double (sourceLength))
        referencePreviewPlaying.store (false, std::memory_order_release);
}

void WavetableAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;

    auto outputBuffer = getBusBuffer (buffer, false, 0);
    auto sidechainBuffer = getBusBuffer (buffer, true, 0);
    if (outputBuffer.getNumChannels() != 2)
        return;

    if (! dspLock.tryEnter())
    {
        blockMissed = true;
        outputBuffer.clear();
        return;
    }

    if (midiLearn)
        midiLearn->processBlock (midi, outputBuffer.getNumSamples());

	if (mtsClient)
		for (auto itr : midi)
			if (auto m = itr.getMessage(); m.isSysEx())
				MTS_ParseMIDIDataU (mtsClient, itr.data, itr.numBytes);

    if (blockMissed || presetLoaded || lastMono != globalParams.mono->isOn())
    {
        blockMissed = presetLoaded = false;
        lastMono = globalParams.mono->isOn();
        stereoDelay.reset();
        reverb.reset();
        turnOffAllVoices (false);
    }

    startBlock();
    setMPE (globalParams.mpe->isOn());
    setPitchBendRange (globalParams.pitchBend->getUserValueInt());

    playhead = getPlayHead();

    int pos = 0;
    int todo = outputBuffer.getNumSamples();

    outputBuffer.clear();

    setMono (lastMono);
    setLegato (globalParams.legato->isOn());
    setGlissando (globalParams.glideMode->getProcValue() == 1.0f);
    setPortamento (globalParams.glideMode->getProcValue() == 2.0f);
    setGlideRate (globalParams.glideRate->getProcValue());
    setNumVoices (int (globalParams.voices->getProcValue()));

    while (todo > 0)
    {
        int thisBlock = std::min (todo, 32);

        updateParams (thisBlock);

        renderNextBlock (outputBuffer, midi, pos, thisBlock);

        auto bufferSlice = gin::sliceBuffer (outputBuffer, pos, thisBlock);
        applyEffects (bufferSlice);

        modMatrix.finishBlock (thisBlock);

        pos += thisBlock;
        todo -= thisBlock;
    }

    const auto sidechainConnected = sidechainParams.enable->isOn() && sidechainBuffer.getNumChannels() > 0;
    const auto threshold = sidechainParams.threshold->getProcValue();
    const auto amount = sidechainParams.amount->getProcValue();
    const auto releaseSeconds = juce::jmax (0.01f, sidechainParams.release->getProcValue());
    const auto sampleRate = float (juce::AudioProcessor::getSampleRate());
    const auto attackCoefficient = sampleRate > 0.0f ? std::exp (-1.0f / (0.001f * sampleRate)) : 0.0f;
    const auto releaseCoefficient = sampleRate > 0.0f ? std::exp (-1.0f / (releaseSeconds * sampleRate)) : 0.0f;
    for (int frame = 0; frame < outputBuffer.getNumSamples(); ++frame)
    {
        auto detector = 0.0f;
        if (sidechainConnected)
            for (int channel = 0; channel < sidechainBuffer.getNumChannels(); ++channel)
            {
                const auto sample = sidechainBuffer.getSample (channel, frame);
                if (std::isfinite (sample))
                    detector = juce::jmax (detector, std::abs (sample));
            }

        if (! std::isfinite (sidechainEnvelope) || sidechainEnvelope < 0.0f)
            sidechainEnvelope = 0.0f;

        if (detector > sidechainEnvelope)
            sidechainEnvelope = attackCoefficient * sidechainEnvelope + (1.0f - attackCoefficient) * detector;
        else
            sidechainEnvelope *= releaseCoefficient;

        const auto thresholdRange = juce::jmax (1.0e-4f, 1.0f - threshold);
        const auto aboveThreshold = juce::jlimit (0.0f, 1.0f, (sidechainEnvelope - threshold) / thresholdRange);
        const auto duckGain = sidechainConnected ? 1.0f - amount * aboveThreshold : 1.0f;
        for (int channel = 0; channel < outputBuffer.getNumChannels(); ++channel)
            outputBuffer.setSample (channel, frame, outputBuffer.getSample (channel, frame) * duckGain);
    }

    // The A/B reference is preloaded by the analysis worker and bypasses synth FX.
    renderReferencePreview (outputBuffer);

    playhead = nullptr;

    if (outputBuffer.getNumSamples() <= scopeFifo.getFreeSpace()
        && outputBuffer.getNumChannels() == scopeFifo.getNumChannels())
        scopeFifo.write (outputBuffer);

    endBlock (outputBuffer.getNumSamples());
       
    dspLock.exit();
}

juce::Array<float> WavetableAudioProcessor::getLiveFilterCutoff()
{
    juce::Array<float> values;

    for (auto v : voices)
    {
        if (v->isActive())
        {
            auto vav = dynamic_cast<WavetableVoice*>(v);
            values.add (vav->getFilterCutoffNormalized());
        }
    }
    return values;
}

gin::WTOscillator::Params WavetableAudioProcessor::getLiveWTParams (int osc)
{
    for (auto v : voices)
        if (v->isActive())
            if (auto vav = dynamic_cast<WavetableVoice*>(v))
                return vav->getLiveWTParams (osc);

    gin::WTOscillator::Params p;
    p.position  = oscParams[osc].pos->getUserValue() / 100.0f;
    p.formant   = oscParams[osc].formant->getUserValue();
    p.bend      = oscParams[osc].bend->getUserValue();
    return p;
}

void WavetableAudioProcessor::applyEffect (juce::AudioSampleBuffer& buffer, int fxId)
{
    // Apply gate
    if (fxId == fxGate && gateParams.enable->isOn())
        gate.process (buffer, noteOnIndex, noteOffIndex);

    // Apply Chorus
    if (fxId == fxChorus && chorusParams.enable->isOn())
        chorus.process (buffer);

    // Apply Distortion
    if (fxId == fxDistort && distortionParams.enable->isOn())
    {
        auto mode = fxParams.distMode->getUserValueInt();
        if (mode == 0)
        {
            auto clip = 1.0f / (2.0f * distortionVal);
            gin::Distortion::processBlock (buffer, distortionVal, -clip, clip);
        }
        else if (mode == 1)
        {
            bitcrusher.processReplacing ((float**)buffer.getArrayOfWritePointers(), (float**)buffer.getArrayOfWritePointers(), buffer.getNumSamples());
        }
        else if (mode == 2)
        {
            fireAmp.processReplacing ((float**)buffer.getArrayOfWritePointers(), (float**)buffer.getArrayOfWritePointers(), buffer.getNumSamples());
        }
        else if (mode == 3)
        {
            grindAmp.processReplacing ((float**)buffer.getArrayOfWritePointers(), (float**)buffer.getArrayOfWritePointers(), buffer.getNumSamples());
        }
    }

    // Apply Delay
    if (fxId == fxDelay && delayParams.enable->isOn())
    {
        if (delayParams.sync->isOn())
            stereoDelay.process (buffer);
        else
            stereoDelay.processSmoothed (buffer);
    }

    // Apply Reverb
    if (fxId == fxReverb && reverbParams.enable->isOn())
        reverb.process (buffer.getWritePointer (0), buffer.getWritePointer (1), buffer.getNumSamples ());
}

void WavetableAudioProcessor::applyEffects (juce::AudioSampleBuffer& buffer)
{
    applyEffect (buffer, fxParams.fx1->getUserValueInt());
    applyEffect (buffer, fxParams.fx2->getUserValueInt());
    applyEffect (buffer, fxParams.fx3->getUserValueInt());
    applyEffect (buffer, fxParams.fx4->getUserValueInt());
    applyEffect (buffer, fxParams.fx5->getUserValueInt());

    applyEqualizer (buffer);

    // Output gain
    outputGain.process (buffer);
}

void WavetableAudioProcessor::applyEqualizer (juce::AudioSampleBuffer& buffer)
{
    const auto sampleRate = float (gin::Processor::getSampleRate());
    if (sampleRate <= 0.0f)
        return;

    const std::array<float, 3> frequencies { 120.0f, 1000.0f, 8000.0f };
    const std::array<float, 3> gains { eqParams.low->getProcValue(), eqParams.mid->getProcValue(),
                                       eqParams.high->getProcValue() };
    for (int band = 0; band < 3; ++band)
    {
        const auto a = std::pow (10.0f, gains[size_t (band)] / 40.0f);
        const auto safeFrequency = juce::jmin (frequencies[size_t (band)], sampleRate * 0.45f);
        const auto omega = juce::MathConstants<float>::twoPi * safeFrequency / sampleRate;
        const auto cosine = std::cos (omega);
        const auto alpha = std::sin (omega) / (2.0f * 0.70710678f);
        const auto a0 = 1.0f + alpha / a;
        const auto b0 = (1.0f + alpha * a) / a0;
        const auto b1 = (-2.0f * cosine) / a0;
        const auto b2 = (1.0f - alpha * a) / a0;
        const auto a1 = (-2.0f * cosine) / a0;
        const auto a2 = (1.0f - alpha / a) / a0;

        for (int channel = 0; channel < juce::jmin (2, buffer.getNumChannels()); ++channel)
            eqFilters[band][channel].setCoefficients (b0, b1, b2, a1, a2);
    }

    for (int channel = 0; channel < juce::jmin (2, buffer.getNumChannels()); ++channel)
    {
        auto* samples = buffer.getWritePointer (channel);
        for (int frame = 0; frame < buffer.getNumSamples(); ++frame)
        {
            auto sample = samples[frame];
            for (int band = 0; band < 3; ++band)
                sample = eqFilters[band][channel].process (sample);
            samples[frame] = sample;
        }
    }
}

void WavetableAudioProcessor::updateParams (int newBlockSize)
{
    // Update Mono LFOs
    for (int i = 0; i < Cfg::numLFOs; i++)
    {
        if (lfoParams[i].enable->isOn())
        {
            gin::LFO::Parameters params;

            float freq = 0;
            if (lfoParams[i].sync->getProcValue() > 0.0f)
                freq = 1.0f / gin::NoteDuration::getNoteDurations()[size_t (lfoParams[i].beat->getProcValue())].toSeconds (playhead);
            else
                freq = modMatrix.getValue (lfoParams[i].rate);

            params.waveShape = (gin::LFO::WaveShape) int (lfoParams[i].wave->getProcValue());
            params.frequency = freq;
            params.phase     = modMatrix.getValue (lfoParams[i].phase);
            params.offset    = modMatrix.getValue (lfoParams[i].offset);
            params.depth     = modMatrix.getValue (lfoParams[i].depth);
            params.delay     = 0;
            params.fade      = 0;

            modLFOs[i].setParameters (params);
            modLFOs[i].process (newBlockSize);

            modMatrix.setMonoValue (modSrcMonoLFO[i], modLFOs[i].getOutput());
        }
        else
        {
            modMatrix.setMonoValue (modSrcMonoLFO[i], 0);
        }
    }

    // Update Mono Step LFO
    if (stepLfoParams.enable->isOn())
    {
        float freq = 1.0f / gin::NoteDuration::getNoteDurations()[size_t (stepLfoParams.beat->getProcValue())].toSeconds (playhead);

        modStepLFO.setFreq (freq);

        int n = int (stepLfoParams.length->getProcValue());
        modStepLFO.setNumPoints (n);
        for (int i = n; --i >= 0;)
            modStepLFO.setPoint (i, stepLfoParams.level[i]->getProcValue());

        modStepLFO.process (newBlockSize);

        modMatrix.setMonoValue (modSrcMonoStep, modStepLFO.getOutput());
    }
    else
    {
        modMatrix.setMonoValue (modSrcMonoStep, 0);
    }

    // Update Gate
    if (gateParams.enable->isOn())
    {
        float freq = 1.0f / gin::NoteDuration::getNoteDurations()[size_t (gateParams.beat->getProcValue())].toSeconds (playhead);

        int n = int (gateParams.length->getProcValue());

        gate.setLength (n);

        for (int i = 0; i < n; i++)
            gate.setStep (i, gateParams.l[i]->isOn(), gateParams.r[i]->isOn());

        gate.setFrequency (freq);
        gate.setAttack (modMatrix.getValue (gateParams.attack));
        gate.setRelease (modMatrix.getValue (gateParams.release));
    }

    // Update Chorus
    if (chorusParams.enable->isOn())
    {
        chorus.setParams (modMatrix.getValue (chorusParams.delay),
                          modMatrix.getValue (chorusParams.rate),
                          modMatrix.getValue (chorusParams.depth),
                          modMatrix.getValue (chorusParams.width),
                          modMatrix.getValue (chorusParams.mix));
    }

    // Update Distortion
    if (distortionParams.enable->isOn())
    {
        auto mode = fxParams.distMode->getUserValueInt();
        if (mode == 0)
        {
            distortionVal = modMatrix.getValue (distortionParams.amount);
        }
        else if (mode == 1)
        {
            bitcrusher.setParameter (0, modMatrix.getValue (bitcrusherParams.rez));
            bitcrusher.setParameter (1, modMatrix.getValue (bitcrusherParams.rate));
            bitcrusher.setParameter (2, modMatrix.getValue (bitcrusherParams.hard));
            bitcrusher.setParameter (3, modMatrix.getValue (bitcrusherParams.mix));
        }
        else if (mode == 2)
        {
            fireAmp.setParameter (0, modMatrix.getValue (fireAmpParams.gain));
            fireAmp.setParameter (1, modMatrix.getValue (fireAmpParams.tone));
            fireAmp.setParameter (2, modMatrix.getValue (fireAmpParams.output));
            fireAmp.setParameter (3, modMatrix.getValue (fireAmpParams.mix));
        }
        else if (mode == 3)
        {
            grindAmp.setParameter (0, modMatrix.getValue (grindAmpParams.gain));
            grindAmp.setParameter (1, modMatrix.getValue (grindAmpParams.tone));
            grindAmp.setParameter (2, modMatrix.getValue (grindAmpParams.output));
            grindAmp.setParameter (3, modMatrix.getValue (grindAmpParams.mix));
        }
    }

    // Update Delay
    if (delayParams.enable->isOn())
    {
        if (delayParams.sync->isOn())
        {
            auto& duration = gin::NoteDuration::getNoteDurations()[(size_t)modMatrix.getValue (delayParams.beat)];
            delayParams.delay->setUserValue (duration.toSeconds (getPlayHead()));
            stereoDelay.setParams (delayParams.delay->getUserValue(),
                                   modMatrix.getValue (delayParams.mix),
                                   modMatrix.getValue (delayParams.fb),
                                   modMatrix.getValue (delayParams.cf));
        }
        else
        {
            delayParams.delay->setUserValue (modMatrix.getValue (delayParams.time));
            stereoDelay.setParams (modMatrix.getValue (delayParams.delay),
                                   modMatrix.getValue (delayParams.mix),
                                   modMatrix.getValue (delayParams.fb),
                                   modMatrix.getValue (delayParams.cf));
        }
    }

    // Update Reverb
    if (reverbParams.enable->isOn())
    {
        reverb.setSize (modMatrix.getValue (reverbParams.size));
        reverb.setDecay (modMatrix.getValue (reverbParams.decay));
        reverb.setLowpass (modMatrix.getValue (reverbParams.lowpass));
        reverb.setDamping (modMatrix.getValue (reverbParams.damping));
        reverb.setPredelay (modMatrix.getValue (reverbParams.predelay));
        reverb.setMix (modMatrix.getValue (reverbParams.mix));
    }

    // Output gain
    outputGain.setGain (modMatrix.getValue (globalParams.level));
}

bool WavetableAudioProcessor::loadWaveTable (gin::Wavetable& table, double sr, const juce::MemoryBlock& wav,
                                             const juce::String& format, int size, int maximumTableCount)
{
    auto is = new juce::MemoryInputStream (wav, false);

    if (format == "wav")
    {
        if (auto reader = std::unique_ptr<juce::AudioFormatReader> (juce::WavAudioFormat().createReaderFor (is, true)))
        {
            if (size <= 0)
                size = gin::getWavetableSize (wav);

            if (size > 0)
            {
                const auto tableCount = reader->lengthInSamples / size;
                const auto supportedImportSize = size == 256 || size == 512 || size == 1024 || size == 2048;
                if (maximumTableCount > 0
                    && (! supportedImportSize || reader->lengthInSamples <= 0
                        || tableCount < 1 || tableCount > maximumTableCount
                        || reader->lengthInSamples % size != 0))
                    return false;

                int samplesToUse = int (reader->lengthInSamples);
                int frames = samplesToUse / size;

                samplesToUse = frames * size;

                juce::AudioSampleBuffer buf (1, samplesToUse);
                if (! reader->read (&buf, 0, samplesToUse, 0, true, false))
                    return false;

                if (maximumTableCount > 0)
                    for (int sample = 0; sample < samplesToUse; ++sample)
                    {
                        const auto value = buf.getSample (0, sample);
                        if (! std::isfinite (value) || std::abs (value) > 16.0f)
                            return false;
                    }

                gin::Wavetable t;
                loadWavetables (t, sr, buf, reader->sampleRate, size);

                juce::ScopedLock sl (dspLock);
                std::swap (t, table);

                return true;
            }
        }
    }
    else if (format == "flac")
    {
        if (auto reader = std::unique_ptr<juce::AudioFormatReader> (juce::FlacAudioFormat().createReaderFor (is, true)))
        {
            juce::AudioSampleBuffer buf (1, int (reader->lengthInSamples));
            reader->read (&buf, 0, int (reader->lengthInSamples), 0, true, false);

            gin::Wavetable t;
            loadWavetables (t, sr, buf, reader->sampleRate, 2048);

            juce::ScopedLock sl (dspLock);
            std::swap (t, table);

            return true;
        }
    }

    return false;
}

void WavetableAudioProcessor::handleMidiEvent (const juce::MidiMessage& m)
{
    gin::Synthesiser::handleMidiEvent (m);

    if (m.isPitchWheel())
        modMatrix.setMonoValue (modScrPitchBend, float (m.getPitchWheelValue()) / 0x2000 - 1.0f);
}

void WavetableAudioProcessor::handleController ([[maybe_unused]] int ch, int num, int val)
{
	if (num >= 0 && num <= 119)
		modMatrix.setMonoValue (modSrcCC[num], val / 127.0f);
}

//==============================================================================
bool WavetableAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* WavetableAudioProcessor::createEditor()
{
    return new gin::ScaledPluginEditor (new WavetableAudioProcessorEditor (*this), state);
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new WavetableAudioProcessor();
}
