#include "Collision.hpp"
#include "SharedBattlePhase.hpp"
#include "NativeFighterSlotContext.hpp"
#include "BattleManagerVirtuals.hpp"
#include "engine/RenderModeManager.hpp"
#include "BattleObjectManagerRuntime.hpp"

namespace th123 {


struct InfoManagerPhaseView;
typedef void (__thiscall *InfoManagerPhaseCallback)(
    InfoManagerPhaseView *manager);

struct InfoManagerPhaseView {
    InfoManagerPhaseCallback *vtable_00;
};

BattleObjectManager *g_battle_object_manager;
FighterPhaseContext *g_fighter_phase_context;
EffectSink *g_effect_sink;
void __cdecl render_battle_debug_overlay();

void Fighter::emit_fighter_effect_433cc0(
    int effect_code,
    float x,
    float y,
    int direction,
    int trailing_value)
{
    g_effect_sink->emit_effect(
        effect_code, x, y, direction, trailing_value, this);
}

void SharedBattlePhaseController::run_shared_battle_phase_sequence()
{
    g_battle_object_manager->phase_466980();
    g_render_mode_manager.set_blend_mode(1);
    g_render_mode_manager.set_mode(2);
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->render_owned_and_fighters();
    g_render_mode_manager.set_mode(1);
    g_battle_object_manager->phase_4669f0();
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->render_owned_layer(-2);
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->finalize_render_state();
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->render_trails();
    g_effect_sink->phase_18(-1);
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->render_owned_layer(-1);
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->render_fighters();
    g_battle_object_manager->phase_466a50();
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->render_owned_layer(1);
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->render_owned_layer(2);
    g_effect_sink->phase_18(1);
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->render_owned_layer(3);
}

void CBattleManager::run_shared_pre_phase_46bf00()
{
    g_render_mode_manager.prepare_frame();
    reinterpret_cast<SharedBattlePhaseController *>(this)->run_shared_battle_phase_sequence();
    InfoManagerPhaseView *manager =
        reinterpret_cast<InfoManagerPhaseView *>(g_info_manager);
    manager->vtable_00[5](manager);
    render_battle_debug_overlay();
}

} // namespace th123
