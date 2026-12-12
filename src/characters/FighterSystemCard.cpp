#include "characters/FighterInputPolicy.hpp"
#include "characters/CommandGates.hpp"
#include "battle/FighterCardRuntime.hpp"
#include "battle/CollisionPhaseRuntime.hpp"
#include "battle/CommonFighterActionInitialization.hpp"

namespace th123 {

// The native card gates evaluate the live queue for each alternative.
#define FIELD(type, off) (*reinterpret_cast<type *>(reinterpret_cast<unsigned char *>(this) + (off)))
#define B(off) FIELD(unsigned char, off)
#define F(off) FIELD(float, off)
#define FRONT (reinterpret_cast<FighterCardRuntimeView *>(this)->cards_5e8[0].record_id_00)
#define PERMITTED ((action->action_id_13c > 299 && action->phase_state_190 != 0 && action->phase_state_190 != 3) || action->action_id_13c < 300)
#define EFFECT action->emit_effect(71, action->x_ec, action->y_f0 + 100.0, static_cast<unsigned char>(action->facing_104), 1)
#define CONSUME reinterpret_cast<FighterCardRuntimeView *>(this)->consume_card(0, 0, 60); action->call_483d60()
#define ACTIVATE(id) action->field_7d0 = FRONT; action->field_12c = 0; pack_input(); set_action(id); CONSUME
#define SIMPLE(id) action->field_12c=0; CONSUME; pack_input(); set_action(id); return 1

unsigned char FighterInputPolicyView::gate_48a700(int window)
{
    CommonActionEntryView *action = reinterpret_cast<CommonActionEntryView *>(this);
    collision_phase::PhaseFighter *fighter = reinterpret_cast<collision_phase::PhaseFighter *>(this);
    if (action->field_758 || action->field_754) {
        if (window <= FIELD(CommandGateMap *, 0x160)->find(690)->second->field_10 &&
            FRONT >= 100 && FRONT <= 199 && PERMITTED) {
            action->field_12c = 0;
            pack_input();
            set_action(690);
            return 1;
        }
    }
    if ((FRONT == 2 || FRONT == 4 || FRONT == 5 || FRONT == 6 || FRONT == 10 ||
         FRONT == 14 || FRONT == 17 || FRONT == 18 || FRONT == 19) &&
        window <= 0 && PERMITTED) {
        ACTIVATE(691);
        EFFECT;
        return 1;
    }
    if ((FRONT == 7 || FRONT == 16 || FRONT == 17 || FRONT == 20) && window <= 50 && PERMITTED) {
        ACTIVATE(691);
        EFFECT;
        return 1;
    }
    if (FRONT == 8 && window <= 50 && PERMITTED) {
        ACTIVATE(697);
        return 1;
    }
    if (FRONT == 11 && window <= 50 && PERMITTED) {
        ACTIVATE(698);
        EFFECT;
        return 1;
    }
    if (FRONT == 3 && window <= 50 && PERMITTED) {
        action->field_7d0 = FRONT;
        action->field_12c = 0;
        pack_input();
        set_action(200);
        fighter->spend_response_resource(400, 300);
        CONSUME;
        EFFECT;
        B(0x836) = 1;
        return 1;
    }
    if (window <= command_window(696) && FRONT == 13 &&
        action->action_id_13c >= 150 && action->action_id_13c <= 157 && PERMITTED) {
        SIMPLE(696);
    }
    if (B(0x83c) == 0 && FRONT == 12 && action->action_id_13c >= 150 && action->action_id_13c <= 158 && PERMITTED) {
        pack_input();
        int recovery = 160;
        if (action->field_5e6 > 0) {
            for (int i = 0; i < action->field_5e6; ++i) {
                if(reinterpret_cast<FighterCardRuntimeView *>(this)->cards_5e8[i].record_id_00 == 12) {
                    recovery -= 20;
                    if (recovery < 80)
                        recovery = 80;
                }
            }
        }
        fighter->spend_response_resource(200, recovery);
        F(0x838) = 15.0f;
        B(0x83c) = 1;
        if(action->action_id_13c>=154 && action->action_id_13c<=157)
            action->emit_effect(71,action->x_ec,action->y_f0+50.0,static_cast<unsigned char>(action->facing_104),1);
        else
            EFFECT;
        return 1;
    }
    if (window <= command_window(695) && FRONT == 0 && PERMITTED) {
        action->field_12c=0;
        pack_input();
        CONSUME;
        set_action(695);
        return 1;
    }
    if (window <= 50) {
        if (FRONT == 1 && PERMITTED) { SIMPLE(694); }
        if (FRONT == 15 && PERMITTED) { SIMPLE(693); }
        if (FRONT == 9 && PERMITTED) { SIMPLE(692); }
    }
    return 0;
}
#undef FIELD
#undef B
#undef F
#undef FRONT
#undef PERMITTED
#undef EFFECT
#undef CONSUME
#undef ACTIVATE
#undef SIMPLE
}
