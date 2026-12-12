#include "FighterObjectQueries.hpp"

namespace th123 {

struct Fighter;
int __fastcall is_y_at_or_below_stage_surface(Fighter *fighter);

int FighterObjectQueryView::is_idle_or_moving()
{
    return action_id_13c < 50;
}

int FighterObjectQueryView::is_in_recovery_action()
{
    return action_id_13c >= 150 && action_id_13c < 168;
}

int FighterObjectQueryView::is_in_hitstun()
{
    return action_id_13c >= 50 && action_id_13c < 150;
}

int FighterObjectQueryView::is_in_action_range_95_99()
{
    return action_id_13c >= 95 && action_id_13c <= 99;
}

int FighterObjectQueryView::is_grounded_input()
{
    const int at_surface = is_y_at_or_below_stage_surface(
        reinterpret_cast<Fighter *>(this));
    return at_surface & (surface_gate_4c4 == 0);
}

} // namespace th123
