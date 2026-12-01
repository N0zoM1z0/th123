#include "battle/CommonFighterActionInitialization.hpp"
#include <cmath>

namespace th123 {

extern int g_current_weather_id;

struct TenshiActionEntryView : CommonActionEntryView {
    void initialize_action_entry();
    unsigned char unknown_890[0x9c];
    unsigned char field_92c;
};

typedef char CheckTenshi_92c[offsetof(TenshiActionEntryView, field_92c) == 0x92c ? 1 : -1];

void TenshiActionEntryView::initialize_action_entry()
{
    float payload404[3];
    switch (action_id_13c) {
    case 4:
        velocity_x_f4 = 4.5f;
        return;

    case 5:
        velocity_x_f4 = -4.5f;
        return;

    case 217:
        action_scratch()->reset();
    case 214:
        field_7d6 = 0;
        velocity_x_f4 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0.6f;
        field_108 = 0;
        field_10c = 95.0f;
        field_7dc = 12.0f;
        field_7ec = 0;
        return;

    case 300:
    case 301:
    case 302:
    case 330:
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        field_7f4 = 1;
        return;

    case 303:
    case 322:
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 304:
        field_49a = 0;
        phase_index_194 = 1;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 305:
        velocity_y_f8 = 0;
        field_49a = 0;
        phase_state_190 = 0;
        velocity_x_f4 = 13.5f;
        phase_index_194 = 1;
        acceleration_y_100 = 0;
        return;

    case 306:
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 307:
        phase_state_190 = 0;
        field_7d0 = 0;
        phase_index_194 = 1;
        field_7f4 = 1;
        return;

    case 308:
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 309:
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 310:
        field_7d0 = 0;
        acceleration_y_100 = 0.5f;
        phase_state_190 = 0;
        phase_index_194 = 4;
        return;

    case 320:
        field_49a = 0;
        phase_index_194 = 1;
        phase_state_190 = 0;
        zero_motion();
        return;

    case 321:
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 0;
        return;

    case 400:
        phase_state_190 = 0;
        zero_motion();
        field_7dc = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7e4 = 0;
        field_7f4 = 1;
        return;

    case 401:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        return;

    case 402:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 0;
        return;

    case 404: {
        acceleration_y_100 = 0;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        velocity_y_f8 *= 0.2f;
        payload404[0] = 0;
        payload404[1] = 0;
        payload404[2] = 2;
        spawn_owned_object(848, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, payload404, 3);
        return;
    }

    case 405:
    case 406: {
        float payload[3];
        acceleration_y_100 = 0;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        field_7d0 = 0;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 2;
        spawn_owned_object(848, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, payload, 3);
        return;
    }

    case 408:
        velocity_x_f4 = 13.5f;
        field_49a = 0;
        field_7d0 = 0;
        phase_state_190 = 0;
        velocity_y_f8 = 0;
        phase_index_194 = 4;
        return;

    case 409:
        field_49a = 0;
        acceleration_y_100 = 0.35f;
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 410:
    case 411:
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 412:
        phase_state_190 = 0;
        zero_motion();
        return;

    case 414: {
        float payload[3];
        acceleration_y_100 = 0;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        field_7f4 = 1;
        velocity_y_f8 *= 0.2f;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 2;
        spawn_owned_object(848, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, payload, 3);
        return;
    }

    case 415: {
        float payload[3];
        phase_state_190 = 0;
        acceleration_y_100 = 0;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 2;
        spawn_owned_object(848, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, payload, 3);
        return;
    }

    case 416:
        phase_state_190 = 0;
        acceleration_y_100 = 0;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 418:
        velocity_x_f4 = 12.0f;
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 500:
    case 501:
        field_18c = 0;
        zero_motion();
        field_49a = 0;
        acceleration_y_100 = 0.55f;
        field_7d0 = 0;
        phase_index_194 = 1;
        phase_state_190 = 1;
        return;

    case 502:
    case 503: {
        float payload[3];
        field_18c = 0;
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 1;
        field_49a = 0;
        field_7d0 = 0;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 2;
        spawn_owned_object(848, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, payload, 3);
        return;
    }

    case 505:
    case 506:
        field_18c = 4;
        zero_motion();
        phase_index_194 = 0;
        field_49a = 0;
        field_7d0 = 0;
        phase_state_190 = 1;
        return;

    case 510:
    case 511:
        field_18c = 8;
        zero_motion();
        phase_index_194 = 0;
        field_49a = 0;
        phase_state_190 = 1;
        field_7f4 = 1;
        return;

    case 514:
        field_12c = 0;
        if (field_13e == 0) {
            velocity_y_f8 = 0;
            y_f0 = stage_surface_height_at_x();
            velocity_x_f4 = -10.0f;
            emit_effect(2, x_ec + static_cast<float>(facing_104 * frame_158->offset_x_90), y_f0 - static_cast<float>(frame_158->offset_y_9c), static_cast<unsigned char>(facing_104), 1);
            dispatch_event(1);
        }
        if (field_13e == 1) {
            velocity_y_f8 = 10.0f;
            acceleration_y_100 = 0.5f;
            velocity_x_f4 = -10.0f;
            emit_effect(2, x_ec + static_cast<float>(facing_104 * frame_158->offset_x_90), y_f0 - static_cast<float>(frame_158->offset_y_9c), static_cast<unsigned char>(facing_104), 1);
            dispatch_event(1);
        }
        return;

    case 520:
    case 521:
        field_18c = 1;
        zero_motion();
        field_49a = 0;
        field_7d0 = 0;
        phase_index_194 = 99;
        phase_state_190 = 1;
        return;

    case 522:
    case 523: {
        float payload[3];
        field_18c = 1;
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 1;
        field_49a = 0;
        field_7d0 = 0;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 2;
        spawn_owned_object(848, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, payload, 3);
        return;
    }

    case 525:
    case 526:
    case 527:
        field_18c = 5;
        zero_motion();
        phase_index_194 = 0;
        field_49a = 0;
        field_7d0 = 0;
        phase_state_190 = 1;
        return;

    case 528:
    case 529: {
        float payload[3];
        velocity_x_f4 *= 0.15f;
        field_18c = 5;
        phase_index_194 = 0;
        phase_state_190 = 1;
        field_49a = 0;
        field_7d0 = 0;
        velocity_y_f8 *= 0.15f;
        acceleration_y_100 = 0;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 2;
        spawn_owned_object(848, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, payload, 3);
        return;
    }

    case 530:
    case 531:
        field_18c = 9;
        zero_motion();
        return;

    case 540:
    case 541:
    case 542:
    case 543:
        field_18c = 2;
        phase_state_190 = 1;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 0;
        if (action_id_13c == 542 || action_id_13c == 543) {
            float payload[3];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            spawn_owned_object(848, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, payload, 3);
        }
        return;

    case 545:
    case 546:
    case 547:
    case 548: {
        field_18c = 6;
        phase_state_190 = 1;
        zero_motion();
        field_7f4 = 1;
        if (action_id_13c == 547 || action_id_13c == 548) {
            float payload[3];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            spawn_owned_object(848, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, payload, 3);
        }
        return;
    }

    case 550:
    case 551:
        field_18c = 10;
        phase_state_190 = 0;
        phase_index_194 = 0;
        zero_motion();
        return;

    case 560:
    case 561:
        field_18c = 3;
        phase_state_190 = 0;
        phase_index_194 = 1;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        return;

    case 565:
    case 566:
        field_7d0 = 0;
        field_7d2 = 0;
        field_18c = 7;
        phase_state_190 = 0;
        phase_index_194 = 0;
        zero_motion();
        return;

    case 570:
    case 571:
    case 572:
    case 573:
        field_18c = 11;
        field_92c = 1;
        phase_state_190 = 0;
        phase_index_194 = 1;
        zero_motion();
        return;

    case 599:
        phase_state_190 = 1;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        return;

    case 600:
    case 603:
    case 606:
    case 607:
    case 609:
    case 657:
    case 659:
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        return;

    case 601:
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_49a = 0;
        return;

    case 602:
        zero_motion();
        phase_state_190 = 0;
        phase_index_194 = 1;
        field_49a = 0;
        return;

    case 604:
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        phase_index_194 = 1;
        field_7d2 = (g_current_weather_id != 21) ? 1 : 0;
        return;

    case 605:
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 608:
        zero_motion();
        phase_state_190 = 0;
        phase_index_194 = 1;
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 700:
        return;

    case 720: {
        phase_state_190 = 0;
        phase_index_194 = 1;
        zero_motion();
        field_860 = 25.0f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d6 = 0;
        CommonActionEntryView *peer = other_fighter_170;
        float distance = static_cast<float>((x_ec - peer->x_ec) / 45.0);
        distance = static_cast<float>(std::fabs(distance));
        field_85c = distance;
        field_864 = 0.5555555820465088f;
        return;
    }

    case 730:
        face_opponent_and_flip_horizontal_velocity();
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7dc = 0;
        return;

    case 731:
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        return;

    case 740:
    case 741:
        phase_state_190 = 1;
        zero_motion();
        field_7dc = 0;
        field_7d0 = 0;
        field_7e0 = 0;
        return;

    case 750: {
        float payload[3];
        field_7ec = 0;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        spawn_owned_object(940, static_cast<float>(x_ec + facing_104 * 30), static_cast<float>(y_f0 + 120.0), static_cast<unsigned char>(facing_104), 1, payload, 3);
        return;
    }

    case 780:
        zero_motion();
        return;

    case 788:
        field_7d0 = 0;
        return;

    case 795:
    case 797:
    case 798:
        field_7d0 = 0;
        velocity_x_f4 = 0;
        velocity_y_f8 = -15.0f;
        acceleration_y_100 = 0.5f;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th123
