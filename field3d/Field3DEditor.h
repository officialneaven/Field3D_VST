#pragma once

#include "Field3DProcessor.h"

#include <array>
#include <memory>
#include <vector>

class Field3DEditor final : public juce::AudioProcessorEditor,
                            private juce::Timer
{
public:
    explicit Field3DEditor (Field3DProcessor& processor);
    ~Field3DEditor() override;

    void paint (juce::Graphics& g) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent& event) override;
    void mouseDrag (const juce::MouseEvent& event) override;
    void mouseUp (const juce::MouseEvent& event) override;
    void mouseMove (const juce::MouseEvent& event) override;
    void mouseExit (const juce::MouseEvent& event) override;
    void mouseWheelMove (const juce::MouseEvent& event, const juce::MouseWheelDetails& wheel) override;

private:
    struct LookAndFeel;
    struct Hotspot
    {
        juce::Rectangle<float> area;
        juce::String text;
    };

    static constexpr int numParameters = 11;
    static constexpr int numFormats = 6;
    static constexpr int numCategories = 14;
    static constexpr int presetsPerCategory = 20;

    void timerCallback() override;
    void renderBackground();
    void paintHeader (juce::Graphics& g);
    void paintControls (juce::Graphics& g, juce::Rectangle<float> panel);
    void paintScene (juce::Graphics& g, juce::Rectangle<float> panel);
    void paintSpectrum (juce::Graphics& g, juce::Rectangle<float> panel);
    void paintScope (juce::Graphics& g, juce::Rectangle<float> panel);
    void paintSettingsOverlay (juce::Graphics& g);
    void paintPresetsOverlay (juce::Graphics& g);
    void paintHoverTip (juce::Graphics& g);
    void paintKnobDecor (juce::Graphics& g, int index);
    void paintStatChip (juce::Graphics& g, juce::Rectangle<float> bounds, const juce::String& caption,
                        const juce::String& value, juce::Colour valueColour);
    void paintMeter (juce::Graphics& g, juce::Rectangle<float> bounds, const juce::String& caption,
                     float level, float db);

    juce::Point<float> projectPoint (float x, float y, float z, juce::Rectangle<float> area) const;
    void setScenePointFromMouse (juce::Point<float> logicalPosition, bool editHeight);
    void setUiScale (float newScale);
    void updateSliderVisibility();
    void applyPreset (int category, int index);
    void addHotspot (juce::Rectangle<float> area, const juce::String& text);
    void updateHover (juce::Point<float> logicalPosition);
    int activeParameter() const;
    float levelToUnit (float rms) const;
    float formatNodeLevel (int source, float outputRms, float measuredPan, float midRms, float sideRms) const;
    juce::Rectangle<float> toPhysical (juce::Rectangle<float> logical) const;

    float logicalWidth() const { return static_cast<float> (getWidth()) / uiScale; }
    float logicalHeight() const { return static_cast<float> (getHeight()) / uiScale; }
    juce::Point<float> toLogical (juce::Point<float> physical) const { return physical / uiScale; }

    juce::Rectangle<float> getHeaderBounds() const;
    juce::Rectangle<float> getControlsPanelBounds() const;
    juce::Rectangle<float> getScenePanelBounds() const;
    juce::Rectangle<float> getSpectrumPanelBounds() const;
    juce::Rectangle<float> getScopePanelBounds() const;
    juce::Rectangle<float> getSpatialPlotBounds() const;
    juce::Rectangle<float> getRoomPillBounds() const;
    juce::Rectangle<float> getScopePlotBounds() const;
    juce::Rectangle<float> getSpectrumPlotBounds() const;
    juce::Rectangle<float> getPositionModuleBounds() const;
    juce::Rectangle<float> getImageModuleBounds() const;
    juce::Rectangle<float> getDynamicsModuleBounds() const;
    juce::Rectangle<float> getKnobBounds (int index) const;
    juce::Rectangle<float> getFormatChipBounds (int index) const;
    juce::Rectangle<float> getSettingsButtonBounds() const;
    juce::Rectangle<float> getPresetsButtonBounds() const;
    juce::Rectangle<float> getHostChipBounds() const;
    juce::Rectangle<float> getInputChipBounds() const;
    juce::Rectangle<float> getStatusPillBounds() const;
    juce::Rectangle<float> getSettingsPanelBounds() const;
    juce::Rectangle<float> getScaleButtonBounds (int index) const;
    juce::Rectangle<float> getPresetsPanelBounds() const;
    juce::Rectangle<float> getPresetCategoryBounds (int index) const;
    juce::Rectangle<float> getPresetCellBounds (int index) const;
    juce::String formatValue (int index, float value) const;
    juce::String formatDb (float rms) const;

    Field3DProcessor& processor;
    std::unique_ptr<LookAndFeel> lookAndFeel;
    juce::Image backgroundCache;

    std::array<juce::Slider, numParameters> sliders;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, numParameters> attachments;
    std::array<std::atomic<float>*, numParameters> rawValues {};
    std::array<juce::RangedAudioParameter*, numParameters> parameterPointers {};
    std::array<juce::String, numParameters> parameterIds { "x", "y", "z", "spread", "center", "pan",
                                                          "width", "room", "ceiling", "saturation", "compress" };
    std::array<juce::String, numParameters> parameterNames { "X POSITION", "Y DEPTH", "Z HEIGHT", "SPREAD",
                                                            "CENTER", "PAN TRIM", "WIDTH", "ROOM SIZE",
                                                            "CEILING", "SATURATION", "COMPRESS" };

    std::vector<Hotspot> hotspots;
    juce::String hoverText;
    juce::Point<float> hoverPosition { 0.0f, 0.0f };

    float uiScale = 1.0f;
    inline static float persistedScale = 1.0f;
    juce::String hostName;
    juce::String busInfo;

    bool draggingScene = false;
    bool draggingRoom = false;
    float roomDragStartY = 0.0f;
    float roomDragStartValue = 0.0f;
    bool showSettings = false;
    bool showPresets = false;
    bool applyingPreset = false;
    int monitorFormat = 0;
    int presetCategory = 5;
    int activePreset = -1;
    int hoveredParameter = -1;
    int lastTouchedParameter = -1;
    float touchedHold = 0.0f;
    float smoothedInput = 0.0f;
    float smoothedOutput = 0.0f;
    float animationTime = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Field3DEditor)
};
