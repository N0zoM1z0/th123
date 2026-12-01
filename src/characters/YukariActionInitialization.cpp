#include "battle/CommonFighterActionInitialization.hpp"

namespace th123 {

struct YukariActionEntryView : CommonActionEntryView {
    void initialize_action_entry();
    short field_890;
};

typedef char CheckYukari_890[offsetof(YukariActionEntryView, field_890) == 0x890 ? 1 : -1];

void YukariActionEntryView::initialize_action_entry()
{
    switch (action_id_13c) {
    case 4:
        velocity_x_f4 = 4.5f;
        return;

    case 5:
        velocity_x_f4 = -4.5f;
        return;

    case 70:
        field_7d0 = 0;
        velocity_x_f4 = -field_1a4;
        velocity_y_f8 = field_1a8;
        acceleration_y_100 = 0.8f;
        if (velocity_x_f4 > 0.0f) {
            field_7d0 = 1;
        }
        if (velocity_x_f4 < 0.0f) {
            field_7d0 = -1;
        }
        field_12c = 0;
        return;

    case 71:
        velocity_x_f4 = -field_1a4;
        velocity_y_f8 = field_1a8;
        acceleration_y_100 = 0.5f;
        field_7d0 = 7;
        field_12c = 0;
        return;

    case 72:
        velocity_x_f4 = -field_1a4;
        velocity_y_f8 = field_1a8;
        acceleration_y_100 = 1.3f;
        field_12c = 0;
        return;

    case 73:
    case 88:
        velocity_x_f4 = -field_1a4;
        velocity_y_f8 = field_1a8;
        acceleration_y_100 = 0.8f;
        field_7d0 = 7;
        field_12c = 0;
        return;

    case 74:
    case 75:
        velocity_x_f4 = -field_1a4;
        velocity_y_f8 = field_1a8;
        acceleration_y_100 = 0.8f;
        field_12c = 0;
        return;

    case 76:
        call_483db0();
        for (int i = 0; i < 5; ++i) {
            emit_effect(201, x_ec, static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1);
        }
        ++field_7d0;
        field_196 = 5;
        field_88c = 0;
        field_88e = 85;
        emit_effect(38, static_cast<float>(x_ec - facing_104 * 50), static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1);
        emit_effect(59, static_cast<float>(x_ec - facing_104 * 50), static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1);
        field_108 = field_88c;
        field_10c = field_88e;
        velocity_x_f4 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0;
        publish_layout_scalar(6.0f);
        dispatch_event(22);
        field_12c = 0;
        return;

    case 77:
        field_88c = 0;
        velocity_x_f4 = -field_1a4;
        field_88e = 85;
        velocity_y_f8 = field_1a8;
        acceleration_y_100 = 0.8f;
        field_108 = 0;
        field_10c = 85.0f;
        field_12c = 0;
        return;

    case 78:
        call_483db0();
        for (int i = 0; i < 5; ++i) {
            emit_effect(201, x_ec, static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1);
        }
        ++field_7d0;
        velocity_x_f4 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0;
        publish_layout_scalar(4.0f);
        dispatch_event(22);
        emit_effect(38, static_cast<float>(x_ec - facing_104 * 50), static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1);
        emit_effect(59, static_cast<float>(x_ec - facing_104 * 50), static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1);
        field_12c = 0;
        return;

    case 89:
        call_483db0();
        for (int i = 0; i < 5; ++i) {
            emit_effect(201, x_ec, static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1);
        }
        if (field_890 == 0) {
            field_890 = 1;
            spawn_owned_object(999, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, 0, 0);
        }
        emit_effect(58, x_ec, 0, static_cast<unsigned char>(facing_104), -1);
        field_12c = 0;
        return;

    case 145:
        velocity_x_f4 = -10.0f;
        velocity_y_f8 = 14.0f;
        acceleration_y_100 = 0.5f;
        field_7d0 = 7;
        field_12c = 0;
        return;

    case 214:
    case 217:
        action_scratch()->reset();
        velocity_x_f4 = 0;
        velocity_y_f8 = 0;
        field_7d6 = 0;
        acceleration_y_100 = 0.6f;
        field_108 = 0;
        field_10c = 115.0f;
        field_7dc = 10.0f;
        field_7ec = 0;
        return;

    case 300:
    case 330:
        if (frame_timer_142 == 0 && frame_index_140 == 0) {
            if (field_49a == 0) {
                zero_motion();
            }
            phase_index_194 = 1;
            phase_state_190 = 0;
        }
        if (field_49a != 0) {
            velocity_x_f4 = static_cast<float>(velocity_x_f4 - 0.5);
            if (velocity_x_f4 < 0) {
                velocity_x_f4 = 0;
                field_49a = 0;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(0);
        }
        if (frame_timer_142 == 0 && frame_index_140 == 3) {
            dispatch_event(27);
            field_49a = 0;
        }
        return;

    case 301:
    case 303:
    case 320:
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 302:
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        field_7f4 = 1;
        return;

    case 304:
        velocity_y_f8 = 0;
        acceleration_y_100 = 0;
        phase_index_194 = 1;
        phase_state_190 = 0;
        zero_motion();
        field_49a = 0;
        field_7f4 = 1;
        return;

    case 305:
        velocity_x_f4 = 10.0f;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d8 = 0;
        phase_index_194 = 1;
        return;

    case 306:
    case 307:
    case 309:
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 308:
        phase_index_194 = 1;
        phase_state_190 = 0;
        zero_motion();
        return;

    case 310:
        velocity_x_f4 = 15.0f;
        field_7d0 = 0;
        acceleration_y_100 = 0.5f;
        phase_state_190 = 0;
        field_108 = 0;
        phase_index_194 = 3;
        field_10c = 105.0f;
        return;

    case 321:
        field_49a = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 322:
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 0;
        return;

    case 400:
    case 401:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7f4 = 1;
        return;

    case 402:
        phase_state_190 = 0;
        zero_motion();
        field_7e0 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        return;

    case 404:
    case 405:
        acceleration_y_100 = 0;
        phase_state_190 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        velocity_x_f4 *= 0.2f;
        field_7d0 = 0;
        velocity_y_f8 *= 0.2f;
        field_7f4 = 1;
        return;

    case 406:
        field_7e0 = 0;
        phase_state_190 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        acceleration_y_100 = 0;
        velocity_x_f4 *= 0.1f;
        field_7d0 = 0;
        velocity_y_f8 *= 0.1f;
        field_7f4 = 1;
        return;

    case 408:
    case 418:
        velocity_x_f4 = 12.5f;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0;
        field_49a = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 410:
    case 411:
    case 412:
        phase_state_190 = 0;
        zero_motion();
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 414:
    case 415:
    case 416:
        phase_state_190 = 0;
        velocity_x_f4 *= 0.25;
        velocity_y_f8 *= 0.25;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 500:
    case 501:
    case 502:
    case 503:
        field_18c = 0;
        phase_state_190 = 1;
        zero_motion();
        field_7f4 = 1;
        return;

    case 505:
    case 506:
        field_18c = 4;
        phase_state_190 = 1;
        zero_motion();
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 510:
    case 511:
        field_18c = 8;
        phase_state_190 = 1;
        zero_motion();
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 512:
    case 513:
        acceleration_y_100 = 0;
        field_18c = 8;
        phase_state_190 = 1;
        velocity_x_f4 *= 0.1f;
        velocity_y_f8 *= 0.1f;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 520:
        field_18c = 1;
        field_7d0 = 0;
        phase_index_194 = 4;
        if (skill_levels_6a4[0][1] >= 3) {
            phase_index_194 = 5;
        }
        phase_state_190 = 0;
        zero_motion();
        return;

    case 521:
        field_7d0 = 0;
        phase_state_190 = 0;
        field_18c = 1;
        phase_index_194 = 4;
        zero_motion();
        return;

    case 522:
    case 523:
        field_18c = 1;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.25;
        velocity_y_f8 *= 0.25;
        return;

    case 525:
    case 526:
        field_18c = 5;
        field_7d0 = 0;
        phase_index_194 = 0;
        phase_state_190 = 1;
        zero_motion();
        field_7f4 = 1;
        return;

    case 527:
    case 528:
        field_18c = 5;
        phase_index_194 = 0;
        phase_state_190 = 1;
        acceleration_y_100 = 0.025f;
        velocity_x_f4 *= 0.1f;
        field_7d0 = 0;
        velocity_y_f8 *= 0.1f;
        field_7f4 = 1;
        return;

    case 530:
    case 531:
        field_18c = 9;
        phase_index_194 = 0;
        phase_state_190 = 1;
        zero_motion();
        field_7f4 = 1;
        field_7d0 = 0;
        return;

    case 540:
    case 541:
    case 542:
    case 543:
        field_18c = 2;
        zero_motion();
        phase_state_190 = 1;
        field_49a = 0;
        return;

    case 545:
    case 546:
        field_7f4 = 1;
        field_18c = 6;
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 1;
        field_49a = 0;
        return;

    case 547:
    case 548:
        field_7f4 = 1;
        field_18c = 6;
        zero_motion();
        phase_state_190 = 1;
        field_49a = 0;
        return;

    case 550:
    case 551:
        field_18c = 10;
        zero_motion();
        phase_state_190 = 1;
        field_49a = 0;
        return;

    case 552:
    case 553:
        acceleration_y_100 = 0;
        field_18c = 10;
        velocity_x_f4 *= 0.1f;
        velocity_y_f8 *= 0.1f;
        phase_state_190 = 1;
        field_49a = 0;
        return;

    case 560:
    case 561:
        field_18c = 3;
        zero_motion();
        field_7e0 = 0;
        phase_index_194 = 0;
        phase_state_190 = 0;
        field_7d0 = 0;
        return;

    case 562:
    case 563:
        field_18c = 3;
        zero_motion();
        field_7e0 = 0;
        phase_index_194 = 0;
        phase_state_190 = 0;
        field_7d0 = 0;
        return;

    case 565:
    case 566:
        field_18c = 7;
        zero_motion();
        field_7dc = 10.0f;
        field_108 = 0;
        field_7d0 = 0;
        field_49a = 0;
        phase_state_190 = 0;
        phase_index_194 = 10;
        field_7f4 = 1;
        field_10c = 135.0f;
        return;

    case 570:
    case 571:
    case 572:
    case 573:
        field_18c = 11;
        zero_motion();
        phase_index_194 = 0;
        phase_state_190 = 0;
        return;

    case 600:
    case 601:
    case 602:
    case 603:
        phase_state_190 = 1;
        zero_motion();
        return;

    case 604:
    case 605:
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 1;
        zero_motion();
        return;

    case 606:
    case 608:
    case 656:
    case 658:
        field_7dc = 0;
        field_7d0 = 0;
        field_7d8 = 0;
        phase_state_190 = 0;
        zero_motion();
        return;

    case 607:
    case 657:
    case 740:
    case 741:
    case 750:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d6 = 0;
        return;

    case 615:
        zero_motion();
        phase_state_190 = 0;
        return;

    case 700:
    case 701:
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 1;
        zero_motion();
        acceleration_y_100 = 0.25f;
        return;

    case 708:
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        phase_state_190 = 1;
        zero_motion();
        return;

    case 710:
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        zero_motion();
        return;

    case 720:
        zero_motion();
        field_7d0 = 0;
        field_7d8 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 721:
        zero_motion();
        field_7d0 = 0;
        field_49a = 0;
        phase_state_190 = 0;
        phase_index_194 = 10;
        return;

    case 730:
        field_7d0 = 0;
        field_7d8 = 0;
        phase_state_190 = 0;
        return;

    case 797: {
        float payload[3];
        zero_motion();
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 0;
        field_7d0 = 0;
        spawn_owned_object(899, 360.0f, 100.0f, static_cast<unsigned char>(facing_104), -1, payload, 3);
        dispatch_character_wave_handle(1);
        return;
    }

    case 798: {
        float payload[3];
        zero_motion();
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 0;
        field_7d0 = 0;
        spawn_owned_object(899, 920.0f, 100.0f, static_cast<unsigned char>(facing_104), -1, payload, 3);
        dispatch_character_wave_handle(1);
        return;
    }

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th123
