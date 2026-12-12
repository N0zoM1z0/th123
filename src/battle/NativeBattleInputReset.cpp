#include "BattleManagerVirtuals.hpp"
#include "FighterNativeInput.hpp"

namespace th123 {

void __fastcall reset_fighter_fields_6bc_728(void *context)
{
    NativeScriptedInputView *volatile *fighter =
        reinterpret_cast<NativeScriptedInputView *volatile *>(
            &static_cast<CBattleManager *>(context)->fighter_0c);
    int count = 2;
    do {
        (*fighter)->snapshot_774.buttons[0] = 0;
        (*fighter)->edge_794[0] = 0;
        (*fighter)->buttons_75c[0] = 0;
        (*fighter)->snapshot_774.buttons[1] = 0;
        (*fighter)->edge_794[1] = 0;
        (*fighter)->buttons_75c[1] = 0;
        (*fighter)->snapshot_774.buttons[2] = 0;
        (*fighter)->edge_794[2] = 0;
        (*fighter)->buttons_75c[2] = 0;
        (*fighter)->snapshot_774.buttons[5] = 0;
        (*fighter)->edge_794[5] = 0;
        (*fighter)->buttons_75c[5] = 0;
        (*fighter)->state_7c8 = 0;
        ++fighter;
    } while (--count != 0);
}

void __fastcall reset_fighter_fields_6b4_728(void *context)
{
    NativeScriptedInputView *volatile *fighter =
        reinterpret_cast<NativeScriptedInputView *volatile *>(
            &static_cast<CBattleManager *>(context)->fighter_0c);
    int count = 2;
    do {
        (*fighter)->snapshot_774.horizontal = 0;
        (*fighter)->horizontal_754 = 0;
        (*fighter)->snapshot_774.vertical = 0;
        (*fighter)->vertical_758 = 0;
        (*fighter)->snapshot_774.buttons[0] = 0;
        (*fighter)->edge_794[0] = 0;
        (*fighter)->buttons_75c[0] = 0;
        (*fighter)->snapshot_774.buttons[1] = 0;
        (*fighter)->edge_794[1] = 0;
        (*fighter)->buttons_75c[1] = 0;
        (*fighter)->snapshot_774.buttons[2] = 0;
        (*fighter)->edge_794[2] = 0;
        (*fighter)->buttons_75c[2] = 0;
        (*fighter)->snapshot_774.buttons[3] = 0;
        (*fighter)->edge_794[3] = 0;
        (*fighter)->buttons_75c[3] = 0;
        (*fighter)->snapshot_774.buttons[4] = 0;
        (*fighter)->edge_794[4] = 0;
        (*fighter)->buttons_75c[4] = 0;
        (*fighter)->snapshot_774.buttons[5] = 0;
        (*fighter)->edge_794[5] = 0;
        (*fighter)->buttons_75c[5] = 0;
        (*fighter)->state_7c8 = 0;
        (*fighter)->state_7c4 = 0;
        ++fighter;
    } while (--count != 0);
}

} // namespace th123
