#include "characters/UtsuhoObjectUpdate.hpp"

namespace th123 {

void UtsuhoObjectUpdateView::set_orbit_position(float radius, float angle, float tilt, float center_x,
                                                float center_y, float scale_x, float scale_y) {
    float x = lookup_orientation_cosine_quantized_abs(angle) * radius * scale_x;
    float y = lookup_orientation_sine_quantized_abs(angle) * radius * scale_y;
    if (tilt != 0.0f) {
        float const tilted_x = static_cast<float>(lookup_orientation_cosine_quantized_abs(tilt) * x -
                                                  lookup_orientation_sine_quantized_abs(tilt) * y);
        float const tilted_y = static_cast<float>(lookup_orientation_cosine_quantized_abs(tilt) * y +
                                                  lookup_orientation_sine_quantized_abs(tilt) * x);
        x = tilted_x;
        y = tilted_y;
    }
    x_ec = facing_104 * x + center_x;
    y_f0 = y + center_y;
}

} // namespace th123
