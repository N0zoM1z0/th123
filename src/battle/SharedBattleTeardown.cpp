#include "NativeFighterSlotContext.hpp"
#include "BattleObjectManagerRuntime.hpp"
#include "EventEffectStateData.hpp"
#include "PracticeInputState.hpp"
#include "Collision.hpp"
#include "ui/MenuPractice.hpp"

namespace th123 {

void __cdecl destroy_scene_managers();
void __cdecl release_common_fighter_pat();
extern PracticeBattleSettingsView *g_practice_settings;

void __cdecl destroy_shared_battle_runtime()
{
    destroy_scene_managers();
    g_event_effect_state->prepare_shutdown_469ec0();
    reinterpret_cast<CEffectManager<EffectObject> *>(g_effect_sink)->clear_effects_and_resources();
    delete reinterpret_cast<PracticeInputState *>(g_practice_settings);
    delete reinterpret_cast<CEffectManager<EffectObject> *>(g_effect_sink);
    delete g_event_effect_state;
    delete g_battle_object_manager;
    delete reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context);
    release_common_fighter_pat();
}

}
