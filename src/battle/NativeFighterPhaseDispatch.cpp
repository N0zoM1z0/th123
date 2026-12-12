#include "NativeFighterSlotContext.hpp"
#include "FighterPhaseRenderState.hpp"
#include "FighterEmbeddedStateRuntime.hpp"
#include "engine/RenderModeManager.hpp"

namespace th123 {

extern signed char g_fighter_phase_order_flag;

struct FighterPhaseSubobjectView {
    virtual void slot_00();
    virtual void slot_04();
    virtual void slot_08();
    virtual void slot_0c();
    virtual void slot_10();
    virtual void render_layer(int);
    virtual void render_objects();
};

struct FighterPhaseObjectView {
#define SLOT(n) virtual void slot_##n();
    SLOT(00) SLOT(04) SLOT(08) SLOT(0c) SLOT(10) SLOT(14) SLOT(18) SLOT(1c)
    SLOT(20) SLOT(24) SLOT(28) SLOT(2c) SLOT(30) SLOT(34) SLOT(38) SLOT(3c)
    SLOT(40)
#undef SLOT
    unsigned char fields_004[0x138];
    short action_13c;
    unsigned char fields_13e[0x20e];
    int character_34c;
    unsigned char fields_350[0x9c];
    FighterEmbeddedState3d0Runtime effect_3ec;
    unsigned char fields_after_effect[0x6f8-0x3ec-sizeof(FighterEmbeddedState3d0Runtime)];
    FighterPhaseSubobjectView *owned_6f8;
    unsigned char fields_6fc[0x18];
    FighterPhaseRenderState trail_714;

    void update_common_character();
    void integrate_position();
    void process_transient_status();
    void decrement_timers();
};

typedef char FighterPhaseCharacterOffset[offsetof(FighterPhaseObjectView, character_34c)==0x34c?1:-1];
typedef char FighterPhaseEffectOffset[offsetof(FighterPhaseObjectView, effect_3ec)==0x3ec?1:-1];
typedef char FighterPhaseOwnedOffset[offsetof(FighterPhaseObjectView, owned_6f8)==0x6f8?1:-1];
typedef char FighterPhaseTrailOffset[offsetof(FighterPhaseObjectView, trail_714)==0x714?1:-1];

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
