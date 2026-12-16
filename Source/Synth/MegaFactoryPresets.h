#pragma once
#include "FactoryPresetsPart1_BassLead.h"
#include "FactoryPresetsPart2_PadPluckKeys.h"
#include "FactoryPresetsPart3_ArpBrassFX.h"
#include "FactoryPresetsPart4_808_909_Drums.h"

namespace Redtails::Synth {

// =============================================================================
// HyperION16 Mega Factory Preset Expansion (+696 Presets -> 826 Total)
//   Part 1 (130-359): 115 Bass + 115 Lead (230)
//   Part 2 (360-614): 110 Pad + 75 Pluck + 70 Keys (255)
//   Part 3 (615-769): 65 Arp / Seq + 45 Brass + 45 FX / Atmos (155)
//   Part 4 (770-825): 28 TR-808 + 28 TR-909 Individual Drum Patches (56)
//
// Integration in FactoryPresetBank.h (right after appendExpandedFactoryPresets):
//   #include "MegaFactoryPresets.h"
//   ...
//   appendExpandedFactoryPresets(presets);
//   appendMegaFactoryPresets(presets);
// =============================================================================
inline void appendMegaFactoryPresets(std::vector<FactoryPreset>& presets)
{
    presets.reserve(presets.size() + 696);
    appendFactoryPresetsPart1_BassLead(presets);
    appendFactoryPresetsPart2_PadPluckKeys(presets);
    appendFactoryPresetsPart3_ArpBrassFX(presets);
    appendFactoryPresetsPart4_808_909_Drums(presets);
}

} // namespace Redtails::Synth
