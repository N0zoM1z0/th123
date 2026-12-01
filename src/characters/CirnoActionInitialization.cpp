#include "battle/CommonFighterActionInitialization.hpp"

namespace th123 {

struct CirnoActionEntryView : CommonActionEntryView {
    void initialize_action_entry();
};

void CirnoActionEntryView::initialize_action_entry()
{
    switch (action_id_13c) {
    case 4:
        velocity_x_f4 = 6.0f;
        return;

    case 5:
        velocity_x_f4 = -5.0f;
        return;

    case 10:
        zero_motion();
        return;

    case 214:
    case 217:
        action_scratch()->reset();
        velocity_x_f4 = 0.0f;
        field_7d6 = 0;
        velocity_y_f8 = 0.0f;
        acceleration_y_100 = 0.6f;
        field_108 = 0.0f;
        field_10c = 95.0f;
        field_7dc = 12.0f;
        field_7ec = 0.0f;
        return;

    case 301:
    case 321:
        if (!field_49a) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 3;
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

    case 307:
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_7f4 = 1;
        acceleration_y_100 = 0.0f;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 308:
        phase_index_194 = 4;
        field_7d0 = 0;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.5f;
        velocity_y_f8 *= 0.2f;
        field_7f4 = 1;
        acceleration_y_100 = 0.2f;
        return;

    case 309:
        phase_index_194 = 1;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        field_7f4 = 1;
        acceleration_y_100 = 0.2f;
        return;

    case 310:
        acceleration_y_100 = 0.5f;
    case 306:
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 400:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7f4 = 1;
        return;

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
        phase_state_190 = 0;
        zero_motion();
        return;

    case 404:
    case 405:
        acceleration_y_100 = 0.05f;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 406:
    case 415:
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        acceleration_y_100 = 0.0f;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 408:
        velocity_x_f4 = 12.0f;
        field_49a = 0;
        velocity_y_f8 = 0.0f;
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 6;
        return;

    case 409:
        acceleration_y_100 = 0.35f;
        field_49a = 0;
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
        field_7f4 = 1;
    case 430:
    case 431:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        return;

    case 414:
        acceleration_y_100 = 0.0f;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 416:
        phase_state_190 = 0;
        acceleration_y_100 = 0.05f;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        field_7f4 = 1;
        return;

    case 418:
        velocity_x_f4 = 15.0f;
    case 300:
    case 303:
    case 322:
    case 330:
        if (!field_49a) {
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
        return;

    case 422:
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        acceleration_y_100 = 0.0f;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 432:
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        acceleration_y_100 = 0.0f;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 500:
    case 501:
        field_7d0 = 3;
        if (skill_levels_6a4[0][0] >= 1) {
            field_7d0 = 4;
        }
        if (skill_levels_6a4[0][0] >= 3) {
            field_7d0 = 5;
        }
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d6 = 0;
        field_18c = 0;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        field_7f4 = 1;
        return;

    case 502:
    case 503:
        field_7d0 = 3;
        if (skill_levels_6a4[0][0] >= 1) {
            field_7d0 = 4;
        }
        if (skill_levels_6a4[0][0] >= 3) {
            field_7d0 = 5;
        }
        acceleration_y_100 = 0.05f;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d6 = 0;
        field_18c = 0;
        velocity_x_f4 *= 0.15f;
        velocity_y_f8 *= 0.15f;
        phase_state_190 = 0;
        field_49a = 0;
        field_7f4 = 1;
        return;

    case 505:
    case 506:
        field_18c = 4;
        field_7d0 = 3;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d6 = 0;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        field_7f4 = 1;
        return;

    case 510:
    case 512:
        field_18c = 8;
        zero_motion();
        phase_index_194 = 0;
        phase_state_190 = 0;
        field_49a = 0;
        return;

    case 520:
    case 521:
        field_18c = 1;
        zero_motion();
        field_7d0 = 0;
        field_49a = 0;
        phase_state_190 = 1;
        field_7f4 = 1;
        return;

    case 525:
    case 526:
    case 527:
    case 528:
        field_18c = 5;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        phase_index_194 = 1;
        return;

    case 530:
    case 531:
    case 532:
    case 533:
        field_18c = 9;
        zero_motion();
        phase_index_194 = 1;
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
        field_7f4 = 1;
        return;

    case 542:
        phase_state_190 = 0;
        field_7f4 = 0;
        field_18c = 2;
        phase_index_194 = 1;
        return;

    case 545:
    case 546:
        field_18c = 6;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 547:
    case 548:
        field_18c = 6;
        phase_state_190 = 0;
        field_7f4 = 1;
        velocity_x_f4 *= 0.1f;
        velocity_y_f8 *= 0.1f;
        acceleration_y_100 = 0.0f;
        return;

    case 550:
    case 551:
        field_18c = 10;
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        return;

    case 560:
    case 561:
        field_18c = 3;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 562:
    case 563:
        acceleration_y_100 = 0.0f;
        field_18c = 3;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.1f;
        velocity_y_f8 *= 0.1f;
        return;

    case 565:
    case 566:
        field_18c = 7;
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 567:
    case 568:
        field_18c = 7;
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        acceleration_y_100 = 0.0f;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 570:
    case 571:
    case 572:
    case 573:
        field_18c = 11;
        field_7d0 = 0;
        phase_state_190 = 0;
        zero_motion();
        phase_index_194 = 1;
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
    case 650:
        field_7d0 = 3;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d6 = 0;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        return;

    case 601:
    case 602:
    case 652:
        phase_state_190 = 0;
        zero_motion();
        field_49a = 0;
        return;

    case 603:
    case 653:
        phase_state_190 = 0;
        zero_motion();
        field_49a = 0;
        phase_index_194 = 99;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        return;

    case 604:
    case 654:
        field_7d0 = 0;
        field_49a = 0;
        phase_state_190 = 0;
        zero_motion();
        return;

    case 605:
    case 606:
    case 655:
        field_49a = 0;
        phase_state_190 = 0;
        zero_motion();
        return;

    case 607:
        zero_motion();
        field_49a = 0;
        phase_state_190 = 0;
        field_7d0 = 0;
        phase_index_194 = 4;
        return;

    case 608:
    case 610:
    case 613:
    case 658:
    case 660:
    case 663:
        phase_state_190 = 0;
        zero_motion();
        return;

    case 707:
    case 720:
    case 722:
        zero_motion();
        return;

    case 708:
        zero_motion();
    case 797:
        field_7d0 = 0;
    case 721:
    case 725:
        return;

    case 710:
    case 712:
        zero_motion();
        face_opponent_and_flip_horizontal_velocity();
        return;

    case 711:
        velocity_x_f4 *= 0.25f;
        velocity_y_f8 *= 0.25f;
        face_opponent_and_flip_horizontal_velocity();
        return;

    case 730:
    case 732:
        field_7d0 = 0;
        field_7d2 = 0;
        zero_motion();
        return;

    case 731:
    case 733:
        field_7d0 = 0;
        field_7dc = 0.0f;
        field_7d2 = 0;
        zero_motion();
        return;

    case 780:
        field_7d0 = 30;
        field_7dc = 0.0f;
        return;

    case 798:
        field_7d0 = 0;
        dispatch_character_wave_handle(5);
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th123
