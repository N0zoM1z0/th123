#include "battle/BattleManagerVirtuals.hpp"
#include "battle/BattleController.hpp"
#include "battle/NativeFighterSlotContext.hpp"
#include "config/ScoreArcadeRewards.hpp"

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *, const char *, ...);
extern "C" void __cdecl load_bgm_source(const char *);

namespace th123 {
struct BattleObjectManagerResetView {
    void reset_battle_render_state_and_signal_465f70();
};
struct BattleObjectManager;
extern BattleObjectManager *g_battle_object_manager;
struct BattleAudioSetupView {
    void set_stage_music_433860(int, int);
};
struct ArcadePairSetupView {
    void initialize_battle_fighter_pair_46a490();
};
struct BattleInputSlotConfigView {
    void configure_session_input_slots(signed char, signed char);
};
extern int g_match_identifier;
void mt19937_seed_u32(unsigned);
int selector_random_roll(int);
MenuInput *get_combined_menu_input();

void CBattleManager::prepare_battle_setup_472110(MatchSetup *setup)
{
    char path[260];
    if (get_session_setup_option() == 2) {
        get_player2_input()->load_battle_setup_slot(0, setup);
    } else if (get_session_setup_option() == 1) {
        reinterpret_cast<BattleInputSlotConfigView *>(get_player2_input())
            ->configure_session_input_slots(1, get_game_mode());
        get_player2_input()->save_battle_setup_slot(0, setup);
    }

    g_match_identifier = setup->match_identifier_00;
    mt19937_seed_u32(setup->seed_48);
    reinterpret_cast<BattleObjectManagerResetView *>(g_battle_object_manager)
        ->reset_battle_render_state_and_signal_465f70();
    reinterpret_cast<BattleAudioSetupView *>(&frame_counter_04)
        ->set_stage_music_433860(setup->stage_04, 0);
    wsprintfA(path, "data/bgm/st%02d.ogg", setup->bgm_id_05);
    load_bgm_source(path);
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)
        ->initialize_slot(0, &setup->sides_08[0], false);
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)
        ->initialize_slot(1, &setup->sides_08[1], false);
    reinterpret_cast<ArcadePairSetupView *>(this)->initialize_battle_fighter_pair_46a490();
    *reinterpret_cast<unsigned char *>(reinterpret_cast<unsigned char *>(this) + 0x904) = 0;
    get_score_data()->clear_record_keys();
    int count = static_cast<signed char>(selector_random_roll(3)) + 2;
    if (count > 0) {
        int remaining = count;
        do {
            reinterpret_cast<ScoreArcadeView *>(get_score_data())->award_random_card();
        } while (--remaining);
    }
    phase_object_8c.slot_00(get_combined_menu_input());
}

void CBattleManager::slot_08()
{
    phase_object_8c.slot_04();
}

} // namespace th123
