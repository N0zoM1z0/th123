#include "CollisionPhaseRuntime.hpp"

namespace th123 {
extern short g_info_mode_value_6fa88c;
namespace collision_phase {

void PhaseFighter::apply_guard_crush_damage(short amount)
{
    if (control_state_7cc != 2) {
        const short before = capped_resource_5e4;
        if (before < amount) {
            if (resource_level_5e6 > 0) {
                capped_resource_5e4 = static_cast<short>(before - amount + 500);
                if (weather_52c == 7)
                    g_info_mode_value_6fa88c = static_cast<short>(
                        (g_info_mode_value_6fa88c * 3) / 4);
                emit_resource_effect(160, x_ec, y_f0 + 100.0, facing_104, 1);
                advance_resource_sequence();
                return;
            }
            capped_resource_5e4 = 0;
            return;
        }
        capped_resource_5e4 = static_cast<short>(before - amount);
    }
}

} // namespace collision_phase
} // namespace th123
