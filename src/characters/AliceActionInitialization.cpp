#include "battle/CommonFighterActionInitialization.hpp"

namespace th123 {

struct AliceActionEntryView : CommonActionEntryView {
    void initialize_action_entry();
    unsigned char unknown_890[0x2c];
    unsigned char field_8bc;
};

typedef char CheckAlice_8bc[offsetof(AliceActionEntryView, field_8bc) == 0x8bc ? 1 : -1];

void AliceActionEntryView::initialize_action_entry()
{
    switch (action_id_13c) {
    case 4:
        velocity_x_f4 = 6.0f;
        return;

    case 5:
        velocity_x_f4 = -6.0f;
        return;

    case 197:
        zero_motion();
        velocity_x_f4 = 15.0f;
        return;

    case 198:
        zero_motion();
        velocity_x_f4 = -15.0f;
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
        field_7f4 = 1;
    case 301:
        if (!field_49a) {
            zero_motion();
        }
        phase_state_190 = 0;
        return;

    case 304:
        field_49a = 0;
        phase_index_194 = 0;
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        return;

    case 305:
        velocity_y_f8 = 0.0f;
        velocity_x_f4 = 15.0f;
        acceleration_y_100 = 0.0f;
    case 320:
        field_49a = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 306:
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 307:
        phase_state_190 = 0;
        velocity_x_f4 *= 0.25f;
        velocity_y_f8 *= 0.25f;
        return;

    case 308:
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        phase_index_194 = 4;
        return;

    case 309:
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        phase_index_194 = 4;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        acceleration_y_100 = 0.0f;
        return;

    case 310:
        velocity_x_f4 = 0.0f;
        field_7d0 = 0;
        velocity_y_f8 = 0.0f;
        phase_state_190 = 0;
        phase_index_194 = 99;
        acceleration_y_100 = 0.5f;
        return;

    case 322:
        zero_motion();
        field_49a = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        field_7f4 = 1;
        return;

    case 400:
    case 401:
    case 410:
    case 411:
    case 412:
    case 419:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 1;
        return;

    case 402:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        return;

    case 404:
    case 405:
    case 406:
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        velocity_x_f4 *= 0.2f;
        field_7d8 = 0;
        field_7f4 = 1;
        velocity_y_f8 *= 0.2f;
        acceleration_y_100 = 0.6f;
        return;

    case 408:
        phase_state_190 = 0;
        field_49a = 0;
        if (velocity_x_f4 < 7.5) {
            velocity_x_f4 = 7.5f;
        }
        return;

    case 409:
        field_49a = 0;
        acceleration_y_100 = 0.35f;
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 414:
    case 415:
    case 416:
        phase_state_190 = 0;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        acceleration_y_100 = 0.5f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 1;
        return;

    case 418:
        phase_state_190 = 0;
        field_49a = 0;
        if (velocity_x_f4 < 10.0f) {
            velocity_x_f4 = 10.0f;
        }
        return;

    case 500:
        phase_state_190 = 1;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        return;

    case 501:
    case 505:
    case 506:
    case 540:
    case 541:
        phase_state_190 = 1;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        return;

    case 507:
    case 508:
        acceleration_y_100 = 0.0f;
        phase_state_190 = 1;
        velocity_x_f4 *= 0.25f;
        velocity_y_f8 *= 0.25f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        return;

    case 510:
    case 511:
    case 550:
    case 551:
    case 560:
    case 570:
        phase_state_190 = 0;
        zero_motion();
        return;

    case 512:
    case 513:
        phase_state_190 = 0;
        velocity_x_f4 *= 0.1f;
        velocity_y_f8 *= 0.1f;
        acceleration_y_100 = 0.025f;
        return;

    case 520:
    case 521:
    case 522:
    case 523:
    case 525:
    case 526:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 1;
        return;

    case 530:
    case 531:
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 542:
    case 543:
        acceleration_y_100 = 0.0f;
        phase_state_190 = 1;
        velocity_x_f4 *= 0.2f;
        velocity_y_f8 *= 0.2f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        return;

    case 545:
    case 546:
    case 568:
    case 610:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        return;

    case 547:
    case 548:
    case 660:
        phase_state_190 = 0;
        velocity_x_f4 *= 0.25f;
        velocity_y_f8 *= 0.25f;
        acceleration_y_100 = 0.5f;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        return;

    case 565:
    case 566:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_8bc = 1;
        return;

    case 567:
    case 569:
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        velocity_x_f4 *= 0.1f;
        field_7d8 = 0;
        field_8bc = 0;
        velocity_y_f8 *= 0.1f;
        acceleration_y_100 = 0.0f;
        return;

    case 600:
    case 601:
    case 603:
    case 604:
    case 607:
    case 608:
    case 609:
    case 657:
    case 659:
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 1;
        zero_motion();
        return;

    case 602:
    case 605:
    case 606:
    case 652:
        phase_state_190 = 1;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_8bc = 1;
        return;

    case 611:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        return;

    case 710:
        zero_motion();
        field_7d0 = 0;
        return;

    case 711:
        zero_motion();
        field_7d0 = 1;
        return;

    case 720:
    case 721:
    case 730:
        zero_motion();
        return;

    case 740:
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        return;

    case 797:
        zero_motion();
        dispatch_event(31);
        velocity_x_f4 = 12.0f;
        field_7d0 = 0;
        velocity_y_f8 = 0.0f;
        acceleration_y_100 = 0.5f;
        return;

    case 798:
        zero_motion();
        dispatch_event(31);
        velocity_x_f4 = 12.0f;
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
