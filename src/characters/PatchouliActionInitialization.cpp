#include "battle/CommonFighterActionInitialization.hpp"

namespace th123 {

struct PatchouliActionEntryView : CommonActionEntryView {
    void initialize_action_entry();
};

void PatchouliActionEntryView::initialize_action_entry()
{
    float payload547[3];
    switch (action_id_13c) {
    case 4:
        velocity_x_f4 = 4.0f;
        return;

    case 5:
        velocity_x_f4 = -4.0f;
        return;

    case 197:
        velocity_x_f4 = 11.0f;
        return;

    case 198:
        velocity_x_f4 = -11.0f;
        return;

    case 214:
        action_scratch()->reset();
        velocity_x_f4 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0.6f;
        field_7d6 = 0;
        field_7dc = 9.0f;
        field_7ec = 0;
        return;

    case 217:
        action_scratch()->reset();
        velocity_x_f4 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0.6f;
        field_108 = 0;
        field_10c = 95.0f;
        field_7d6 = 0;
        field_7dc = 9.0f;
        field_7ec = 0;
        return;

    case 300:
    case 301:
    case 330:
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        field_7f4 = 1;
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

    case 303:
    case 321:
    case 322:
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 304:
        field_49a = 0;
        phase_index_194 = 1;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 305:
        field_49a = 0;
        velocity_x_f4 = 10.0f;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 306:
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 3;
        return;

    case 307:
        phase_index_194 = 1;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        field_7f4 = 1;
        acceleration_y_100 = 0;
        return;

    case 308:
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 309:
        phase_index_194 = 0;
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
        field_7d0 = 0;
        zero_motion();
        field_49a = 0;
        phase_state_190 = 0;
        phase_index_194 = 3;
        return;

    case 400:
    case 401:
    case 402:
    case 407:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        return;

    case 404:
    case 406:
    case 409:
    case 415:
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        acceleration_y_100 = 0;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 408:
        velocity_y_f8 = 0;
        field_7d0 = 0;
        field_49a = 0;
        velocity_x_f4 = 10.0f;
        phase_state_190 = 0;
        phase_index_194 = 3;
        acceleration_y_100 = 0;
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

    case 411:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7f4 = 1;
        return;

    case 412:
        phase_state_190 = 1;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        return;

    case 414:
        acceleration_y_100 = 0;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 1;
        velocity_y_f8 *= 0.2f;
        return;

    case 416:
        phase_state_190 = 0;
        field_7d8 = 0;
        phase_index_194 = 1;
        return;

    case 418:
        velocity_x_f4 = 8.5f;
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 500:
    case 501:
    case 502:
    case 503:
        field_7f4 = 1;
        field_18c = 0;
        zero_motion();
        field_49a = 0;
        phase_state_190 = 1;
        return;

    case 505:
    case 506:
        field_18c = 5;
        field_7f4 = 1;
        zero_motion();
        field_49a = 0;
        field_7d0 = 0;
        phase_state_190 = 1;
        return;

    case 507:
    case 508:
        acceleration_y_100 = 0;
        field_18c = 5;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        field_49a = 0;
        field_7d0 = 0;
        phase_state_190 = 1;
        return;

    case 510:
    case 511:
        field_18c = 10;
        field_7f4 = 1;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        return;

    case 520:
    case 521:
        field_18c = 1;
        zero_motion();
        field_49a = 0;
        field_7d0 = 0;
        phase_state_190 = 1;
        return;

    case 525:
    case 526:
        field_18c = 6;
        zero_motion();
        phase_index_194 = 0;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 527:
    case 528:
        acceleration_y_100 = 0;
        phase_index_194 = 0;
        velocity_x_f4 *= 0.2f;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        field_18c = 6;
        velocity_y_f8 *= 0.2f;
        return;

    case 530:
    case 531:
        field_18c = 11;
        zero_motion();
        phase_index_194 = 0;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 532:
    case 533:
        velocity_x_f4 *= 0.2f;
        phase_index_194 = 0;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        field_18c = 11;
        velocity_y_f8 *= 0.2f;
        acceleration_y_100 = 0.025f;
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
    case 548: {
        acceleration_y_100 = 0.025f;
        velocity_x_f4 *= 0.1f;
        field_18c = 6;
        velocity_y_f8 *= 0.1f;
        phase_state_190 = 0;
        field_7f4 = 1;
        payload547[0] = 0;
        payload547[1] = 0;
        payload547[2] = 10.0f;
        spawn_owned_object(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, payload547, 3);
        return;
    }

    case 550:
    case 551:
        field_18c = 12;
        if (skill_levels_6a4[3][0] >= 2) {
            field_51c = 3;
        }
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 560:
    case 561:
        field_18c = 3;
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7e4 = 0;
        field_7d2 = 0;
        field_7f4 = 1;
        return;

    case 565:
    case 566:
        field_18c = 8;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 567:
    case 568:
        field_18c = 8;
        phase_state_190 = 0;
        field_7f4 = 1;
        acceleration_y_100 = 0;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 570:
    case 571:
        field_18c = 13;
        field_7f4 = 1;
        field_7d0 = 0;
        zero_motion();
        return;

    case 580:
    case 581:
        field_18c = 4;
        phase_state_190 = 1;
        zero_motion();
        field_7d0 = 0;
        field_7e4 = 0;
        field_7d2 = 0;
        field_7f4 = 1;
        return;

    case 585:
    case 586:
        field_18c = 9;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 590:
    case 591:
        field_18c = 14;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 600:
    case 604:
        phase_state_190 = 0;
        zero_motion();
        return;

    case 601:
    case 611:
    case 651:
    case 661:
        field_7d0 = 0;
        field_7dc = 10.0f;
        field_7d2 = 0;
        phase_state_190 = 0;
        zero_motion();
        return;

    case 602:
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 99;
        zero_motion();
        return;

    case 603:
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 0;
        zero_motion();
        return;

    case 605:
    case 606:
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        return;

    case 607:
        zero_motion();
        field_49a = 0;
        return;

    case 610:
        phase_state_190 = 1;
        zero_motion();
        return;

    case 612:
    case 613:
        phase_state_190 = 1;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        return;

    case 615:
        phase_state_190 = 1;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 1;
        return;

    case 690:
        emit_effect(71, x_ec, static_cast<float>(y_f0 + 100.0), static_cast<unsigned char>(facing_104), 1);
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 1;
        zero_motion();
        call_489ac0();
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
        velocity_x_f4 = 0;
        field_7d0 = 0;
        return;

    case 709:
        field_7d0 = 0;
        return;

    case 721: {
        const double y = y_f0;
        if (stage_surface_height_at_x() >= y) {
            zero_motion();
        }
        return;
    }

    case 730:
        zero_motion();
        field_6f5 = 1;
        finalize_sequence_entry(-1);
        publish_texture_state(2, -1);
        copy_action_word_176_to_174();
        field_820 = 0;
        field_81e = 1;
        field_81a = 0;
        field_81c = 0;
        field_818 = 0;
        dispatch_event(23);
        return;

    case 797:
        zero_motion();
        acceleration_y_100 = 0.4f;
        field_7d0 = 0;
        return;

    case 798:
        zero_motion();
        acceleration_y_100 = 0.4f;
        field_7d0 = 0;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th123
