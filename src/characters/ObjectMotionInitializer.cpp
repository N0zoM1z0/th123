#include "ObjectMotionInitializer.hpp"

namespace th123 {

static __forceinline float unsigned_random_as_float(int limit)
{
    return static_cast<float>(
        static_cast<unsigned>(selector_random_roll(limit)));
}

void ObjectMotionInitializerView::initialize_ping_pong_motion()
{
    if (parameters_35c[2] > 0.0f)
        select_sequence(static_cast<short>(static_cast<int>(parameters_35c[2])));

    if (sequence_id_13e == 0) {
        phase_378 = unsigned_random_as_float(360);
        const float scaled_random = static_cast<float>(
            unsigned_random_as_float(10) * static_cast<double>(0.01f));
        rate_37c = static_cast<float>(scaled_random + 2.0);

        ObjectMotionInitializerOwnerView *const owner = owner_364;
        owner_offset_x_36c = static_cast<short>(static_cast<int>(
            motion_004.x_e8 - owner->x_ec));
        owner_offset_y_36e = static_cast<short>(static_cast<int>(
            motion_004.y_ec - owner->y_f0));
    }

    if (sequence_id_13e == 1) {
        motion_004.set_oriented_components(parameters_35c[0], parameters_35c[1]);
        motion_004.velocity_y_f4 = 1.0f;
        const float scale = static_cast<float>(
            unsigned_random_as_float(5) * static_cast<double>(0.01f) +
            static_cast<double>(0.2f));
        alpha_113 = 0;
        scale_x_11c = scale;
        scale_y_120 = scale;
        phase_378 = 0.0f;
    }
}

} // namespace th123
