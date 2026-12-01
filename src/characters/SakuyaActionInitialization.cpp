#include "battle/CommonFighterActionInitialization.hpp"
namespace th123 {
struct SakuyaActionEntryView : CommonActionEntryView {
    void initialize_action_entry();
    unsigned char unknown_890[0xc];
    unsigned char field_89c;
};
typedef char CheckSakuya_89c[offsetof(SakuyaActionEntryView, field_89c) == 0x89c ? 1 : -1];
}

namespace th123 {

void SakuyaActionEntryView::initialize_action_entry()
{
    switch (action_id_13c) {
    case 4:
        velocity_x_f4 = 6.0f;
        return;

    case 5:
        velocity_x_f4 = -6.0f;
        return;

    case 217:
        action_scratch()->reset();
    case 214:
        field_7d6 = 0;
        velocity_x_f4 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0.6f;
        field_108 = 0;
        field_10c = 75.0f;
        field_7dc = 10.5f;
        field_7ec = 0;
        return;

    case 300:
    case 301:
    case 303:
    case 321:
    case 322:
    case 330:
        field_89c = 1;
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 302:
        field_89c = 1;
        zero_motion();
        phase_state_190 = 0;
        field_49a = 0;
        phase_index_194 = 1;
        field_7f4 = 1;
        return;

    case 304:
        field_89c = 1;
        field_49a = 0;
        phase_index_194 = 2;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 305:
        field_89c = 1;
        velocity_y_f8 = 0;
        if (velocity_x_f4 < 12.5) {
            velocity_x_f4 = 12.5f;
        }
        acceleration_y_100 = 0;
        field_49a = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 306:
        field_7d0 = 0;
        phase_state_190 = 0;
        field_89c = 1;
        phase_index_194 = 1;
        return;

    case 307:
    case 309:
        field_89c = 1;
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 308:
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        field_89c = 1;
        acceleration_y_100 = 0;
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 310:
        velocity_x_f4 = 0;
        field_7d0 = 0;
        velocity_y_f8 = 0;
        phase_state_190 = 0;
        field_89c = 1;
        acceleration_y_100 = 0.5f;
        phase_index_194 = 99;
        return;

    case 320:
        field_89c = 1;
        field_49a = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 400:
    case 401:
    case 402:
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        return;

    case 404:
    case 405:
    case 406:
        acceleration_y_100 = 0;
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        return;

    case 408:
        velocity_x_f4 = 12.5f;
        field_7d0 = 0;
        field_49a = 0;
        phase_state_190 = 0;
        velocity_y_f8 = 0;
        field_89c = 1;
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
        field_7d0 = 0;
        field_7dc = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7f4 = 1;
        return;

    case 411:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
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
        field_7dc = 0;
        phase_state_190 = 0;
        acceleration_y_100 = 0;
        velocity_x_f4 *= 0.2f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7f4 = 1;
        velocity_y_f8 *= 0.2f;
        return;

    case 415:
    case 416:
        acceleration_y_100 = 0;
        phase_state_190 = 0;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        velocity_y_f8 *= 0.2f;
        return;

    case 418:
        field_89c = 1;
        if (velocity_x_f4 < 12.5) {
            velocity_x_f4 = 12.5f;
        }
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 500:
        field_18c = 0;
        zero_motion();
        phase_index_194 = 4;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 501:
        field_18c = 0;
        zero_motion();
        phase_index_194 = 5;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 502:
        field_18c = 0;
        velocity_x_f4 *= 0.25;
        velocity_y_f8 *= 0.25;
        phase_index_194 = 4;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 503:
        field_18c = 0;
        velocity_x_f4 *= 0.25;
        velocity_y_f8 *= 0.25;
        phase_index_194 = 5;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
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
        phase_state_190 = 1;
        return;

    case 505:
    case 506:
        field_18c = 4;
        zero_motion();
        phase_index_194 = 0;
        field_49a = 0;
        phase_state_190 = 1;
        return;

    case 510:
    case 511:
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
        field_7dc = 0;
        field_49a = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 1;
        field_7f4 = 1;
        return;

    case 525:
    case 526:
        field_18c = 5;
        zero_motion();
        field_7dc = 0;
        field_49a = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 1;
        field_7f4 = 1;
        return;

    case 530:
    case 531:
        field_18c = 9;
        zero_motion();
        phase_state_190 = 1;
        field_49a = 0;
        field_7f4 = 1;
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
        field_18c = 2;
        acceleration_y_100 = 0;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 0;
        velocity_y_f8 *= 0.2f;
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

    case 547:
    case 548:
        acceleration_y_100 = 0;
        field_18c = 6;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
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
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 0;
        return;

    case 552:
    case 553:
        field_18c = 10;
        acceleration_y_100 = 0;
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 0;
        velocity_y_f8 *= 0.2f;
        return;

    case 560:
    case 561:
    case 562:
    case 563:
        field_18c = 3;
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        return;

    case 565:
    case 566:
    case 567:
    case 568:
        field_18c = 7;
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        return;

    case 570:
    case 571:
    case 572:
    case 573:
        field_7d0 = 0;
        field_18c = 11;
        phase_state_190 = 0;
        phase_index_194 = 1;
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
        phase_state_190 = 1;
        zero_motion();
        return;

    case 601:
    case 602:
    case 605:
    case 607:
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 0;
        zero_motion();
        return;

    case 603:
    case 653:
        field_7d0 = 0;
        field_7dc = 90.0f;
        field_7d2 = 0;
        phase_state_190 = 1;
        zero_motion();
        return;

    case 604:
    case 608:
    case 609:
    case 610:
    case 720:
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 1;
        zero_motion();
        return;

    case 606:
    case 656:
    case 710:
    case 711:
        zero_motion();
        field_49a = 0;
        return;

    case 611:
        field_7d2 = 0;
        field_7dc = 0;
        phase_state_190 = 1;
        zero_motion();
        return;

    case 612:
        phase_state_190 = 1;
        zero_motion();
        field_7f4 = 1;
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

    case 613:
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 707:
        zero_motion();
        return;

    case 708:
        field_7d0 = 0;
        velocity_x_f4 = 0;
        return;

    case 721:
        field_7e0 = 0;
        field_7d0 = 0;
        zero_motion();
        field_49a = 0;
        return;

    case 722:
    case 730:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        return;

    case 740:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7dc = 0;
        field_7d2 = 0;
        field_7d6 = 0;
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
        field_7d0 = 0;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th123
