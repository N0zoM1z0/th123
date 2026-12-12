#include "battle/Collision.hpp"
#include "battle/BattleObjectManagerRuntime.hpp"
#include "battle/BattlePresentation.hpp"
#include "battle/PracticeInputState.hpp"
#include "ui/MenuPractice.hpp"

namespace th123 {
extern PracticeBattleSettingsView *g_practice_settings;
extern unsigned g_frame_counter;

void BattlePresentationView::update_presentation()
{
    if (first_0c->round_value_740 != 0 || second_10->round_value_740 != 0)
        g_battle_object_manager->effect_level_delta_fc = -10;
    if (get_game_mode() != GAME_MODE_NETWORK_CLIENT &&
        get_game_mode() != GAME_MODE_NETWORK_WATCH)
        reinterpret_cast<PracticeInputState *>(g_practice_settings)->update_practice_state();
    g_effect_sink->unknown_14();
    g_battle_object_manager->update_background_runtime_466f40();
    ++g_frame_counter;
}
}
