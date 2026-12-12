#pragma once

#include "battle/FighterPhaseRenderState.hpp"
#include "battle/FighterEmbeddedStateRuntime.hpp"
#include <stddef.h>

namespace th123 {

struct FighterPhaseFrameView {
    unsigned char fields_00[0x4c];
    unsigned flags_4c;
};

struct FighterPhaseSubobjectView {
    virtual void slot_00();
    virtual void slot_04();
    virtual void slot_08();
    virtual void slot_0c();
    virtual void slot_10();
    virtual void render_layer(int);
    virtual void render_objects();
};

// Pointer-only common fighter view, verified at each used native offset.
struct FighterPhaseObjectView {
#define SLOT(n) virtual void slot_##n();
    SLOT(00) SLOT(04)
    virtual int set_action(int action);
    SLOT(0c) SLOT(10) SLOT(14) SLOT(18) SLOT(1c)
    SLOT(20) SLOT(24) SLOT(28) SLOT(2c) SLOT(30) SLOT(34) SLOT(38) SLOT(3c)
    SLOT(40) SLOT(44) SLOT(48) SLOT(4c) SLOT(50)
#undef SLOT
    unsigned char fields_004[0xe8];
    float x_ec, y_f0, velocity_x_f4, velocity_y_f8;
    unsigned char fields_fc[8];
    signed char facing_104;
    unsigned char fields_105[0x37];
    short action_13c;
    unsigned char fields_13e[0x1a];
    FighterPhaseFrameView *frame_158;
    unsigned char fields_15c[0x14];
    FighterPhaseObjectView *other_170;
    unsigned char fields_174[0x10];
    short health_184, max_health_186;
    unsigned char fields_188[0xe];
    unsigned short freeze_196;
    unsigned char fields_198[0x1b4];
    int character_34c;
    signed char player_350;
    unsigned char fields_351[0x9b];
    FighterEmbeddedState3d0Runtime effect_3ec;
    short snapshot_health_498;
    unsigned char fields_49a[4];
    short resource_49e, resource_capacity_4a0, recharge_delay_4a2, capacity_progress_4a4;
    short pending_freeze_4a6, freeze_4a8, timer_4aa;
    unsigned char fields_4ac[0xe];
    short recovery_window_4ba;
    short timer_4bc, limit_4be, hold_4c0;
    unsigned char fields_4c2[2];
    unsigned char surface_gate_4c4;
    unsigned char fields_4c5[0x57];
    short timer_51c,timer_51e,timer_520,timer_522,timer_524,timer_526;
    unsigned char fields_528[4];
    int weather_52c;
    unsigned char fields_530[0x30];
    short resource_tier_560;
    unsigned char fields_562[2];
    float motion_scale_564,motion_scale_568;
    unsigned char fields_56c[5];
    unsigned char clamp_x_571,clamp_y_572;
    unsigned char fields_573[0x71];
    short charge_5e4;
    signed char level_5e6;
    unsigned char fields_5e7[0x105];
    int timer_6ec;
    unsigned char fields_6f0[8];
    FighterPhaseSubobjectView *owned_6f8;
    unsigned char fields_6fc[0x14];
    int timer_710;
    FighterPhaseRenderState trail_714;
    unsigned char fields_after_trail[0x740-0x714-sizeof(FighterPhaseRenderState)];
    short timer_740;
    unsigned char fields_742[2];
    float overlap_744;
    unsigned char fields_748[4];
    float peer_component_74c;
    void *input_link_750;
    int horizontal_754,vertical_758;
    int buttons_75c[6];
    unsigned char fields_774[0x38];
    signed char input_timer_7ac;
    unsigned char fields_7ad[0x1f];
    signed char mode_7cc;

    void update_common_character();
    void integrate_position();
    void process_transient_status();
    void decrement_timers();
    void update_recovery_window();
    void update_resources();
};

#define PHASE_OFFSET(field, offset) typedef char PhaseOffset_##field[offsetof(FighterPhaseObjectView, field)==offset?1:-1]
PHASE_OFFSET(x_ec,0xec);
PHASE_OFFSET(facing_104,0x104);
PHASE_OFFSET(frame_158,0x158);
PHASE_OFFSET(other_170,0x170);
PHASE_OFFSET(freeze_196,0x196);
PHASE_OFFSET(character_34c,0x34c);
PHASE_OFFSET(effect_3ec,0x3ec);
PHASE_OFFSET(snapshot_health_498,0x498);
PHASE_OFFSET(resource_49e,0x49e);
PHASE_OFFSET(recovery_window_4ba,0x4ba);
PHASE_OFFSET(resource_tier_560,0x560);
PHASE_OFFSET(input_link_750,0x750);
PHASE_OFFSET(pending_freeze_4a6,0x4a6);
PHASE_OFFSET(timer_4bc,0x4bc);
PHASE_OFFSET(surface_gate_4c4,0x4c4);
PHASE_OFFSET(timer_51c,0x51c);
PHASE_OFFSET(weather_52c,0x52c);
PHASE_OFFSET(motion_scale_564,0x564);
PHASE_OFFSET(clamp_x_571,0x571);
PHASE_OFFSET(charge_5e4,0x5e4);
PHASE_OFFSET(timer_6ec,0x6ec);
PHASE_OFFSET(owned_6f8,0x6f8);
PHASE_OFFSET(trail_714,0x714);
PHASE_OFFSET(timer_740,0x740);
PHASE_OFFSET(peer_component_74c,0x74c);
PHASE_OFFSET(input_timer_7ac,0x7ac);
PHASE_OFFSET(mode_7cc,0x7cc);
#undef PHASE_OFFSET

} // namespace th123
