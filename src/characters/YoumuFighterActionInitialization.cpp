#include "battle/CommonFighterActionInitialization.hpp"

namespace th123 {

class YoumuFighterActionEntryView : public CommonActionEntryView {
public:
    void initialize_action_entry();

    unsigned char unknown_890[0x29];
    unsigned char field_8b9;
    unsigned char unknown_8ba[0x16];
    unsigned char spawned_899_8d0;
};

typedef char CheckYoumuActionInit_8b9[offsetof(YoumuFighterActionEntryView, field_8b9) == 0x8b9 ? 1 : -1];
typedef char CheckYoumuActionInit_8d0[offsetof(YoumuFighterActionEntryView, spawned_899_8d0) == 0x8d0 ? 1 : -1];

void YoumuFighterActionEntryView::initialize_action_entry()
{
    if (spawned_899_8d0 == 0) {
        float payload[3] = {0, 0, 0};
        spawn_owned_object(899, static_cast<float>(x_ec - facing_104 * 600),
                           static_cast<float>(y_f0 + 100.0),
                           static_cast<unsigned char>(facing_104), -1, payload, 3);
        spawned_899_8d0 = 1;
    }

    unsigned char phase;
    switch (action_id_13c) {
    case 4:
        velocity_x_f4 = 4.0f;
        return;

    case 5:
        velocity_x_f4 = -4.0f;
        return;

    case 217:
        action_scratch()->reset();
    case 214:
        velocity_x_f4 = 0;
        field_7d6 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0.6f;
        field_108 = 0;
        field_10c = 95.0f;
        field_7dc = 14.5f;
        field_7ec = 0;
        return;

    case 300:
    case 301:
    case 303:
    case 311:
    case 321:
    case 322:
    case 323:
    case 330:
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        phase_index_194 = 1;
        field_8b9 = 1;
        return;

    case 302:
        if (field_49a == 0) {
            zero_motion();
        }
        phase_state_190 = 0;
        field_7d8 = 0;
        field_7f4 = 1;
        phase_index_194 = 1;
        field_8b9 = 1;
        return;

    case 304:
        field_49a = 0;
        phase_state_190 = 0;
        field_7f4 = 1;
        phase_index_194 = 1;
        field_8b9 = 1;
        zero_motion();
        return;

    case 305:
        phase_state_190 = 0;
        phase_index_194 = 1;
        field_8b9 = 1;
        return;

    case 306:
    case 309:
        phase_state_190 = 0;
        field_7d0 = 0;
        phase_index_194 = 1;
        field_8b9 = 1;
        return;

    case 307:
        zero_motion();
        phase_state_190 = 0;
        field_7dc = 0;
        field_7d0 = 0;
        phase_index_194 = 1;
        field_8b9 = 1;
        return;

    case 308:
        zero_motion();
        phase_state_190 = 0;
        phase_index_194 = 1;
        field_8b9 = 1;
        return;

    case 310:
        velocity_x_f4 = 0;
        phase_state_190 = 0;
        velocity_y_f8 = 0;
        field_7d0 = 0;
        phase_index_194 = 99;
        acceleration_y_100 = 0.5f;
        return;

    case 320:
        field_49a = 0;
        phase_state_190 = 0;
        phase_index_194 = 1;
        field_8b9 = 1;
        return;

    case 400:
    case 401:
    case 402:
    case 410:
    case 411:
    case 412:
        phase_state_190 = 1;
        zero_motion();
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 404:
    case 406:
        phase_state_190 = 1;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 408:
        velocity_x_f4 = 14.0f;
        field_49a = 0;
        phase_state_190 = 0;
        field_7d0 = 0;
        velocity_y_f8 = 0;
        phase_index_194 = 1;
        acceleration_y_100 = 0;
        field_8b9 = 1;
        return;

    case 414:
    case 415:
    case 416:
        acceleration_y_100 = 0;
        phase_state_190 = 1;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d6 = 0;
        field_7d8 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        velocity_x_f4 = static_cast<float>(velocity_x_f4 * 0.2f);
        velocity_y_f8 = static_cast<float>(velocity_y_f8 * 0.2f);
        return;

    case 418:
        velocity_x_f4 = 14.0f;
        field_49a = 0;
        phase_state_190 = 0;
        field_7d0 = 0;
        velocity_y_f8 = 0;
        phase_index_194 = 1;
        field_8b9 = 1;
        return;

    case 500:
    case 501:
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 505:
    case 506:
    case 560:
    case 561:
    case 565:
    case 566:
    case 570:
    case 571:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 507:
    case 508:
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        velocity_x_f4 *= 0.1f;
        velocity_y_f8 *= 0.1f;
        acceleration_y_100 = 0.05f;
        return;

    case 510:
    case 511:
        phase_state_190 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 520:
    case 521:
        phase_state_190 = 0;
        phase_index_194 = 1;
        field_8b9 = 1;
        zero_motion();
        field_7f4 = 1;
        if (skill_levels_6a4[0][1] >= 1) {
            field_51c = 2;
        }
        return;

    case 525:
    case 526: {
        phase_state_190 = 0;
        phase_index_194 = 1;
        field_8b9 = 1;
        zero_motion();
        signed char sequence = skill_levels_6a4[1][1];
        field_7f4 = 1;
        if (sequence >= 2) {
            select_sequence(static_cast<short>(sequence));
        }
        return;
    }

    case 529:
        field_49a = 0;
        phase_state_190 = 0;
        field_7f4 = 1;
        phase_index_194 = 1;
        field_8b9 = 1;
        zero_motion();
        return;

    case 530:
    case 531:
        phase_state_190 = 0;
        phase_index_194 = 0;
        zero_motion();
        field_7f4 = 1;
        return;

    case 540:
    case 541:
    case 545:
    case 550:
    case 551:
    case 552:
    case 553:
        phase_state_190 = 0;
        phase_index_194 = 1;
        field_8b9 = 1;
        zero_motion();
        field_7f4 = 1;
        return;

    case 546:
        phase_state_190 = 0;
        phase_index_194 = 3;
        field_8b9 = 3;
        zero_motion();
        field_7d0 = 0;
        field_7f4 = 1;
        return;

    case 572:
    case 573:
        acceleration_y_100 = 0;
        phase_state_190 = 0;
        field_7d0 = 0;
        field_7f4 = 1;
        velocity_x_f4 = static_cast<float>(velocity_x_f4 * 0.1f);
        velocity_y_f8 = static_cast<float>(velocity_y_f8 * 0.1f);
        return;

    case 600:
    case 603:
    case 612:
        phase_state_190 = 0;
        phase_index_194 = 1;
        field_8b9 = 1;
        zero_motion();
        field_7d0 = 0;
        return;

    case 601:
        phase = 5;
        phase_state_190 = 0;
        phase_index_194 = phase;
        field_8b9 = phase;
        zero_motion();
        field_7d0 = 0;
        return;

    case 604:
        phase = 6;
        phase_state_190 = 0;
        phase_index_194 = phase;
        field_8b9 = phase;
        zero_motion();
        field_7d0 = 0;
        return;

    case 602:
    case 605:
    case 606:
    case 607:
    case 710:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        return;

    case 608:
        phase_state_190 = 0;
        zero_motion();
        field_7d0 = 0;
        call_469c70(0, 0, 60);
        call_483d60();
        call_483db0();
        return;

    case 720:
    case 730:
        phase_state_190 = 0;
        zero_motion();
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d0 = 0;
        return;

    case 797:
        zero_motion();
        dispatch_event(31);
        velocity_x_f4 = 17.5f;
        field_7d0 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 1.2f;
        return;

    case 798:
        zero_motion();
        dispatch_event(31);
        velocity_x_f4 = 17.5f;
        field_7d0 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 1.2f;
        return;

    default:
        initialize_common_action_entry();
        return;
    }
}

} // namespace th123
