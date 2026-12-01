#include "battle/CommonFighterActionInitialization.hpp"

namespace th123 {

struct IkuActionEntryView : CommonActionEntryView {
    void initialize_action_entry();
};

void IkuActionEntryView::initialize_action_entry()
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
    case 301:
    case 303:
    case 321:
    case 322:
    case 323:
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
        velocity_y_f8 = 0;
        velocity_x_f4 = 8.5f;
        acceleration_y_100 = 0;
        field_49a = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 320:
        field_49a = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 306:
        phase_state_190 = 0;
        field_7d0 = 0;
        phase_index_194 = 1;
        return;

    case 307:
    case 308:
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 309:
        phase_index_194 = 4;
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 310:
        velocity_x_f4 = 0;
        phase_state_190 = 0;
        velocity_y_f8 = 0;
        field_7d0 = 0;
        phase_index_194 = 99;
        acceleration_y_100 = 0.5f;
        return;

    case 400:
    case 401:
    case 402:
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 404:
    case 406:
        phase_state_190 = 0;
        acceleration_y_100 = 0;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 408:
        velocity_x_f4 = 12.5f;
        velocity_y_f8 = 0;
        phase_index_194 = 1;
        field_49a = 0;
        phase_state_190 = 0;
        field_7d0 = 0;
        return;

    case 409:
        acceleration_y_100 = 0.35f;
        phase_index_194 = 1;
        field_49a = 0;
        phase_state_190 = 0;
        field_7d0 = 0;
        return;

    case 410:
        phase_state_190 = 0;
        zero_motion();
        field_7d6 = 0;
        field_7d8 = 0;
        field_7d2 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 411:
        phase_state_190 = 0;
        zero_motion();
        field_7d6 = 0;
        field_7d2 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 412:
        phase_state_190 = 0;
        zero_motion();
        field_7d6 = 0;
        field_7d8 = 0;
        field_7d2 = 0;
        field_7d0 = 0;
        return;

    case 414:
        acceleration_y_100 = 0;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7d2 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        velocity_y_f8 *= 0.2f;
        return;

    case 415:
        field_7d6 = 0;
        acceleration_y_100 = 0;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        phase_state_190 = 0;
        field_7d2 = 0;
        field_7d0 = 0;
        velocity_y_f8 *= 0.2f;
        return;

    case 416:
    case 417:
        acceleration_y_100 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        velocity_x_f4 *= 0.15f;
        phase_state_190 = 0;
        field_7d2 = 0;
        field_7d0 = 0;
        velocity_y_f8 *= 0.15f;
        return;

    case 418:
        velocity_x_f4 = 10.5f;
        phase_index_194 = 1;
        phase_state_190 = 0;
        return;

    case 500:
        field_18c = 0;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        phase_index_194 = 4;
        return;

    case 501:
        field_18c = 0;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        phase_index_194 = 6;
        return;

    case 505:
    case 506:
        field_18c = 4;
        zero_motion();
        phase_index_194 = 0;
        field_49a = 0;
        field_7d0 = 0;
        phase_state_190 = 1;
        field_7f4 = 1;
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

    case 520:
    case 521:
        field_18c = 1;
        zero_motion();
        field_7d0 = 0;
        field_49a = 0;
        phase_state_190 = 0;
        field_49d = 0;
        phase_index_194 = 1;
        if (skill_levels_6a4[0][1] >= 1) {
            select_sequence(1);
        }
        if (skill_levels_6a4[0][1] >= 3) {
            select_sequence(2);
        }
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

    case 527:
    case 528:
        velocity_x_f4 *= 0.2f;
        phase_index_194 = 0;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        field_18c = 5;
        velocity_y_f8 *= 0.2f;
        acceleration_y_100 = 0;
        return;

    case 530: {
        field_18c = 9;
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        if (skill_levels_6a4[2][1] >= 3) {
            select_sequence(4);
            float params[3] = { 0, 0, 4.0f };
            spawn_owned_object(821, x_ec, static_cast<float>(y_f0 + 100.0), facing_104, 1, params, 3);
        }
        return;
    }

    case 531: {
        field_18c = 9;
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        if (skill_levels_6a4[2][1] >= 3) {
            select_sequence(4);
            float params[3] = { 0, 0, 4.0f };
            spawn_owned_object(821, x_ec, static_cast<float>(y_f0 + 100.0), facing_104, 1, params, 3);
        }
        return;
    }

    case 540:
    case 541:
        field_18c = 2;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 0;
        return;

    case 545:
    case 546:
        field_18c = 6;
        phase_state_190 = 0;
        zero_motion();
        if (skill_levels_6a4[1][2] >= 2) {
            select_sequence(1);
        }
        if (skill_levels_6a4[1][2] >= 4) {
            select_sequence(2);
        }
        return;

    case 547:
        phase_state_190 = 0;
        field_7f4 = 0;
        field_18c = 2;
        phase_index_194 = 1;
        return;

    case 550:
    case 551:
        field_18c = 10;
        zero_motion();
        phase_index_194 = 0;
        phase_state_190 = 0;
        field_49a = 0;
        field_7f4 = 1;
        return;

    case 560:
    case 561:
    case 562:
    case 563:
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
        field_7d4 = 0;
        field_7d2 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 567:
    case 568:
        field_18c = 7;
        field_7d4 = 0;
        acceleration_y_100 = 0;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        phase_state_190 = 0;
        field_7d2 = 0;
        field_7d0 = 0;
        velocity_y_f8 *= 0.2f;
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

    case 599:
        phase_state_190 = 1;
        zero_motion();
        field_7d6 = 0;
        field_7d8 = 0;
        field_7d2 = 0;
        field_7d0 = 0;
        return;

    case 600:
    case 602:
    case 606:
    case 611:
    case 650:
    case 661:
    case 710:
    case 720:
        phase_state_190 = 0;
        zero_motion();
        return;

    case 601:
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        phase_index_194 = 99;
        return;

    case 603:
        phase_state_190 = 1;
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

    case 607:
        zero_motion();
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 608:
        phase_state_190 = 0;
        zero_motion();
        if (field_13e == 3) {
            phase_index_194 = 1;
            emit_effect(69, x_ec, static_cast<float>(y_f0 + 100.0), facing_104, 1);
            field_4a6 = 10;
        }
        if (field_13e == 4) {
            phase_index_194 = 4;
            emit_effect(69, x_ec, static_cast<float>(y_f0 + 100.0), facing_104, 1);
            field_4a6 = 10;
        }
        return;

    case 609:
    case 610:
    case 660:
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 1;
        zero_motion();
        return;

    case 612:
    case 615:
        phase_state_190 = 1;
        zero_motion();
        field_7d6 = 0;
        field_7d8 = 0;
        field_7d2 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 613:
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 730:
        phase_state_190 = 0;
        zero_motion();
        field_7d4 = 0;
        return;

    case 740:
        zero_motion();
        field_7d6 = 0;
        field_7d8 = 0;
        field_7d2 = 0;
        field_7d0 = 0;
        return;

    case 780:
        zero_motion();
        return;

    case 781:
        field_7dc = 13.0f;
        field_7d2 = 0;
        field_7e0 = 200.0f;
        field_7d0 = 0;
        return;

    case 797:
    case 798:
        velocity_x_f4 = 10.0f;
        velocity_y_f8 = -5.0f;
        acceleration_y_100 = -0.12f;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th123
