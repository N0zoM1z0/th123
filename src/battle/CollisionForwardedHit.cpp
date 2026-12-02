#include "CollisionPhaseRuntime.hpp"
#include <windows.h>

namespace th123 {
namespace collision_phase {

namespace {
void add_fighter_health(PhaseFighter *fighter, short amount)
{
    fighter->health_184 = static_cast<short>(max(min(fighter->health_184 + amount, fighter->max_health_186), 1));
}
}
void CollisionPhase::apply_forwarded_quantity_to_pair(
    PhaseObject *candidate, PhaseFighter *fighter,
    int quantity, int scalar_per_thousand,
    short forwarded_counter_delta, signed char use_dynamic_scalar)
{
    if (static_cast<signed char>(fighter->is_in_hitstun()) == 0 && fighter->hold_4c0 == 0)
        reset_hit_exchange_scratch(candidate->owner_16c, fighter);
    int applied_quantity = quantity;
    if (use_dynamic_scalar != 0)
        applied_quantity = static_cast<int>(candidate->calculate_forwarded_quantity() * applied_quantity);
    if (candidate->owner_16c->deferred_resource_factor_554 == 0.0f)
        fighter->adjust_capped_resource(static_cast<short>(applied_quantity / 20));
    candidate->owner_16c->hit_count_4b4 += forwarded_counter_delta;
    candidate->owner_16c->quantity_factor_4b0 =
        (static_cast<float>(scalar_per_thousand) / 1000.0f) * candidate->owner_16c->quantity_factor_4b0;
    candidate->owner_16c->hit_quantity_4b6 += static_cast<short>(applied_quantity);
    short health_credit = 0;
    if (candidate->owner_16c->deferred_health_factor_550 > 0.0f) {
        PhaseFighter *owner = candidate->owner_16c;
        health_credit = static_cast<short>(owner->deferred_health_factor_550 * applied_quantity);
    }
    if (fighter->owner_16c->target_health_factor_558 > 0.0f)
        health_credit = static_cast<short>(candidate->owner_16c->deferred_health_factor_550 * applied_quantity);
    add_fighter_health(candidate->owner_16c, health_credit);
    fighter->health_184 -= static_cast<short>(applied_quantity);
    if (fighter->health_184 <= 0) {
        fighter->health_184 = 0;
        mark_terminal_pending(fighter);
    }
    fighter->accumulated_hit_quantity_188 += static_cast<int>(fighter->statistic_factor_55c * applied_quantity);
}

} // namespace collision_phase
} // namespace th123
