#include "battle/CommonFighterActionInitialization.hpp"

namespace th123 {

struct CommonActionEntryUpgradeHelper {
    void apply_skill_card_upgrade();
};

#define DIR static_cast<unsigned char>(facing_104)

void CommonActionEntryView::initialize_common_action_entry()
{
    switch (action_id_13c) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (field_49a == 0)
            zero_motion();
        return;

    case 6:
        if ((field_7c4 & 4) || (field_768 > 0 && field_758 < 0 && field_754 == 0)) {
            set_action(208);
            return;
        }
        if (field_49a == 0)
            zero_motion();
        acceleration_y_100 = 0;
        return;

    case 7:
        if ((field_7c4 & 16) || (field_768 > 0 && field_758 < 0 && facing_104 * field_754 > 0))
            set_action(209);
        else {
            if (field_49a == 0)
                zero_motion();
            acceleration_y_100 = 0;
        }
        return;

    case 8:
        if ((field_7c4 & 8) || (field_768 > 0 && field_758 < 0 && facing_104 * field_754 < 0))
            set_action(210);
        else {
            if (field_49a == 0)
                zero_motion();
            acceleration_y_100 = 0;
        }
        return;

    case 10:
        dispatch_event(30);
        zero_motion();
        return;

    case 50:
    case 57:
    case 63:
        field_571 = 1;
        field_572 = 1;
        velocity_x_f4 = -15.0f;
        velocity_y_f8 = 0;
        field_1a4 = 0;
        field_1a8 = 0;
        field_12c = 0;
        return;

    case 53:
    case 59:
    case 65:
        field_7d0 = 0;
        field_7d2 = 0;

    case 52:
        field_571 = 1;
        field_572 = 1;
        velocity_x_f4 = -25.0f;
        velocity_y_f8 = 0;
        field_1a4 = 0;
        field_1a8 = 0;
        field_12c = 0;
        return;

    case 56:
    case 62:
        field_571 = 1;
        field_572 = 1;
        velocity_x_f4 = -10.0f;
        velocity_y_f8 = 0;
        field_1a4 = 0;
        field_1a8 = 0;
        field_12c = 0;
        return;

    case 54:
    case 60:
    case 66:
        field_571 = 1;
        field_572 = 1;
        velocity_x_f4 = 0;
        velocity_y_f8 = 0;
        field_1a4 = 0;
        field_1a8 = 0;
        field_12c = 0;
        return;

    case 51:
    case 55:
    case 58:
    case 61:
    case 64:
    case 67:
        field_571 = 1;
        field_572 = 1;
        velocity_x_f4 = -20.0f;
        velocity_y_f8 = 0;
        field_1a4 = 0;
        field_1a8 = 0;
        field_12c = 0;
        return;

    case 70:
        field_571 = 1;
        field_572 = 1;
        field_7d0 = 0;
        velocity_x_f4 = -field_1a4;
        velocity_y_f8 = field_1a8;
        acceleration_y_100 = 0.8f;
        if (velocity_x_f4 > 0)
            field_7d0 = 1;
        if (velocity_x_f4 < 0)
            field_7d0 = -1;
        field_12c = 0;
        return;

    case 71:
        field_571 = 1;
        field_572 = 1;
        velocity_x_f4 = -field_1a4;
        velocity_y_f8 = field_1a8;
        acceleration_y_100 = 0.5f;
        field_7d0 = 7;
        field_12c = 0;
        return;

    case 72:
        field_571 = 1;
        field_572 = 1;
        velocity_x_f4 = -field_1a4;
        velocity_y_f8 = field_1a8;
        acceleration_y_100 = 1.3f;
        field_12c = 0;
        return;

    case 74:
    case 75:
        field_571 = 1;
        field_572 = 1;
        velocity_x_f4 = -field_1a4;
        velocity_y_f8 = field_1a8;
        acceleration_y_100 = 0.8f;
        field_12c = 0;
        return;

    case 76:
        field_571 = 1;
        field_572 = 1;
        advance_secondary_event_effect_cycle();
        for (int i = 0; i < 5; ++i)
            emit_effect(201, x_ec, static_cast<float>(y_f0 + 100.0), DIR, 1);
        ++field_7d0;
        field_108 = field_88c;
        field_10c = field_88e;
        field_196 = 5;
        emit_effect(38, static_cast<float>(x_ec - facing_104 * 50), static_cast<float>(y_f0 + 100.0), DIR, 1);
        emit_effect(59, static_cast<float>(x_ec - facing_104 * 50), static_cast<float>(y_f0 + 100.0), DIR, 1);
        velocity_x_f4 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0;
        publish_layout_scalar(2.0f);
        dispatch_event(22);
        field_12c = 0;
        return;

    case 77:
        field_571 = 1;
        field_572 = 1;
        velocity_x_f4 = -field_1a4;
        velocity_y_f8 = field_1a8;
        acceleration_y_100 = 0.8f;
        field_108 = field_88c;
        field_10c = field_88e;
        field_12c = 0;
        return;

    case 78:
        field_571 = 1;
        field_572 = 1;
        advance_secondary_event_effect_cycle();
        for (int i = 0; i < 5; ++i)
            emit_effect(201, x_ec, y_f0, DIR, 1);
        ++field_7d0;
        velocity_x_f4 = 0;
        velocity_y_f8 = 0;
        acceleration_y_100 = 0;
        publish_layout_scalar(4.0f);
        dispatch_event(22);
        emit_effect(38, static_cast<float>(x_ec - facing_104 * 50), static_cast<float>(y_f0 + 100.0), DIR, 1);
        emit_effect(59, static_cast<float>(x_ec - facing_104 * 50), static_cast<float>(y_f0 + 100.0), DIR, 1);
        field_12c = 0;
        return;

    case 73:
    case 88:
        field_571 = 1;
        field_572 = 1;
        velocity_x_f4 = -field_1a4;
        velocity_y_f8 = field_1a8;
        acceleration_y_100 = 0.8f;
        field_7d0 = 7;
        field_12c = 0;
        return;

    case 89:
        field_571 = 1;
        field_572 = 1;
        advance_secondary_event_effect_cycle();
        emit_effect(58, x_ec, y_f0, DIR, -1);
        for (int i = 0; i < 5; ++i)
            emit_effect(201, x_ec, static_cast<float>(y_f0 + 100.0), DIR, 1);
        field_12c = 0;
        return;

    case 97:
        advance_secondary_event_effect_cycle();
        emit_effect(58, x_ec, y_f0, DIR, -1);
        for (int i = 0; i < 5; ++i)
            emit_effect(201, x_ec, y_f0, DIR, 1);
        field_12c = 0;
        if (field_884 > 0)
            set_action(96);
        return;

    case 98:
        zero_motion();
        field_49b = 0;
        field_7d0 = 0;
        return;

    case 99:
        zero_motion();
        field_7dc = 0;
        field_7e0 = 0;
        field_49b = 0;
        field_7e4 = 0;
        field_7d6 = 0;
        field_7e8 = 0;
        field_7d8 = 0;
        field_7ec = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d0 = 0;
        return;

    case 112:
    case 113:
    case 197:
    case 198:
    case 199:
        zero_motion();
        return;

    case 115:
        field_108 = field_88c;
        field_10c = field_88e;
        field_12c = 0;
        return;

    case 140:
        field_571 = 1;
        field_572 = 1;
        velocity_x_f4 = -11.0f;
        field_7d0 = 0;
        velocity_y_f8 = 0;
        field_12c = 0;
        return;

    case 143:
    case 144:
        field_571 = 1;
        field_572 = 1;
        velocity_x_f4 = -12.0f;
        field_7d0 = 0;
        velocity_y_f8 = 0;
        field_12c = 0;
        return;

    case 145:
        velocity_x_f4 = -10.0f;
        velocity_y_f8 = 14.0f;
        field_571 = 1;
        field_572 = 1;
        acceleration_y_100 = 0.5f;
        field_12c = 0;
        return;

    case 149:
        field_571 = 1;
        field_572 = 1;
        field_108 = field_88c;
        field_10c = field_88e;
        velocity_x_f4 = -3.0f;
        velocity_y_f8 = 17.5f;
        acceleration_y_100 = 0.5f;
        return;

    case 150:
    case 154:
        field_7d0 = 0;
        velocity_x_f4 = -6.0f;
        velocity_y_f8 = 0;
        phase_state_190 = 0;
        field_83c = 0;
        return;

    case 151:
    case 155:
        field_7d0 = 0;
        velocity_x_f4 = -10.0f;
        velocity_y_f8 = 0;
        phase_state_190 = 0;
        field_83c = 0;
        return;

    case 152:
    case 156:
        field_7d0 = 0;
        velocity_x_f4 = -13.0f;
        velocity_y_f8 = 0;
        phase_state_190 = 0;
        field_83c = 0;
        return;

    case 153:
    case 157:
        field_7d0 = 0;
        velocity_x_f4 = -14.5f;
        velocity_y_f8 = 0;
        phase_state_190 = 0;
        field_83c = 0;
        return;

    case 158:
        velocity_x_f4 = -6.0f;
        field_7d0 = 7;
        velocity_y_f8 = 12.0f;
        field_7d2 = 0;
        field_83c = 0;
        acceleration_y_100 = 0.75f;
        return;

    case 159:
    case 163:
        field_7d0 = 0;
        velocity_x_f4 = -6.0f;
        velocity_y_f8 = 0;
        phase_state_190 = 0;
        return;

    case 160:
    case 164:
        field_7d0 = 0;
        velocity_x_f4 = -10.0f;
        velocity_y_f8 = 0;
        phase_state_190 = 0;
        return;

    case 161:
    case 165:
        field_7d0 = 0;
        velocity_x_f4 = -13.0f;
        velocity_y_f8 = 0;
        phase_state_190 = 0;
        return;

    case 162:
    case 166:
        field_7d0 = 0;
        velocity_x_f4 = -14.5f;
        velocity_y_f8 = 0;
        phase_state_190 = 0;
        return;

    case 167:
        velocity_x_f4 = -6.0f;
        field_7d0 = 7;
        velocity_y_f8 = 8.0f;
        acceleration_y_100 = 0.75f;
        return;

    case 180:
        zero_motion();
        velocity_x_f4 = 8.0f;
        velocity_y_f8 = 12.5f;
        acceleration_y_100 = 0.75f;
        emit_effect(61, x_ec, static_cast<float>(y_f0 + 100.0), DIR, 1);
        field_12c = 0;
        return;

    case 181:
        zero_motion();
        velocity_x_f4 = -8.0f;
        velocity_y_f8 = 12.5f;
        acceleration_y_100 = 0.75f;
        emit_effect(61, x_ec, static_cast<float>(y_f0 + 100.0), DIR, 1);
        field_12c = 0;
        return;

    case 200:
        field_49a = 1;
        zero_motion();
        field_7dc = 0;
        field_7e0 = 0;
        field_7e4 = 0;
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d0 = 0;
        return;

    case 201:
    case 202:
    case 203:
        zero_motion();
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d0 = 0;
        return;

    case 208:
    case 209:
    case 210:
    case 211:
    case 212:
        if (field_49a == 0)
            zero_motion();
        acceleration_y_100 = 0;
        return;

    case 220:
    case 221:
    case 222:
        zero_motion();
        emit_effect(69, x_ec, static_cast<float>(y_f0 + 100.0), DIR, 1);
        return;

    case 223:
        field_49a = 1;
        zero_motion();
        emit_effect(69, x_ec, static_cast<float>(y_f0 + 100.0), DIR, 1);
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d0 = 0;
        return;

    case 224:
        zero_motion();
        emit_effect(69, x_ec, static_cast<float>(y_f0 + 100.0), DIR, 1);
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d0 = 0;
        return;

    case 225:
    case 226:
        zero_motion();
        emit_effect(69, x_ec, static_cast<float>(y_f0 + 100.0), DIR, 1);
        field_7d2 = 0;
        field_7d4 = 0;
        field_7d0 = 0;
        return;

    case 690:
        zero_motion();
        if (field_5e6 > 0) {
            phase_state_190 = 0;
            reinterpret_cast<CommonActionEntryUpgradeHelper *>(this)->apply_skill_card_upgrade();
        }
        return;

    case 691:
        phase_state_190 = 0;
        zero_motion();
        switch (field_7d0) {
        case 4:
            field_840 = static_cast<float>(field_840 + 1.0);
            if (field_840 > 4.0f)
                field_840 = 4.0f;
            emit_effect(static_cast<short>(static_cast<int>(field_840) + 130), x_ec, y_f0, 1, 1);
            return;

        case 5:
            ++field_560;
            if (field_560 > 4)
                field_560 = 4;
            emit_effect(static_cast<short>(field_560 + 130), x_ec, y_f0, 1, 1);
            return;

        case 10: {
            ++field_834;
            if (field_834 > 4)
                field_834 = 4;
            float params[3] = { 0.0f, 0.0f, 1.0f };
            spawn_owned_object(1010, x_ec, y_f0, DIR, 1, params, 3);
            emit_effect(static_cast<short>(field_834 + 130), x_ec, y_f0, 1, 1);
            return;
        }

        case 17:
            field_84e = 240;
            return;

        case 18:
            field_844 = static_cast<float>(field_844 + 1.0);
            if (field_844 > 4.0f)
                field_844 = 4.0f;
            emit_effect(static_cast<short>(static_cast<int>(field_844) + 130), x_ec, y_f0, 1, 1);
            return;

        case 19:
            ++field_850;
            if (field_850 >= 3) {
                field_852 += 420;
                field_850 = 3;
                emit_effect(139, x_ec, y_f0, 1, 1);
                return;
            }
            emit_effect(static_cast<short>(field_850 + 130), x_ec, y_f0, 1, 1);
            return;
        }
        return;

    case 692:
        emit_effect(71, x_ec, static_cast<float>(y_f0 + 100.0), DIR, 1);
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 0;
        zero_motion();
        return;

    case 693:
        emit_effect(71, x_ec, static_cast<float>(y_f0 + 100.0), DIR, 1);
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 0;
        zero_motion();
        return;

    case 694:
        emit_effect(71, x_ec, static_cast<float>(y_f0 + 100.0), DIR, 1);
        field_7d0 = 0;
        field_7d2 = 0;
        phase_state_190 = 0;
        zero_motion();
        return;

    case 695:
        phase_index_194 = 1;
        phase_state_190 = 0;
        zero_motion();
        return;

    case 696:
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_49a = 0;
        zero_motion();
        emit_effect(69, x_ec, static_cast<float>(y_f0 + 100.0), DIR, 1);
        field_4a6 = 10;
        return;

    case 697:
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_49a = 0;
        zero_motion();
        emit_effect(69, x_ec, static_cast<float>(y_f0 + 100.0), DIR, 1);
        return;

    case 698:
        field_7d0 = 0;
        phase_index_194 = 1;
        phase_state_190 = 0;
        field_49a = 0;
        zero_motion();
        return;

    case 700:
        zero_motion();
        acceleration_y_100 = 0;
        phase_state_190 = 1;
        return;

    case 701:
    case 702:
    case 703:
        zero_motion();
        acceleration_y_100 = 0;
        return;

    case 704:
        if (acceleration_y_100 == 0.0f)
            acceleration_y_100 = 0.5f;
        return;

    case 705:
        zero_motion();
        velocity_x_f4 = field_854;
        return;

    case 706:
        zero_motion();
        velocity_x_f4 = field_858;
        return;

    case 709:
        dispatch_event(30);
        zero_motion();
        return;

    case 789:
        field_7d8 = 0;
        zero_motion();
        return;

    case 790:
        field_7d0 = 0;
        zero_motion();
        return;

    case 795:
        field_7d0 = 0;
        return;

    case 796:
    case 799:
        field_7dc = 0;
        zero_motion();
        return;
    }
}

#undef DIR

} // namespace th123
