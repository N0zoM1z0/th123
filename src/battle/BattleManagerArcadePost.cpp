#include "BattleManagerArcade.hpp"
namespace th123 {
struct ArcadeFighterTerminalView {
    unsigned char observed_prefix_000[0x573];
    unsigned char terminal_delay_573;
    unsigned char terminal_pending_574;
    unsigned char terminal_secondary_575;
    unsigned char terminal_finalize_576;
};
#define FIRST reinterpret_cast<ArcadeFighterTerminalView *>(fighter_0c)
#define SECOND reinterpret_cast<ArcadeFighterTerminalView *>(fighter_10)
void CBattleManagerArcade::post_pipeline_slot_30()
{
    if (FIRST->terminal_pending_574 != 0) {
        if (SECOND->terminal_pending_574 != 0) {
            SECOND->terminal_delay_573 = 1;
            FIRST->terminal_delay_573 = 1;
            terminal_state_904 = 2;
            transition_slot_34(3);
            return;
        }
        ++SECOND->terminal_delay_573;
        if (SECOND->terminal_delay_573 == 2) {
            FIRST->terminal_finalize_576 = 1;
            terminal_state_904 = 2;
            transition_slot_34(5);
            return;
        }
        ++terminal_state_904;
        transition_slot_34(3);
        return;
    }
    if (SECOND->terminal_pending_574 != 0) {
        ++FIRST->terminal_delay_573;
        if (FIRST->terminal_delay_573 == 2) {
            SECOND->terminal_finalize_576 = 1;
            terminal_state_904 = 2;
            transition_slot_34(5);
            return;
        }
        ++terminal_state_904;
        transition_slot_34(3);
    }
}
}
