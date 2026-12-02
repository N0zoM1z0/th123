#include "ObjectPingPong.hpp"

namespace th123 {

void ObjectPingPongView::update_ping_pong_motion_and_periodic_spawn()
{
    float copied_words[3];

    switch (static_cast<int>(update_mode_13e)) {
    case 1: {
        float value;
        if (ping_pong_direction_36c == 0) {
            if (ping_pong_phase_113 <= 250u) {
                ping_pong_phase_113 += 5;
            } else {
                ping_pong_phase_113 = 0xff;
                ping_pong_direction_36c = 1;
            }
        } else {
            if (ping_pong_phase_113 >= 4u) {
                ping_pong_phase_113 -= 4;
            } else {
                goto expire;
            }
        }

        value = scale_x_11c + static_cast<double>(0.0025f);
        scale_x_11c = value;
        scale_y_120 = value;
        angle_12c += 2.0;
        velocity_x_f4 *= static_cast<double>(0.99f);
        velocity_y_f8 += static_cast<double>(0.01f);
        if (velocity_y_f8 > 2.0f) {
            velocity_y_f8 = 2.0f;
        }
        *parameters_35c += 3.0;
        spawn_phase_378 += static_cast<double>(0.05f);
        x_ec += static_cast<float>(facing_104) * velocity_x_f4;
        y_f0 += velocity_y_f8;
        return;

    expire:
        --lifetime_34c;
        return;
    }
    case 0:
        break;
    default:
        return;
    }

    float time = static_cast<float>(time_counter_144);
    if (time >= parameters_35c[1]) {
        --lifetime_34c;
        return;
    }
    if (time_counter_144 % 2 == 0) {
        copied_words[0] = time * spawn_rate_37c + spawn_phase_378;
        copied_words[1] = 1.0f;
        copied_words[2] = 1.0f;
        spawn_unparented(980, x_ec, y_f0,
            static_cast<unsigned char>(facing_104), spawn_field_358,
            reinterpret_cast<const unsigned *>(copied_words), 3);
    }
}

} // namespace th123
