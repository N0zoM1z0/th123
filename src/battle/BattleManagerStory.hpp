#pragma once

#include "Collision.hpp"

#include <stddef.h>

namespace th123 {

struct StoryInfoPhaseCounterView {
    unsigned char reserved_000[0x494];
    int counter_494;
};

// Current RTTI identifies the vtable at 0x006C1374 as CBattleManagerStory.
// Only the target-backed prefix used by the recovered Story phase virtuals is
// exposed here; the remaining derived extent stays deliberately unnamed.
struct CBattleManagerStory {
    virtual void slot_00();
    virtual void slot_04(MatchSetup *setup);
    virtual void slot_08();
    virtual int slot_0c();
    virtual int run_scenario_gate_471590();
    virtual int run_countdown_pipeline_4715d0();
    virtual int slot_18();
    virtual int run_threshold_pipeline_471670();
    virtual int run_180_300_pipeline_471740();
    virtual int run_story_pipeline_4717e0();
    virtual int slot_28();
    virtual void slot_2c(Fighter *fighter);
    virtual void slot_30();
    virtual void transition_slot_34(int phase);
    virtual void render();
    virtual void reset_info_mode_and_present_471580();
    virtual void pre_reset_slot_40();

    unsigned frame_counter_04;
    int pending_08;
    Fighter *fighter_0c;
    Fighter *fighter_10;
    unsigned char reserved_14[0x74];
    int phase_88;
    StoryInfoPhaseCounterView *info_8c;
    signed char mode_90;
    unsigned char outcome_latched_91;
    int outcome_band_94, tally_second_98, tally_third_9c;
    int continue_count_a0;
    unsigned char continue_active_a4;

    // Caller-backed member views of independently recovered target bodies.
    void reset_fighter_fields_6b4_728_view();
    void reset_fighter_fields_6bc_728_view();
    void prepare_match_roster_470060();
    int run_interlude_pipeline();
    void run_global_action_owned_phase_view();
    void run_attack_projectile_collision_phase();
    void resolve_fighter_body_collision();
    void run_global_position_status_timer_phase_view();
    void run_post_update_callbacks_view();
    void update_presentation_46b160_view();
};

typedef char CBattleManagerStory_fighter_offset_must_be_0x0c[
    offsetof(CBattleManagerStory, fighter_0c) == 0x0c ? 1 : -1];
typedef char CBattleManagerStory_phase_offset_must_be_0x88[
    offsetof(CBattleManagerStory, phase_88) == 0x88 ? 1 : -1];
typedef char CBattleManagerStory_info_offset_must_be_0x8c[
    offsetof(CBattleManagerStory, info_8c) == 0x8c ? 1 : -1];
typedef char CBattleManagerStory_mode_offset_must_be_0x90[
    offsetof(CBattleManagerStory, mode_90) == 0x90 ? 1 : -1];

} // namespace th123
