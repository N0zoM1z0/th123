#include "battle/CommonFighterActionInitialization.hpp"

namespace th123 {

struct MarisaActionEntryView : CommonActionEntryView {
    void initialize_action_entry();
    short field_890;
    short field_892;
    short field_894;
};

typedef char CheckMarisa_890[offsetof(MarisaActionEntryView, field_890) == 0x890 ? 1 : -1];
typedef char CheckMarisa_892[offsetof(MarisaActionEntryView, field_892) == 0x892 ? 1 : -1];
typedef char CheckMarisa_894[offsetof(MarisaActionEntryView, field_894) == 0x894 ? 1 : -1];

void MarisaActionEntryView::initialize_action_entry()
{
    float payload542[3];
    float payload603[3];
    switch (action_id_13c) {
    case 4:
        velocity_x_f4 = 6.0f;
        return;

    case 5:
        velocity_x_f4 = -5.0f;
        return;

    case 214:
    case 217:
        action_scratch()->reset();
        velocity_x_f4 = 0;
        field_7d6 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0.6f;
        field_108 = 0;
        field_10c = 95.0f;
        field_7dc = 12.0f;
        field_7ec = 0;
        return;

    case 300:
    case 301:
    case 303:
    case 321:
    case 322:
    case 330:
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
        field_49a = 0;
        phase_index_194 = 1;
        field_7f4 = 1;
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
        velocity_x_f4 = 17.5f;
        phase_index_194 = 1;
        acceleration_y_100 = 0;
        return;

    case 306:
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 307:
    case 308:
    case 309:
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 310:
        field_7d0 = 0;
        acceleration_y_100 = 0.5f;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 320:
        field_49a = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 400:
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
    case 415:
        acceleration_y_100 = 0;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        velocity_y_f8 *= 0.2f;
        return;

    case 408:
        velocity_x_f4 = 17.5f;
        field_49a = 0;
        field_7d0 = 0;
        phase_state_190 = 0;
        velocity_y_f8 = 0;
        phase_index_194 = 1;
        return;

    case 409:
        field_49a = 0;
        acceleration_y_100 = 0.35f;
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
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
        field_7f4 = 1;
        zero_motion();
        field_7dc = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        return;

    case 414:
        acceleration_y_100 = 0;
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 416:
        phase_state_190 = 0;
        field_7d8 = 0;
        phase_index_194 = 1;
        return;

    case 418:
        velocity_x_f4 = 17.5f;
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 420:
    case 421:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_894 = 0;
        field_890 = 0;
        return;

    case 422:
        acceleration_y_100 = 0;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_894 = 0;
        field_890 = 0;
        velocity_y_f8 *= 0.2f;
        return;

    case 430:
    case 431:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_894 = 0;
        field_890 = 0;
        return;

    case 432:
        acceleration_y_100 = 0;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_894 = 0;
        field_890 = 0;
        velocity_y_f8 *= 0.2f;
        return;

    case 500:
        field_18c = 0;
        zero_motion();
        phase_state_190 = 0;
        acceleration_y_100 = 0.55f;
        field_49a = 0;
        field_7d0 = 0;
        phase_index_194 = 1;
        return;

    case 504:
        field_18c = 0;
        zero_motion();
        velocity_x_f4 = 10.0f;
        field_49a = 0;
        velocity_y_f8 = 10.0f;
        field_7d0 = 0;
        phase_index_194 = 1;
        acceleration_y_100 = 0.55f;
        phase_state_190 = (skill_levels_6a4[0][0] >= 1) ? 1 : 0;
        return;

    case 505:
    case 506:
        field_18c = 4;
        zero_motion();
        field_49a = 0;
        field_7d0 = 0;
        phase_index_194 = 1;
        phase_state_190 = 1;
        return;

    case 510:
    case 511:
    case 512:
    case 513:
        field_18c = 8;
        zero_motion();
        field_7dc = 0;
        phase_index_194 = 0;
        phase_state_190 = 0;
        field_49a = 0;
        return;

    case 520:
        field_18c = 1;
        zero_motion();
        phase_index_194 = 99;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        if (skill_levels_6a4[0][1] >= 1) {
            field_51c = 2;
        }
        return;

    case 521:
        field_18c = 1;
        zero_motion();
        phase_index_194 = 99;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 525:
    case 526:
        field_18c = 5;
        zero_motion();
        phase_index_194 = 0;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 530:
    case 531:
        field_18c = 9;
        zero_motion();
        phase_index_194 = 0;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 540:
    case 541:
        field_18c = 2;
        phase_state_190 = 0;
        zero_motion();
        field_7dc = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 1;
        return;

    case 542:
    case 543: {
        velocity_x_f4 *= 0.1f;
        velocity_y_f8 *= 0.1f;
        field_18c = 2;
        phase_state_190 = 0;
        acceleration_y_100 = 0.025f;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7dc = 0;
        field_7f4 = 1;
        payload542[0] = 0;
        payload542[1] = 0;
        payload542[2] = 11.0f;
        spawn_owned_object(820, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, payload542, 3);
        return;
    }

    case 545:
    case 546:
        field_18c = 6;
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 0;
        return;

    case 547:
    case 548:
        field_18c = 6;
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 0;
        return;

    case 550:
    case 551:
        field_18c = 10;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 0;
        return;

    case 552:
    case 553:
        field_18c = 10;
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 0;
        return;

    case 560:
    case 561:
        field_18c = 3;
        phase_state_190 = 0;
        zero_motion();
        field_7dc = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        return;

    case 562:
    case 563:
        field_7dc = 0;
        acceleration_y_100 = 0;
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_18c = 3;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        field_7d6 = 0;
        return;

    case 565:
    case 566:
        field_18c = 7;
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        return;

    case 567:
    case 568:
        field_18c = 7;
        acceleration_y_100 = 0;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        velocity_y_f8 *= 0.2f;
        return;

    case 570:
    case 571:
        field_18c = 11;
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        return;

    case 572:
    case 573:
        field_18c = 11;
        acceleration_y_100 = 0;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        velocity_y_f8 *= 0.2f;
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
    case 601:
    case 602:
    case 610:
    case 611:
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 1;
        zero_motion();
        return;

    case 603: {
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 1;
        zero_motion();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) == 0) {
            payload603[0] = 0;
            payload603[1] = 0;
            payload603[2] = 10.0f;
            spawn_owned_object(853, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, payload603, 3);
        }
        return;
    }

    case 604:
        field_7dc = 0;
        phase_state_190 = 0;
        field_7e0 = 0;
        zero_motion();
        return;

    case 605:
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 6;
        zero_motion();
        field_7d2 = 0;
        field_7d4 = 0;
        return;

    case 606:
        zero_motion();
        phase_index_194 = 99;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 607:
        zero_motion();
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 608:
    case 658:
        field_7d0 = 0;
        field_7dc = 0;
        field_7d2 = 0;
        phase_state_190 = 1;
        zero_motion();
        return;

    case 609:
        zero_motion();
        field_49a = 0;
        return;

    case 612:
        phase_state_190 = 1;
        zero_motion();
        return;

    case 614:
        phase_state_190 = 0;
        zero_motion();
        return;

    case 615:
        phase_state_190 = 1;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 1;
        if (field_892 > 0) {
            slot14();
        }
        return;

    case 613:
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 619:
        field_7d0 = 0;
        field_7d2 = 0;
        zero_motion();
        return;

    case 707:
    case 720:
    case 721:
    case 722:
    case 730:
        zero_motion();
        return;

    case 708:
        zero_motion();
        field_7d0 = 0;
        return;

    case 710:
    case 711:
        zero_motion();
        face_opponent_and_flip_horizontal_velocity();
        return;

    case 733:
        field_7d0 = 0;
        field_7dc = 0;
        field_7d2 = 0;
        return;

    case 797:
        field_7d0 = 0;
        dispatch_character_wave_handle(5);
        return;

    case 798:
        dispatch_character_wave_handle(5);
        zero_motion();
        velocity_x_f4 = 15.0f;
        field_7d0 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0.5f;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th123
