#include "FighterNativeInput.hpp"
#include "characters/FighterInputPolicy.hpp"
namespace th123 {
void FighterInputPolicyView::reset_input_snapshot()
{
    NativeScriptedInputView *input = reinterpret_cast<NativeScriptedInputView *>(this);
    input->snapshot_774.horizontal=0;
    input->snapshot_774.vertical=0;
    input->snapshot_774.buttons[0]=0;
    input->snapshot_774.buttons[1]=0;
    input->snapshot_774.buttons[2]=0;
    input->snapshot_774.buttons[3]=0;
    input->snapshot_774.buttons[4]=0;
    input->snapshot_774.buttons[5]=0;
    input->timer_7ac=0;
}
}
