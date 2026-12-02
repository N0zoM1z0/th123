#include "CollisionPhaseRuntime.hpp"
namespace th123 {
namespace collision_phase {
void PhaseFighter::spend_response_resource(int amount, int recovery)
{
    if (action_13c >= 500 && action_13c <= 599 && repeat_count_4c8 > 0)
        amount >>= repeat_count_4c8 - 1;
    resource_49e -= static_cast<short>(amount);
    if (resource_49e < 0)
        resource_49e = 0;
    if (recovery_4a2 < recovery)
        recovery_4a2 = static_cast<short>(recovery);
}

} // namespace collision_phase
} // namespace th123
