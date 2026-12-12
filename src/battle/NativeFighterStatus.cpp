#include "NativeFighterPhaseObject.hpp"
#include "FighterObjectQueries.hpp"
#include "CollisionPhaseRuntime.hpp"
#include "FighterCardRuntime.hpp"
#include "CommonFighterActionInitialization.hpp"
#include "characters/FighterInputPolicy.hpp"

namespace th123 {
extern int g_current_weather_id;

void FighterPhaseObjectView::process_transient_status()
{
    if (freeze_4a8)
        --freeze_4a8;
    if (pending_freeze_4a6) {
        freeze_4a8 = pending_freeze_4a6;
        pending_freeze_4a6 = 0;
    }
    peer_component_74c = 0.0f;
    motion_scale_564 = 1.0f;
    motion_scale_568 = 1.0f;
    if (health_184 < 0)
        health_184 = 0;
    if (snapshot_health_498 < 0)
        snapshot_health_498 = 0;
    if (health_184 > max_health_186)
        health_184 = max_health_186;
    if (!static_cast<unsigned char>(reinterpret_cast<FighterObjectQueryView *>(this)->is_in_hitstun()))
        snapshot_health_498 = health_184;
    effect_3ec.step_4652f0();
    if (timer_710 > 0)
        --timer_710;
    if (timer_526)
        weather_52c = 21;
    else
        weather_52c = g_current_weather_id;
    reinterpret_cast<collision_phase::PhaseFighter *>(this)->refresh_scalar_modifiers();
}

void FighterPhaseObjectView::decrement_timers()
{
    if (other_170->freeze_4a8)
        return;
    if (freeze_196) {
        --freeze_196;
        return;
    }
    if (timer_740 > 0) --timer_740;
    if (timer_4bc) --timer_4bc;
    if (limit_4be) {
        if ((action_13c >= 197 && action_13c <= 199) ||
            (!hold_4c0 && !static_cast<unsigned char>(reinterpret_cast<FighterObjectQueryView *>(this)->is_in_hitstun()))) {
            limit_4be = 0;
            hold_4c0 = 0;
        }
    }
    if (hold_4c0) {
        if (static_cast<unsigned char>(reinterpret_cast<FighterObjectQueryView *>(this)->is_in_hitstun()))
            hold_4c0 = 0;
        else
            --hold_4c0;
    }
    if (timer_51c) --timer_51c;
    if (timer_51e) --timer_51e;
    if (frame_158->flags_4c & 0x800)
        timer_51e = 10;
    if (timer_520) --timer_520;
    if (timer_4aa) --timer_4aa;
    if (timer_522) --timer_522;
    if (timer_6ec > 0) --timer_6ec;
    if (timer_524 > 0) --timer_524;
    if (timer_526 > 0) --timer_526;
    if (charge_5e4 >= 500 && level_5e6 < 5 && mode_7cc != 2) {
        reinterpret_cast<FighterCardRuntimeView *>(this)->draw_card();
        reinterpret_cast<CommonActionEntryView *>(this)->dispatch_event(36);
        charge_5e4 = 0;
    } else if (level_5e6 >= 5) {
        charge_5e4 = 0;
    }
    update_resources();
}

void FighterPhaseObjectView::update_common_character()
{
    if (freeze_196 != 0 || other_170->freeze_4a8 != 0)
        return;
    if (static_cast<unsigned char>(reinterpret_cast<FighterObjectQueryView *>(this)->is_idle_or_moving())) {
        slot_48();
        if (hold_4c0 == 0)
            limit_4be = 0;
    }
    if (action_13c >= 50 && action_13c < 150 && y_f0 > 0.0f)
        update_recovery_window();
    if (action_13c < 300 && input_timer_7ac <= 6)
        reinterpret_cast<FighterInputPolicyView *>(this)->reset_input_snapshot();
    slot_50();
}

} // namespace th123
