// What the editor (ui.wasm) tells the plugin (module.wasm) beside parameters and states, as frames of the kit's protocol.
#pragma once

#include <wclap_juce/protocol.h>

namespace chameleon_sync
{
enum Type : std::uint8_t
{
    kTone = juce::webclap::protocol::firstPluginType // page to module: 1 byte, the tone, 0 red, 1 gold or 2 green
};
} // namespace chameleon_sync
