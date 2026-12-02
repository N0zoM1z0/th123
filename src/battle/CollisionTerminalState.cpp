#include "CollisionPhaseRuntime.hpp"
#include "battle/GameMode.hpp"

namespace th123 {
namespace collision_phase {

void CollisionPhase::mark_terminal_pending(PhaseFighter *fighter)
{
    if (get_game_mode() != GAME_MODE_PRACTICE)
        fighter->state_574 = 1;
}

} // namespace collision_phase
} // namespace th123
