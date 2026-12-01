#include "battle/CommonFighterActionInitialization.hpp"

namespace th123 {

unsigned int selector_random_roll(unsigned int modulus);

struct SuikaActionEntryView : CommonActionEntryView {
    void initialize_action_entry();
};

void SuikaActionEntryView::initialize_action_entry()
{
    switch (action_id_13c) {
    case 4:
        velocity_x_f4 = 5.5f;
        return;

    case 5:
        velocity_x_f4 = -5.5f;
        return;

    case 217:
        action_scratch()->reset();
    case 214:
        field_7d6 = 0;
        velocity_x_f4 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0.6f;
        field_108 = 0;
        field_10c = 72.0f;
        field_7dc = 9.0f;
        field_7ec = 0;
        return;

    case 300:
    case 301:
    case 330:
        field_7f4 = 1;
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 302:
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        phase_index_194 = 1;
        field_7f4 = 1;
        return;

    case 303:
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
        velocity_x_f4 = 9.0f;
        phase_index_194 = 2;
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
        acceleration_y_100 = 0;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 308:
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 309:
        phase_index_194 = 1;
        phase_state_190 = 0;
        if (velocity_x_f4 > 8.0f) {
            velocity_x_f4 = 8.0f;
        }
        if (velocity_x_f4 < -8.0f) {
            velocity_x_f4 = -8.0f;
        }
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
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 321:
    case 322:
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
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
        phase_state_190 = 0;
        zero_motion();
        field_7d6 = 0;
        field_7d2 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 402:
        phase_state_190 = 0;
        phase_index_194 = 1;
        zero_motion();
        field_7d6 = 0;
        field_7d2 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 404:
    case 405:
    case 406:
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7f4 = 1;
        acceleration_y_100 = 0;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 408:
        velocity_x_f4 = 10.0f;
        field_49a = 0;
        field_7d0 = 0;
        phase_state_190 = 0;
        velocity_y_f8 = 0;
        phase_index_194 = 3;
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
        field_7d2 = 0;
        field_7f4 = 1;
        return;

    case 411:
    case 412:
        phase_state_190 = 0;
        zero_motion();
        field_7d2 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 414:
        phase_state_190 = 0;
        acceleration_y_100 = 0;
        field_7d2 = 0;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        field_7f4 = 1;
        return;

    case 415:
    case 416:
        field_7d0 = 0;
        phase_state_190 = 0;
        acceleration_y_100 = 0;
        field_7d2 = 0;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        field_7f4 = 1;
        return;

    case 418:
        velocity_x_f4 = 10.0f;
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 500:
    case 501:
        field_7f4 = 1;
        field_18c = 0;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_188 = 0;
        phase_index_194 = 1;
        field_538 = 0;
        return;

    case 505:
    case 506:
        field_18c = 4;
        field_7f4 = 1;
        zero_motion();
        phase_index_194 = 0;
        phase_state_190 = 1;
        field_49a = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        return;

    case 507:
    case 508:
        velocity_x_f4 *= 0.1f;
        field_18c = 4;
        field_7f4 = 1;
        velocity_y_f8 *= 0.1f;
        acceleration_y_100 = 0.025f;
        phase_index_194 = 0;
        phase_state_190 = 1;
        field_49a = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        return;

    case 510:
    case 511:
    case 512:
    case 513:
        field_7f4 = 1;
        field_18c = 8;
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_7d0 = 0;
        field_49a = 0;
        field_7d2 = 0;
        return;

    case 520:
    case 521:
        field_18c = 1;
        zero_motion();
        phase_index_194 = 0;
        if (skill_levels_6a4[0][1] >= 2) {
            phase_index_194 = 1;
        }
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 522:
    case 523:
        field_18c = 1;
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 525:
    case 526:
        field_18c = 5;
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 530:
    case 531:
        field_18c = 9;
        zero_motion();
        phase_index_194 = 0;
        field_49a = 0;
        phase_state_190 = 1;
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
        velocity_y_f8 *= 0.2f;
        velocity_x_f4 *= 0.2f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 0;
        return;

    case 545:
    case 546:
    case 547:
    case 548:
        field_7e8 = 0;
        field_7ec = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_18c = 6;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 550:
    case 551:
        field_7d0 = 0;
        field_7d2 = 0;
        field_18c = 10;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 560:
    case 561:
        field_18c = 3;
        phase_state_190 = 1;
        zero_motion();
        field_7f4 = 1;
        return;

    case 565:
    case 566:
        field_18c = 7;
        phase_state_190 = 1;
        zero_motion();
        field_7d6 = 0;
        field_7d2 = 0;
        field_7d0 = 0;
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
        field_7d0 = 0;
        field_7d2 = 0;
        phase_index_194 = 0;
        phase_state_190 = 0;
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
    case 650:
        phase_state_190 = 1;
        zero_motion();
        field_7d0 = 0;
        return;

    case 601:
    case 604:
        phase_index_194 = 1;
        phase_state_190 = 0;
        zero_motion();
        return;

    case 602:
        field_7d0 = 0;
        field_7dc = 1.0f;
        phase_index_194 = 1;
        phase_state_190 = 0;
        zero_motion();
        return;

    case 603:
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        zero_motion();
        return;

    case 605:
    case 730:
        field_7d0 = 0;
        field_7dc = 2.0f;
        phase_index_194 = 1;
        phase_state_190 = 0;
        zero_motion();
        return;

    case 606:
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        return;

    case 607:
        zero_motion();
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 608:
        field_7d0 = 0;
        field_7d2 = 0;
        phase_index_194 = 0;
        phase_state_190 = 0;
        zero_motion();
        return;

    case 612:
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        zero_motion();
        return;

    case 615:
        phase_state_190 = 1;
        zero_motion();
        field_7d8 = 0;
        field_7d6 = 0;
        field_7d2 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 613:
        phase_state_190 = 0;
        field_7f4 = 1;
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
    case 710:
    case 711:
    case 720:
        zero_motion();
        return;

    case 705:
        velocity_x_f4 = 6.0f;
        return;

    case 706:
        velocity_x_f4 = -6.0f;
        return;

    case 708:
        field_7d0 = 0;
        velocity_x_f4 = 0;
        return;

    case 709:
        field_7d0 = 0;
        return;

    case 740:
        field_7dc = 0;
        field_7d0 = 0;
        field_7e0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7e8 = 0;
        phase_index_194 = 0;
        phase_state_190 = 0;
        zero_motion();
        return;

    case 751:
        zero_motion();
        field_7dc = 0;
        phase_index_194 = 0;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        return;

    case 795:
        field_7dc = 200.0f;
        field_7d4 = 0;
        dispatch_character_wave_handle(19);
        return;

    case 797:
    case 798: {
        float payload[3];
        velocity_y_f8 = 3.0f;
        field_7d4 = 0;
        acceleration_y_100 = 0.1f;
        dispatch_character_wave_handle(19);
        for (float index = 0; index < 8.0f; index += 1.0f) {
            payload[0] = static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(40))) + (index * 45.0 - 20.0));
            payload[1] = static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(12))) + 16.0);
            payload[2] = 0;
            spawn_owned_object(999, x_ec, static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1, payload, 3);
        }
        return;
    }

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th123
