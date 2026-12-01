#include "battle/CommonFighterActionInitialization.hpp"

namespace th123 {

struct SanaeActionEntryView : CommonActionEntryView {
    void initialize_action_entry();

    unsigned char unknown_890[0x1c];
    unsigned char field_8ac;
    unsigned char field_8ad;
};

typedef char CheckSanae_8ac[offsetof(SanaeActionEntryView, field_8ac) == 0x8ac ? 1 : -1];
typedef char CheckSanae_8ad[offsetof(SanaeActionEntryView, field_8ad) == 0x8ad ? 1 : -1];

void SanaeActionEntryView::initialize_action_entry()
{
    switch (action_id_13c) {
    case 4:
        velocity_x_f4 = 6.0f;
        return;

    case 5:
        velocity_x_f4 = -5.0f;
        return;

    case 214:
        action_scratch()->reset();
        acceleration_y_100 = 0.6f;
        field_108 = 0.0f;
        field_10c = 95.0f;
        field_7dc = 3.0f;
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
        field_7dc = 12.0f;
        field_7d6 = 0;
        field_7ec = 0.0f;
        return;

    case 300:
    case 301:
    case 303:
    case 321:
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
        velocity_y_f8 = 0.0f;
        velocity_x_f4 = 10.0f;
        acceleration_y_100 = 0.0f;
    case 320:
        field_49a = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 307:
    case 309:
        phase_index_194 = 1;
    case 613:
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 308:
        phase_index_194 = 1;
        velocity_x_f4 *= 0.5f;
        phase_state_190 = 0;
        return;

    case 310:
        acceleration_y_100 = 0.5f;
    case 306:
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 322:
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 0;
        return;

    case 400:
    case 401:
    case 402:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7dc = 0.0f;
        field_7d2 = 0;
        field_8ac = 0;
        field_7f4 = 1;
        return;

    case 404:
    case 406:
        acceleration_y_100 = 0.0f;
        field_8ac = 0;
        field_7dc = 0.0f;
        field_7d2 = 0;
        field_7d0 = 0;
        phase_state_190 = 0;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 408:
        field_49a = 0;
        velocity_x_f4 = 10.0f;
        phase_state_190 = 0;
        phase_index_194 = 3;
        return;

    case 409:
        acceleration_y_100 = 0.35f;
        field_49a = 0;
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 410:
    case 411:
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 412:
        phase_state_190 = 0;
        zero_motion();
        field_8ad = 0;
        field_7f4 = 0;
        field_7d0 = 0;
        return;

    case 413:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        return;

    case 414:
        acceleration_y_100 = 0.05f;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        field_7f4 = 1;
        velocity_y_f8 *= 0.2f;
        return;

    case 415:
        acceleration_y_100 = 0.05f;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 416:
        acceleration_y_100 = 0.05f;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.1f;
        field_8ad = 0;
        velocity_y_f8 *= 0.1f;
        field_7f4 = 0;
        return;

    case 417:
        acceleration_y_100 = 0.05f;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.1f;
        velocity_y_f8 *= 0.1f;
        return;

    case 418:
        phase_index_194 = 2;
        velocity_x_f4 = 8.0f;
        phase_state_190 = 0;
        return;

    case 500:
    case 501:
        field_18c = 0;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        return;

    case 504:
        field_18c = 0;
        zero_motion();
        velocity_x_f4 = 10.0f;
        field_49a = 0;
        velocity_y_f8 = 10.0f;
        field_7d0 = 0;
        phase_index_194 = 1;
        phase_state_190 = 1;
        acceleration_y_100 = 0.55f;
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
        field_18c = 8;
        field_7d0 = 0;
        zero_motion();
        field_49a = 0;
        phase_state_190 = 1;
        field_7f4 = 1;
        return;

    case 512:
    case 513:
        acceleration_y_100 = 0.0f;
        field_18c = 8;
        field_7d0 = 0;
        velocity_x_f4 *= 0.25f;
        velocity_y_f8 *= 0.25f;
        field_49a = 0;
        phase_state_190 = 1;
        field_7f4 = 1;
        return;

    case 520:
    case 521:
        field_18c = 1;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        return;

    case 525:
    case 526:
        field_18c = 5;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        return;

    case 527:
    case 528:
        acceleration_y_100 = 0.0f;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.1f;
        field_49a = 0;
        velocity_y_f8 *= 0.1f;
        field_18c = 5;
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
        phase_index_194 = 1;
        zero_motion();
        return;

    case 542:
    case 543:
        acceleration_y_100 = 0.0f;
        field_18c = 2;
        phase_index_194 = 1;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.1f;
        velocity_y_f8 *= 0.1f;
        return;

    case 545:
    case 546:
        field_18c = 6;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 0;
        return;

    case 547:
    case 548:
        acceleration_y_100 = 0.0f;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        field_7f4 = 0;
        velocity_y_f8 *= 0.2f;
        field_18c = 6;
        return;

    case 550:
    case 551:
    case 552:
    case 553:
        field_18c = 10;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 0;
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
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 565:
    case 566:
        field_18c = 7;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 570:
    case 571:
        field_18c = 11;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 572:
    case 573:
        acceleration_y_100 = 0.0f;
        field_18c = 11;
        field_7d6 = 0;
        field_7d2 = 0;
        field_7d0 = 0;
        phase_state_190 = 0;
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
        field_7dc = 0.0f;
        phase_state_190 = 1;
        field_49a = 0;
        field_7e0 = 50.0f;
        zero_motion();
        return;

    case 601:
    case 651:
        field_7dc = 0.0f;
    case 603:
    case 604:
    case 606:
    case 607:
        zero_motion();
        field_49a = 0;
        return;

    case 602:
        field_7dc = 200.0f;
        zero_motion();
        field_49a = 0;
        return;

    case 605:
        zero_motion();
        field_49a = 0;
        phase_index_194 = 1;
        phase_state_190 = 0;
        return;

    case 608:
    case 611:
    case 658:
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 1;
        zero_motion();
        return;

    case 610:
        field_7dc = 0.0f;
        field_7e0 = 0.0f;
        field_7d0 = 0;
        phase_state_190 = 0;
        zero_motion();
        field_188 = 0;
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

    case 619:
    case 730:
    case 732:
        field_7d0 = 0;
        field_7d2 = 0;
        zero_motion();
        return;

    case 707:
    case 722:
        zero_motion();
        return;

    case 708:
        zero_motion();
        field_7d0 = 0;
        return;

    case 710:
    case 711:
    case 720:
    case 721:
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        return;

    case 731:
    case 733:
        field_7d0 = 0;
        field_7dc = 0.0f;
        field_7d2 = 0;
        zero_motion();
        return;

    case 797:
        field_7d0 = 0;
        dispatch_character_wave_handle(5);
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
