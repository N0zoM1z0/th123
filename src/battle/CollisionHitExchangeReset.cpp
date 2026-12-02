#include "CollisionPhaseRuntime.hpp"
#include "battle/Collision.hpp"

namespace th123 {
namespace collision_phase {

void CollisionPhase::reset_hit_exchange_scratch(PhaseFighter *owner, PhaseFighter *fighter)
{
    fighter->snapshot_health_498 = fighter->health_184;
    fighter->limit_4be = 0;
    owner->hit_count_4b4 = 0;
    owner->quantity_factor_4b0 = 1.0f;
    owner->hit_quantity_4b6 = 0;
    owner->published_limit_4b8 = 0;
    owner->flags_4ad = 0;
    g_info_manager->indexed_entries_16c[owner->player_350].reset_info_manager_indexed_entry();
}

} // namespace collision_phase
} // namespace th123
