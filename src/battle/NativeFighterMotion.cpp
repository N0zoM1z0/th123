#include "NativeFighterPhaseObject.hpp"
#include "Collision.hpp"

namespace th123 {

void FighterPhaseObjectView::integrate_position()
{
    Fighter *fighter = reinterpret_cast<Fighter *>(this);
    if (freeze_196 != 0 || other_170->freeze_4a8 != 0)
        return;
    if (clamp_x_571) {
        const float delta = (overlap_744 + velocity_x_f4 + other_170->peer_component_74c) * facing_104 * motion_scale_564;
        signed char edge = fighter->classify_fighter_x_boundary();
        if (0.0 <= delta * static_cast<float>(edge) &&
            static_cast<unsigned char>(fighter->test_proposed_x_against_stage_height(delta)) == 0)
            x_ec += delta;
        if (x_ec < 40.0f)
            x_ec = 40.0f;
        if (x_ec > 1240.0f)
            x_ec = 1240.0f;
    } else {
        x_ec += (other_170->peer_component_74c + velocity_x_f4) * facing_104 * motion_scale_564;
    }
    y_f0 += motion_scale_568 * velocity_y_f8;
    if (clamp_y_572 && (static_cast<unsigned char>(is_y_at_or_below_stage_surface(fighter)) & static_cast<unsigned char>(surface_gate_4c4 == 0)))
        y_f0 = stage_surface_height_at_x(fighter);
}

} // namespace th123
