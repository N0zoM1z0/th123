#include "CollisionPhaseRuntime.hpp"
#include "battle/PatResourceContracts.hpp"

namespace th123 {
namespace collision_phase {

bool __fastcall update_fighter_facing_from_other_x(PhaseFighter *fighter);

bool CollisionPhase::try_outcome_path_a(PhaseObject *candidate, PhaseFighter *fighter)
{
    PatRecord88 *frame = reinterpret_cast<PatRecord88 *>(candidate->prepared_frame_1c0);
    if (static_cast<signed char>(fighter->is_in_hitstun()) == 0 && fighter->hold_4c0 == 0)
        reset_hit_exchange_scratch(candidate->owner_16c, fighter);
    if (fighter->state_575 == 0) {
        const unsigned short quantity = static_cast<unsigned short>(candidate->calculate_descriptor_scaled_quantity_20());
        fighter->health_184 -= quantity;
        if (fighter->health_184 < 1)
            fighter->health_184 = 1;
        if (candidate->owner_16c->deferred_health_factor_550 > 0.0f)
            deferred_74[candidate->owner_16c->player_350] += static_cast<short>(static_cast<short>(quantity) * candidate->owner_16c->deferred_health_factor_550);
        if (fighter->owner_16c->target_health_factor_558 > 0.0f)
            deferred_74[candidate->owner_16c->player_350] -= static_cast<short>(fighter->owner_16c->target_health_factor_558 * static_cast<short>(quantity));
    }
    if (frame->amount_22 != 0) {
        const short before = fighter->resource_49e;
        if ((candidate->prepared_frame_1c0->flags_50 & 0x400000) != 0) {
            if (fighter->select_outcome_path_from_frame_flags(candidate->prepared_frame_1c0->flags_50) == 5) {
                fighter->resource_49e -= frame->amount_22;
                if (candidate->prepared_frame_1c0->action_offset_48 == 0)
                    fighter->recovery_4a2 = 60;
                if (candidate->prepared_frame_1c0->action_offset_48 == 1)
                    fighter->recovery_4a2 = 60;
                if (candidate->prepared_frame_1c0->action_offset_48 >= 2)
                    fighter->recovery_4a2 = 75;
            } else {
                fighter->resource_49e -= frame->amount_22;
                if (candidate->prepared_frame_1c0->action_offset_48 == 0)
                    fighter->recovery_4a2 = 60;
                if (candidate->prepared_frame_1c0->action_offset_48 == 1)
                    fighter->recovery_4a2 = 60;
                if (candidate->prepared_frame_1c0->action_offset_48 >= 2)
                    fighter->recovery_4a2 = 60;
            }
        } else if (fighter->select_outcome_path_from_frame_flags(candidate->prepared_frame_1c0->flags_50) == 5) {
            fighter->resource_49e -= reinterpret_cast<PatRecord88 *>(candidate->prepared_frame_1c0)->amount_22 / 2;
            if (candidate->prepared_frame_1c0->action_offset_48 == 0)
                fighter->recovery_4a2 = 60;
            if (candidate->prepared_frame_1c0->action_offset_48 == 1)
                fighter->recovery_4a2 = 75;
            if (candidate->prepared_frame_1c0->action_offset_48 >= 2)
                fighter->recovery_4a2 = 90;
        }
        if (fighter->resource_49e <= 0 && fighter->resource_49e < before) {
            apply_terminal_outcome(candidate, fighter);
            return true;
        }
    }
    candidate->result_190 = 2;
    candidate->result_194 = static_cast<signed char>(candidate->snapshot_result_slot_1bc - 1);
    candidate->counter_196 = frame->result_2e;
    fighter->counter_196 = frame->result_30;
    fighter->response_1a4 = frame->response_3c;
    fighter->response_1a8 = frame->response_40;
    fighter->outcome_gate_49d = 1;
    const short adjusted_amount = static_cast<short>(static_cast<short>(frame->amount_34) * candidate->owner_16c->resource_factor_54c);
    candidate->owner_16c->adjust_capped_resource(adjusted_amount);
    if (candidate->owner_16c->deferred_resource_factor_554 > 0.0f)
        deferred_7c[fighter->player_350] -= static_cast<short>((static_cast<short>(adjusted_amount) / 2) * candidate->owner_16c->deferred_resource_factor_554);
    update_fighter_facing_from_other_x(fighter);
    dispatch_indexed_event(20);
    emit_effect_at_collision_center(50, fighter->facing_104);
    reset_collision_extents();
    return false;
}

} // namespace collision_phase
} // namespace th123
