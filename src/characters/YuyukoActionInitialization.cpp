#include "battle/CommonFighterActionInitialization.hpp"

namespace th123 {

struct YuyukoActionEntryView : CommonActionEntryView {
    void initialize_action_entry();
};

void YuyukoActionEntryView::initialize_action_entry()
{
    switch (action_id_13c) {
    case 4:
        velocity_x_f4 = 4.0f;
        return;

    case 5:
        velocity_x_f4 = -4.0f;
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
        field_7dc = 9.0f;
        field_7ec = 0;
        return;

    case 300:
    case 301:
    case 303:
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
        velocity_x_f4 = 12.0f;
        phase_index_194 = 1;
        acceleration_y_100 = 0;
        return;

    case 306:
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 307:
    case 309:
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 308:
        phase_index_194 = 4;
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 310:
        velocity_x_f4 = 0;
        field_7d0 = 0;
        velocity_y_f8 = 0;
        phase_state_190 = 0;
        phase_index_194 = 99;
        acceleration_y_100 = 0.5f;
        return;

    case 320:
        field_49a = 0;
        zero_motion();
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 321:
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 0;
        return;

    case 400:
    case 401:
    case 411:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        return;

    case 402:
    case 410:
    case 412:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7f4 = 1;
        return;

    case 404:
    case 406:
        field_7d6 = 0;
        field_7d2 = 0;
        acceleration_y_100 = 0;
        field_7d0 = 0;
        phase_state_190 = 0;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 408:
        velocity_x_f4 = 14.5f;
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

    case 414:
    case 416:
        acceleration_y_100 = 0.05f;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7f4 = 1;
        velocity_y_f8 *= 0.2f;
        return;

    case 415:
        field_7d4 = 0;
        field_7d2 = 0;
        acceleration_y_100 = 0;
        field_7d0 = 0;
        phase_state_190 = 0;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 418:
        velocity_x_f4 = 15.0f;
        phase_index_194 = 1;
        phase_state_190 = 0;
        return;

    case 500:
    case 501:
        field_18c = 0;
        zero_motion();
        field_49a = 0;
        field_7d0 = 0;
        phase_state_190 = 1;
        return;

    case 502:
    case 503:
        field_18c = 0;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        acceleration_y_100 = 0;
        field_49a = 0;
        field_7d0 = 0;
        phase_state_190 = 1;
        return;

    case 505:
    case 506:
        field_18c = 4;
        zero_motion();
        field_49a = 0;
        field_7d0 = 0;
        phase_state_190 = 1;
        return;

    case 507:
    case 508:
        field_18c = 4;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        acceleration_y_100 = 0;
        field_49a = 0;
        field_7d0 = 0;
        phase_state_190 = 1;
        return;

    case 510:
    case 511:
        field_18c = 8;
        zero_motion();
        phase_state_190 = 1;
        field_49a = 0;
        field_7d0 = 0;
        field_7e0 = 0;
        return;

    case 512:
    case 513:
        velocity_x_f4 *= 0.2f;
        field_49a = 0;
        field_7d0 = 0;
        field_18c = 8;
        phase_state_190 = 1;
        velocity_y_f8 *= 0.2f;
        acceleration_y_100 = 0;
        field_7e0 = 0;
        return;

    case 520:
    case 521:
        field_18c = 1;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        return;

    case 522:
    case 523:
        velocity_x_f4 *= 0.2f;
        phase_state_190 = 0;
        field_49a = 0;
        field_18c = 1;
        velocity_y_f8 *= 0.2f;
        acceleration_y_100 = 0;
        return;

    case 525:
    case 526:
        field_18c = 5;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        return;

    case 530:
    case 531:
        field_18c = 9;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        return;

    case 540:
    case 541:
        field_18c = 2;
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 0;
        return;

    case 542:
    case 543:
        acceleration_y_100 = 0;
        field_18c = 2;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.1f;
        velocity_y_f8 *= 0.1f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 0;
        return;

    case 545:
    case 546:
        field_18c = 6;
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 1;
        return;

    case 547:
        field_18c = 2;
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_7f4 = 0;
        return;

    case 550:
    case 551:
        field_18c = 10;
        phase_state_190 = 0;
        phase_index_194 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 1;
        return;

    case 560:
    case 561:
        field_18c = 3;
        phase_index_194 = 1;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 562:
        field_18c = 3;
        field_7d6 = 0;
        field_7d2 = 0;
        acceleration_y_100 = 0;
        field_7d0 = 0;
        phase_state_190 = 0;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 565:
    case 566:
        if (skill_levels_6a4[1][3] >= 3) {
            select_sequence(1);
        }
        field_18c = 7;
        phase_index_194 = 1;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 567:
        field_18c = 7;
        phase_index_194 = 1;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 570:
        field_18c = 11;
        phase_index_194 = 1;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        if (skill_levels_6a4[2][3] >= 2) {
            select_sequence(1);
        }
        if (skill_levels_6a4[2][3] >= 4) {
            select_sequence(2);
        }
        return;

    case 571:
        field_18c = 11;
        phase_index_194 = 1;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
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
    case 602:
    case 605:
    case 606:
    case 656:
        phase_state_190 = 1;
        zero_motion();
        return;

    case 601:
    case 604:
    case 608:
    case 610:
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 1;
        zero_motion();
        return;

    case 651:
        acceleration_y_100 = 0;
        field_7d0 = 0;
        velocity_y_f8 *= 0.2f;
        field_7d2 = 0;
        phase_state_190 = 1;
        velocity_x_f4 *= 0.2f;
        return;

    case 603:
        field_7d0 = 0;
        field_7e0 = 0;
        field_7d2 = 0;
        phase_state_190 = 1;
        zero_motion();
        return;

    case 607:
    case 657:
        phase_state_190 = 1;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        return;

    case 609:
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        phase_state_190 = 0;
        phase_index_194 = 7;
        zero_motion();
        return;

    case 612:
    case 615:
        phase_state_190 = 1;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 1;
        return;

    case 613:
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 619:
        field_7d0 = 0;
        phase_state_190 = 1;
        zero_motion();
        return;

    case 700:
        return;

    case 701:
    case 702:
    case 703:
        if (field_49a == 0) {
            zero_motion();
        }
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
        velocity_x_f4 = 0;
        field_7d0 = 0;
        return;

    case 709:
        field_7d0 = 0;
        return;

    case 710:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        return;

    case 720:
    case 730:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7dc = 0;
        return;

    case 725:
        velocity_x_f4 = 4.0f;
        field_7d0 = 0;
        return;

    case 726:
        field_7d0 = 0;
        velocity_x_f4 = -4.0f;
        return;

    case 731:
        phase_state_190 = 0;
        zero_motion();
        field_7dc = 0;
        field_7d0 = 0;
        field_7e0 = y_f0;
        field_7e4 = 0;
        return;

    case 797:
        field_7d0 = 0;
        dispatch_character_wave_handle(50);
        return;

    case 798:
        field_7d0 = 0;
        dispatch_character_wave_handle(50);
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th123
