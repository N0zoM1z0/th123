#include "battle/CommonFighterActionInitialization.hpp"

namespace th123 {

struct UdongeActionEntryView : CommonActionEntryView {
    void reset_action_visual_state();
    void initialize_action_entry();

    unsigned char unknown_890[0x2];
    short field_892;
};

typedef char CheckUdonge_892[offsetof(UdongeActionEntryView, field_892) == 0x892 ? 1 : -1];

void UdongeActionEntryView::initialize_action_entry()
{
    float payload[3];
    switch (action_id_13c) {
    case 4:
        velocity_x_f4 = 4.0f;
        return;

    case 5:
        velocity_x_f4 = -4.0f;
        return;

    case 50:
    case 57:
    case 63:
        velocity_x_f4 = -15.0f;
        velocity_y_f8 = 0.0f;
        field_1a4 = 0.0f;
        field_1a8 = 0.0f;
        field_12c = 0.0f;
        reset_action_visual_state();
        return;

    case 51:
        velocity_x_f4 = -20.0f;
        velocity_y_f8 = 0.0f;
        field_1a4 = 0.0f;
        field_1a8 = 0.0f;
        field_12c = 0.0f;
        reset_action_visual_state();
        return;

    case 53:
        field_7d0 = 0;
        field_7d2 = 0;
    case 52:
        velocity_x_f4 = -25.0f;
        velocity_y_f8 = 0.0f;
        field_1a4 = 0.0f;
        field_1a8 = 0.0f;
        field_12c = 0.0f;
        reset_action_visual_state();
        return;

    case 54:
    case 60:
    case 66:
        velocity_x_f4 = 0.0f;
        velocity_y_f8 = 0.0f;
        field_1a4 = 0.0f;
        field_1a8 = 0.0f;
        field_12c = 0.0f;
        reset_action_visual_state();
        return;

    case 55:
    case 58:
    case 61:
    case 64:
    case 67:
        velocity_x_f4 = -20.0f;
        velocity_y_f8 = 0.0f;
        field_1a4 = 0.0f;
        field_1a8 = 0.0f;
        field_12c = 0.0f;
        reset_action_visual_state();
        return;

    case 56:
    case 62:
        velocity_x_f4 = -10.0f;
        velocity_y_f8 = 0.0f;
        field_1a4 = 0.0f;
        field_1a8 = 0.0f;
        field_12c = 0.0f;
        reset_action_visual_state();
        return;

    case 59:
    case 65:
        field_7d0 = 0;
        field_7d2 = 0;
        velocity_x_f4 = -25.0f;
        velocity_y_f8 = 0.0f;
        field_1a4 = 0.0f;
        field_1a8 = 0.0f;
        field_12c = 0.0f;
        reset_action_visual_state();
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
        field_12c = 0.0f;
        reset_action_visual_state();
        return;

    case 71:
        velocity_x_f4 = -field_1a4;
        velocity_y_f8 = field_1a8;
        acceleration_y_100 = 0.5f;
        field_7d0 = 7;
        field_12c = 0.0f;
        reset_action_visual_state();
        return;

    case 72:
        velocity_x_f4 = -field_1a4;
        velocity_y_f8 = field_1a8;
        acceleration_y_100 = 1.3f;
        field_12c = 0.0f;
        reset_action_visual_state();
        return;

    case 73:
    case 88:
        velocity_x_f4 = -field_1a4;
        velocity_y_f8 = field_1a8;
        acceleration_y_100 = 0.8f;
        field_7d0 = 7;
        field_12c = 0.0f;
        reset_action_visual_state();
        return;

    case 74:
    case 75:
        velocity_x_f4 = -field_1a4;
        velocity_y_f8 = field_1a8;
        acceleration_y_100 = 0.8f;
        field_12c = 0.0f;
        reset_action_visual_state();
        return;

    case 76: {
        call_483db0();
        int n = 5;
        do {
            emit_effect(201, x_ec, static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1);
        } while (--n);
        ++field_7d0;
        field_108 = static_cast<float>(field_88c);
        field_10c = static_cast<float>(field_88e);
        field_196 = 5;
        emit_effect(38, x_ec - facing_104 * 50, static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1);
        emit_effect(59, x_ec - facing_104 * 50, static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1);
        velocity_x_f4 = 0.0f;
        velocity_y_f8 = 0.0f;
        acceleration_y_100 = 0.0f;
        publish_layout_scalar(2.0f);
        dispatch_event(22);
        field_12c = 0.0f;
        reset_action_visual_state();
        return;
    }

    case 77:
        velocity_x_f4 = -field_1a4;
        velocity_y_f8 = field_1a8;
        acceleration_y_100 = 0.8f;
        field_108 = static_cast<float>(field_88c);
        field_10c = static_cast<float>(field_88e);
        field_12c = 0.0f;
        reset_action_visual_state();
        return;

    case 78: {
        call_483db0();
        int n = 5;
        do {
            emit_effect(201, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1);
        } while (--n);
        ++field_7d0;
        velocity_x_f4 = 0.0f;
        velocity_y_f8 = 0.0f;
        acceleration_y_100 = 0.0f;
        publish_layout_scalar(4.0f);
        dispatch_event(22);
        emit_effect(38, x_ec - facing_104 * 50, static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1);
        emit_effect(59, x_ec - facing_104 * 50, static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1);
        field_12c = 0.0f;
        reset_action_visual_state();
        return;
    }

    case 89: {
        call_483db0();
        emit_effect(58, x_ec, 0.0f, static_cast<unsigned char>(facing_104), -1);
        int n = 5;
        do {
            emit_effect(201, x_ec, static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1);
        } while (--n);
        field_12c = 0.0f;
        reset_action_visual_state();
        return;
    }

    case 97: {
        call_483db0();
        emit_effect(58, x_ec, 0.0f, static_cast<unsigned char>(facing_104), -1);
        int n = 5;
        do {
            emit_effect(201, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1);
        } while (--n);
        field_12c = 0.0f;
        reset_action_visual_state();
        return;
    }

    case 98:
        zero_motion();
        field_49b = 0;
        field_7d0 = 0;
        reset_action_visual_state();
        return;

    case 99:
        zero_motion();
        field_7dc = 0.0f;
        field_7e0 = 0.0f;
        field_7e4 = 0.0f;
        field_49b = 0;
        field_7e8 = 0.0f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7ec = 0.0f;
        field_7d4 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        return;

    case 140:
        velocity_x_f4 = -11.0f;
        field_7d0 = 0;
        velocity_y_f8 = 0.0f;
        field_12c = 0.0f;
        reset_action_visual_state();
        return;

    case 143:
    case 144:
        velocity_x_f4 = -12.0f;
        field_7d0 = 0;
        velocity_y_f8 = 0.0f;
        field_12c = 0.0f;
        reset_action_visual_state();
        return;

    case 145:
        velocity_x_f4 = -10.0f;
        velocity_y_f8 = 14.0f;
        acceleration_y_100 = 0.5f;
        field_12c = 0.0f;
        reset_action_visual_state();
        return;

    case 149:
        velocity_x_f4 = -10.0f;
        velocity_y_f8 = 14.0f;
        acceleration_y_100 = 0.5f;
        reset_action_visual_state();
        return;

    case 214:
        velocity_x_f4 = 0.0f;
        velocity_y_f8 = 0.0f;
        acceleration_y_100 = 0.6f;
        field_108 = 0.0f;
        field_10c = 95.0f;
        field_7dc = 9.0f;
        field_7d6 = 0;
        field_7ec = 0.0f;
        return;

    case 217:
        action_scratch()->reset();
        velocity_x_f4 = 0.0f;
        velocity_y_f8 = 0.0f;
        acceleration_y_100 = 0.6f;
        field_108 = 0.0f;
        field_10c = 95.0f;
        field_7dc = 11.0f;
        field_7d6 = 0;
        field_7ec = 0.0f;
        return;

    case 300:
    case 301:
    case 303:
    case 321:
    case 322:
    case 330:
        if (!field_49a) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 302:
        if (!field_49a) {
            zero_motion();
        }
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_49a = 0;
        field_7f4 = 1;
        return;

    case 304:
        field_7d0 = 0;
        field_49a = 0;
        phase_index_194 = 1;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 305:
        velocity_y_f8 = 0.0f;
        velocity_x_f4 = 12.5f;
        acceleration_y_100 = 0.0f;
    case 320:
        field_49a = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 306:
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 307:
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 = 0.2f * velocity_y_f8;
        acceleration_y_100 = 0.0f;
        return;

    case 308:
        acceleration_y_100 = 0.5f;
        payload[0] = velocity_x_f4;
        payload[1] = velocity_y_f8;
        payload[2] = 5.0f;
        field_7f4 = 1;
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_892 = 0;
        spawn_owned_object(848, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, payload, 3);
        field_7d0 = 0;
        velocity_y_f8 = 5.5f;
        return;

    case 309:
        field_7f4 = 1;
        phase_index_194 = 1;
        phase_state_190 = 0;
        return;

    case 310:
        velocity_x_f4 = 0.0f;
        velocity_y_f8 = 0.0f;
        field_7d0 = 0;
        phase_state_190 = 0;
        acceleration_y_100 = 0.5f;
        phase_index_194 = 99;
        return;

    case 400:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7f4 = 1;
        return;

    case 401:
    case 402:
    case 411:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        return;

    case 404:
    case 406:
        acceleration_y_100 = 0.0f;
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        velocity_x_f4 *= 0.2f;
        field_7f4 = 1;
        velocity_y_f8 = 0.2f * velocity_y_f8;
        return;

    case 408:
        velocity_x_f4 = 17.5f;
        velocity_y_f8 = 0.0f;
        field_49a = 0;
        field_7d0 = 0;
        phase_index_194 = 1;
        phase_state_190 = 0;
        return;

    case 409:
        acceleration_y_100 = 0.35f;
        field_49a = 0;
        field_7d0 = 0;
        phase_index_194 = 1;
        phase_state_190 = 0;
        return;

    case 410:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 1;
        return;

    case 412:
        phase_state_190 = 0;
        zero_motion();
        return;

    case 414:
    case 415:
    case 416:
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        velocity_x_f4 *= 0.25f;
        phase_state_190 = 1;
        field_7f4 = 1;
        velocity_y_f8 = 0.25f * velocity_y_f8;
        acceleration_y_100 = 0.0f;
        return;

    case 418:
        velocity_x_f4 = 12.0f;
        phase_state_190 = 0;
        field_49a = 0;
        phase_index_194 = 1;
        return;

    case 500:
    case 501:
        field_18c = 0;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        field_7f4 = 1;
        return;

    case 505:
    case 506:
        field_18c = 4;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        field_7f4 = 1;
        return;

    case 507:
    case 508:
        velocity_x_f4 *= 0.2f;
        phase_state_190 = 1;
        field_7f4 = 1;
        velocity_y_f8 = 0.2f * velocity_y_f8;
        acceleration_y_100 = 0.0f;
        return;

    case 510:
    case 511:
        field_18c = 8;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        field_7f4 = 1;
        return;

    case 520:
    case 521:
        field_18c = 1;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        field_7f4 = 1;
        return;

    case 525:
    case 526:
        field_7dc = 0.0f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_18c = 5;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        field_7f4 = 1;
        return;

    case 527:
    case 528:
        field_7dc = 0.0f;
        field_7d0 = 0;
        acceleration_y_100 = 0.0f;
        field_7d2 = 0;
        field_18c = 5;
        velocity_x_f4 *= 0.1f;
        velocity_y_f8 = 0.1f * velocity_y_f8;
        phase_state_190 = 0;
        field_49a = 0;
        field_7f4 = 1;
        return;

    case 529:
        zero_motion();
        field_49a = 0;
        return;

    case 530:
    case 531:
        field_18c = 9;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        field_7f4 = 1;
        return;

    case 532:
    case 533:
        acceleration_y_100 = 0.0f;
        field_18c = 9;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 = 0.2f * velocity_y_f8;
        phase_state_190 = 0;
        field_49a = 0;
        field_7f4 = 1;
        return;

    case 540:
    case 541:
        field_18c = 2;
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7f4 = 1;
        return;

    case 545:
    case 546:
        field_18c = 6;
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7f4 = 1;
        return;

    case 550:
    case 551:
        field_18c = 10;
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        if (skill_levels_6a4[2][2] >= 4) {
            field_522 = 2;
            field_7d6 = 1;
        }
        return;

    case 560:
    case 561:
        field_18c = 3;
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7f4 = 1;
        return;

    case 565:
    case 566:
    case 567:
    case 568:
        field_18c = 7;
        phase_state_190 = 0;
        zero_motion();
        field_7dc = 0.0f;
        field_7d0 = 0;
        field_7e0 = 0.0f;
        field_7f4 = 1;
        return;

    case 570:
    case 571:
    case 572:
    case 573:
        field_18c = 11;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 600:
    case 604:
    case 606:
    case 607:
    case 608:
    case 610:
    case 611:
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        return;

    case 602:
    case 605:
    case 652:
    case 655:
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 1;
        zero_motion();
        return;

    case 603:
        zero_motion();
        field_7d0 = 0;
        phase_state_190 = 0;
        field_49a = 0;
        return;

    case 609:
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 650:
        acceleration_y_100 = 0.0f;
        phase_state_190 = 0;
        field_49a = 0;
        velocity_x_f4 *= 0.1f;
        velocity_y_f8 = 0.1f * velocity_y_f8;
        return;

    case 700:
        return;

    case 701:
    case 702:
    case 703:
        if (field_49a) {
            return;
        }
        zero_motion();
        return;

    case 704:
    case 707:
        zero_motion();
        return;

    case 705:
        velocity_x_f4 = 6.0f;
        return;

    case 706:
        velocity_x_f4 = -6.0f;
        return;

    case 708:
        velocity_x_f4 = 0.0f;
    case 709:
        field_7d0 = 0;
        return;

    case 710:
        field_7dc = 0.0f;
        field_7d0 = 0;
        field_7d2 = 0;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        field_7f4 = 1;
        return;

    case 725:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        return;

    case 726:
        field_7dc = 0.0f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_18c = 5;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        field_7f4 = 1;
        return;

    case 730:
        zero_motion();
        field_7dc = 0.0f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d6 = 0;
        return;

    case 797:
    case 798:
        zero_motion();
        velocity_y_f8 = 0.0f;
        field_892 = 0;
        field_7d0 = 0;
        dispatch_character_wave_handle(9);
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th123
