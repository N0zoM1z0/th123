#pragma once
#include <stddef.h>

namespace th123 {

class FighterObjectQueryView {
public:
    int is_in_hitstun();
    int is_idle_or_moving();
    int is_in_recovery_action();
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

} // namespace th123
