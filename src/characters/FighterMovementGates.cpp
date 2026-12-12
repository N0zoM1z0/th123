#include "characters/FighterInputPolicy.hpp"
#include "battle/CommonFighterActionInitialization.hpp"
#include "battle/Collision.hpp"

namespace th123 {
#define ACTION CommonActionEntryView *a = reinterpret_cast<CommonActionEntryView *>(this)
#define FIELD(type,offset) (*reinterpret_cast<type *>(reinterpret_cast<unsigned char *>(this)+(offset)))
#define PERMITTED ((a->action_id_13c > 299 && a->phase_state_190 != 0 && a->phase_state_190 != 3) || a->action_id_13c < 300)
#define FLAGS FIELD(unsigned,0x7c4)
#define HORIZONTAL (a->facing_104 * a->field_754)
#define FORWARD (((FLAGS & 1) && a->facing_104 == 1) || ((FLAGS & 2) && a->facing_104 == -1))
#define BACKWARD (((FLAGS & 2) && a->facing_104 == 1) || ((FLAGS & 1) && a->facing_104 == -1))
#define COMMIT(id) a->field_12c = 0; pack_input(); set_action(id); return 1

unsigned char FighterInputPolicyView::gate_489e90(int window,int bypass)
{
    ACTION;
    if ((FLAGS & 4) ||
        (a->field_768 > 0 && a->field_758 < 0 && a->field_754 == 0) ||
        (a->field_758 < 0 && a->field_754 == 0 && window >= 40)) {
        if ((window <= command_window(208) || bypass) && PERMITTED) {
            COMMIT(208);
        }
    }
    if ((FLAGS & 16) ||
        (a->field_768 > 0 && a->field_758 < 0 && HORIZONTAL > 0) ||
        (a->field_758 < 0 && HORIZONTAL > 0 && window >= 40)) {
        if ((window <= command_window(209) || bypass) && PERMITTED) {
            COMMIT(209);
        }
    }
    if ((FLAGS & 8) ||
        (a->field_768 > 0 && a->field_758 < 0 && HORIZONTAL < 0) ||
        (a->field_758 < 0 && HORIZONTAL < 0 && window >= 40)) {
        if ((window <= command_window(210) || bypass) && PERMITTED) {
            COMMIT(210);
        }
    }
    return 0;
}

unsigned char FighterInputPolicyView::gate_48a0a0(int window,int bypass)
{
    ACTION;
    if ((FORWARD || (a->field_768 > 0 && a->field_758 == 0 && HORIZONTAL > 0)) &&
        a->action_id_13c != 204 && window <= command_window(200) && PERMITTED) {
        COMMIT(200);
    }
    if ((BACKWARD || (a->field_768 > 0 && a->field_758 == 0 && HORIZONTAL < 0)) &&
        (window <= command_window(201) || bypass) && PERMITTED) {
        a->field_12c=0;
        pack_input();
        set_action(201);
        if (reinterpret_cast<Fighter *>(this)->classify_fighter_x_boundary() == a->facing_104)
            select_sequence(4);
        return 1;
    }
    return 0;
}

unsigned char FighterInputPolicyView::gate_48a220(int window,int bypass)
{
    ACTION;
    if ((FORWARD || (a->field_768 > 0 && a->field_758 == 0 && HORIZONTAL > 0)) &&
        a->action_id_13c != 204 && window <= command_window(200) && PERMITTED) {
        COMMIT(200);
    }
    if ((BACKWARD || (a->field_768 > 0 && a->field_758 == 0 && HORIZONTAL < 0)) &&
        (window <= command_window(201) || bypass) && PERMITTED) {
        COMMIT(201);
    }
    return 0;
}

unsigned char FighterInputPolicyView::gate_48a380(int window,int bypass,int count,int minimum)
{
    ACTION;
    if (static_cast<signed char>(a->field_49b) < count &&
        (a->action_id_13c != 202 || a->field_13e >= minimum) &&
        FORWARD && (window <= command_window(202) || bypass)) {
        if (!(a->velocity_y_f8 <= 0.0f) && !(a->y_f0 > 100.0))
            return 0;
        if (PERMITTED) {
            a->field_12c = 0;
            pack_input();
            ++a->field_49b;
            set_action(202);
            return 1;
        }
    }
    return 0;
}

unsigned char FighterInputPolicyView::gate_48a470(int window,int bypass,int count,int minimum)
{
    ACTION;
    if (static_cast<signed char>(a->field_49b) < count &&
        (a->action_id_13c != 203 || a->field_13e >= minimum) &&
        BACKWARD && (window <= command_window(203) || bypass)) {
        if (!(a->velocity_y_f8 <= 0.0f) && !(a->y_f0 > 100.0))
            return 0;
        if (PERMITTED) {
            a->field_12c = 0;
            pack_input();
            ++a->field_49b;
            set_action(203);
            return 1;
        }
    }
    return 0;
}

unsigned char FighterInputPolicyView::gate_48a560(int window,int bypass,int count)
{
    ACTION;
    if (static_cast<signed char>(a->field_49b) < count && a->field_768 >= 1 &&
        (a->field_754 != 0 || a->field_758 != 0)) {
        if (!(a->velocity_y_f8 <= 0.0f) && !(a->y_f0 > 100.0))
            return 0;
        if ((window <= command_window(214) || bypass) && PERMITTED) {
            if (a->field_758 > 0) {
                if (HORIZONTAL > 0) a->field_7e0 = -45.0f;
                if (HORIZONTAL < 0) a->field_7e0 = -135.0f;
                if (HORIZONTAL == 0) a->field_7e0 = -90.0f;
            }
            if (a->field_758 < 0) {
                if (HORIZONTAL > 0) a->field_7e0 = 45.0f;
                if (HORIZONTAL < 0) a->field_7e0 = 135.0f;
                if (HORIZONTAL == 0) a->field_7e0 = 90.0f;
            }
            if (a->field_758 == 0) {
                if (HORIZONTAL > 0) a->field_7e0 = 0.0f;
                if (HORIZONTAL < 0) a->field_7e0 = 180.0f;
                if (HORIZONTAL == 0) a->field_7e0 = 0.0f;
            }
            a->field_12c=0;
            pack_input();
            ++a->field_49b;
            set_action(214);
            return 1;
        }
    }
    return 0;
}

#undef ACTION
#undef FIELD
#undef PERMITTED
#undef FLAGS
#undef HORIZONTAL
#undef FORWARD
#undef BACKWARD
#undef COMMIT
}
