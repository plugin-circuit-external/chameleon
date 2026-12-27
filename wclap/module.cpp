/*
    Chameleon as module.wasm: the original's processor, wrapped by the kit's plugin.cpp. CHAMELEON_HEADLESS leaves out the editor, which
    is ui.wasm (editor.cpp).
*/

#include "PluginProcessor.h"
#include "sync.h"

#include <wclap_juce/plugin.h>

#include <clap/plugin-features.h>

namespace
{
/** Runs on the main thread, while the audio thread may be processing. */
struct Page final : wclap_juce::PageExtension
{
    void receive (juce::AudioProcessor& p, std::uint8_t type, const void* payload, std::size_t size) override
    {
        const auto* bytes = static_cast<const std::uint8_t*> (payload);
        if (type != chameleon_sync::kTone || size != 1 || bytes[0] > 2)
            return;

        auto& processor = static_cast<ChameleonAudioProcessor&> (p);
        processor.current_model_index = bytes[0];
        processor.setMode();
        pageEditedState = true;
    }
};
} // namespace

std::unique_ptr<wclap_juce::PageExtension> wclap_juce::createPageExtension() { return std::make_unique<Page>(); }

const wclap_juce::PluginInfo& wclap_juce::getPluginInfo()
{
    static const char* const features[] = { CLAP_PLUGIN_FEATURE_AUDIO_EFFECT, CLAP_PLUGIN_FEATURE_DISTORTION, CLAP_PLUGIN_FEATURE_STEREO,
                                            nullptr };

    static const PluginInfo info {
        "com.GuitarML.Chameleon", // the original's bundle identifier
        "Chameleon",
        "GuitarML",
        "https://github.com/GuitarML/Chameleon",
        JucePlugin_VersionString,
        "Guitar amplifier with three sounds, played by a neural network",
        features,
        "/ui/index.html",
        774,
        293
    };

    return info;
}
