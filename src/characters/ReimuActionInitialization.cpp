#include "battle/CommonFighterActionInitialization.hpp"

namespace th123 {

struct ReimuActionEntryView : CommonActionEntryView {
    void initialize_action_entry();
    short field_890;
    unsigned char unknown_892[0x22];
    short field_8b4;
    short field_8b6;
    short field_8b8;
};

typedef char CheckReimu_890[offsetof(ReimuActionEntryView, field_890) == 0x890 ? 1 : -1];
typedef char CheckReimu_8b4[offsetof(ReimuActionEntryView, field_8b4) == 0x8b4 ? 1 : -1];
typedef char CheckReimu_8b8[offsetof(ReimuActionEntryView, field_8b8) == 0x8b8 ? 1 : -1];

void ReimuActionEntryView::initialize_action_entry()
{
    float payload[3];
    switch (action_id_13c) {
    case 4:
        velocity_x_f4 = 4.5f;
        return;

    case 5:
        velocity_x_f4 = -4.5f;
        return;

    case 70:
        field_571 = 1;
        field_572 = 1;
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
        field_572 = 1;
        field_12c = 0;
        field_571 = 1;
        return;

    case 72:
        field_571 = 1;
        field_572 = 1;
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
        field_572 = 1;
        field_12c = 0;
        field_571 = 1;
        return;

    case 74:
    case 75:
        velocity_x_f4 = -field_1a4;
        velocity_y_f8 = field_1a8;
        acceleration_y_100 = 0.8f;
        field_572 = 1;
        field_12c = 0;
        field_571 = 1;
        return;

    case 76:
        field_571 = 1;
        field_572 = 1;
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
        acceleration_y_100 = velocity_y_f8 = velocity_x_f4 = 0;
        publish_layout_scalar(6.0f);
        dispatch_event(22);
        field_12c = 0;
        return;

    case 77:
        field_571 = 1;
        field_572 = 1;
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
        field_571 = 1;
        field_572 = 1;
        call_483db0();
        for (int i = 0; i < 5; ++i) {
            emit_effect(201, x_ec, static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1);
        }
        ++field_7d0;
        acceleration_y_100 = velocity_y_f8 = velocity_x_f4 = 0;
        publish_layout_scalar(4.0f);
        dispatch_event(22);
        emit_effect(38, static_cast<float>(x_ec - facing_104 * 50), static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1);
        emit_effect(59, static_cast<float>(x_ec - facing_104 * 50), static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1);
        field_12c = 0;
        return;

    case 89:
        field_571 = 1;
        field_572 = 1;
        call_483db0();
        for (int i = 0; i < 5; ++i) {
            emit_effect(201, x_ec, static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1);
        }
        if (field_890 == 0) {
            field_890 = 1;
            spawn_owned_object(951, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, 0, 0);
        }
        emit_effect(58, x_ec, 0, static_cast<unsigned char>(facing_104), -1);
        field_12c = 0;
        return;

    case 145:
        velocity_x_f4 = -10.0f;
        velocity_y_f8 = 14.0f;
        acceleration_y_100 = 0.5f;
        field_7d0 = 7;
        field_572 = 1;
        field_12c = 0;
        field_571 = 1;
        return;

    case 149:
        field_108 = field_88c;
        field_571 = 1;
        field_10c = field_88e;
        field_572 = 1;
        velocity_x_f4 = -3.0f;
        velocity_y_f8 = 17.5f;
        acceleration_y_100 = 0.5f;
        return;

    case 217:
        action_scratch()->reset();
    case 214:
        velocity_x_f4 = 0;
        field_7d6 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0.6f;
        field_108 = 0;
        field_10c = 95.0f;
        field_7dc = 10.0f;
        field_7ec = 0;
        return;

    case 300:
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        field_8b8 = 0;
        phase_index_194 = 1;
        return;

    case 301:
    case 320:
    case 330:
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        field_8b8 = 0;
        phase_index_194 = 1;
        return;

    case 302:
        if (field_49a == 0) {
            zero_motion();
        }
        field_7f4 = 1;
        phase_index_194 = 1;
        field_49a = 0;
        phase_state_190 = 0;
        field_8b8 = 0;
        return;

    case 303:
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        field_8b8 = 0;
        phase_index_194 = 6;
        return;

    case 304:
        zero_motion();
        field_7f4 = 1;
        phase_index_194 = 1;
        field_49a = 0;
        phase_state_190 = 0;
        field_8b8 = 0;
        return;

    case 305:
        velocity_x_f4 = 15.0f;
        field_7d8 = 0;
        phase_index_194 = 1;
        field_49a = 0;
        phase_state_190 = 0;
        field_8b8 = 0;
        return;

    case 307:
        zero_motion();
    case 306:
        field_7d0 = 0;
        phase_state_190 = 0;
        field_8b8 = 0;
        phase_index_194 = 1;
        return;

    case 308:
    case 309:
        phase_state_190 = 0;
        field_8b8 = 0;
        phase_index_194 = 1;
        return;

    case 310:
        velocity_x_f4 = 15.0f;
        field_7d0 = 0;
        acceleration_y_100 = 0.5f;
        phase_state_190 = 0;
        field_8b8 = 0;
        field_108 = 0;
        phase_index_194 = 3;
        field_10c = 105.0f;
        return;

    case 322:
        if (field_49a == 0) {
            zero_motion();
            field_7d8 = 0;
            phase_index_194 = 1;
            field_49a = 0;
            phase_state_190 = 0;
            field_8b8 = 0;
            return;
        }
        field_7d8 = 0;
        phase_index_194 = 1;
        field_49a = 0;
        phase_state_190 = 0;
        field_8b8 = 0;
        return;

    case 400:
    case 401:
    case 410:
    case 412:
        phase_state_190 = 0;
        zero_motion();
        field_7d6 = field_7d2 = field_7d0 = field_7d8 = 0;
        field_7f4 = 1;
        field_8b8 = 1;
        return;

    case 402:
        phase_state_190 = 0;
        zero_motion();
        field_7d8 = field_7d6 = field_7d2 = field_7d0 = 0;
        field_8b8 = 1;
        return;

    case 404:
    case 406:
        acceleration_y_100 = 0;
        field_7d4 = 0;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        break;

    case 408:
        velocity_x_f4 = 14.0f;
        acceleration_y_100 = velocity_y_f8 = 0;
    case 321:
        phase_index_194 = 1;
        field_49a = 0;
        phase_state_190 = 0;
        field_8b8 = 0;
        return;

    case 414:
    case 416:
        phase_state_190 = 0;
        velocity_x_f4 *= 0.25;
        velocity_y_f8 *= 0.25;
        break;

    case 418:
        velocity_x_f4 = 8.5f;
        acceleration_y_100 = velocity_y_f8 = 0;
        phase_index_194 = 1;
        field_49a = 0;
        phase_state_190 = 0;
        field_8b8 = 0;
        return;

    case 500:
    case 501:
        field_18c = 0;
        phase_state_190 = 0;
        zero_motion();
        field_7d6 = field_7d2 = field_7d0 = 0;
        field_7f4 = 1;
        field_8b8 = 1;
        return;

    case 502:
    case 503:
    case 512:
    case 513:
        field_18c = 0;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.25;
        velocity_y_f8 *= 0.25;
        field_7d6 = field_7d2 = field_7d0 = 0;
        field_7f4 = 1;
        field_8b8 = 1;
        return;

    case 505:
    case 506:
        field_18c = 4;
        phase_state_190 = 0;
        zero_motion();
        field_7d6 = field_7d2 = field_7d0 = 0;
        field_7f4 = 1;
        field_8b8 = 1;
        return;

    case 507:
    case 508:
        field_18c = 4;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.25;
        velocity_y_f8 *= 0.25;
        field_7d6 = field_7d2 = field_7d0 = 0;
        field_7f4 = 1;
        field_8b8 = 1;
        return;

    case 510:
    case 511:
        field_18c = 8;
        phase_state_190 = 0;
        zero_motion();
        field_7d6 = field_7d2 = field_7d0 = 0;
        field_7f4 = 1;
        field_8b8 = 1;
        return;

    case 520:
    case 521:
        field_18c = 1;
        phase_state_190 = 0;
        zero_motion();
        field_8b8 = 1;
        return;

    case 522:
    case 523:
        field_18c = 1;
        phase_state_190 = 0;
        field_8b8 = 1;
        velocity_x_f4 *= 0.25;
        velocity_y_f8 *= 0.25;
        return;

    case 525:
    case 526:
        field_18c = 5;
        field_7d8 = field_7d2 = field_7d0 = 0;
        phase_state_190 = 0;
        zero_motion();
        field_8b8 = 1;
        return;

    case 527:
    case 528:
        acceleration_y_100 = 0;
        velocity_x_f4 *= 0.1f;
        field_18c = 5;
        velocity_y_f8 *= 0.1f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d8 = 0;
        phase_state_190 = 0;
        field_8b8 = 1;
        payload[0] = 0;
        payload[1] = 0;
        payload[2] = 8.0f;
        spawn_owned_object(816, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, payload, 3);
        return;

    case 530:
    case 531:
        field_18c = 9;
        phase_state_190 = 0;
        zero_motion();
        field_8b8 = 1;
        return;

    case 540:
        field_18c = 2;
        zero_motion();
        phase_index_194 = 1;
        field_49a = 0;
        phase_state_190 = 0;
        field_8b8 = 0;
        return;

    case 541:
        field_18c = 2;
        zero_motion();
        phase_index_194 = 99;
        field_7d4 = field_7d0 = 0;
        field_49a = 0;
        phase_state_190 = 0;
        field_8b8 = 0;
        return;

    case 545:
    case 546:
        field_18c = 6;
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 1;
        field_49a = 0;
        field_8b8 = 1;
        return;

    case 550:
    case 551:
        field_18c = 10;
        zero_motion();
        phase_index_194 = 0;
        phase_state_190 = 0;
        field_49a = 0;
        field_8b8 = 1;
        return;

    case 560:
    case 561:
        velocity_y_f8 = velocity_x_f4 = 0;
        field_18c = 3;
        acceleration_y_100 = 0;
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_8b8 = 0;
        if (skill_levels_6a4[0][3] >= 4 && action_id_13c == 560) {
            field_51c = 2;
        }
        return;

    case 565:
    case 566:
        velocity_y_f8 = velocity_x_f4 = 0;
        field_7d2 = field_7d0 = 0;
        acceleration_y_100 = 0;
        field_7d4 = 0;
        field_49a = 0;
        phase_state_190 = 0;
        field_8b8 = 0;
        field_18c = 7;
        phase_index_194 = 1;
        field_7f4 = 1;
        return;

    case 570:
    case 571:
    case 572:
    case 573:
        field_18c = 11;
        zero_motion();
        phase_state_190 = 0;
        field_8b8 = 1;
        field_7f4 = 1;
        return;

    case 600:
    case 601:
    case 602:
    case 605:
    case 606:
        field_7d2 = field_7d0 = 0;
        phase_state_190 = 1;
        zero_motion();
        field_8b8 = 1;
        return;

    case 604:
        phase_state_190 = 1;
        zero_motion();
        field_8b8 = 1;
        return;

    case 607:
    case 657:
        field_7dc = 0;
        phase_state_190 = 0;
        zero_motion();
        field_8b8 = 1;
        return;

    case 608:
    case 658:
        field_7d2 = field_7d0 = field_7d4 = 0;
        phase_state_190 = 1;
        zero_motion();
        field_8b8 = 1;
        return;

    case 609:
        field_7d8 = field_7d2 = field_7d0 = 0;
        phase_state_190 = 1;
        zero_motion();
        call_469c70(0, 0, 60);
        call_483d60();
        call_483db0();
        field_4a6 = 40;
        dispatch_event(23);
        emit_effect(115, static_cast<float>(facing_104 * 24 + x_ec), static_cast<float>(y_f0 + 144.0), static_cast<unsigned char>(facing_104), 1);
        field_8b8 = 1;
        return;

    case 610:
        field_7d2 = field_7d0 = 0;
        phase_state_190 = 1;
        zero_motion();
        call_469c70(0, 0, 60);
        call_483d60();
        call_483db0();
        field_4a6 = 40;
        dispatch_event(23);
        emit_effect(115, static_cast<float>(facing_104 * 24 + x_ec), static_cast<float>(y_f0 + 144.0), static_cast<unsigned char>(facing_104), 1);
        field_8b8 = 1;
        return;

    case 612:
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        phase_index_194 = 5;
        field_8b8 = 1;
        return;

    case 614:
        velocity_y_f8 = velocity_x_f4 = 0;
        field_7d0 = 0;
        phase_state_190 = 0;
        acceleration_y_100 = 0;
        field_8b8 = 0;
        return;

    case 616:
        zero_motion();
        field_7dc = 0;
        phase_state_190 = 0;
        phase_index_194 = 5;
        field_49a = 0;
        field_8b8 = 1;
        return;

    case 619:
        zero_motion();
        field_7dc = 0;
        field_8b6 = field_8b4 = 0;
        field_49a = 0;
        phase_state_190 = 0;
        field_8b8 = 0;
        return;

    case 650:
    case 651:
        field_7d2 = field_7d0 = 0;
        phase_state_190 = 1;
        zero_motion();
        field_8b8 = 1;
        acceleration_y_100 = 0.25f;
        return;

    case 669:
        field_7d4 = 0;
        field_7dc = 0;
        field_7d2 = field_7d0 = 0;
        phase_state_190 = 1;
        zero_motion();
        field_8b8 = 1;
        return;

    case 695:
    case 696:
    case 697:
    case 698:
        field_8b8 = 0;
        initialize_common_action_entry();
        return;

    case 710:
    case 711:
    case 730:
    case 731:
    case 740:
        zero_motion();
    case 797:
        field_7d0 = 0;
        return;

    case 720:
    case 721:
        zero_motion();
        return;

    case 760:
        zero_motion();
        field_7d0 = 0;
        finalize_sequence_entry(-1);
        field_6f5 = 1;
        publish_texture_state(6, -1);
        copy_action_word_176_to_174();
        dispatch_event(23);
        return;

    case 798:
        zero_motion();
        velocity_x_f4 = 12.0f;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0.5f;
        field_7d0 = 0;
        return;

    default:
        initialize_common_action_entry();
        return;
    }

    field_7d6 = field_7d2 = field_7d0 = field_7d8 = 0;
    field_7f4 = 1;
    field_8b8 = 1;
    return;
}

} // namespace th123
