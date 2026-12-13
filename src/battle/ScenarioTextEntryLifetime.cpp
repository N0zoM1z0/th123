#include "ScenarioData.hpp"
#include "ScenarioNativeLifetime.hpp"
#include "battle/NativeFighterSlotContext.hpp"
#include "battle/FighterPhaseContext.hpp"
#include <utility>

namespace th123 {

ScenarioTextEntryDC::ScenarioTextEntryDC()
{
    value_0cc = 30;
    value_0c0 = 400;
    value_0c4 = 0;
    value_0c8 = 0;
    flag_0d9 = 0;
    flag_0d6 = 0;
    flag_0d7 = 0;
    flag_0d8 = 0;
    resource_handle_000 = 0;
}

int __cdecl resolve_scenario_event_name(std::string value);

void ScenarioNativeLifetime::install_character(
    std::string name, std::string text, int slot, int x, int y,
    unsigned char red, unsigned char green, unsigned char blue)
{
    ScenarioNativeLifetime &s = *this;
    const signed char side = static_cast<signed char>(slot);
    ScenarioTextEntryDC entry;
    entry.text_098 = text;
    entry.flag_0d4 = side;
    if (side > 0) {
        entry.sprite_004.scale_x_88 = -1.0f;
        entry.sprite_004.scale_y_8c = 1.0f;
        entry.flag_0d5 = -1;
        entry.value_0b8 = 640 - x;
    } else {
        entry.value_0b8 = x;
        entry.flag_0d5 = 1;
    }
    entry.value_0bc = 480 + y;
    entry.flag_0b5 = red;
    entry.flag_0b6 = green;
    entry.flag_0b7 = blue;
    // The checked map converts the mutable key pair to its value_type.
    s.text_entries_33c.insert(std::pair<std::string, ScenarioTextEntryDC>(name, entry));
    TextFontConfig128 *config = &s.config_1fc;
    config->colors_100[0] = 0xff;
    config->colors_100[2] = 0xff;
    config->colors_100[4] = 0xff;
    config->colors_100[1] = entry.flag_0b5;
    config->colors_100[3] = entry.flag_0b6;
    config->colors_100[5] = entry.flag_0b7;
    s.font_068.configure(config);
    if (slot >= 3) {
        s.pending_858.character_key_00 = resolve_scenario_event_name(text);
        s.pending_858.fighter_option_05 = 0;
        s.pending_858.unknown_07 = 0;
        s.pending_858.fighter_option_04 = static_cast<unsigned char>(slot);
        s.pending_858.transition_link_1c = 0;
        reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)
            ->initialize_slot(3, reinterpret_cast<MatchSetup::Side *>(&s.pending_858), true);
    }
}

} // namespace th123
