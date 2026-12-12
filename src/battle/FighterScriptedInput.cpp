#include "FighterNativeInput.hpp"
#include "characters/FighterInputPolicy.hpp"
#include "battle/FighterObjectQueries.hpp"
extern template void std::deque<short>::push_back(const short &);
namespace th123 {
extern int g_match_identifier;
int __cdecl selector_random_roll(int);
void NativeScriptedInputView::update_scripted_input()
{
    if (link_750) {
        sample_input();
        {
            // The packed input is consumed by the history queue before the policy callback.
            short packed = buttons_75c[5]==1;
            packed = (packed<<1)|(buttons_75c[4]==1);
            packed = (packed<<1)|(buttons_75c[3]==1);
            packed = (packed<<1)|(buttons_75c[2]==1);
            packed = (packed<<1)|(buttons_75c[1]==1);
            packed = (packed<<1)|(buttons_75c[0]==1);
            packed = (packed<<1)|(vertical_758>0);
            packed = (packed<<1)|(vertical_758<0);
            packed = (packed<<1)|(horizontal_754>0);
            packed = (packed<<1)|(horizontal_754<0);
            if (buttons_75c[0]==1 || buttons_75c[1]==1 || buttons_75c[2]==1 ||
                buttons_75c[3]==1 || buttons_75c[4]==1 || buttons_75c[5]==1) {
                timer_7ac=10;
                snapshot_774.horizontal=horizontal_754;
                snapshot_774.vertical=vertical_758;
                snapshot_774.buttons[0]=buttons_75c[0]==1;
                snapshot_774.buttons[1]=buttons_75c[1]==1;
                snapshot_774.buttons[2]=buttons_75c[2]==1;
                snapshot_774.buttons[3]=buttons_75c[3]==1;
                snapshot_774.buttons[4]=buttons_75c[4]==1;
                snapshot_774.buttons[5]=buttons_75c[5]==1;
            } else if ((action_13c<300 &&
                        !static_cast<unsigned char>(reinterpret_cast<FighterObjectQueryView *>(this)->is_in_recovery_action()) &&
                        !static_cast<unsigned char>(reinterpret_cast<FighterObjectQueryView *>(this)->is_in_hitstun())) ||
                       timer_7ac<=0) {
                reinterpret_cast<FighterInputPolicyView *>(this)->reset_input_snapshot();
            }
            if (timer_7ac!=0)
                --timer_7ac;
            history_7b0.push_back(packed);
            history_7b0.pop_front();
        }
        bound_policy();
        return;
    }
    switch(mode_7cc) {
    case 2: alternate_policy();break;
    case 3: update_cpu_input();break;
    default: cpu_policy();break;
    }
    switch(g_match_identifier) {
    case 0: if (static_cast<unsigned>(selector_random_roll(100)) >= 90) return; break;
    case 1: if (static_cast<unsigned>(selector_random_roll(100)) >= 50) return; break;
    case 2: if (static_cast<unsigned>(selector_random_roll(100)) >= 25) return; break;
    default: return;
    }
    edge_794[0]=0;buttons_75c[0]=0;
    edge_794[1]=0;buttons_75c[1]=0;
    edge_794[2]=0;buttons_75c[2]=0;
    edge_794[3]=0;buttons_75c[3]=0;
    edge_794[4]=0;buttons_75c[4]=0;
    edge_794[5]=0;buttons_75c[5]=0;
    state_7c8=0;
}

}
