#include "CollisionPhaseRuntime.hpp"
#include "battle/PatResourceContracts.hpp"

namespace th123 {
namespace collision_phase {

bool __fastcall update_fighter_facing_from_other_x(PhaseFighter *fighter);

void CollisionPhase::apply_terminal_outcome(PhaseObject *candidate, PhaseFighter *fighter)
{
    PatRecord88 *frame = reinterpret_cast<PatRecord88 *>(candidate->prepared_frame_1c0);
    if (candidate->source_168->terminal_gate_56d == 0)
        fighter->consume_resource_steps(1);
    reset_hit_exchange_scratch(candidate->owner_16c, fighter);
    candidate->result_190 = 2;
    candidate->result_194 = static_cast<signed char>(candidate->snapshot_result_slot_1bc - 1);
    candidate->counter_196 = frame->result_2e;
    candidate->owner_16c->flags_4ad |= 4;
    fighter->counter_196 = frame->result_30;
    fighter->response_1a4 = frame->response_3c;
    fighter->response_1a8 = frame->response_40;
    fighter->window_4ba = 0x4000;
    candidate->owner_16c->adjust_capped_resource(frame->amount_34);
    if (candidate->owner_16c->deferred_resource_factor_554 > 0.0f)
        deferred_7c[fighter->player_350] -= static_cast<short>((static_cast<short>(frame->amount_34) / 2) * candidate->owner_16c->deferred_resource_factor_554);
    update_fighter_facing_from_other_x(fighter);
    dispatch_indexed_event(20);
    emit_effect_at_collision_center(53, fighter->facing_104);
    reset_collision_extents();
}

} // namespace collision_phase
} // namespace th123
