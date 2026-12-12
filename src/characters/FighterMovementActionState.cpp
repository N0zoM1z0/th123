#include "battle/NativeFighterPhaseObject.hpp"
#include "battle/Collision.hpp"
#include "battle/PatResourceContracts.hpp"

namespace th123 {

struct FighterMovementActionStateView {
    virtual void slot_00();
    virtual void slot_04();
    virtual void set_action(int action);
    unsigned char reserved_004[0x100];
    signed char facing_104;
    unsigned char reserved_105[0x37];
    short state_13c;
    unsigned char reserved_13e[0x1e];
    PatGroup *sequence_15c;
    unsigned char reserved_160[0x33b];
    unsigned char repeat_49b,repeat_49c;
    unsigned char reserved_49d[0x27];
    unsigned char surface_gate_4c4;
    unsigned char reserved_4c5[0x28f];
    int horizontal_754,vertical_758;
    void update_movement_action_state();
};

typedef char MovementSequenceOffset[offsetof(FighterMovementActionStateView,sequence_15c)==0x15c?1:-1];
typedef char MovementRepeatOffset[offsetof(FighterMovementActionStateView,repeat_49b)==0x49b?1:-1];
typedef char MovementInputOffset[offsetof(FighterMovementActionStateView,horizontal_754)==0x754?1:-1];

#define GROUND (static_cast<unsigned char>(is_y_at_or_below_stage_surface(reinterpret_cast<Fighter *>(this))) & static_cast<unsigned char>(surface_gate_4c4==0))
#define FACE update_fighter_facing_from_other_x(reinterpret_cast<Fighter *>(this))

void FighterMovementActionStateView::update_movement_action_state()
{
    if (GROUND) {
        repeat_49b = 0;
        repeat_49c = 0;
    }
    if (sequence_15c->field_10 || !GROUND)
        return;
    if (state_13c == 6 || state_13c == 7 || state_13c == 8)
        return;
    if (vertical_758 < 0) {
        FACE;
        if (horizontal_754 == 0) {
            if (state_13c != 6)
                set_action(6);
            return;
        }
        const int direction = facing_104 * horizontal_754;
        if (direction > 0) {
            if (state_13c != 7)
                set_action(7);
            return;
        }
        if (direction < 0 && state_13c != 8)
            set_action(8);
        return;
    }
    if (vertical_758 > 0) {
        if (state_13c != 2) {
            if (state_13c != 1) {
                set_action(1);
                FACE;
                return;
            }
        }
        if (state_13c != 1 && state_13c != 2) {
            set_action(2);
            FACE;
            return;
        }
    } else if (horizontal_754 != 0) {
        FACE;
        const int direction = facing_104 * horizontal_754;
        if (direction > 0) {
            if (state_13c != 4) {
                set_action(4);
                FACE;
                return;
            }
        } else {
            if (state_13c != 5) {
                set_action(5);
                FACE;
                return;
            }
        }
    } else {
        if (state_13c == 1 || state_13c == 2) {
            set_action(3);
        } else if (state_13c != 0 && state_13c != 3 && state_13c != 10) {
            set_action(0);
            FACE;
            return;
        }
    }
    FACE;
}

#undef GROUND
#undef FACE

}
