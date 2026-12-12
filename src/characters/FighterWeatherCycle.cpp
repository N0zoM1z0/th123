#include "battle/CommonFighterActionInitialization.hpp"
#include "characters/FighterInputPolicy.hpp"
#include "battle/CollisionPhaseRuntime.hpp"
#include "battle/EventSubobject130.hpp"

namespace th123 {
extern short g_info_mode_value_6fa88c;
extern int g_current_weather_id;
extern int g_secondary_event_effect_id;
void FighterInputPolicyView::update_skill_state()
{
    collision_phase::PhaseFighter *fighter = reinterpret_cast<collision_phase::PhaseFighter *>(this);
    const double scale = 0.9f;
    if (fighter->weather_52c == 3)
        g_info_mode_value_6fa88c = static_cast<short>(g_info_mode_value_6fa88c * scale);
    if (fighter->weather_52c == 4)
        g_info_mode_value_6fa88c = static_cast<short>(g_info_mode_value_6fa88c * scale);
    if (fighter->weather_52c == 9)
        g_info_mode_value_6fa88c = static_cast<short>(g_info_mode_value_6fa88c * scale);
}

void CommonActionEntryView::call_483db0()
{
    if (g_current_weather_id != 21)
        return;
    switch (g_secondary_event_effect_id) {
    case 0: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(1); break;
    case 1: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(2); break;
    case 2: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(3); break;
    case 3: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(4); break;
    case 4: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(5); break;
    case 5: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(6); break;
    case 6: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(7); break;
    case 7: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(8); break;
    case 8: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(9); break;
    case 9: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(10); break;
    case 10: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(11); break;
    case 11: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(12); break;
    case 12: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(13); break;
    case 13: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(14); break;
    case 14: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(15); break;
    case 15: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(16); break;
    case 16: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(17); break;
    case 17: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(18); break;
    case 18: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(19); break;
    case 19: reinterpret_cast<EventSubobject130 *>(unknown_130)->trigger_secondary_event_effect(0); break;
    }
}
}
