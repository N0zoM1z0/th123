#include "battle/CommonFighterActionInitialization.hpp"
#include "battle/CollisionPhaseRuntime.hpp"

namespace th123 {
extern short g_info_mode_value_6fa88c;
void CommonActionEntryView::call_483d60()
{
    collision_phase::PhaseFighter *fighter = reinterpret_cast<collision_phase::PhaseFighter *>(this);
    if (fighter->weather_52c == 11)
        g_info_mode_value_6fa88c = 1;
    if (fighter->weather_52c == 2)
        g_info_mode_value_6fa88c = 1;
    if (fighter->weather_52c == 1)
        g_info_mode_value_6fa88c = static_cast<short>(g_info_mode_value_6fa88c * 0.75);
}
}
