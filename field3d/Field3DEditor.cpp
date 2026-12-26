#include "Field3DEditor.h"

#include <algorithm>
#include <cmath>

namespace
{
namespace Theme
{
// Five neutral colours.
const juce::Colour ink      { 0xff08090b };
const juce::Colour graphite { 0xff101216 };
const juce::Colour slate    { 0xff171a1f };
const juce::Colour line     { 0xff2a2e36 };
const juce::Colour text     { 0xffe8eaee };

// Neutral shades derived from the text colour.
const juce::Colour secondary { 0xff969ba5 };
const juce::Colour muted     { 0xff5e636d };

// Three status colours.
const juce::Colour ok    { 0xff4fd6c4 }; // active, live signal
const juce::Colour warn  { 0xfff2c14e }; // affected parameter, caution
const juce::Colour alert { 0xfff0675f }; // clipping, danger
}

juce::Font makeFont (float height, const juce::String& style = {})
{
    auto options = juce::FontOptions().withHeight (height);
    if (style.isNotEmpty())
        options = options.withStyle (style);
    return juce::Font (options);
}

juce::Colour knobColour (int index)
{
    return index >= 8 ? Theme::warn : Theme::ok;
}

juce::ColourGradient verticalRamp (juce::Colour top, juce::Colour bottom, juce::Rectangle<float> area)
{
    return juce::ColourGradient (top, area.getX(), area.getY(), bottom, area.getX(), area.getBottom(), false);
}

juce::ColourGradient horizontalRamp (juce::Colour left, juce::Colour right, juce::Rectangle<float> area)
{
    return juce::ColourGradient (left, area.getX(), area.getCentreY(), right, area.getRight(), area.getCentreY(), false);
}

juce::ColourGradient radialFade (juce::Colour colour, float alpha, juce::Point<float> centre, float radius)
{
    return juce::ColourGradient (colour.withAlpha (alpha), centre.x, centre.y,
                                 colour.withAlpha (0.0f), centre.x + radius, centre.y, true);
}

juce::String signedValue (float value, int decimals = 2)
{
    return juce::String (value >= 0.0f ? "+" : "") + juce::String (value, decimals);
}

void drawCard (juce::Graphics& g, juce::Rectangle<float> bounds, juce::Colour tint)
{
    constexpr float corner = 14.0f;

    g.setColour (juce::Colours::black.withAlpha (0.35f));
    g.fillRoundedRectangle (bounds.translated (0.0f, 3.0f).expanded (1.5f, 1.0f), corner + 2.0f);

    g.setGradientFill (verticalRamp (Theme::slate.withAlpha (0.96f), Theme::graphite.withAlpha (0.98f), bounds));
    g.fillRoundedRectangle (bounds, corner);

    juce::ColourGradient outline (tint.withAlpha (0.30f), bounds.getX(), bounds.getY(),
                                  Theme::line.withAlpha (0.90f), bounds.getRight(), bounds.getBottom(), false);
    g.setGradientFill (outline);
    g.drawRoundedRectangle (bounds.reduced (0.5f), corner, 1.0f);

    g.setColour (juce::Colours::white.withAlpha (0.05f));
    g.drawLine (bounds.getX() + corner, bounds.getY() + 1.0f,
                bounds.getRight() - corner, bounds.getY() + 1.0f, 1.0f);
}

void drawPanelHeading (juce::Graphics& g, juce::Rectangle<float> panel,
                       const juce::String& title, const juce::String& subtitle, juce::Colour accent)
{
    auto area = panel.reduced (18.0f, 16.0f).removeFromTop (22.0f);
    g.setColour (accent);
    g.fillRoundedRectangle (area.getX(), area.getY() + 3.0f, 3.0f, 16.0f, 1.5f);
    g.setColour (Theme::text);
    g.setFont (makeFont (12.0f, "Bold"));
    g.drawText (title, area.withTrimmedLeft (11.0f), juce::Justification::centredLeft, false);
    g.setColour (Theme::muted);
    g.setFont (makeFont (7.5f, "Bold"));
    g.drawText (subtitle, area, juce::Justification::centredRight, false);
}

void drawCornerBrackets (juce::Graphics& g, juce::Rectangle<float> bounds, juce::Colour accent)
{
    constexpr float len = 12.0f;
    g.setColour (accent);
    g.drawLine (bounds.getX(), bounds.getY(), bounds.getX() + len, bounds.getY(), 1.4f);
    g.drawLine (bounds.getX(), bounds.getY(), bounds.getX(), bounds.getY() + len, 1.4f);
    g.drawLine (bounds.getRight() - len, bounds.getY(), bounds.getRight(), bounds.getY(), 1.4f);
    g.drawLine (bounds.getRight(), bounds.getY(), bounds.getRight(), bounds.getY() + len, 1.4f);
    g.drawLine (bounds.getX(), bounds.getBottom() - len, bounds.getX(), bounds.getBottom(), 1.4f);
    g.drawLine (bounds.getX(), bounds.getBottom(), bounds.getX() + len, bounds.getBottom(), 1.4f);
    g.drawLine (bounds.getRight() - len, bounds.getBottom(), bounds.getRight(), bounds.getBottom(), 1.4f);
    g.drawLine (bounds.getRight(), bounds.getBottom() - len, bounds.getRight(), bounds.getBottom(), 1.4f);
}

//==============================================================================
enum NodeSource
{
    SrcLeft = 0,
    SrcRight,
    SrcMid,
    SrcSide,
    SrcSub,
    SrcSideLeft,
    SrcSideRight
};

struct NodeDef
{
    const char* label = nullptr;
    float x = 0.0f;
    float y = 0.0f;
    int source = SrcLeft;
};

struct FormatLayout
{
    int count = 0;
    std::array<NodeDef, 8> nodes {};
};

FormatLayout makeFormatLayout (int format)
{
    FormatLayout layout {};
    auto add = [&layout] (const char* label, float x, float y, int source)
    {
        if (layout.count < static_cast<int> (layout.nodes.size()))
            layout.nodes[static_cast<size_t> (layout.count++)] = { label, x, y, source };
    };

    switch (format)
    {
        case 0:
            add ("L", -1.0f, 0.0f, SrcLeft);
            add ("R", 1.0f, 0.0f, SrcRight);
            break;
        case 1:
            add ("M", -0.45f, 0.0f, SrcMid);
            add ("S", 0.45f, 0.0f, SrcSide);
            break;
        case 2:
            add ("L", -1.0f, 0.15f, SrcLeft);
            add ("C", 0.0f, 0.62f, SrcMid);
            add ("R", 1.0f, 0.15f, SrcRight);
            break;
        case 3:
            add ("L", -0.85f, 0.25f, SrcLeft);
            add ("R", 0.85f, 0.25f, SrcRight);
            add ("SUB", 0.0f, 0.72f, SrcSub);
            break;
        case 4:
            add ("L", -0.85f, 0.45f, SrcLeft);
            add ("C", 0.0f, 0.92f, SrcMid);
            add ("R", 0.85f, 0.45f, SrcRight);
            add ("SUB", 0.0f, 0.55f, SrcSub);
            add ("LS", -0.90f, -0.55f, SrcSideLeft);
            add ("RS", 0.90f, -0.55f, SrcSideRight);
            break;
        default:
            add ("L", -0.85f, 0.50f, SrcLeft);
            add ("C", 0.0f, 0.96f, SrcMid);
            add ("R", 0.85f, 0.50f, SrcRight);
            add ("SUB", 0.0f, 0.60f, SrcSub);
            add ("LS", -1.0f, 0.0f, SrcSideLeft);
            add ("RS", 1.0f, 0.0f, SrcSideRight);
            add ("LB", -0.75f, -0.75f, SrcSideLeft);
            add ("RB", 0.75f, -0.75f, SrcSideRight);
            break;
    }
    return layout;
}

const FormatLayout& formatLayout (int format)
{
    static const std::array<FormatLayout, 6> layouts {
        makeFormatLayout (0), makeFormatLayout (1), makeFormatLayout (2),
        makeFormatLayout (3), makeFormatLayout (4), makeFormatLayout (5)
    };
    return layouts[static_cast<size_t> (juce::jlimit (0, 5, format))];
}

const char* formatName (int format)
{
    static const char* const names[] { "STEREO", "M/S", "L-C-R", "2.1", "5.1", "7.1" };
    return names[static_cast<size_t> (juce::jlimit (0, 5, format))];
}

const char* formatTip (int format)
{
    static const char* const tips[] {
        "Stereo monitor: two bus nodes, Left and Right.",
        "Mid / Side monitor: Mid and Side bus nodes.",
        "Left-Center-Right monitor: three bus nodes around the listener.",
        "2.1 monitor nodes: Left, Right and Sub, derived from the stereo output.",
        "5.1 monitor nodes: L, C, R, SUB, LS, RS, derived from the stereo output (virtual, no surround bus).",
        "7.1 monitor nodes: L, C, R, SUB, LS, RS, LB, RB, derived from the stereo output (virtual, no surround bus)."
    };
    return tips[static_cast<size_t> (juce::jlimit (0, 5, format))];
}

//==============================================================================
struct CategoryBase
{
    const char* name;
    float x, y, z, spread, center, pan, width, room, ceiling, saturation, compress;
};

const std::array<CategoryBase, 14> categoryBases {{
    { "KICK",     0.00f, 0.00f, -0.20f, 0.25f, 1.00f, 0.00f, 0.80f, 0.15f, -1.0f, 0.25f, 0.30f },
    { "SNARE",    0.00f, 0.05f,  0.05f, 0.60f, 0.90f, 0.00f, 1.00f, 0.40f, -1.0f, 0.20f, 0.30f },
    { "HATS",     0.20f, 0.20f,  0.35f, 0.80f, 0.60f, 0.10f, 1.40f, 0.35f, -1.5f, 0.10f, 0.15f },
    { "BASS",     0.00f, 0.00f, -0.25f, 0.20f, 1.00f, 0.00f, 0.60f, 0.10f, -1.0f, 0.35f, 0.35f },
    { "PERC",     0.30f, 0.15f,  0.15f, 0.75f, 0.70f, 0.00f, 1.25f, 0.45f, -1.0f, 0.15f, 0.20f },
    { "SYNTH",    0.00f, 0.10f,  0.15f, 0.70f, 0.80f, 0.00f, 1.30f, 0.50f, -1.5f, 0.20f, 0.20f },
    { "NOTES",   -0.10f, 0.10f,  0.15f, 0.60f, 0.85f, 0.00f, 1.10f, 0.45f, -1.5f, 0.15f, 0.20f },
    { "KEYS",     0.00f, 0.12f,  0.05f, 0.55f, 0.90f, 0.00f, 1.05f, 0.50f, -1.5f, 0.10f, 0.20f },
    { "PIANO",    0.00f, 0.15f,  0.10f, 0.65f, 0.90f, 0.00f, 1.10f, 0.65f, -1.5f, 0.05f, 0.20f },
    { "GUITAR",   0.00f, 0.12f,  0.05f, 0.50f, 0.90f, 0.00f, 1.00f, 0.45f, -1.5f, 0.20f, 0.20f },
    { "VOCAL",    0.00f, 0.02f,  0.08f, 0.30f, 1.00f, 0.00f, 0.90f, 0.35f, -1.0f, 0.12f, 0.40f },
    { "DRUM BUS", 0.00f, 0.05f,  0.00f, 0.60f, 0.95f, 0.00f, 1.15f, 0.45f, -1.0f, 0.20f, 0.45f },
    { "MIX BUS",  0.00f, 0.05f,  0.00f, 0.50f, 1.00f, 0.00f, 1.05f, 0.50f, -1.0f, 0.15f, 0.30f },
    { "MASTER",   0.00f, 0.00f,  0.00f, 0.50f, 1.00f, 0.00f, 1.00f, 0.40f, -0.5f, 0.10f, 0.25f },
}};

const std::array<const char*, 20> intentNames {{
    "TIGHT", "WIDE", "CENTER", "LEFT", "RIGHT", "FAR", "NEAR", "HIGH", "LOW", "SOFT",
    "PUNCH", "WARM", "BRIGHT", "DEEP", "THIN", "BIG", "SMALL", "EDGE", "SMOOTH", "LOUD"
}};

struct IntentDelta
{
    float x, y, z, spread, center, pan, width, room, ceiling, saturation, compress;
};

const std::array<IntentDelta, 20> intentDeltas {{
    {  0.00f,  0.00f,  0.00f, -0.12f,  0.08f,  0.00f, -0.18f, -0.08f,  0.0f,  0.05f,  0.10f },
    {  0.00f,  0.00f,  0.00f,  0.22f, -0.05f,  0.00f,  0.45f,  0.12f, -0.5f,  0.00f, -0.05f },
    {  0.00f,  0.00f,  0.00f, -0.08f,  0.10f,  0.00f,  0.00f,  0.00f,  0.0f,  0.00f,  0.00f },
    { -0.85f,  0.00f,  0.00f,  0.00f,  0.00f, -0.75f,  0.00f,  0.00f,  0.0f,  0.00f,  0.00f },
    {  0.85f,  0.00f,  0.00f,  0.00f,  0.00f,  0.75f,  0.00f,  0.00f,  0.0f,  0.00f,  0.00f },
    {  0.00f,  0.40f,  0.10f,  0.10f, -0.05f,  0.00f,  0.10f,  0.20f, -0.5f,  0.00f, -0.05f },
    {  0.00f, -0.40f, -0.05f, -0.08f,  0.05f,  0.00f, -0.10f, -0.15f,  0.5f,  0.00f,  0.05f },
    {  0.00f,  0.00f,  0.35f,  0.05f,  0.05f,  0.00f,  0.05f,  0.05f, -0.5f,  0.05f,  0.00f },
    {  0.00f,  0.00f, -0.35f, -0.05f,  0.00f,  0.00f, -0.05f, -0.05f,  0.0f,  0.00f,  0.05f },
    {  0.00f,  0.00f,  0.00f, -0.05f,  0.05f,  0.00f, -0.10f, -0.05f,  1.0f, -0.10f, -0.10f },
    {  0.00f,  0.00f, -0.05f, -0.10f,  0.10f,  0.00f, -0.05f, -0.10f, -1.5f,  0.10f,  0.20f },
    {  0.00f,  0.00f, -0.05f, -0.05f,  0.05f,  0.00f, -0.05f, -0.05f,  0.5f,  0.15f,  0.05f },
    {  0.00f,  0.00f,  0.10f,  0.05f,  0.05f,  0.00f,  0.05f,  0.00f, -1.0f,  0.10f,  0.00f },
    {  0.00f,  0.00f, -0.20f, -0.05f,  0.05f,  0.00f, -0.10f,  0.10f,  0.0f,  0.00f,  0.05f },
    {  0.00f,  0.00f,  0.00f, -0.15f,  0.00f,  0.00f, -0.35f, -0.05f,  0.0f, -0.05f, -0.05f },
    {  0.00f,  0.00f,  0.00f,  0.20f, -0.05f,  0.00f,  0.55f,  0.20f, -0.5f,  0.05f,  0.10f },
    {  0.00f,  0.00f,  0.00f, -0.20f,  0.05f,  0.00f, -0.40f, -0.20f,  0.5f, -0.05f, -0.05f },
    {  0.25f,  0.00f,  0.00f,  0.05f,  0.00f,  0.20f,  0.00f,  0.00f, -1.0f,  0.20f,  0.05f },
    {  0.00f,  0.00f,  0.00f, -0.10f,  0.05f,  0.00f, -0.05f, -0.05f,  1.0f, -0.05f, -0.10f },
    {  0.00f,  0.00f,  0.00f,  0.05f,  0.10f,  0.00f,  0.05f,  0.05f, -2.0f,  0.10f,  0.25f }
}};

std::array<float, 11> makePresetValues (int category, int index)
{
    const auto categoryIndex = juce::jlimit (0, static_cast<int> (categoryBases.size()) - 1, category);
    const auto presetIndex = juce::jlimit (0, static_cast<int> (intentNames.size()) - 1, index);
    const auto& base = categoryBases[static_cast<size_t> (categoryIndex)];
    const auto& delta = intentDeltas[static_cast<size_t> (presetIndex)];

    std::array<float, 11> values {};
    values[0] = juce::jlimit (-1.0f, 1.0f, base.x + delta.x);
    values[1] = juce::jlimit (-1.0f, 1.0f, base.y + delta.y);
    values[2] = juce::jlimit (-1.0f, 1.0f, base.z + delta.z);
    values[3] = juce::jlimit (0.0f, 1.0f, base.spread + delta.spread);
    values[4] = juce::jlimit (0.2f, 1.0f, base.center + delta.center);
    values[5] = juce::jlimit (-1.0f, 1.0f, base.pan + delta.pan);
    values[6] = juce::jlimit (0.2f, 2.0f, base.width + delta.width);
    values[7] = juce::jlimit (0.0f, 1.0f, base.room + delta.room);
    values[8] = juce::jlimit (-12.0f, 0.0f, base.ceiling + delta.ceiling);
    values[9] = juce::jlimit (0.0f, 1.0f, base.saturation + delta.saturation);
    values[10] = juce::jlimit (0.0f, 1.0f, base.compress + delta.compress);

    if (presetIndex == 2) { values[0] = 0.0f; values[5] = 0.0f; }
    if (presetIndex == 3) { values[0] = -0.85f; values[5] = -0.75f; }
    if (presetIndex == 4) { values[0] = 0.85f; values[5] = 0.75f; }

    return values;
}

juce::String presetName (int category, int index)
{
    const auto categoryIndex = juce::jlimit (0, static_cast<int> (categoryBases.size()) - 1, category);
    const auto presetIndex = juce::jlimit (0, static_cast<int> (intentNames.size()) - 1, index);
    return categoryBases[static_cast<size_t> (categoryIndex)].name + juce::String (" ")
         + intentNames[static_cast<size_t> (presetIndex)];
}

juce::String presetSummary (int category, int index)
{
    const auto v = makePresetValues (category, index);
    return presetName (category, index)
         + ": X " + signedValue (v[0]) + ", Y " + signedValue (v[1]) + ", Z " + signedValue (v[2])
         + ", spread " + juce::String (juce::roundToInt (v[3] * 100.0f)) + "%"
         + ", width " + juce::String (v[6], 2) + "x"
         + ", room " + juce::String (3.0f + v[7] * 17.0f, 1) + " m"
         + ", ceiling " + juce::String (v[8], 1) + " dB"
         + ", sat " + juce::String (juce::roundToInt (v[9] * 100.0f)) + "%"
         + ", comp " + juce::String (juce::roundToInt (v[10] * 100.0f)) + "%.";
}

juce::String tooltipForParameter (int index)
{
    switch (index)
    {
        case 0:  return "X POSITION: left/right position in the room. It adds to PAN TRIM.";
        case 1:  return "Y DEPTH: distance from the listener. Farther sources get up to -3 dB.";
        case 2:  return "Z HEIGHT: up/down position. Below the horizon it rolls off highs like air absorption.";
        case 3:  return "SPREAD: side level. 0% = mono, 50% = unchanged, 100% = 2x side.";
        case 4:  return "CENTER: mid (center) level of the stereo signal.";
        case 5:  return "PAN TRIM: extra left/right balance added to X POSITION.";
        case 6:  return "WIDTH: scales the stereo side signal. 1.00x keeps the input width.";
        case 7:  return "ROOM SIZE: room length from 3 to 20 m. Sets wall reflections and scene scale.";
        case 8:  return "CEILING: output ceiling in dB. Soft-limits peaks above the knee.";
        case 9:  return "SATURATION: soft tanh drive. 0% is clean.";
        case 10: return "COMPRESS: one-knob compressor. More compression lowers the threshold and raises the ratio.";
        default: return {};
    }
}

const char* const scaleLabels[] { "100%", "75%", "50%" };
const float scaleValues[] { 1.0f, 0.75f, 0.5f };
}

//==============================================================================
struct Field3DEditor::LookAndFeel final : public juce::LookAndFeel_V4
{
    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle,
                           float rotaryEndAngle, juce::Slider& slider) override
    {
        const auto bounds = juce::Rectangle<float> (static_cast<float> (x), static_cast<float> (y),
                                                    static_cast<float> (width), static_cast<float> (height)).reduced (2.0f);
        const auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
        const auto centre = bounds.getCentre();
        const auto angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);
        const auto accent = slider.findColour (juce::Slider::rotarySliderFillColourId);
        const auto active = slider.isMouseOverOrDragging();

        // Soft status glow behind the knob.
        const auto glowRadius = radius * (active ? 1.14f : 1.05f);
        g.setGradientFill (radialFade (accent, active ? 0.18f : 0.07f, centre, glowRadius));
        g.fillEllipse (centre.x - glowRadius, centre.y - glowRadius, glowRadius * 2.0f, glowRadius * 2.0f);

        const auto trackRadius = radius * 0.76f;
        const auto arcThickness = juce::jmax (2.4f, radius * 0.085f);

        // Tick ring.
        constexpr int numTicks = 25;
        for (int i = 0; i < numTicks; ++i)
        {
            const auto t = static_cast<float> (i) / static_cast<float> (numTicks - 1);
            const auto a = rotaryStartAngle + t * (rotaryEndAngle - rotaryStartAngle);
            const auto major = (i % 6 == 0);
            const auto inner = trackRadius + arcThickness * (major ? 1.35f : 1.65f);
            const auto outer = trackRadius + arcThickness * (major ? 2.15f : 2.35f);
            const auto lit = t <= sliderPosProportional + 0.001f;
            g.setColour (lit ? accent.withAlpha (major ? 0.85f : 0.45f)
                             : juce::Colours::white.withAlpha (major ? 0.15f : 0.06f));
            g.drawLine (centre.x + std::sin (a) * inner, centre.y - std::cos (a) * inner,
                        centre.x + std::sin (a) * outer, centre.y - std::cos (a) * outer,
                        major ? 1.5f : 0.9f);
        }

        // Neutral track arc.
        juce::Path track;
        track.addCentredArc (centre.x, centre.y, trackRadius, trackRadius, 0.0f,
                             rotaryStartAngle, rotaryEndAngle, true);
        g.setColour (Theme::line.darker (0.35f));
        g.strokePath (track, juce::PathStrokeType (arcThickness, juce::PathStrokeType::curved,
                                                   juce::PathStrokeType::rounded));

        // Status value arc.
        if (sliderPosProportional > 0.001f)
        {
            juce::Path valueArc;
            valueArc.addCentredArc (centre.x, centre.y, trackRadius, trackRadius, 0.0f,
                                    rotaryStartAngle, angle, true);
            g.setColour (accent.withAlpha (0.20f));
            g.strokePath (valueArc, juce::PathStrokeType (arcThickness + 4.0f, juce::PathStrokeType::curved,
                                                          juce::PathStrokeType::rounded));
            g.setColour (accent);
            g.strokePath (valueArc, juce::PathStrokeType (arcThickness, juce::PathStrokeType::curved,
                                                          juce::PathStrokeType::rounded));
        }

        // Neutral knob body.
        const auto bodyRadius = radius * 0.60f;
        juce::ColourGradient body (Theme::line, centre.x, centre.y - bodyRadius,
                                   Theme::ink, centre.x, centre.y + bodyRadius, false);
        body.addColour (0.55, Theme::slate);
        g.setGradientFill (body);
        g.fillEllipse (centre.x - bodyRadius, centre.y - bodyRadius, bodyRadius * 2.0f, bodyRadius * 2.0f);

        g.setColour (juce::Colours::white.withAlpha (0.10f));
        g.drawEllipse (centre.x - bodyRadius, centre.y - bodyRadius, bodyRadius * 2.0f, bodyRadius * 2.0f, 1.0f);
        g.setColour (accent.withAlpha (active ? 0.55f : 0.24f));
        g.drawEllipse (centre.x - bodyRadius * 0.86f, centre.y - bodyRadius * 0.86f,
                       bodyRadius * 1.72f, bodyRadius * 1.72f, 1.0f);

        // Glass cap highlight.
        g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.10f), centre.x, centre.y - bodyRadius * 0.72f,
                                                 juce::Colours::transparentBlack, centre.x, centre.y + bodyRadius * 0.25f, false));
        g.fillEllipse (centre.x - bodyRadius * 0.66f, centre.y - bodyRadius * 0.66f,
                       bodyRadius * 1.32f, bodyRadius * 1.32f);

        // Pointer.
        const auto pointerStart = bodyRadius * 0.22f;
        const auto pointerEnd = bodyRadius * 0.82f;
        const auto px0 = centre.x + std::sin (angle) * pointerStart;
        const auto py0 = centre.y - std::cos (angle) * pointerStart;
        const auto px1 = centre.x + std::sin (angle) * pointerEnd;
        const auto py1 = centre.y - std::cos (angle) * pointerEnd;
        g.setColour (accent.withAlpha (0.30f));
        g.drawLine (px0, py0, px1, py1, 3.6f);
        g.setColour (juce::Colours::white.withAlpha (0.90f));
        g.drawLine (px0, py0, px1, py1, 1.6f);
        g.setColour (accent);
        g.fillEllipse (px1 - 2.0f, py1 - 2.0f, 4.0f, 4.0f);
    }
};

//==============================================================================
Field3DEditor::Field3DEditor (Field3DProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    uiScale = juce::jlimit (0.5f, 1.0f, persistedScale);
    setOpaque (true);
    setResizable (true, true);
    setResizeLimits (juce::roundToInt (1120.0f * uiScale), juce::roundToInt (630.0f * uiScale),
                     juce::roundToInt (2200.0f * uiScale), juce::roundToInt (1238.0f * uiScale));
    setSize (juce::roundToInt (1280.0f * uiScale), juce::roundToInt (720.0f * uiScale));

    hostName = juce::String (juce::PluginHostType().getHostDescription()).toUpperCase();
    if (hostName.isEmpty())
        hostName = "UNKNOWN HOST";

    if (const auto* inputBus = processor.getBus (true, 0))
        if (const auto* outputBus = processor.getBus (false, 0))
            busInfo = inputBus->getCurrentLayout().getDescription().toUpperCase() + " IN  >  "
                    + outputBus->getCurrentLayout().getDescription().toUpperCase() + " OUT";
    if (busInfo.isEmpty())
        busInfo = "STEREO IN  >  STEREO OUT";

    lookAndFeel = std::make_unique<LookAndFeel>();
    setLookAndFeel (lookAndFeel.get());

    const std::array<float, numParameters> defaults { 0.0f, 0.0f, 0.0f, 0.5f, 1.0f, 0.0f, 1.0f,
                                                      0.35f, 0.0f, 0.0f, 0.0f };

    for (size_t i = 0; i < sliders.size(); ++i)
    {
        rawValues[i] = processor.parameters.getRawParameterValue (parameterIds[i]);
        parameterPointers[i] = processor.parameters.getParameter (parameterIds[i]);

        sliders[i].setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        sliders[i].setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        sliders[i].setRotaryParameters (juce::MathConstants<float>::pi * 1.25f,
                                        juce::MathConstants<float>::pi * 2.75f, true);
        sliders[i].setColour (juce::Slider::rotarySliderFillColourId, knobColour (static_cast<int> (i)));
        sliders[i].setDoubleClickReturnValue (true, defaults[i]);
        sliders[i].setTooltip (tooltipForParameter (static_cast<int> (i)));
        sliders[i].onValueChange = [this, i]
        {
            if (! applyingPreset && sliders[i].isMouseOverOrDragging())
            {
                lastTouchedParameter = static_cast<int> (i);
                touchedHold = 1.4f;
            }
            repaint();
        };
        sliders[i].addMouseListener (this, false);
        addAndMakeVisible (sliders[i]);

        attachments[i] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
            processor.parameters, parameterIds[i], sliders[i]);
    }

    startTimerHz (30);
}

Field3DEditor::~Field3DEditor()
{
    setLookAndFeel (nullptr);
}

//==============================================================================
juce::Rectangle<float> Field3DEditor::getHeaderBounds() const
{
    return { 0.0f, 0.0f, logicalWidth(), 80.0f };
}

juce::Rectangle<float> Field3DEditor::getControlsPanelBounds() const
{
    return { 18.0f, 94.0f, 336.0f, logicalHeight() - 110.0f };
}

juce::Rectangle<float> Field3DEditor::getScopePanelBounds() const
{
    return { logicalWidth() - 18.0f - 344.0f, 94.0f, 344.0f, logicalHeight() - 110.0f };
}

juce::Rectangle<float> Field3DEditor::getScenePanelBounds() const
{
    const auto controls = getControlsPanelBounds();
    const auto scope = getScopePanelBounds();
    const auto x = controls.getRight() + 12.0f;
    const auto width = juce::jmax (320.0f, scope.getX() - 12.0f - x);
    const auto height = logicalHeight() - 110.0f;
    const auto sceneHeight = (height - 10.0f) * 0.60f;
    return { x, 94.0f, width, sceneHeight };
}

juce::Rectangle<float> Field3DEditor::getSpectrumPanelBounds() const
{
    const auto scene = getScenePanelBounds();
    const auto height = logicalHeight() - 110.0f;
    return { scene.getX(), scene.getBottom() + 10.0f, scene.getWidth(),
             juce::jmax (140.0f, 94.0f + height - (scene.getBottom() + 10.0f)) };
}

juce::Rectangle<float> Field3DEditor::getSpatialPlotBounds() const
{
    auto area = getScenePanelBounds().reduced (16.0f, 0.0f);
    area.removeFromTop (50.0f);
    area.removeFromBottom (40.0f);
    return area;
}

juce::Rectangle<float> Field3DEditor::getRoomPillBounds() const
{
    const auto plot = getSpatialPlotBounds();
    const auto readout = juce::Rectangle<float> (plot.getX(), plot.getBottom() + 9.0f, plot.getWidth(), 25.0f);
    constexpr float gap = 6.0f;
    const auto pillWidth = (readout.getWidth() - gap * 3.0f) / 4.0f;
    return { readout.getX() + 3.0f * (pillWidth + gap), readout.getY(), pillWidth, readout.getHeight() };
}

juce::Rectangle<float> Field3DEditor::getSpectrumPlotBounds() const
{
    auto area = getSpectrumPanelBounds().reduced (16.0f, 0.0f);
    area.removeFromTop (46.0f);
    area.removeFromBottom (20.0f);
    return area;
}

juce::Rectangle<float> Field3DEditor::getScopePlotBounds() const
{
    const auto panel = getScopePanelBounds();
    const auto innerWidth = panel.getWidth() - 36.0f;
    const auto plotTop = panel.getY() + 82.0f;
    const auto availableHeight = panel.getBottom() - 12.0f - 176.0f - plotTop;
    const auto side = juce::jmax (120.0f, juce::jmin (innerWidth, availableHeight));
    return { panel.getCentreX() - side * 0.5f, plotTop, side, side };
}

juce::Rectangle<float> Field3DEditor::getPositionModuleBounds() const
{
    const auto inner = getControlsPanelBounds().reduced (12.0f, 10.0f).withTrimmedTop (34.0f);
    const auto available = inner.getHeight() - 16.0f;
    return { inner.getX(), inner.getY(), inner.getWidth(), available * 0.26f };
}

juce::Rectangle<float> Field3DEditor::getImageModuleBounds() const
{
    const auto inner = getControlsPanelBounds().reduced (12.0f, 10.0f).withTrimmedTop (34.0f);
    const auto available = inner.getHeight() - 16.0f;
    const auto position = getPositionModuleBounds();
    return { inner.getX(), position.getBottom() + 8.0f, inner.getWidth(), available * 0.37f };
}

juce::Rectangle<float> Field3DEditor::getDynamicsModuleBounds() const
{
    const auto inner = getControlsPanelBounds().reduced (12.0f, 10.0f).withTrimmedTop (34.0f);
    const auto image = getImageModuleBounds();
    const auto top = image.getBottom() + 8.0f;
    return { inner.getX(), top, inner.getWidth(), juce::jmax (60.0f, inner.getBottom() - top) };
}

juce::Rectangle<float> Field3DEditor::getKnobBounds (int index) const
{
    juce::Rectangle<float> cell;
    if (index < 3)
    {
        const auto module = getPositionModuleBounds().reduced (8.0f).withTrimmedTop (22.0f);
        const auto cellWidth = module.getWidth() / 3.0f;
        cell = { module.getX() + static_cast<float> (index) * cellWidth, module.getY(), cellWidth, module.getHeight() };
    }
    else
    {
        const auto module = (index < 7 ? getImageModuleBounds() : getDynamicsModuleBounds())
                                .reduced (8.0f).withTrimmedTop (22.0f);
        const auto cellWidth = module.getWidth() * 0.5f;
        const auto cellHeight = module.getHeight() * 0.5f;
        const auto local = index < 7 ? index - 3 : index - 7;
        cell = { module.getX() + static_cast<float> (local % 2) * cellWidth,
                 module.getY() + static_cast<float> (local / 2) * cellHeight,
                 cellWidth, cellHeight };
    }
    const auto size = juce::jmax (20.0f, juce::jmin (cell.getWidth() - 22.0f, cell.getHeight() - 38.0f, 78.0f));
    return juce::Rectangle<float> (size, size).withCentre ({ cell.getCentreX(), cell.getY() + 4.0f + size * 0.5f });
}

juce::Rectangle<float> Field3DEditor::getFormatChipBounds (int index) const
{
    const auto panel = getScopePanelBounds();
    constexpr float gap = 4.0f;
    const auto innerWidth = panel.getWidth() - 36.0f;
    const auto chipWidth = (innerWidth - gap * static_cast<float> (numFormats - 1)) / static_cast<float> (numFormats);
    return { panel.getX() + 18.0f + static_cast<float> (index) * (chipWidth + gap), panel.getY() + 48.0f, chipWidth, 22.0f };
}

juce::Rectangle<float> Field3DEditor::getSettingsButtonBounds() const
{
    return { logicalWidth() - 18.0f - 34.0f, 23.0f, 34.0f, 34.0f };
}

juce::Rectangle<float> Field3DEditor::getStatusPillBounds() const
{
    return { getSettingsButtonBounds().getX() - 8.0f - 190.0f, 23.0f, 190.0f, 34.0f };
}

juce::Rectangle<float> Field3DEditor::getInputChipBounds() const
{
    return { getStatusPillBounds().getX() - 8.0f - 124.0f, 23.0f, 124.0f, 34.0f };
}

juce::Rectangle<float> Field3DEditor::getPresetsButtonBounds() const
{
    return { getInputChipBounds().getX() - 8.0f - 92.0f, 23.0f, 92.0f, 34.0f };
}

juce::Rectangle<float> Field3DEditor::getHostChipBounds() const
{
    return { 340.0f, 18.0f, juce::jmax (150.0f, getPresetsButtonBounds().getX() - 12.0f - 340.0f), 44.0f };
}

juce::Rectangle<float> Field3DEditor::getSettingsPanelBounds() const
{
    return { logicalWidth() - 18.0f - 330.0f, 64.0f, 330.0f, 150.0f };
}

juce::Rectangle<float> Field3DEditor::getScaleButtonBounds (int index) const
{
    const auto panel = getSettingsPanelBounds();
    constexpr float gap = 8.0f;
    const auto width = (panel.getWidth() - 36.0f - gap * 2.0f) / 3.0f;
    return { panel.getX() + 18.0f + static_cast<float> (index) * (width + gap), panel.getY() + 74.0f, width, 38.0f };
}

juce::Rectangle<float> Field3DEditor::getPresetsPanelBounds() const
{
    constexpr float width = 760.0f;
    constexpr float height = 440.0f;
    return { (logicalWidth() - width) * 0.5f, juce::jmax (70.0f, (logicalHeight() - height) * 0.5f), width, height };
}

juce::Rectangle<float> Field3DEditor::getPresetCategoryBounds (int index) const
{
    const auto panel = getPresetsPanelBounds();
    auto inner = panel.reduced (22.0f, 18.0f);
    constexpr float gap = 5.0f;
    constexpr float rowHeight = 24.0f;
    const auto cellWidth = (inner.getWidth() - gap * 6.0f) / 7.0f;
    return { inner.getX() + static_cast<float> (index % 7) * (cellWidth + gap),
             panel.getY() + 56.0f + static_cast<float> (index / 7) * (rowHeight + gap),
             cellWidth, rowHeight };
}

juce::Rectangle<float> Field3DEditor::getPresetCellBounds (int index) const
{
    const auto panel = getPresetsPanelBounds();
    auto inner = panel.reduced (22.0f, 18.0f);
    constexpr float gap = 6.0f;
    const auto gridTop = panel.getY() + 124.0f;
    const auto gridHeight = inner.getBottom() - gridTop;
    const auto cellWidth = (inner.getWidth() - gap * 4.0f) / 5.0f;
    const auto cellHeight = (gridHeight - gap * 3.0f) / 4.0f;
    return { inner.getX() + static_cast<float> (index % 5) * (cellWidth + gap),
             gridTop + static_cast<float> (index / 5) * (cellHeight + gap),
             cellWidth, cellHeight };
}

juce::Rectangle<float> Field3DEditor::toPhysical (juce::Rectangle<float> logical) const
{
    return logical * uiScale;
}

juce::String Field3DEditor::formatValue (int index, float value) const
{
    if (index == 3 || index == 4 || index == 9 || index == 10)
        return juce::String (juce::roundToInt (value * 100.0f)) + "%";
    if (index == 6)
        return juce::String (value, 2) + "x";
    if (index == 7)
        return juce::String (3.0f + value * 17.0f, 1) + " m";
    if (index == 8)
        return juce::String (value, 1) + " dB";
    return signedValue (value);
}

juce::String Field3DEditor::formatDb (float rms) const
{
    const auto db = rms > 1.0e-6f ? juce::Decibels::gainToDecibels (rms) : -120.0f;
    if (db <= -119.9f)
        return "-inf dB";
    return juce::String (db, 1) + " dB";
}

//==============================================================================
void Field3DEditor::renderBackground()
{
    const auto physicalWidth = getWidth();
    const auto physicalHeight = getHeight();
    if (physicalWidth <= 0 || physicalHeight <= 0)
        return;

    backgroundCache = juce::Image (juce::Image::ARGB, physicalWidth, physicalHeight, true);
    juce::Graphics g (backgroundCache);
    g.addTransform (juce::AffineTransform::scale (uiScale));

    const auto w = logicalWidth();
    const auto h = logicalHeight();
    const juce::Rectangle<float> full { 0.0f, 0.0f, w, h };

    g.setGradientFill (juce::ColourGradient (Theme::graphite, 0.0f, 0.0f,
                                             Theme::ink, w, h, false));
    g.fillRect (full);

    // Neutral washes: one status tint, very low, behind the room.
    const auto centre = juce::Point<float> (w * 0.5f, h * 0.42f);
    g.setGradientFill (radialFade (Theme::ok, 0.05f, centre, w * 0.55f));
    g.fillRect (full);

    // Micro grid.
    g.setColour (juce::Colours::white.withAlpha (0.025f));
    for (float y = 12.0f; y < h; y += 24.0f)
        for (float x = 12.0f; x < w; x += 24.0f)
            g.fillEllipse (x, y, 1.5f, 1.5f);
}

//==============================================================================
void Field3DEditor::addHotspot (juce::Rectangle<float> area, const juce::String& text)
{
    hotspots.push_back ({ area, text });
}

void Field3DEditor::updateHover (juce::Point<float> logicalPosition)
{
    juce::String newText;
    for (auto it = hotspots.rbegin(); it != hotspots.rend(); ++it)
    {
        if (it->area.contains (logicalPosition))
        {
            newText = it->text;
            break;
        }
    }
    hoverPosition = logicalPosition;
    if (newText != hoverText)
    {
        hoverText = newText;
        repaint();
    }
}

//==============================================================================
void Field3DEditor::paintHeader (juce::Graphics& g)
{
    const auto header = getHeaderBounds();
    const auto width = logicalWidth();
    const auto inputRms = processor.getInputRms();
    const auto hasSignal = inputRms > 1.0e-6f;

    g.setGradientFill (verticalRamp (Theme::graphite, Theme::ink.withAlpha (0.92f), header));
    g.fillRect (header);

    // Top hairline: one status colour, fading at both ends.
    {
        auto lineRect = juce::Rectangle<float> (0.0f, 0.0f, width, 2.0f);
        juce::ColourGradient topLine (Theme::ok.withAlpha (0.0f), 0.0f, 0.0f,
                                      Theme::ok.withAlpha (0.0f), width, 0.0f, false);
        topLine.addColour (0.18f, Theme::ok.withAlpha (0.85f));
        topLine.addColour (0.82f, Theme::ok.withAlpha (0.85f));
        g.setGradientFill (topLine);
        g.fillRect (lineRect);
    }

    // Bottom divider.
    g.setColour (Theme::line.withAlpha (0.85f));
    g.fillRect (0.0f, header.getBottom() - 1.0f, width, 1.0f);

    // Logo: neutral hexagon with a status outline and an orbit ring.
    {
        const auto centre = juce::Point<float> (38.0f, header.getCentreY());
        const auto radius = 13.0f;
        juce::Path hex;
        for (int i = 0; i < 6; ++i)
        {
            const auto a = juce::MathConstants<float>::pi / 3.0f * static_cast<float> (i) - juce::MathConstants<float>::pi / 6.0f;
            const auto pt = centre + juce::Point<float> (std::cos (a), std::sin (a)) * radius;
            if (i == 0)
                hex.startNewSubPath (pt);
            else
                hex.lineTo (pt);
        }
        hex.closeSubPath();

        g.setColour (Theme::slate);
        g.fillPath (hex);
        g.setColour (Theme::ok.withAlpha (0.9f));
        g.strokePath (hex, juce::PathStrokeType (1.7f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        g.setColour (Theme::ok);
        g.fillEllipse (centre.x - 3.0f, centre.y - 3.0f, 6.0f, 6.0f);
        g.setColour (Theme::text.withAlpha (0.35f));
        g.drawEllipse (centre.x - 17.0f, centre.y - 5.5f, 34.0f, 11.0f, 1.1f);
    }

    // Wordmark: neutral-to-status gradient.
    {
        const juce::Rectangle<float> wordArea (66.0f, 10.0f, 260.0f, 38.0f);
        g.setGradientFill (verticalRamp (Theme::text, Theme::ok, wordArea));
        g.setFont (makeFont (26.0f, "Bold"));
        g.drawText ("FIELD3D", wordArea, juce::Justification::centredLeft, false);

        g.setColour (Theme::muted);
        g.setFont (makeFont (8.0f, "Bold"));
        g.drawText ("SPATIAL ROOM PROCESSOR", juce::Rectangle<float> (68.0f, 48.0f, 300.0f, 14.0f),
                    juce::Justification::centredLeft, false);
    }

    // Host / bus chip.
    {
        const auto chip = getHostChipBounds();
        g.setColour (Theme::slate.withAlpha (0.85f));
        g.fillRoundedRectangle (chip, 8.0f);
        g.setColour (Theme::line);
        g.drawRoundedRectangle (chip.reduced (0.5f), 8.0f, 1.0f);

        g.setColour (Theme::muted);
        g.setFont (makeFont (7.5f, "Bold"));
        g.drawText ("HOST", chip.withTrimmedLeft (12.0f).withWidth (38.0f).withTrimmedTop (5.0f).withHeight (12.0f),
                    juce::Justification::centredLeft, false);
        g.drawText ("BUS", chip.withTrimmedLeft (12.0f).withWidth (38.0f).withTrimmedTop (22.0f).withHeight (12.0f),
                    juce::Justification::centredLeft, false);

        g.setColour (Theme::text);
        g.setFont (makeFont (9.0f, "Bold"));
        g.drawFittedText (hostName, chip.withTrimmedLeft (48.0f).withTrimmedRight (10.0f).withTrimmedTop (5.0f).withHeight (13.0f).toNearestInt(),
                          juce::Justification::centredLeft, 1);
        g.setColour (Theme::secondary);
        g.setFont (makeFont (8.0f, "Bold"));
        g.drawFittedText (busInfo, chip.withTrimmedLeft (48.0f).withTrimmedRight (10.0f).withTrimmedTop (22.0f).withHeight (13.0f).toNearestInt(),
                          juce::Justification::centredLeft, 1);

        addHotspot (chip, "Detected host and bus layout. VST3 does not send the mixer track name to plugins; the nodes follow the selected monitor format.");
    }

    // Presets button.
    {
        const auto button = getPresetsButtonBounds();
        g.setColour (showPresets ? Theme::ok.withAlpha (0.14f) : Theme::slate.withAlpha (0.85f));
        g.fillRoundedRectangle (button, 8.0f);
        g.setColour (showPresets ? Theme::ok.withAlpha (0.85f) : Theme::line);
        g.drawRoundedRectangle (button.reduced (0.5f), 8.0f, 1.0f);
        g.setColour (showPresets ? Theme::ok : Theme::secondary);
        g.setFont (makeFont (8.5f, "Bold"));
        g.drawText ("PRESETS", button, juce::Justification::centred, false);
        addHotspot (button, "Open instrument presets: 20 per category, with guide markers in the 3D room.");
    }

    // Settings gear.
    {
        const auto button = getSettingsButtonBounds();
        const auto active = showSettings;
        g.setColour (active ? Theme::ok.withAlpha (0.14f) : Theme::slate.withAlpha (0.85f));
        g.fillRoundedRectangle (button, 8.0f);
        g.setColour (active ? Theme::ok.withAlpha (0.85f) : Theme::line);
        g.drawRoundedRectangle (button.reduced (0.5f), 8.0f, 1.0f);

        const auto c = button.getCentre();
        const auto outer = 9.0f;
        g.setColour (active ? Theme::ok : Theme::secondary);
        for (int i = 0; i < 8; ++i)
        {
            const auto a = juce::MathConstants<float>::twoPi * static_cast<float> (i) / 8.0f;
            g.drawLine (c.x + std::cos (a) * outer * 0.62f, c.y + std::sin (a) * outer * 0.62f,
                        c.x + std::cos (a) * outer, c.y + std::sin (a) * outer, 1.8f);
        }
        g.drawEllipse (c.x - outer * 0.55f, c.y - outer * 0.55f, outer * 1.1f, outer * 1.1f, 1.5f);
        g.fillEllipse (c.x - outer * 0.16f, c.y - outer * 0.16f, outer * 0.32f, outer * 0.32f);
        addHotspot (button, "Settings: interface scale 100%, 75% or 50%.");
    }

    // Status pill.
    {
        const auto pill = getStatusPillBounds();
        g.setColour (Theme::slate.withAlpha (0.85f));
        g.fillRoundedRectangle (pill, 17.0f);
        g.setColour ((hasSignal ? Theme::ok : Theme::line).withAlpha (hasSignal ? 0.65f : 1.0f));
        g.drawRoundedRectangle (pill.reduced (0.5f), 17.0f, 1.0f);

        const auto led = juce::Point<float> (pill.getX() + 20.0f, pill.getCentreY());
        if (hasSignal)
        {
            const auto pulse = 0.7f + 0.3f * std::sin (animationTime * 5.0f);
            g.setGradientFill (radialFade (Theme::ok, 0.45f * pulse, led, 11.0f));
            g.fillEllipse (led.x - 11.0f, led.y - 11.0f, 22.0f, 22.0f);
        }
        g.setColour (hasSignal ? Theme::ok : Theme::muted);
        g.fillEllipse (led.x - 4.0f, led.y - 4.0f, 8.0f, 8.0f);

        g.setColour (hasSignal ? Theme::text : Theme::secondary);
        g.setFont (makeFont (9.0f, "Bold"));
        g.drawText (hasSignal ? "SIGNAL ACTIVE" : "WAITING FOR INPUT",
                    pill.withTrimmedLeft (36.0f).withTrimmedRight (8.0f),
                    juce::Justification::centredLeft, false);
        addHotspot (pill, "Input state: SIGNAL ACTIVE when audio reaches the plugin, WAITING FOR INPUT otherwise.");
    }

    // Input chip.
    {
        const auto chip = getInputChipBounds();
        g.setColour (Theme::slate.withAlpha (0.85f));
        g.fillRoundedRectangle (chip, 17.0f);
        g.setColour (Theme::line);
        g.drawRoundedRectangle (chip.reduced (0.5f), 17.0f, 1.0f);
        g.setColour (Theme::muted);
        g.setFont (makeFont (8.0f, "Bold"));
        g.drawText ("INPUT", chip.withTrimmedLeft (14.0f).withWidth (46.0f), juce::Justification::centredLeft, false);
        g.setColour (hasSignal ? Theme::ok : Theme::muted);
        g.setFont (makeFont (10.5f, "Bold"));
        g.drawText (formatDb (inputRms), chip.withTrimmedRight (14.0f), juce::Justification::centredRight, false);
        addHotspot (chip, "Input level in dBFS (RMS) before processing.");
    }
}

void Field3DEditor::paintKnobDecor (juce::Graphics& g, int index)
{
    const auto knob = getKnobBounds (index);
    const auto colour = knobColour (index);
    const auto value = rawValues[static_cast<size_t> (index)] != nullptr
                     ? rawValues[static_cast<size_t> (index)]->load() : 0.0f;

    const auto labelArea = juce::Rectangle<float> (knob.getX() - 12.0f, knob.getBottom() + 2.0f,
                                                   knob.getWidth() + 24.0f, 12.0f);
    g.setColour (Theme::secondary);
    g.setFont (makeFont (8.5f, "Bold"));
    g.drawText (parameterNames[static_cast<size_t> (index)], labelArea, juce::Justification::centred, false);

    g.setColour (colour.brighter (0.15f));
    g.setFont (makeFont (11.5f, "Bold"));
    g.drawFittedText (formatValue (index, value), labelArea.translated (0.0f, 13.0f).withHeight (15.0f).toNearestInt(),
                      juce::Justification::centred, 1);

    addHotspot (knob.expanded (4.0f), tooltipForParameter (index));
}

void Field3DEditor::paintControls (juce::Graphics& g, juce::Rectangle<float> panel)
{
    drawCard (g, panel, Theme::ok);
    drawPanelHeading (g, panel, "CONTROL DECK", "11 PARAMETERS", Theme::ok);

    auto drawModule = [] (juce::Graphics& graphics, juce::Rectangle<float> module,
                          const juce::String& title, juce::Colour accent)
    {
        graphics.setColour (Theme::ink.withAlpha (0.55f));
        graphics.fillRoundedRectangle (module, 9.0f);
        graphics.setColour (Theme::line.withAlpha (0.8f));
        graphics.drawRoundedRectangle (module.reduced (0.5f), 9.0f, 1.0f);

        graphics.setColour (accent);
        graphics.fillRoundedRectangle (module.getX() + 11.0f, module.getY() + 10.0f, 5.0f, 5.0f, 2.5f);
        graphics.setColour (Theme::secondary);
        graphics.setFont (makeFont (8.5f, "Bold"));
        graphics.drawText (title, juce::Rectangle<float> (module.getX() + 22.0f, module.getY() + 5.0f,
                                                          module.getWidth() - 32.0f, 16.0f),
                           juce::Justification::centredLeft, false);
    };

    drawModule (g, getPositionModuleBounds(), "POSITION  XYZ", Theme::ok);
    drawModule (g, getImageModuleBounds(), "STEREO IMAGE", Theme::ok);
    drawModule (g, getDynamicsModuleBounds(), "ROOM & DYNAMICS", Theme::warn);

    for (int i = 0; i < numParameters; ++i)
        paintKnobDecor (g, i);
}

void Field3DEditor::paintStatChip (juce::Graphics& g, juce::Rectangle<float> bounds, const juce::String& caption,
                                   const juce::String& value, juce::Colour valueColour)
{
    g.setColour (Theme::ink.withAlpha (0.75f));
    g.fillRoundedRectangle (bounds, 9.0f);
    g.setColour (Theme::line.withAlpha (0.85f));
    g.drawRoundedRectangle (bounds.reduced (0.5f), 9.0f, 1.0f);

    // Left status stripe with a fade ramp.
    const auto stripe = juce::Rectangle<float> (bounds.getX(), bounds.getY() + 8.0f, 3.0f, bounds.getHeight() - 16.0f);
    g.setGradientFill (verticalRamp (valueColour, valueColour.withAlpha (0.15f), stripe));
    g.fillRoundedRectangle (stripe, 1.5f);

    auto inner = bounds.reduced (11.0f, 5.0f).withTrimmedLeft (3.0f);
    const auto captionArea = inner.removeFromTop (12.0f);
    g.setColour (Theme::muted);
    g.setFont (makeFont (7.5f, "Bold"));
    g.drawText (caption, captionArea, juce::Justification::centredLeft, false);

    g.setColour (valueColour);
    g.setFont (makeFont (14.0f, "Bold"));
    g.drawFittedText (value, inner.toNearestInt(), juce::Justification::centredLeft, 1);
}

void Field3DEditor::paintMeter (juce::Graphics& g, juce::Rectangle<float> bounds, const juce::String& caption,
                                float level, float db)
{
    const auto captionArea = bounds.removeFromLeft (30.0f);
    g.setColour (Theme::secondary);
    g.setFont (makeFont (8.5f, "Bold"));
    g.drawText (caption, captionArea, juce::Justification::centredLeft, false);

    const auto valueArea = bounds.removeFromRight (52.0f);
    const auto track = bounds.reduced (0.0f, 5.0f);

    g.setColour (Theme::ink);
    g.fillRoundedRectangle (track, track.getHeight() * 0.5f);
    g.setColour (Theme::line.withAlpha (0.9f));
    g.drawRoundedRectangle (track.reduced (0.5f), track.getHeight() * 0.5f, 1.0f);

    const auto clampedLevel = juce::jlimit (0.0f, 1.0f, level);
    const auto fillWidth = track.getWidth() * clampedLevel;
    if (fillWidth > 0.5f)
    {
        const auto drawWidth = juce::jlimit (track.getHeight(), track.getWidth(), fillWidth);
        juce::ColourGradient grad (Theme::ok, track.getX(), track.getY(),
                                   Theme::alert, track.getRight(), track.getY(), false);
        grad.addColour (0.62, Theme::warn);
        g.setGradientFill (grad);
        g.fillRoundedRectangle (track.withWidth (drawWidth), track.getHeight() * 0.5f);

        const auto px = juce::jmin (track.getRight() - 1.0f, track.getX() + fillWidth);
        g.setColour (Theme::text.withAlpha (0.8f));
        g.fillRect (px - 1.0f, track.getY() - 2.0f, 2.0f, track.getHeight() + 4.0f);
    }

    g.setColour (db > -60.0f ? Theme::text : Theme::muted);
    g.setFont (makeFont (9.5f, "Bold"));
    g.drawText (db > -119.9f ? juce::String (db, 1) : juce::String ("-inf"),
                valueArea.reduced (2.0f, 0.0f), juce::Justification::centredRight, false);
}

float Field3DEditor::levelToUnit (float rms) const
{
    if (rms <= 1.0e-6f)
        return 0.0f;
    const auto db = juce::Decibels::gainToDecibels (rms);
    return juce::jmap (juce::jlimit (-60.0f, 0.0f, db), -60.0f, 0.0f, 0.0f, 1.0f);
}

float Field3DEditor::formatNodeLevel (int source, float outputRms, float measuredPan, float midRms, float sideRms) const
{
    const auto left = outputRms * std::sqrt (juce::jmax (0.0f, 0.5f * (1.0f - measuredPan)));
    const auto right = outputRms * std::sqrt (juce::jmax (0.0f, 0.5f * (1.0f + measuredPan)));
    float rms = 0.0f;
    switch (source)
    {
        case SrcLeft:      rms = left; break;
        case SrcRight:     rms = right; break;
        case SrcMid:       rms = midRms; break;
        case SrcSide:      rms = sideRms; break;
        case SrcSub:       rms = midRms * 0.6f; break;
        case SrcSideLeft:  rms = sideRms * 0.8f; break;
        case SrcSideRight: rms = sideRms * 0.8f; break;
        default: break;
    }
    return levelToUnit (rms);
}

int Field3DEditor::activeParameter() const
{
    if (draggingRoom)
        return 7;
    if (draggingScene)
        return 0;
    if (hoveredParameter >= 0)
        return hoveredParameter;
    return touchedHold > 0.0f ? lastTouchedParameter : -1;
}

void Field3DEditor::paintScene (juce::Graphics& g, juce::Rectangle<float> panel)
{
    const auto active = activeParameter();
    const auto highlight = Theme::warn;
    const auto base = Theme::ok;
    const auto roomValue = rawValues[7]->load();
    const auto roomMeters = 3.0f + roomValue * 17.0f;

    drawCard (g, panel, Theme::ok);
    drawPanelHeading (g, panel, "SPATIAL ROOM", "DRAG MOVE  /  SHIFT-DRAG HEIGHT  /  ROOM PILL OR WHEEL TO RESIZE", Theme::ok);
    drawCornerBrackets (g, panel.reduced (9.0f), Theme::ok.withAlpha (0.5f));

    const auto plot = getSpatialPlotBounds();
    addHotspot (plot, "Spatial room: drag the source marker to move it. Hold SHIFT and drag for height. Use the mouse wheel over the room, or drag the ROOM pill, to change room size.");
    addHotspot (getRoomPillBounds(), "ROOM SIZE: drag up or down on this pill, or use the mouse wheel over the room, to set room length from 3 to 20 m.");

    {
        g.setGradientFill (verticalRamp (Theme::ink, Theme::graphite, plot));
        g.fillRoundedRectangle (plot, 11.0f);
        g.setGradientFill (radialFade (base, 0.06f, { plot.getCentreX(), plot.getCentreY() }, plot.getHeight() * 0.55f));
        g.fillRoundedRectangle (plot.reduced (1.0f), 10.0f);
        g.setColour (Theme::line.withAlpha (0.9f));
        g.drawRoundedRectangle (plot.reduced (0.5f), 11.0f, 1.0f);
    }

    const auto depth = rawValues[1]->load();
    const auto height = rawValues[2]->load();
    const auto measuredPan = processor.getOutputPan();
    const auto widthRatio = processor.getOutputWidth();
    const auto outputRms = processor.getOutputRms();
    const auto midRms = processor.getOutputMidRms();
    const auto sideRms = processor.getOutputSideRms();
    const auto outputDb = outputRms > 1.0e-6f ? juce::Decibels::gainToDecibels (outputRms) : -120.0f;
    const auto activity = juce::jmap (juce::jlimit (-60.0f, 0.0f, outputDb), -60.0f, 0.0f, 0.0f, 1.0f);
    const auto channelPresence = 1.0f - std::abs (measuredPan);
    const auto imageSpread = 0.75f * widthRatio / (1.0f + widthRatio) * channelPresence;

    const auto drawable = plot.reduced (6.0f);
    const auto roomHalf = 0.55f + 0.45f * roomValue;
    const auto roomActive = active == 7;
    const auto ceilingActive = active == 8;
    const auto orbActive = (active >= 0 && active <= 6) || active == 9 || active == 10;
    const auto legsActive = active == 0 || (active >= 3 && active <= 6);
    const auto roomColour = roomActive ? highlight : base;
    const auto ceilingColour = ceilingActive ? highlight : base;
    const auto orbColour = orbActive ? highlight : base;
    const auto legColour = legsActive ? highlight : base;

    {
        juce::Graphics::ScopedSaveState clipped (g);
        juce::Path clip;
        clip.addRoundedRectangle (plot.reduced (1.0f), 10.0f);
        g.reduceClipRegion (clip);

        // Floor grid inside the room bounds.
        for (int i = 0; i <= 8; ++i)
        {
            const auto v = -roomHalf + (2.0f * roomHalf) * static_cast<float> (i) / 8.0f;
            const auto major = (i % 4 == 0);
            g.setColour (roomColour.withAlpha (major ? 0.30f : 0.10f));
            g.drawLine (juce::Line<float> (projectPoint (-roomHalf, v, -1.0f, drawable),
                                           projectPoint (roomHalf, v, -1.0f, drawable)), major ? 1.2f : 0.7f);
            g.drawLine (juce::Line<float> (projectPoint (v, -roomHalf, -1.0f, drawable),
                                           projectPoint (v, roomHalf, -1.0f, drawable)), major ? 1.2f : 0.7f);
        }

        // Sweet-spot rings on the floor.
        for (const auto ringRadius : { roomHalf * 0.35f, roomHalf * 0.68f })
        {
            juce::Path ring;
            for (int s = 0; s <= 48; ++s)
            {
                const auto a = juce::MathConstants<float>::twoPi * static_cast<float> (s) / 48.0f;
                const auto pt = projectPoint (ringRadius * std::cos (a), ringRadius * std::sin (a), -1.0f, drawable);
                if (s == 0)
                    ring.startNewSubPath (pt);
                else
                    ring.lineTo (pt);
            }
            ring.closeSubPath();
            g.setColour (roomColour.withAlpha (ringRadius < roomHalf * 0.5f ? 0.32f : 0.16f));
            g.strokePath (ring, juce::PathStrokeType (1.0f));
        }

        // Corner pillars and ceiling frame: the room size scales them.
        for (int corner = 0; corner < 4; ++corner)
        {
            const auto cx = (corner & 1) != 0 ? roomHalf : -roomHalf;
            const auto cy = (corner & 2) != 0 ? roomHalf : -roomHalf;
            g.setColour ((ceilingActive ? highlight : base).withAlpha (cx < 0.0f ? 0.20f : 0.10f));
            g.drawLine (juce::Line<float> (projectPoint (cx, cy, -1.0f, drawable),
                                           projectPoint (cx, cy, 1.0f, drawable)), 1.0f);
        }
        {
            juce::Path topFrame;
            topFrame.startNewSubPath (projectPoint (-roomHalf, -roomHalf, 1.0f, drawable));
            topFrame.lineTo (projectPoint (roomHalf, -roomHalf, 1.0f, drawable));
            topFrame.lineTo (projectPoint (roomHalf, roomHalf, 1.0f, drawable));
            topFrame.lineTo (projectPoint (-roomHalf, roomHalf, 1.0f, drawable));
            topFrame.closeSubPath();
            g.setColour (ceilingColour.withAlpha (ceilingActive ? 0.85f : 0.16f));
            g.strokePath (topFrame, juce::PathStrokeType (ceilingActive ? 1.8f : 1.0f));
        }

        // Axes.
        auto drawAxis = [this, &g, drawable] (float x0, float y0, float z0, float x1, float y1, float z1,
                                              juce::Colour colour, const juce::String& label)
        {
            const auto a = projectPoint (x0, y0, z0, drawable);
            const auto b = projectPoint (x1, y1, z1, drawable);
            g.setColour (colour.withAlpha (0.20f));
            g.drawLine (juce::Line<float> (a, b), 3.6f);
            g.setColour (colour.withAlpha (0.9f));
            g.drawLine (juce::Line<float> (a, b), 1.4f);

            const auto distance = a.getDistanceFrom (b);
            if (distance > 1.0f)
            {
                const auto dir = (b - a) / distance;
                const auto perp = juce::Point<float> (-dir.y, dir.x);
                juce::Path head;
                head.startNewSubPath (b + dir * 2.0f);
                head.lineTo (b - dir * 8.0f + perp * 4.0f);
                head.lineTo (b - dir * 8.0f - perp * 4.0f);
                head.closeSubPath();
                g.fillPath (head);
            }

            g.setColour (colour);
            g.setFont (makeFont (9.0f, "Bold"));
            g.drawText (label, juce::Rectangle<float> (b.x - 18.0f, b.y - 20.0f, 14.0f, 14.0f),
                        juce::Justification::centred, false);
        };

        drawAxis (-roomHalf, 0.0f, -1.0f, roomHalf, 0.0f, -1.0f, active == 0 ? highlight : base, "X");
        drawAxis (0.0f, -roomHalf, -1.0f, 0.0f, roomHalf, -1.0f, active == 1 ? highlight : base, "Y");
        drawAxis (0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, active == 2 ? highlight : base, "Z");

        // Guide markers for the selected instrument category.
        for (int i = 0; i < presetsPerCategory; ++i)
        {
            const auto values = makePresetValues (presetCategory, i);
            const auto pt = projectPoint (values[0], values[1], values[2], drawable);
            const auto selected = (i == activePreset);
            const auto markerColour = selected ? highlight : Theme::secondary;
            g.setColour (markerColour.withAlpha (selected ? 0.95f : 0.26f));
            g.drawEllipse (pt.x - 2.0f, pt.y - 2.0f, 4.0f, 4.0f, selected ? 1.6f : 1.0f);
            if (selected)
            {
                g.setColour (highlight.withAlpha (0.35f));
                g.drawEllipse (pt.x - 6.0f, pt.y - 6.0f, 12.0f, 12.0f, 1.0f);
            }
        }

        // Monitor bus nodes around the listener.
        const auto& layout = formatLayout (monitorFormat);
        for (int i = 0; i < layout.count; ++i)
        {
            const auto& node = layout.nodes[static_cast<size_t> (i)];
            const auto pt = projectPoint (node.x * roomHalf * 0.82f, node.y * roomHalf * 0.82f, -1.0f, drawable);
            const auto nodeLevel = formatNodeLevel (node.source, outputRms, measuredPan, midRms, sideRms);

            if (nodeLevel > 0.02f)
            {
                const auto glowRadius = 9.0f + 12.0f * nodeLevel;
                g.setGradientFill (radialFade (base, 0.30f * nodeLevel, pt, glowRadius));
                g.fillEllipse (pt.x - glowRadius, pt.y - glowRadius, glowRadius * 2.0f, glowRadius * 2.0f);
            }

            juce::Path diamond;
            diamond.startNewSubPath (pt.x, pt.y - 5.0f);
            diamond.lineTo (pt.x + 5.0f, pt.y);
            diamond.lineTo (pt.x, pt.y + 5.0f);
            diamond.lineTo (pt.x - 5.0f, pt.y);
            diamond.closeSubPath();
            g.setColour (base.withAlpha (0.20f + 0.65f * nodeLevel));
            g.fillPath (diamond);
            g.setColour (base.withAlpha (0.85f));
            g.strokePath (diamond, juce::PathStrokeType (1.2f));

            g.setColour (nodeLevel > 0.05f ? base : Theme::secondary);
            g.setFont (makeFont (7.5f, "Bold"));
            g.drawText (node.label, juce::Rectangle<float> (pt.x - 16.0f, pt.y + 7.0f, 32.0f, 10.0f),
                        juce::Justification::centred, false);
            addHotspot ({ pt.x - 12.0f, pt.y - 12.0f, 24.0f, 26.0f },
                        juce::String ("Bus node ") + node.label + ": " + formatName (monitorFormat)
                            + " position. Its glow follows the stereo output level.");
        }

        // Listener: the head stands at the centre of the floor; the ears sit at ear level.
        {
            const auto floorCentre = projectPoint (0.0f, 0.0f, -1.0f, drawable);
            const auto earsPoint = projectPoint (0.0f, 0.0f, 0.0f, drawable);

            g.setColour (base.withAlpha (0.32f));
            g.drawEllipse (earsPoint.x - 12.0f, earsPoint.y - 12.0f, 24.0f, 24.0f, 1.0f);

            g.setColour (Theme::graphite);
            g.fillEllipse (floorCentre.x - 8.0f, floorCentre.y - 8.0f, 16.0f, 16.0f);
            g.setColour (Theme::text.withAlpha (0.9f));
            g.drawEllipse (floorCentre.x - 8.0f, floorCentre.y - 8.0f, 16.0f, 16.0f, 1.4f);
            g.fillEllipse (floorCentre.x - 11.5f, floorCentre.y - 2.5f, 4.5f, 5.0f);
            g.fillEllipse (floorCentre.x + 7.0f, floorCentre.y - 2.5f, 4.5f, 5.0f);

            g.setColour (Theme::secondary);
            g.setFont (makeFont (7.0f, "Bold"));
            g.drawText ("LISTENER @ CENTRE 0.0, 0.0",
                        juce::Rectangle<float> (floorCentre.x - 88.0f, floorCentre.y + 12.0f, 176.0f, 10.0f),
                        juce::Justification::centred, false);
            addHotspot ({ floorCentre.x - 28.0f, floorCentre.y - 22.0f, 56.0f, 46.0f },
                        "Listener ears: fixed at the sweet spot in the middle of the room (X 0.00, Y 0.00, height 0.00).");
        }

        const auto clampedPan = juce::jlimit (-1.0f, 1.0f, measuredPan);
        const auto centerPoint = projectPoint (clampedPan, depth, height, drawable);
        const auto leftPoint = projectPoint (juce::jlimit (-1.0f, 1.0f, clampedPan - imageSpread), depth, height, drawable);
        const auto rightPoint = projectPoint (juce::jlimit (-1.0f, 1.0f, clampedPan + imageSpread), depth, height, drawable);
        const auto floorPoint = projectPoint (clampedPan, depth, -1.0f, drawable);

        // Floor shadow and dashed stem.
        g.setColour (juce::Colours::black.withAlpha (0.5f));
        g.fillEllipse (floorPoint.x - 12.0f, floorPoint.y - 4.0f, 24.0f, 8.0f);
        g.setColour (orbColour.withAlpha (0.45f));
        g.drawEllipse (floorPoint.x - 12.0f, floorPoint.y - 4.0f, 24.0f, 8.0f, 1.0f);
        {
            juce::Path stem;
            stem.startNewSubPath (floorPoint);
            stem.lineTo (centerPoint);
            const float dashes[] { 4.0f, 5.0f };
            juce::Path dashed;
            juce::PathStrokeType (1.2f).createDashedStroke (dashed, stem, dashes, 2);
            g.setColour (orbColour.withAlpha (0.55f));
            g.fillPath (dashed);
        }

        // Stereo spread legs.
        auto drawLeg = [&g, centerPoint, legColour] (juce::Point<float> point)
        {
            g.setColour (legColour.withAlpha (0.20f));
            g.drawLine (juce::Line<float> (centerPoint, point), 5.5f);
            g.setColour (legColour.withAlpha (0.95f));
            g.drawLine (juce::Line<float> (centerPoint, point), 2.0f);
            g.setColour (legColour.withAlpha (0.28f));
            g.fillEllipse (point.x - 8.0f, point.y - 8.0f, 16.0f, 16.0f);
            g.setColour (legColour);
            g.fillEllipse (point.x - 3.5f, point.y - 3.5f, 7.0f, 7.0f);
        };
        if (imageSpread > 0.01f)
        {
            drawLeg (leftPoint);
            drawLeg (rightPoint);

            g.setFont (makeFont (9.0f, "Bold"));
            g.setColour (legColour);
            g.drawText ("L", juce::Rectangle<float> (leftPoint.x - 20.0f, leftPoint.y - 22.0f, 14.0f, 12.0f),
                        juce::Justification::centred, false);
            g.drawText ("R", juce::Rectangle<float> (rightPoint.x + 6.0f, rightPoint.y - 22.0f, 14.0f, 12.0f),
                        juce::Justification::centred, false);
        }

        // Source orb with expanding ping ring.
        {
            const auto t = std::fmod (animationTime * 0.7f, 1.0f);
            const auto pingRadius = 13.0f + 46.0f * t;
            g.setColour (orbColour.withAlpha ((1.0f - t) * (0.15f + 0.40f * activity)));
            g.drawEllipse (centerPoint.x - pingRadius, centerPoint.y - pingRadius,
                           pingRadius * 2.0f, pingRadius * 2.0f, 1.4f);
        }
        {
            const auto haloRadius = 18.0f + 46.0f * activity;
            g.setGradientFill (radialFade (orbColour, 0.38f, centerPoint, haloRadius));
            g.fillEllipse (centerPoint.x - haloRadius, centerPoint.y - haloRadius, haloRadius * 2.0f, haloRadius * 2.0f);

            g.setColour (orbColour.withAlpha (0.85f));
            g.drawEllipse (centerPoint.x - 9.0f, centerPoint.y - 9.0f, 18.0f, 18.0f, 1.4f);

            if (active == 9 || active == 10)
            {
                g.setColour (highlight.withAlpha (0.8f));
                g.drawEllipse (centerPoint.x - 14.0f, centerPoint.y - 14.0f, 28.0f, 28.0f, 1.6f);
            }

            const auto coreRadius = 5.0f + 3.5f * activity;
            g.setGradientFill (verticalRamp (juce::Colours::white, orbColour,
                                             { centerPoint.x - coreRadius, centerPoint.y - coreRadius, coreRadius * 2.0f, coreRadius * 2.0f }));
            g.fillEllipse (centerPoint.x - coreRadius, centerPoint.y - coreRadius,
                           coreRadius * 2.0f, coreRadius * 2.0f);
        }

        // Guide legend.
        {
            const auto guideName = juce::String (categoryBases[static_cast<size_t> (presetCategory)].name);
            auto guideText = "GUIDE  " + guideName + "  (" + juce::String (presetsPerCategory) + ")";
            if (activePreset >= 0)
                guideText += "  /  " + presetName (presetCategory, activePreset);
            g.setColour (Theme::muted);
            g.setFont (makeFont (7.5f, "Bold"));
            g.drawText (guideText, juce::Rectangle<float> (plot.getX() + 10.0f, plot.getY() + 8.0f, plot.getWidth() * 0.6f, 11.0f),
                        juce::Justification::centredLeft, false);
        }

        // Active parameter tag: which control is affecting the room now.
        if (active >= 0)
        {
            const auto tagText = "AFFECT  " + parameterNames[static_cast<size_t> (active)];
            const auto tagWidth = juce::GlyphArrangement::getStringWidth (makeFont (8.0f, "Bold"), tagText) + 18.0f;
            const auto tag = juce::Rectangle<float> (plot.getRight() - 10.0f - tagWidth, plot.getY() + 7.0f, tagWidth, 17.0f);
            g.setColour (Theme::graphite.withAlpha (0.9f));
            g.fillRoundedRectangle (tag, 8.5f);
            g.setColour (highlight.withAlpha (0.85f));
            g.drawRoundedRectangle (tag.reduced (0.5f), 8.5f, 1.0f);
            g.setFont (makeFont (8.0f, "Bold"));
            g.drawText (tagText, tag, juce::Justification::centred, false);
        }
    }

    g.setColour (Theme::line.withAlpha (0.9f));
    g.drawRoundedRectangle (plot.reduced (0.5f), 11.0f, 1.0f);

    // Readout pills under the plot.
    {
        const auto readout = juce::Rectangle<float> (plot.getX(), plot.getBottom() + 9.0f, plot.getWidth(), 25.0f);
        struct Segment { const char* caption; juce::String value; juce::Colour colour; };
        const std::array<Segment, 4> segments {{
            { "PAN",    signedValue (measuredPan), Theme::ok },
            { "DEPTH",  signedValue (depth),       Theme::ok },
            { "HEIGHT", signedValue (height),      Theme::ok },
            { "ROOM",   juce::String (roomMeters, 1) + " m", roomActive ? highlight : Theme::ok },
        }};
        constexpr float gap = 6.0f;
        const auto pillWidth = (readout.getWidth() - gap * 3.0f) / 4.0f;
        for (size_t i = 0; i < segments.size(); ++i)
        {
            const auto pill = juce::Rectangle<float> (readout.getX() + static_cast<float> (i) * (pillWidth + gap),
                                                      readout.getY(), pillWidth, readout.getHeight());
            g.setColour (Theme::ink.withAlpha (0.7f));
            g.fillRoundedRectangle (pill, 12.5f);
            g.setColour (Theme::line.withAlpha (0.8f));
            g.drawRoundedRectangle (pill.reduced (0.5f), 12.5f, 0.9f);

            g.setColour (segments[i].colour);
            g.fillEllipse (pill.getX() + 9.0f, pill.getCentreY() - 2.0f, 4.0f, 4.0f);

            g.setColour (Theme::muted);
            g.setFont (makeFont (7.5f, "Bold"));
            g.drawText (segments[i].caption, pill.withTrimmedLeft (18.0f).withWidth (40.0f),
                        juce::Justification::centredLeft, false);

            g.setColour (Theme::text);
            g.setFont (makeFont (10.0f, "Bold"));
            g.drawText (segments[i].value, pill.withTrimmedRight (i == 3 ? 20.0f : 8.0f), juce::Justification::centredRight, false);

            if (i == 3)
            {
                // Up/down chevrons mark the ROOM pill as a vertical drag handle.
                const auto gx = pill.getRight() - 13.0f;
                const auto gy = pill.getCentreY();
                juce::Path arrows;
                arrows.addTriangle (gx - 4.0f, gy - 2.0f, gx + 4.0f, gy - 2.0f, gx, gy - 7.0f);
                arrows.addTriangle (gx - 4.0f, gy + 2.0f, gx + 4.0f, gy + 2.0f, gx, gy + 7.0f);
                g.setColour (segments[i].colour.withAlpha (0.85f));
                g.fillPath (arrows);
            }
        }
    }
}

//==============================================================================
void Field3DEditor::paintSpectrum (juce::Graphics& g, juce::Rectangle<float> panel)
{
    drawCard (g, panel, Theme::ok);
    drawPanelHeading (g, panel, "SPECTROGRAM", "PITCH (Hz) / TIME (s)", Theme::ok);

    const auto plot = getSpectrumPlotBounds();
    addHotspot (plot, "Spectrogram of the output: pitch (Hz, log scale) over time (s). Newest audio is on the right.");

    g.setGradientFill (verticalRamp (Theme::ink, Theme::graphite, plot));
    g.fillRoundedRectangle (plot, 9.0f);

    {
        juce::Graphics::ScopedSaveState clipped (g);
        juce::Path clip;
        clip.addRoundedRectangle (plot.reduced (1.0f), 8.0f);
        g.reduceClipRegion (clip);

        std::array<float, Field3DProcessor::spectrumBands * Field3DProcessor::spectrumColumns> spectrum {};
        processor.getSpectrumSnapshot (spectrum);

        const auto columnWidth = plot.getWidth() / static_cast<float> (Field3DProcessor::spectrumColumns);
        const auto rowHeight = plot.getHeight() / static_cast<float> (Field3DProcessor::spectrumBands);
        for (int column = 0; column < Field3DProcessor::spectrumColumns; ++column)
        {
            for (int band = 0; band < Field3DProcessor::spectrumBands; ++band)
            {
                const auto level = spectrum[static_cast<size_t> (column * Field3DProcessor::spectrumBands + band)];
                if (level <= 0.01f)
                    continue;
                const auto colour = level < 0.5f
                    ? Theme::ink.interpolatedWith (Theme::ok, level * 2.0f)
                    : Theme::ok.interpolatedWith (Theme::text, (level - 0.5f) * 1.5f);
                g.setColour (colour);
                g.fillRect (plot.getX() + static_cast<float> (column) * columnWidth,
                            plot.getY() + static_cast<float> (Field3DProcessor::spectrumBands - 1 - band) * rowHeight,
                            columnWidth + 0.6f, rowHeight + 0.6f);
            }
        }

        // Pitch grid (log frequency).
        {
            constexpr float fMin = 40.0f;
            constexpr float fMax = 18000.0f;
            const std::array<std::pair<float, const char*>, 5> markers {{
                { 40.0f, "40" }, { 250.0f, "250" }, { 1000.0f, "1k" }, { 4000.0f, "4k" }, { 18000.0f, "18k" }
            }};
            g.setFont (makeFont (7.0f, "Bold"));
            for (const auto& marker : markers)
            {
                const auto fraction = std::log (marker.first / fMin) / std::log (fMax / fMin);
                const auto y = plot.getBottom() - fraction * plot.getHeight();
                g.setColour (Theme::text.withAlpha (0.08f));
                g.drawLine (plot.getX(), y, plot.getRight(), y, 0.7f);
                g.setColour (Theme::text.withAlpha (0.55f));
                g.drawText (marker.second, juce::Rectangle<float> (plot.getX() + 4.0f, juce::jlimit (plot.getY(), plot.getBottom() - 22.0f, y - 11.0f),
                                                                 26.0f, 10.0f), juce::Justification::centredLeft, false);
            }
        }

        // Time grid.
        {
            const auto seconds = static_cast<float> (Field3DProcessor::spectrumColumns * Field3DProcessor::spectrumFftSize)
                               / static_cast<float> (processor.getSampleRate() > 0.0 ? processor.getSampleRate() : 48000.0);
            g.setFont (makeFont (7.0f, "Bold"));
            g.setColour (Theme::text.withAlpha (0.50f));
            g.drawText ("NOW", juce::Rectangle<float> (plot.getRight() - 34.0f, plot.getBottom() - 12.0f, 30.0f, 10.0f),
                        juce::Justification::centredRight, false);
            g.drawText (juce::String (seconds, 1) + " s", juce::Rectangle<float> (plot.getX() + 4.0f, plot.getBottom() - 12.0f, 40.0f, 10.0f),
                        juce::Justification::centredLeft, false);
            g.drawText (juce::String (seconds * 0.5f, 1) + " s", juce::Rectangle<float> (plot.getCentreX() - 20.0f, plot.getBottom() - 12.0f, 40.0f, 10.0f),
                        juce::Justification::centred, false);
        }
    }

    g.setColour (Theme::line.withAlpha (0.9f));
    g.drawRoundedRectangle (plot.reduced (0.5f), 9.0f, 1.0f);
}

//==============================================================================
void Field3DEditor::paintScope (juce::Graphics& g, juce::Rectangle<float> panel)
{
    const auto format = juce::jlimit (0, numFormats - 1, monitorFormat);
    const auto subtitle = format == 0 ? juce::String ("L / R PHASE")
                        : format == 1 ? juce::String ("MID / SIDE")
                                      : juce::String ("NODE MAP / FROM STEREO");

    drawCard (g, panel, Theme::ok);
    drawPanelHeading (g, panel, "ANALYSIS", subtitle, Theme::ok);
    drawCornerBrackets (g, panel.reduced (9.0f), Theme::ok.withAlpha (0.5f));

    // Monitor format chips.
    for (int i = 0; i < numFormats; ++i)
    {
        const auto chip = getFormatChipBounds (i);
        const auto selected = (i == format);
        g.setColour (selected ? Theme::ok.withAlpha (0.14f) : Theme::slate.withAlpha (0.7f));
        g.fillRoundedRectangle (chip, 6.0f);
        g.setColour (selected ? Theme::ok.withAlpha (0.9f) : Theme::line);
        g.drawRoundedRectangle (chip.reduced (0.5f), 6.0f, 1.0f);
        g.setColour (selected ? Theme::ok : Theme::secondary);
        g.setFont (makeFont (7.5f, "Bold"));
        g.drawText (formatName (i), chip, juce::Justification::centred, false);
        addHotspot (chip, formatTip (i));
    }

    const auto plot = getScopePlotBounds();
    const auto plotCentre = plot.getCentre();
    const auto inputRms = processor.getInputRms();
    const auto outputRms = processor.getOutputRms();
    const auto inputDb = inputRms > 1.0e-6f ? juce::Decibels::gainToDecibels (inputRms) : -120.0f;
    const auto outputDb = outputRms > 1.0e-6f ? juce::Decibels::gainToDecibels (outputRms) : -120.0f;
    const auto measuredPan = processor.getOutputPan();
    const auto midRms = processor.getOutputMidRms();
    const auto sideRms = processor.getOutputSideRms();

    addHotspot (plot, format == 0 ? "Vectorscope: Left against Right. Mono content collapses onto the diagonal."
                    : format == 1 ? "Vectorscope: Mid against Side. Side to the right means a wider image."
                                  : "Virtual monitor map: speaker nodes around the listener, driven by the stereo output.");

    g.setGradientFill (verticalRamp (Theme::ink, Theme::graphite, plot));
    g.fillRoundedRectangle (plot, 12.0f);

    {
        juce::Graphics::ScopedSaveState clipped (g);
        juce::Path clip;
        clip.addRoundedRectangle (plot.reduced (1.5f), 11.0f);
        g.reduceClipRegion (clip);

        if (format <= 1)
        {
            const auto half = plot.getWidth() * 0.5f;
            for (const auto fraction : { 0.25f, 0.5f, 0.75f, 1.0f })
            {
                const auto r = half * fraction * 0.92f;
                g.setColour (fraction == 0.5f ? Theme::ok.withAlpha (0.22f) : juce::Colours::white.withAlpha (0.06f));
                g.drawEllipse (plotCentre.x - r, plotCentre.y - r, r * 2.0f, r * 2.0f, fraction == 0.5f ? 1.1f : 0.8f);
            }

            g.setColour (juce::Colours::white.withAlpha (0.07f));
            g.drawLine (plot.getX() + 4.0f, plotCentre.y, plot.getRight() - 4.0f, plotCentre.y, 0.8f);
            g.drawLine (plotCentre.x, plot.getY() + 4.0f, plotCentre.x, plot.getBottom() - 4.0f, 0.8f);

            if (format == 0)
            {
                juce::Path diagonal;
                diagonal.startNewSubPath (plot.getX() + 8.0f, plot.getBottom() - 8.0f);
                diagonal.lineTo (plot.getRight() - 8.0f, plot.getY() + 8.0f);
                const float dashes[] { 5.0f, 6.0f };
                juce::Path dashed;
                juce::PathStrokeType (1.0f).createDashedStroke (dashed, diagonal, dashes, 2);
                g.setColour (Theme::ok.withAlpha (0.38f));
                g.fillPath (dashed);
            }

            std::array<float, Field3DProcessor::scopePointCapacity> scopeLeft {};
            std::array<float, Field3DProcessor::scopePointCapacity> scopeRight {};
            const auto scopeCount = processor.getStereoScopeSnapshot (scopeLeft, scopeRight);
            auto scopePeak = 0.0f;
            for (int i = 0; i < scopeCount; ++i)
            {
                const auto l = scopeLeft[static_cast<size_t> (i)];
                const auto r = scopeRight[static_cast<size_t> (i)];
                scopePeak = juce::jmax (scopePeak, juce::jmax (std::abs (l), std::abs (r)));
            }

            if (scopePeak > 1.0e-6f)
            {
                const auto normalisation = 0.90f / scopePeak;
                juce::Path trace;
                for (int i = 0; i < scopeCount; ++i)
                {
                    const auto l = scopeLeft[static_cast<size_t> (i)];
                    const auto r = scopeRight[static_cast<size_t> (i)];
                    const auto xSignal = format == 0 ? l : 0.5f * (l - r);
                    const auto ySignal = format == 0 ? r : 0.5f * (l + r);
                    const auto x = plotCentre.x + xSignal * normalisation * plot.getWidth() * 0.5f;
                    const auto y = plotCentre.y - ySignal * normalisation * plot.getHeight() * 0.5f;
                    if (i == 0)
                        trace.startNewSubPath (x, y);
                    else
                        trace.lineTo (x, y);
                }
                g.setColour (Theme::ok.withAlpha (0.18f));
                g.strokePath (trace, juce::PathStrokeType (5.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
                g.setColour (Theme::ok.withAlpha (0.95f));
                g.strokePath (trace, juce::PathStrokeType (1.6f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
                g.setColour (juce::Colours::white.withAlpha (0.45f));
                g.strokePath (trace, juce::PathStrokeType (0.6f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            }
            else
            {
                const auto pulse = 0.45f + 0.18f * std::sin (animationTime * 2.4f);
                g.setColour (Theme::secondary.withAlpha (pulse));
                g.setFont (makeFont (11.0f, "Bold"));
                g.drawText ("NO SIGNAL", plot, juce::Justification::centred, false);
                g.setColour (Theme::muted);
                g.setFont (makeFont (7.5f, "Bold"));
                g.drawText ("WAITING FOR AUDIO INPUT",
                            plot.withTrimmedTop (plot.getHeight() * 0.5f + 20.0f),
                            juce::Justification::centredTop, false);
            }

            g.setFont (makeFont (8.5f, "Bold"));
            g.setColour (Theme::ok.withAlpha (0.85f));
            g.drawText (format == 0 ? "L" : "S", juce::Rectangle<float> (plot.getX() + 9.0f, plotCentre.y - 18.0f, 14.0f, 14.0f),
                        juce::Justification::centredLeft, false);
            g.drawText (format == 0 ? "R" : "M", juce::Rectangle<float> (plotCentre.x + 8.0f, plot.getY() + 9.0f, 14.0f, 14.0f),
                        juce::Justification::centredLeft, false);
        }
        else
        {
            // Virtual monitor map from the stereo output.
            const auto& layout = formatLayout (format);
            const auto radius = plot.getWidth() * 0.30f;
            g.setColour (Theme::line);
            g.drawEllipse (plotCentre.x - radius * 1.18f, plotCentre.y - radius * 1.18f,
                           radius * 2.36f, radius * 2.36f, 1.0f);
            g.setColour (juce::Colours::white.withAlpha (0.06f));
            g.drawLine (plot.getX() + 8.0f, plotCentre.y, plot.getRight() - 8.0f, plotCentre.y, 0.8f);
            g.drawLine (plotCentre.x, plot.getY() + 8.0f, plotCentre.x, plot.getBottom() - 8.0f, 0.8f);

            // Listener marker at the centre.
            g.setColour (Theme::text.withAlpha (0.7f));
            g.fillEllipse (plotCentre.x - 4.0f, plotCentre.y - 4.0f, 8.0f, 8.0f);

            for (int i = 0; i < layout.count; ++i)
            {
                const auto& node = layout.nodes[static_cast<size_t> (i)];
                const auto pt = juce::Point<float> (plotCentre.x + node.x * radius, plotCentre.y - node.y * radius);
                const auto nodeLevel = formatNodeLevel (node.source, outputRms, measuredPan, midRms, sideRms);

                g.setColour (Theme::line.withAlpha (0.5f));
                g.drawLine (juce::Line<float> (plotCentre, pt), 0.7f);

                if (nodeLevel > 0.02f)
                {
                    const auto glow = 8.0f + 14.0f * nodeLevel;
                    g.setGradientFill (radialFade (Theme::ok, 0.32f * nodeLevel, pt, glow));
                    g.fillEllipse (pt.x - glow, pt.y - glow, glow * 2.0f, glow * 2.0f);
                }

                juce::Path diamond;
                diamond.startNewSubPath (pt.x, pt.y - 6.0f);
                diamond.lineTo (pt.x + 6.0f, pt.y);
                diamond.lineTo (pt.x, pt.y + 6.0f);
                diamond.lineTo (pt.x - 6.0f, pt.y);
                diamond.closeSubPath();
                g.setColour (Theme::ok.withAlpha (0.20f + 0.65f * nodeLevel));
                g.fillPath (diamond);
                g.setColour (Theme::ok.withAlpha (0.9f));
                g.strokePath (diamond, juce::PathStrokeType (1.2f));

                g.setColour (Theme::secondary);
                g.setFont (makeFont (8.0f, "Bold"));
                g.drawText (node.label, juce::Rectangle<float> (pt.x - 20.0f, pt.y + 9.0f, 40.0f, 11.0f),
                            juce::Justification::centred, false);
            }
        }
    }

    g.setColour (Theme::line.withAlpha (0.9f));
    g.drawRoundedRectangle (plot.reduced (0.5f), 12.0f, 1.0f);

    // Stat chips.
    constexpr float gap = 8.0f;
    constexpr float chipHeight = 44.0f;
    const auto chipWidth = (plot.getWidth() - gap) * 0.5f;
    const auto chipsY = plot.getBottom() + 12.0f;
    const auto hasInput = inputRms > 1.0e-6f;
    const auto correlation = processor.getOutputCorrelation();
    const auto widthRatio = processor.getOutputWidth();

    const std::array<juce::Rectangle<float>, 4> chipBounds {{
        { plot.getX(), chipsY, chipWidth, chipHeight },
        { plot.getX() + chipWidth + gap, chipsY, chipWidth, chipHeight },
        { plot.getX(), chipsY + chipHeight + gap, chipWidth, chipHeight },
        { plot.getX() + chipWidth + gap, chipsY + chipHeight + gap, chipWidth, chipHeight },
    }};

    paintStatChip (g, chipBounds[0], "INPUT LEVEL", formatDb (inputRms), hasInput ? Theme::ok : Theme::muted);
    paintStatChip (g, chipBounds[1], "OUTPUT LEVEL", formatDb (outputRms), outputRms > 1.0e-6f ? Theme::text : Theme::muted);
    paintStatChip (g, chipBounds[2], "CORRELATION", juce::String (correlation, 2),
                   correlation < -0.05f ? Theme::alert : (correlation > 0.05f ? Theme::ok : Theme::secondary));
    paintStatChip (g, chipBounds[3], "SIDE / MID", juce::String (widthRatio, 2), Theme::text);

    addHotspot (chipBounds[0], "INPUT LEVEL: input RMS level in dBFS before processing.");
    addHotspot (chipBounds[1], "OUTPUT LEVEL: output RMS level in dBFS after room, saturation, compression and ceiling.");
    addHotspot (chipBounds[2], "CORRELATION: Left/Right phase. +1 = mono, 0 = wide, negative = out of phase.");
    addHotspot (chipBounds[3], "SIDE / MID: side-to-mid energy ratio. 0 = mono.");

    // Level meters.
    const auto meterY = chipsY + chipHeight * 2.0f + gap + 14.0f;
    const auto inputLevel = juce::jmap (juce::jlimit (-60.0f, 0.0f, inputDb), -60.0f, 0.0f, 0.0f, 1.0f);
    const auto outputLevel = juce::jmap (juce::jlimit (-60.0f, 0.0f, outputDb), -60.0f, 0.0f, 0.0f, 1.0f);
    paintMeter (g, { plot.getX(), meterY, plot.getWidth(), 22.0f }, "IN",
                juce::jmax (inputLevel, smoothedInput), inputDb);
    paintMeter (g, { plot.getX(), meterY + 30.0f, plot.getWidth(), 22.0f }, "OUT",
                juce::jmax (outputLevel, smoothedOutput), outputDb);
    addHotspot ({ plot.getX(), meterY, plot.getWidth(), 52.0f }, "IN and OUT meters with peak hold. The ramp runs from active to alert colour.");
}

//==============================================================================
void Field3DEditor::paintSettingsOverlay (juce::Graphics& g)
{
    addHotspot ({ 0.0f, 0.0f, logicalWidth(), logicalHeight() }, {});

    const auto panel = getSettingsPanelBounds();
    g.setColour (juce::Colours::black.withAlpha (0.45f));
    g.fillRoundedRectangle (panel.translated (0.0f, 4.0f).expanded (2.0f, 1.0f), 15.0f);
    g.setColour (Theme::graphite);
    g.fillRoundedRectangle (panel, 12.0f);
    g.setColour (Theme::ok.withAlpha (0.7f));
    g.drawRoundedRectangle (panel.reduced (0.5f), 12.0f, 1.0f);

    g.setColour (Theme::text);
    g.setFont (makeFont (11.0f, "Bold"));
    g.drawText ("SETTINGS", juce::Rectangle<float> (panel.getX() + 18.0f, panel.getY() + 14.0f, 120.0f, 18.0f),
                juce::Justification::centredLeft, false);
    g.setColour (Theme::muted);
    g.setFont (makeFont (7.5f, "Bold"));
    g.drawText ("INTERFACE SCALE", juce::Rectangle<float> (panel.getRight() - 148.0f, panel.getY() + 14.0f, 130.0f, 18.0f),
                juce::Justification::centredRight, false);

    g.setColour (Theme::line);
    g.drawLine (panel.getX() + 18.0f, panel.getY() + 42.0f, panel.getRight() - 18.0f, panel.getY() + 42.0f, 1.0f);

    for (int i = 0; i < 3; ++i)
    {
        const auto button = getScaleButtonBounds (i);
        const auto selected = std::abs (uiScale - scaleValues[i]) < 0.01f;
        g.setColour (selected ? Theme::ok.withAlpha (0.16f) : Theme::slate);
        g.fillRoundedRectangle (button, 8.0f);
        g.setColour (selected ? Theme::ok.withAlpha (0.9f) : Theme::line);
        g.drawRoundedRectangle (button.reduced (0.5f), 8.0f, 1.0f);
        g.setColour (selected ? Theme::ok : Theme::secondary);
        g.setFont (makeFont (11.0f, "Bold"));
        g.drawText (scaleLabels[i], button, juce::Justification::centred, false);
        addHotspot (button, juce::String ("Set the interface scale to ") + scaleLabels[i] + ".");
    }

    g.setColour (Theme::muted);
    g.setFont (makeFont (7.5f));
    g.drawText ("The window shrinks with the scale. Click outside to close.",
                juce::Rectangle<float> (panel.getX() + 18.0f, panel.getBottom() - 24.0f, panel.getWidth() - 36.0f, 14.0f),
                juce::Justification::centredLeft, false);
}

void Field3DEditor::paintPresetsOverlay (juce::Graphics& g)
{
    addHotspot ({ 0.0f, 0.0f, logicalWidth(), logicalHeight() }, {});

    const auto panel = getPresetsPanelBounds();
    g.setColour (juce::Colours::black.withAlpha (0.5f));
    g.fillRoundedRectangle (panel.translated (0.0f, 5.0f).expanded (3.0f, 1.0f), 17.0f);
    g.setColour (Theme::graphite);
    g.fillRoundedRectangle (panel, 14.0f);
    g.setColour (Theme::ok.withAlpha (0.75f));
    g.drawRoundedRectangle (panel.reduced (0.5f), 14.0f, 1.0f);

    g.setColour (Theme::text);
    g.setFont (makeFont (13.0f, "Bold"));
    g.drawText ("INSTRUMENT PRESETS", juce::Rectangle<float> (panel.getX() + 22.0f, panel.getY() + 14.0f, 260.0f, 20.0f),
                juce::Justification::centredLeft, false);
    g.setColour (Theme::muted);
    g.setFont (makeFont (8.0f, "Bold"));
    g.drawText ("20 PER CATEGORY  /  GUIDE MARKERS IN THE 3D ROOM",
                juce::Rectangle<float> (panel.getX() + 22.0f, panel.getY() + 34.0f, 420.0f, 14.0f),
                juce::Justification::centredLeft, false);
    g.setColour (Theme::muted);
    g.setFont (makeFont (7.5f, "Bold"));
    g.drawText ("CLICK OUTSIDE TO CLOSE", juce::Rectangle<float> (panel.getRight() - 180.0f, panel.getY() + 18.0f, 160.0f, 14.0f),
                juce::Justification::centredRight, false);

    // Category chips.
    for (int i = 0; i < numCategories; ++i)
    {
        const auto chip = getPresetCategoryBounds (i);
        const auto selected = (i == presetCategory);
        g.setColour (selected ? Theme::ok.withAlpha (0.16f) : Theme::slate);
        g.fillRoundedRectangle (chip, 6.0f);
        g.setColour (selected ? Theme::ok.withAlpha (0.9f) : Theme::line);
        g.drawRoundedRectangle (chip.reduced (0.5f), 6.0f, 1.0f);
        g.setColour (selected ? Theme::ok : Theme::secondary);
        g.setFont (makeFont (8.0f, "Bold"));
        g.drawText (categoryBases[static_cast<size_t> (i)].name, chip, juce::Justification::centred, false);
        addHotspot (chip, juce::String ("Show 20 ") + categoryBases[static_cast<size_t> (i)].name + " presets and guide markers.");
    }

    // Preset cells.
    for (int i = 0; i < presetsPerCategory; ++i)
    {
        const auto cell = getPresetCellBounds (i);
        const auto selected = (i == activePreset);
        const auto values = makePresetValues (presetCategory, i);

        g.setColour (selected ? Theme::ok.withAlpha (0.14f) : Theme::ink.withAlpha (0.75f));
        g.fillRoundedRectangle (cell, 8.0f);
        g.setColour (selected ? Theme::ok.withAlpha (0.9f) : Theme::line.withAlpha (0.85f));
        g.drawRoundedRectangle (cell.reduced (0.5f), 8.0f, selected ? 1.4f : 1.0f);

        g.setColour (selected ? Theme::ok : Theme::muted);
        g.setFont (makeFont (8.0f, "Bold"));
        g.drawText (juce::String (i + 1).paddedLeft ('0', 2),
                    juce::Rectangle<float> (cell.getX() + 9.0f, cell.getY() + 7.0f, 22.0f, 12.0f),
                    juce::Justification::centredLeft, false);

        g.setColour (selected ? Theme::text : Theme::text.withAlpha (0.9f));
        g.setFont (makeFont (9.5f, "Bold"));
        g.drawText (presetName (presetCategory, i),
                    juce::Rectangle<float> (cell.getX() + 32.0f, cell.getY() + 6.0f, cell.getWidth() - 40.0f, 14.0f),
                    juce::Justification::centredLeft, false);

        g.setColour (Theme::muted);
        g.setFont (makeFont (7.5f, "Bold"));
        g.drawText ("X " + signedValue (values[0]) + "  Y " + signedValue (values[1]) + "  Z " + signedValue (values[2]),
                    juce::Rectangle<float> (cell.getX() + 9.0f, cell.getY() + 26.0f, cell.getWidth() - 16.0f, 11.0f),
                    juce::Justification::centredLeft, false);
        g.drawText ("W " + juce::String (values[6], 2) + "x  ROOM " + juce::String (3.0f + values[7] * 17.0f, 1) + "m",
                    juce::Rectangle<float> (cell.getX() + 9.0f, cell.getY() + 41.0f, cell.getWidth() - 16.0f, 11.0f),
                    juce::Justification::centredLeft, false);

        addHotspot (cell, presetSummary (presetCategory, i));
    }
}

void Field3DEditor::paintHoverTip (juce::Graphics& g)
{
    if (hoverText.isEmpty())
        return;

    const auto font = makeFont (10.0f);
    const auto naturalWidth = juce::GlyphArrangement::getStringWidth (font, hoverText);
    const auto boxWidth = juce::jmin (280.0f, juce::jmax (120.0f, naturalWidth + 22.0f));

    juce::AttributedString content (hoverText);
    content.setFont (font);
    content.setColour (Theme::text);
    juce::TextLayout layout;
    layout.createLayout (content, boxWidth - 20.0f);

    const auto boxHeight = layout.getHeight() + 14.0f;
    const auto maxX = juce::jmax (4.0f, logicalWidth() - boxWidth - 4.0f);
    const auto maxY = juce::jmax (4.0f, logicalHeight() - boxHeight - 4.0f);
    const auto x = juce::jlimit (4.0f, maxX, hoverPosition.x + 14.0f);
    const auto y = juce::jlimit (4.0f, maxY, hoverPosition.y + 18.0f);
    const juce::Rectangle<float> box (x, y, boxWidth, boxHeight);

    g.setColour (juce::Colours::black.withAlpha (0.45f));
    g.fillRoundedRectangle (box.translated (0.0f, 2.0f), 7.0f);
    g.setColour (Theme::slate.withAlpha (0.99f));
    g.fillRoundedRectangle (box, 7.0f);
    g.setColour (Theme::ok.withAlpha (0.6f));
    g.drawRoundedRectangle (box.reduced (0.5f), 7.0f, 1.0f);
    layout.draw (g, box.reduced (10.0f, 7.0f));
}

//==============================================================================
void Field3DEditor::paint (juce::Graphics& g)
{
    if (! backgroundCache.isValid())
        renderBackground();
    g.drawImageAt (backgroundCache, 0, 0);

    juce::Graphics::ScopedSaveState scaled (g);
    g.addTransform (juce::AffineTransform::scale (uiScale));

    hotspots.clear();

    paintHeader (g);
    paintControls (g, getControlsPanelBounds());
    paintScene (g, getScenePanelBounds());
    paintSpectrum (g, getSpectrumPanelBounds());
    paintScope (g, getScopePanelBounds());

    if (showSettings)
        paintSettingsOverlay (g);
    if (showPresets)
        paintPresetsOverlay (g);

    paintHoverTip (g);
}

void Field3DEditor::resized()
{
    for (size_t i = 0; i < sliders.size(); ++i)
        sliders[i].setBounds (toPhysical (getKnobBounds (static_cast<int> (i))).toNearestInt());

    renderBackground();
    repaint();
}

void Field3DEditor::setUiScale (float newScale)
{
    newScale = juce::jlimit (0.5f, 1.0f, newScale);
    if (std::abs (newScale - uiScale) < 0.001f)
        return;

    const auto widthInLogical = static_cast<float> (getWidth()) / uiScale;
    const auto heightInLogical = static_cast<float> (getHeight()) / uiScale;
    uiScale = newScale;
    persistedScale = newScale;

    setResizeLimits (juce::roundToInt (1120.0f * uiScale), juce::roundToInt (630.0f * uiScale),
                     juce::roundToInt (2200.0f * uiScale), juce::roundToInt (1238.0f * uiScale));
    setSize (juce::roundToInt (widthInLogical * uiScale), juce::roundToInt (heightInLogical * uiScale));
    resized();
    repaint();
}

void Field3DEditor::applyPreset (int category, int index)
{
    const auto values = makePresetValues (category, index);
    applyingPreset = true;
    for (int i = 0; i < numParameters; ++i)
    {
        if (auto* parameter = parameterPointers[static_cast<size_t> (i)])
            parameter->setValueNotifyingHost (parameter->convertTo0to1 (values[static_cast<size_t> (i)]));
    }
    applyingPreset = false;
    presetCategory = juce::jlimit (0, numCategories - 1, category);
    activePreset = juce::jlimit (0, presetsPerCategory - 1, index);
    lastTouchedParameter = -1;
    touchedHold = 0.0f;
    repaint();
}

void Field3DEditor::timerCallback()
{
    const auto inputRms = processor.getInputRms();
    const auto outputRms = processor.getOutputRms();
    const auto inputDb = inputRms > 1.0e-6f ? juce::Decibels::gainToDecibels (inputRms) : -120.0f;
    const auto outputDb = outputRms > 1.0e-6f ? juce::Decibels::gainToDecibels (outputRms) : -120.0f;
    const auto targetInput = juce::jmap (juce::jlimit (-60.0f, 0.0f, inputDb), -60.0f, 0.0f, 0.0f, 1.0f);
    const auto targetOutput = juce::jmap (juce::jlimit (-60.0f, 0.0f, outputDb), -60.0f, 0.0f, 0.0f, 1.0f);
    smoothedInput += (targetInput - smoothedInput) * 0.35f;
    smoothedOutput += (targetOutput - smoothedOutput) * 0.35f;

    animationTime += 1.0f / 30.0f;
    if (animationTime > 3600.0f)
        animationTime = 0.0f;

    if (touchedHold > 0.0f)
        touchedHold = juce::jmax (0.0f, touchedHold - 1.0f / 30.0f);

    hoveredParameter = -1;
    for (int i = 0; i < numParameters; ++i)
    {
        if (sliders[static_cast<size_t> (i)].isMouseOverOrDragging())
        {
            hoveredParameter = i;
            break;
        }
    }

    repaint();
}

void Field3DEditor::updateSliderVisibility()
{
    // Sliders are child components, so they always draw above the editor paint.
    // Hide them while an overlay is open so the overlay sits on top.
    const auto overlayOpen = showSettings || showPresets;
    for (auto& slider : sliders)
        slider.setVisible (! overlayOpen);
}

void Field3DEditor::mouseDown (const juce::MouseEvent& event)
{
    const auto pos = event.getEventRelativeTo (this).position / uiScale;

    if (showSettings)
    {
        if (getSettingsButtonBounds().contains (pos))
        {
            showSettings = false;
            hoverText.clear();
            updateSliderVisibility();
            repaint();
            return;
        }
        for (int i = 0; i < 3; ++i)
        {
            if (getScaleButtonBounds (i).contains (pos))
            {
                setUiScale (scaleValues[i]);
                return;
            }
        }
        if (! getSettingsPanelBounds().contains (pos))
        {
            showSettings = false;
            updateSliderVisibility();
            repaint();
        }
        return;
    }

    if (showPresets)
    {
        if (getPresetsButtonBounds().contains (pos))
        {
            showPresets = false;
            hoverText.clear();
            updateSliderVisibility();
            repaint();
            return;
        }
        if (getPresetsPanelBounds().contains (pos))
        {
            for (int c = 0; c < numCategories; ++c)
            {
                if (getPresetCategoryBounds (c).contains (pos))
                {
                    presetCategory = c;
                    activePreset = -1;
                    hoverText.clear();
                    repaint();
                    return;
                }
            }
            for (int p = 0; p < presetsPerCategory; ++p)
            {
                if (getPresetCellBounds (p).contains (pos))
                {
                    applyPreset (presetCategory, p);
                    return;
                }
            }
            return;
        }
        showPresets = false;
        hoverText.clear();
        updateSliderVisibility();
        repaint();
        return;
    }

    if (getSettingsButtonBounds().contains (pos))
    {
        showSettings = true;
        showPresets = false;
        hoverText.clear();
        updateSliderVisibility();
        repaint();
        return;
    }

    if (getPresetsButtonBounds().contains (pos))
    {
        showPresets = true;
        showSettings = false;
        hoverText.clear();
        updateSliderVisibility();
        repaint();
        return;
    }

    for (int i = 0; i < numFormats; ++i)
    {
        if (getFormatChipBounds (i).contains (pos))
        {
            monitorFormat = i;
            hoverText.clear();
            repaint();
            return;
        }
    }

    if (getRoomPillBounds().contains (pos))
    {
        draggingRoom = true;
        draggingScene = false;
        roomDragStartY = pos.y;
        roomDragStartValue = processor.parameters.getRawParameterValue ("room")->load();
        lastTouchedParameter = 7;
        touchedHold = 1.4f;
        hoverText.clear();
        repaint();
        return;
    }

    if (getSpatialPlotBounds().contains (pos))
    {
        draggingScene = true;
        draggingRoom = false;
        hoverText.clear();
        setScenePointFromMouse (pos, event.mods.isShiftDown());
    }
}

void Field3DEditor::mouseDrag (const juce::MouseEvent& event)
{
    const auto pos = event.getEventRelativeTo (this).position / uiScale;
    if (draggingRoom)
    {
        const auto delta = (roomDragStartY - pos.y) / 120.0f;
        if (auto* roomParameter = processor.parameters.getParameter ("room"))
            roomParameter->setValueNotifyingHost (roomParameter->convertTo0to1 (
                juce::jlimit (0.0f, 1.0f, roomDragStartValue + delta)));
        lastTouchedParameter = 7;
        touchedHold = 1.4f;
        repaint();
    }
    else if (draggingScene)
    {
        setScenePointFromMouse (pos, event.mods.isShiftDown());
    }
    else
    {
        updateHover (pos);
    }
}

void Field3DEditor::mouseUp (const juce::MouseEvent&)
{
    draggingScene = false;
    draggingRoom = false;
}

void Field3DEditor::mouseMove (const juce::MouseEvent& event)
{
    const auto pos = event.getEventRelativeTo (this).position / uiScale;
    updateHover (pos);
    setMouseCursor (getRoomPillBounds().contains (pos) ? juce::MouseCursor::UpDownResizeCursor
                                                       : juce::MouseCursor::NormalCursor);
}

void Field3DEditor::mouseExit (const juce::MouseEvent&)
{
    if (hoverText.isNotEmpty())
    {
        hoverText.clear();
        repaint();
    }
}

void Field3DEditor::mouseWheelMove (const juce::MouseEvent& event, const juce::MouseWheelDetails& wheel)
{
    if (showSettings || showPresets)
        return;

    const auto pos = event.getEventRelativeTo (this).position / uiScale;
    if (! getSpatialPlotBounds().contains (pos) && ! getRoomPillBounds().contains (pos))
        return;

    const auto amount = std::abs (wheel.deltaY) > 1.0e-4f ? wheel.deltaY : wheel.deltaX;
    if (std::abs (amount) < 1.0e-4f)
        return;

    if (auto* roomParameter = processor.parameters.getParameter ("room"))
    {
        const auto current = processor.parameters.getRawParameterValue ("room")->load();
        roomParameter->setValueNotifyingHost (roomParameter->convertTo0to1 (
            juce::jlimit (0.0f, 1.0f, current + amount * 0.6f)));
        lastTouchedParameter = 7;
        touchedHold = 1.4f;
        repaint();
    }
}

void Field3DEditor::setScenePointFromMouse (juce::Point<float> logicalPosition, bool editHeight)
{
    const auto plot = getSpatialPlotBounds().reduced (6.0f);
    const auto scale = juce::jmin (plot.getWidth(), plot.getHeight()) * 0.31f;
    if (scale <= 0.0f)
        return;

    const auto centreX = plot.getCentreX();
    const auto centreY = plot.getCentreY();
    const auto pan = processor.parameters.getRawParameterValue ("pan")->load();
    auto* xParameter = processor.parameters.getParameter ("x");
    auto* yParameter = processor.parameters.getParameter ("y");
    auto* zParameter = processor.parameters.getParameter ("z");

    if (editHeight)
    {
        const auto x = processor.parameters.getRawParameterValue ("x")->load();
        const auto y = processor.parameters.getRawParameterValue ("y")->load();
        const auto effectivePan = juce::jlimit (-1.0f, 1.0f, x + pan);
        const auto z = (centreY + (effectivePan + y) * scale * 0.36f - logicalPosition.y) / (scale * 0.82f);
        zParameter->setValueNotifyingHost (zParameter->convertTo0to1 (juce::jlimit (-1.0f, 1.0f, z)));
        return;
    }

    const auto z = processor.parameters.getRawParameterValue ("z")->load();
    const auto xMinusY = (logicalPosition.x - centreX) / (scale * 0.78f);
    const auto xPlusY = (logicalPosition.y - centreY + z * scale * 0.82f) / (scale * 0.36f);
    const auto effectivePan = (xMinusY + xPlusY) * 0.5f;
    const auto y = juce::jlimit (-1.0f, 1.0f, (xPlusY - xMinusY) * 0.5f);
    const auto x = juce::jlimit (-1.0f, 1.0f, effectivePan - pan);
    xParameter->setValueNotifyingHost (xParameter->convertTo0to1 (x));
    yParameter->setValueNotifyingHost (yParameter->convertTo0to1 (y));
}

juce::Point<float> Field3DEditor::projectPoint (float x, float y, float z,
                                                juce::Rectangle<float> area) const
{
    const auto scale = juce::jmin (area.getWidth(), area.getHeight()) * 0.31f;
    const auto centreX = area.getCentreX();
    const auto centreY = area.getCentreY();
    return { centreX + (x - y) * scale * 0.78f,
             centreY + (x + y) * scale * 0.36f - z * scale * 0.82f };
}
