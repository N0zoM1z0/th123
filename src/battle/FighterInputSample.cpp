#include "FighterNativeInput.hpp"
#include <stdlib.h>
namespace th123 {
void NativeScriptedInputView::sample_input()
{
    if (!link_750)
        return;
    CInputManagerEx *source = link_750->input_00;
    source->update_player_input_counters_from_raw();
    unsigned old0=buttons_75c[0], old1=buttons_75c[1], old2=buttons_75c[2];
    unsigned old3=buttons_75c[3], old4=buttons_75c[4], old5=buttons_75c[5];
    horizontal_754=source->hold.horizontal;
    vertical_758=source->hold.vertical;
    buttons_75c[0]=source->hold.buttons[0];
    buttons_75c[1]=source->hold.buttons[1];
    buttons_75c[2]=source->hold.buttons[2];
    buttons_75c[3]=source->hold.buttons[3];
    if (!link_750->direct_04) {
        unsigned first=buttons_75c[0], second=buttons_75c[1];
        if (abs(static_cast<int>(first-second)) < 2) {
            if (first>=second) first=second;
            buttons_75c[4]=first;
        }
        unsigned third=buttons_75c[2];
        if (abs(static_cast<int>(second-third)) < 2) {
            if (second>=third) second=third;
            buttons_75c[5]=second;
        }
        unsigned next=buttons_75c[4];
        if (next<=static_cast<unsigned>(source->hold.buttons[4]))
            next=source->hold.buttons[4];
        buttons_75c[4]=next;
        next=buttons_75c[5];
        if (next<=static_cast<unsigned>(source->hold.buttons[5]))
            next=source->hold.buttons[5];
        buttons_75c[5]=next;
    } else {
        buttons_75c[4]=source->hold.buttons[4];
        buttons_75c[5]=source->hold.buttons[5];
    }
    if (buttons_75c[0]!=0 || old0==0) edge_794[0]=0; else edge_794[0]=old0;
    if (buttons_75c[1]!=0 || old1==0) edge_794[1]=0; else edge_794[1]=old1;
    if (buttons_75c[2]!=0 || old2==0) edge_794[2]=0; else edge_794[2]=old2;
    if (buttons_75c[3]!=0 || old3==0) edge_794[3]=0; else edge_794[3]=old3;
    if (buttons_75c[4]!=0 || old4==0) edge_794[4]=0; else edge_794[4]=old4;
    if (buttons_75c[5]!=0 || old5==0) edge_794[5]=0; else edge_794[5]=old5;
}
}
