#include "CollisionPhaseRuntime.hpp"

namespace th123 {
namespace collision_phase {

void PhaseFighter::adjust_capped_resource(short amount)
{
    if (control_state_7cc != 2 && resource_level_5e6 < resource_limit_5e7) {
        capped_resource_5e4 = static_cast<short>(
            __min(capped_resource_5e4 + amount, 500));
    }
}

void PhaseFighter::refresh_scalar_modifiers()
{
    // Walk the adjacent output/baseline tables through the receiver's byte
    // representation, keeping all accesses within the complete receiver view.
    unsigned char *out = reinterpret_cast<unsigned char *>(this) +
        offsetof(PhaseFighter, scalar_modifier_table_6a4);
    if (scalar_override_56e != 0) {
        for (int i = 0; i < 32; ++i, ++out)
            *out = static_cast<signed char>(out[32]) < 0 ? 0 : 4;
    } else {
        for (int i = 0; i < 32; ++i, ++out) {
            const unsigned int baseline = out[32];
            *out = static_cast<signed char>(baseline) < 0 ? 0 : baseline;
        }
    }
}

} // namespace collision_phase
} // namespace th123
