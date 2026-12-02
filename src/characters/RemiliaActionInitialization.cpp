// TH123 JP1.10a 0x0059AAA0: complete action initializer, independently reviewed.
#include "battle/CommonFighterActionInitialization.hpp"
namespace th123 { struct RemiliaActionEntryView : CommonActionEntryView { void initialize_action_entry(); }; }

namespace th123 {

void RemiliaActionEntryView::initialize_action_entry()
{
    switch (action_id_13c) {
    case 4:
        velocity_x_f4 = 6.5f;
        return;

    case 5:
        velocity_x_f4 = -6.5f;
        return;

    case 214:
        velocity_x_f4 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0.6f;
        field_108 = 0;
        field_10c = 75.0f;
        field_7dc = 25.0f;
        field_7d6 = 0;
        field_7ec = 0;
        return;

    case 217:
        action_scratch()->reset();
        velocity_x_f4 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0.6f;
        field_108 = 0;
        field_10c = 95.0f;
        field_7dc = 17.5f;
        field_7d6 = 0;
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
    case 325:
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 307:
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 308:
    case 309:
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 310:
        velocity_x_f4 = 0;
        field_7d0 = 0;
        phase_index_194 = 99;
        phase_state_190 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0.5f;
        return;

    case 320:
        field_49a = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 321:
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 2;
        return;

    case 400:
    case 401:
    case 402:
    case 410:
    case 411:
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 404:
    case 406:
        phase_state_190 = 0;
        field_7f4 = 1;
        acceleration_y_100 = 0;
        velocity_x_f4 *= 0.2f;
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

    case 412:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        return;

    case 414:
        acceleration_y_100 = 0.025f;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 1;
        velocity_y_f8 *= 0.2f;
        return;

    case 415:
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        acceleration_y_100 = 0.025f;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 416:
        phase_state_190 = 0;
        field_7f4 = 1;
        acceleration_y_100 = 0.025f;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 418:
        velocity_x_f4 = 17.5f;
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 500:
    case 501:
        field_7d0 = 0;
        field_18c = 0;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        phase_index_194 = 1;
        return;

    case 505:
    case 506:
        field_18c = 4;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        phase_index_194 = 1;
        field_7f4 = 1;
        return;

    case 510:
    case 511:
        field_18c = 8;
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_49a = 0;
        if (skill_levels_6a4[2][0] >= 2) {
            select_sequence(3);
        }
        if (skill_levels_6a4[2][0] >= 4) {
            select_sequence(4);
        }
        return;

    case 520:
    case 521:
        field_18c = 1;
        field_7f4 = 1;
        zero_motion();
        phase_state_190 = 1;
        field_49a = 0;
        return;

    case 525:
    case 526:
    case 527:
    case 528:
        field_18c = 5;
        field_7d0 = 0;
        field_7f4 = 1;
        zero_motion();
        field_49a = 0;
        phase_state_190 = 1;
        return;

    case 530:
    case 531:
        field_18c = 9;
        zero_motion();
        phase_index_194 = 0;
        field_49a = 0;
        phase_state_190 = 1;
        field_7f4 = 1;
        return;

    case 540:
    case 541:
        field_7d0 = 0;
        phase_index_194 = 4;
        field_18c = 2;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        if (skill_levels_6a4[0][2] >= 1) {
            field_51c = 2;
        }
        return;

    case 542:
    case 547:
        field_18c = 2;
        phase_index_194 = 1;
        phase_state_190 = 0;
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
        field_7f4 = 0;
        return;

    case 550:
    case 551:
        field_18c = 10;
        phase_index_194 = 0;
        phase_state_190 = 0;
        zero_motion();
        return;

    case 560:
    case 561:
        field_18c = 3;
        phase_index_194 = 1;
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        return;

    case 565:
    case 566:
        field_18c = 7;
        phase_state_190 = 0;
        zero_motion();
        phase_index_194 = 1;
        field_7f4 = 1;
        return;

    case 567:
        field_18c = 7;
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        acceleration_y_100 = 0;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 570:
    case 571:
        field_18c = 11;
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
        field_7dc = 240.0f;
        phase_state_190 = 1;
        zero_motion();
        return;

    case 601:
    case 604:
        phase_state_190 = 1;
        zero_motion();
        return;

    case 602:
    case 605:
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 0;
        phase_index_194 = 20;
        zero_motion();
        return;

    case 603:
        phase_state_190 = 1;
        field_7dc = 320.0f;
        zero_motion();
        return;

    case 606:
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        zero_motion();
        return;

    case 607:
    case 710:
    case 711:
        phase_state_190 = 1;
        zero_motion();
        field_7dc = 0;
        field_7e4 = 0;
        return;

    case 608:
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 1;
        zero_motion();
        return;

    case 609:
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        zero_motion();
        return;

    case 610:
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 1;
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

    case 707:
        zero_motion();
        return;

    case 708:
        velocity_x_f4 = 0;
        field_7d0 = 0;
        return;

    case 709:
        field_7d0 = 0;
        return;

    case 720:
    case 721:
        phase_state_190 = 0;
        phase_index_194 = 1;
        zero_motion();
        field_7d0 = 0;
        return;

    case 730:
    case 731:
    case 740:
        phase_state_190 = 0;
        phase_index_194 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        return;

    case 797:
        zero_motion();
        velocity_x_f4 = 12.0f;
        field_7d0 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0.5f;
        return;

    case 798:
        zero_motion();
        velocity_x_f4 = 12.0f;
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
