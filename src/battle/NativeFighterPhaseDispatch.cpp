#include "NativeFighterSlotContext.hpp"
#include "FighterPhaseRenderState.hpp"
#include "NativeFighterPhaseObject.hpp"
#include "engine/RenderModeManager.hpp"

namespace th123 {

extern signed char g_fighter_phase_order_flag;

void NativeFighterSlotContext::run_action_callbacks()
{
    for (unsigned i=0;i<fighters_3c.size();++i)
        fighters_3c[i]->slot_40();
    for (unsigned i=0;i<fighters_3c.size();++i)
        fighters_3c[i]->owned_6f8->slot_0c();
    for (unsigned i=0;i<fighters_3c.size();++i)
        fighters_3c[i]->slot_28();
    for (unsigned i=0;i<fighters_3c.size();++i)
        fighters_3c[i]->update_common_character();
    for (unsigned i=0;i<fighters_3c.size();++i)
        fighters_3c[i]->owned_6f8->slot_10();
}

void NativeFighterSlotContext::commit_physics_status_timers()
{
    for (unsigned i=0;i<fighters_3c.size();++i)
        fighters_3c[i]->integrate_position();
    for (unsigned i=0;i<fighters_3c.size();++i)
        fighters_3c[i]->process_transient_status();
    for (unsigned i=0;i<fighters_3c.size();++i)
        fighters_3c[i]->decrement_timers();
}

void NativeFighterSlotContext::render_fighters()
{
    if (fighters_3c[1]->character_34c == 21) {
        g_fighter_phase_order_flag = 0;
    } else {
        if (fighters_3c[1]->action_13c >= 300) {
            if (fighters_3c[0]->action_13c < 300)
                g_fighter_phase_order_flag = 1;
        } else {
            if (fighters_3c[0]->action_13c >= 300)
                g_fighter_phase_order_flag = 0;
        }
    }
    g_render_mode_manager.set_gate_states(1,1);
    g_render_mode_manager.set_state_23(8);
    fighters_3c[1-g_fighter_phase_order_flag]->slot_2c();
    fighters_3c[g_fighter_phase_order_flag]->slot_2c();
    g_render_mode_manager.set_gate_states(0,0);
    for (unsigned i=2;i<fighters_3c.size();++i)
        fighters_3c[i]->slot_2c();
}

void NativeFighterSlotContext::render_owned_and_fighters()
{
    for (unsigned i=0;i<fighters_3c.size();++i)
        fighters_3c[i]->owned_6f8->render_objects();
    for (unsigned i=0;i<fighters_3c.size();++i)
        fighters_3c[i]->slot_30();
}

void NativeFighterSlotContext::render_owned_layer(int value)
{
    for (unsigned i=0;i<fighters_3c.size();++i)
        fighters_3c[i]->owned_6f8->render_layer(value);
}

void NativeFighterSlotContext::render_trails()
{
    for (unsigned i=0;i<fighters_3c.size();++i)
        fighters_3c[i]->trail_714.render_45aa00();
}

void NativeFighterSlotContext::finalize_render_state()
{
    for (unsigned i=0;i<fighters_3c.size();++i)
        fighters_3c[i]->effect_3ec.phase_4653f0();
}

} // namespace th123
