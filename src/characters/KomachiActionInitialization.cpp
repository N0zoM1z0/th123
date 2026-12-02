// TH123 JP1.10a 0x00656D20: complete action initializer, independently reviewed.
#include "battle/CommonFighterActionInitialization.hpp"
namespace th123 { struct KomachiActionEntryView : CommonActionEntryView { void initialize_action_entry(); }; }

namespace th123 {

void KomachiActionEntryView::initialize_action_entry()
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
        field_7dc = 12.0f;
        field_7ec = 0;
        return;

    case 300:
    case 301:
    case 303:
    case 321:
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
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 307:
    case 308:
    case 309:
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_7f4 = 1;
        return;

    case 310:
        acceleration_y_100 = 0.5f;
        phase_index_194 = 1;
        phase_state_190 = 0;
        return;

    case 320:
        field_49a = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        return;

    case 400:
    case 401:
    case 402:
        phase_state_190 = 1;
        zero_motion();
        field_7dc = 0;
        field_7e0 = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7e4 = 0;
        field_7d4 = 0;
        field_7f4 = 1;
        return;

    case 404:
    case 405:
    case 406:
        field_7dc = 0;
        field_7d0 = 0;
        field_7e0 = 0;
        field_7d2 = 0;
        field_7e4 = 0;
        field_7d4 = 0;
        acceleration_y_100 = 0;
        phase_state_190 = 1;
        field_7f4 = 1;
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

    case 410:
        phase_state_190 = 1;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7f4 = 1;
        return;

    case 411:
        phase_state_190 = 1;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        return;

    case 412:
        field_7f4 = 1;
        phase_state_190 = 0;
        zero_motion();
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d0 = 0;
        field_7d8 = 0;
        return;

    case 414:
        acceleration_y_100 = 0;
        field_7d0 = 0;
        velocity_x_f4 *= 0.2f;
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        phase_state_190 = 1;
        field_7f4 = 1;
        velocity_y_f8 *= 0.2f;
        return;

    case 415:
    case 416:
        acceleration_y_100 = 0;
        field_7d0 = 0;
        phase_state_190 = 1;
        field_7f4 = 1;
        velocity_x_f4 *= 0.2f;
        field_7d2 = 0;
        field_7d6 = 0;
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
        field_18c = 0;
        zero_motion();
        phase_index_194 = 0;
        field_49a = 0;
        phase_state_190 = 1;
        return;

    case 505:
    case 506:
        field_18c = 4;
        zero_motion();
        phase_index_194 = 0;
        field_49a = 0;
        phase_state_190 = 1;
        field_7f4 = 1;
        return;

    case 507:
    case 508:
        velocity_x_f4 *= 0.1f;
        phase_index_194 = 0;
        field_49a = 0;
        field_18c = 4;
        phase_state_190 = 1;
        field_7f4 = 1;
        velocity_y_f8 *= 0.1f;
        acceleration_y_100 = 0;
        return;

    case 510:
    case 511:
        field_18c = 8;
        zero_motion();
        phase_index_194 = 0;
        field_49a = 0;
        phase_state_190 = 1;
        return;

    case 520:
    case 521:
        field_18c = 1;
        zero_motion();
        phase_state_190 = 1;
        field_49a = 0;
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        return;

    case 525:
        field_18c = 5;
        zero_motion();
        phase_index_194 = 8;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 526:
        field_18c = 5;
        zero_motion();
        phase_index_194 = 12;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 530:
    case 531:
        field_18c = 9;
        zero_motion();
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_49a = 0;
        field_7d0 = 0;
        return;

    case 540:
    case 541:
    case 542:
    case 543:
        field_18c = 2;
        field_7d8 = 0;
        phase_state_190 = 1;
        zero_motion();
        field_7f4 = 0;
        return;

    case 545:
    case 546:
        field_18c = 6;
        phase_state_190 = 1;
        zero_motion();
        field_7f4 = 1;
        return;

    case 550:
        field_7dc = 0;
        phase_index_194 = 1;
        field_18c = 10;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 551:
        phase_index_194 = 1;
        field_7dc = 1;
        field_18c = 10;
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 560:
    case 561:
        field_18c = 3;
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
        return;

    case 565:
    case 566:
        field_18c = 7;
        phase_state_190 = 1;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d6 = 0;
        field_7f4 = 1;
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
        field_7d2 = 0;
        field_7d6 = 0;
        field_7d0 = 0;
        field_7d8 = 0;
        return;

    case 600:
        field_7d0 = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        zero_motion();
        return;

    case 601:
        phase_state_190 = 0;
        phase_index_194 = 1;
        zero_motion();
        return;

    case 602:
    case 605:
    case 606:
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        return;

    case 603:
        field_7d0 = 0;
        phase_index_194 = 0;
        phase_state_190 = 1;
        zero_motion();
        return;

    case 604:
        phase_state_190 = 0;
        phase_index_194 = 1;
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        return;

    case 607:
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 611:
        phase_index_194 = 1;
        phase_state_190 = 0;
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

    case 710:
    case 720:
    case 730:
        zero_motion();
        field_7d0 = 0;
        return;

    case 711:
        zero_motion();
        field_7d0 = 0;
        field_7d2 = 0;
        return;

    case 732:
        zero_motion();
        field_7d0 = 0;
        field_7d8 = 0;
        return;

    case 797:
        zero_motion();
        dispatch_event(31);
        velocity_x_f4 = 12.0f;
        field_7d0 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0.5f;
        return;

    case 798:
        zero_motion();
        dispatch_event(31);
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
