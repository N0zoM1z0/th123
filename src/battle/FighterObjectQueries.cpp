#include <stddef.h>

namespace th123 {

struct Fighter;
int __fastcall is_y_at_or_below_stage_surface(Fighter *fighter);

class FighterObjectQueryView {
public:
    int is_in_hitstun();
    int is_in_action_range_95_99();
    int is_grounded_input();

    unsigned char unknown_000[0x13c];
    short action_id_13c;
    unsigned char unknown_13e[0x4c4 - 0x13e];
    unsigned char surface_gate_4c4;
};

typedef char FighterObjectQuery_action_offset[
    offsetof(FighterObjectQueryView, action_id_13c) == 0x13c ? 1 : -1];
typedef char FighterObjectQuery_surface_gate_offset[
    offsetof(FighterObjectQueryView, surface_gate_4c4) == 0x4c4 ? 1 : -1];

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
