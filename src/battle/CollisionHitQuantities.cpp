#include "CollisionPhaseRuntime.hpp"
#include "battle/PatResourceContracts.hpp"

namespace th123 {
namespace collision_phase {

int PhaseObject::calculate_descriptor_scaled_quantity_1c()
{
    return static_cast<int>(calculate_base_hit_quantity() * reinterpret_cast<PatRecord88 *>(prepared_frame_1c0)->quantity_1c);
}

int PhaseObject::calculate_descriptor_scaled_quantity_20()
{
    return static_cast<int>(calculate_base_hit_quantity() * reinterpret_cast<PatRecord88 *>(prepared_frame_1c0)->quantity_20);
}

} // namespace collision_phase
} // namespace th123
