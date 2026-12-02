#include "CharacterObjectSteering.hpp"

#include <math.h>

namespace th123 {

void CharacterObjectSteeringView::turn_heading_toward_related(
    float heading_bias, float max_step, float y_offset)
{
    y_offset = static_cast<float>(-static_cast<double>(atan2_degrees(
        target_170->y_f0 + y_offset - y_f0,
        (target_170->x_ec - x_ec) * static_cast<float>(facing_104))));
    double const desired_heading = y_offset + heading_bias;
    float delta = static_cast<float>(desired_heading - *heading_35c);
    delta = static_cast<float>(static_cast<int>(delta) % 360);

    if (delta > 180.0f) {
        delta -= 360.0;
    }
    if (delta < -180.0f) {
        delta += 360.0;
    }

    float const absolute_delta = static_cast<float>(fabs(delta));
    if (absolute_delta <= max_step) {
        *heading_35c = desired_heading;
    } else if (delta < 0.0f) {
        *heading_35c -= max_step;
    } else if (delta > 0.0f) {
        *heading_35c += max_step;
    }
}

} // namespace th123
