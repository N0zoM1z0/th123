#include "battle/CommonFighterActionInitialization.hpp"

namespace th123 {

struct MeilingActionEntryView : CommonActionEntryView {
    void initialize_action_entry();
};

void MeilingActionEntryView::initialize_action_entry()
{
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
        velocity_x_f4 = 0.0f;
        field_7d6 = 0;
        velocity_y_f8 = 0.0f;
        acceleration_y_100 = 0.6f;
        field_108 = 0.0f;
        field_10c = 95.0f;
        field_7dc = 12.0f;
        field_7ec = 0.0f;
        return;

    case 300:
        if (!field_49a) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 301:
        if (!field_49a) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 303:
        if (!field_49a) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 321:
        if (!field_49a) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 322:
        if (!field_49a) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 323:
        if (!field_49a) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 324:
        if (!field_49a) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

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
        velocity_x_f4 = 15.0f;
        field_49a = 0;
        velocity_y_f8 = 0.0f;
        phase_state_190 = 0;
        phase_index_194 = 1;
        acceleration_y_100 = 0.0f;
        return;

    case 306:
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 307:
    case 308:
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 309:
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_7f4 = 1;
        zero_motion();
        return;

    case 310:
        acceleration_y_100 = 0.5f;
        field_7d0 = 0;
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
    case 410:
    case 411:
        phase_state_190 = 1;
        zero_motion();
        field_7f4 = 1;
        return;

    case 402:
        phase_state_190 = 1;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        return;

    case 404:
        phase_state_190 = 1;
        field_7f4 = 1;
        return;

    case 405:
    case 406:
        phase_state_190 = 1;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        acceleration_y_100 = 0.0f;
        return;

    case 408:
        velocity_x_f4 = 15.0f;
        field_49a = 0;
        velocity_y_f8 = 0.0f;
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 409:
        acceleration_y_100 = 0.35f;
        field_49a = 0;
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 412:
        phase_state_190 = 1;
        zero_motion();
        return;

    case 414:
    case 416:
        acceleration_y_100 = 0.0f;
        phase_state_190 = 1;
        velocity_x_f4 *= 0.2f;
        field_7f4 = 1;
        velocity_y_f8 *= 0.2f;
        return;

    case 415:
        phase_state_190 = 1;
        acceleration_y_100 = 0.0f;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 418:
        velocity_x_f4 = 15.0f;
        if (!field_49a) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 500:
    case 501:
        field_18c = 0;
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_49a = 0;
        if (skill_levels_6a4[0][0] >= 3) {
            select_sequence(3);
        }
        return;

    case 504:
        field_18c = 0;
        zero_motion();
        velocity_x_f4 = 10.0f;
        field_49a = 0;
        velocity_y_f8 = 10.0f;
        field_7d0 = 0;
        acceleration_y_100 = 0.55f;
        phase_index_194 = 1;
        phase_state_190 = 1;
        return;

    case 505:
    case 506:
        field_18c = 4;
        zero_motion();
        field_7dc = 0.0f;
        phase_index_194 = 0;
        field_49a = 0;
        phase_state_190 = 1;
        return;

    case 510:
    case 511:
    case 512:
    case 513:
        field_18c = 8;
        phase_state_190 = 0;
        phase_index_194 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 520:
    case 521:
        field_18c = 1;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        phase_index_194 = 1;
        return;

    case 525:
    case 526:
        field_18c = 5;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        phase_index_194 = 1;
        return;

    case 530:
    case 531:
        field_18c = 9;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        return;

    case 540:
    case 541:
        field_18c = 2;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 545:
    case 546:
        field_18c = 6;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 550:
    case 551:
        field_7dc = 25.0f;
        field_18c = 10;
        phase_state_190 = 0;
        zero_motion();
        phase_index_194 = 1;
        return;

    case 560:
    case 561:
        field_7d0 = 0;
        field_18c = 3;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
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
        acceleration_y_100 = 0.0f;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 570:
    case 571:
        field_18c = 11;
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7dc = 0.0f;
        field_7d2 = 0;
        field_7f4 = 1;
        return;

    case 572:
    case 573:
        field_7dc = 0.0f;
        field_18c = 11;
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        acceleration_y_100 = 0.0f;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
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
        phase_state_190 = 0;
        field_7d0 = 0;
        phase_index_194 = 1;
        zero_motion();
        return;

    case 601:
        field_7dc = 0.0f;
        phase_state_190 = 0;
        field_7e0 = 0.0f;
        field_7d0 = 0;
        field_7e4 = 0.0f;
        phase_index_194 = 1;
        zero_motion();
        return;

    case 602:
    case 603:
    case 608:
    case 611:
        phase_state_190 = 0;
        zero_motion();
        return;

    case 604:
    case 605:
        phase_state_190 = 0;
        phase_index_194 = 1;
        zero_motion();
        return;

    case 606:
        field_7d0 = 0;
        field_7dc = 0.0f;
        phase_state_190 = 0;
        phase_index_194 = 1;
        zero_motion();
        return;

    case 607:
        field_7d0 = 0;
        field_7d2 = 0;
        field_7dc = 0.0f;
        phase_state_190 = 0;
        phase_index_194 = 1;
        zero_motion();
        return;

    case 609:
        phase_index_194 = 1;
        phase_state_190 = 0;
        zero_motion();
        field_7dc = 0.0f;
        field_7e0 = 0.0f;
        return;

    case 710:
    case 711:
    case 720:
    case 721:
        phase_state_190 = 0;
        zero_motion();
        phase_index_194 = 0;
        return;

    case 712:
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        field_7d8 = 0;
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
        velocity_y_f8 = 0.0f;
        acceleration_y_100 = 0.5f;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th123
