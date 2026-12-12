#include "battle/BattleManagerStory.hpp"
#include "battle/BattleController.hpp"
#include "battle/NativeBattlePhaseBlock.hpp"
#include "battle/NativeFighterSlotContext.hpp"
#include "battle/NativeTransitionFighter.hpp"
#include "battle/GlobalBattlePairState.hpp"
#include "battle/BattleObjectManagerRuntime.hpp"
#include "config/ScoreData.hpp"
#include <windows.h>

extern "C" void __cdecl play_bgm(const char *);

namespace th123 {
struct PlayerInput;
PlayerInput *get_selected_input(unsigned);
void set_session_setup_option(unsigned);
void mt19937_seed_u32(unsigned);
unsigned char get_stage_for_character(int);
unsigned char get_bgm_for_character(int);
struct BattleInputSlotConfigView {
    void configure_session_input_slots(signed char, signed char);
};
struct ArcadePairSetupView {
    void initialize_battle_fighter_pair_46a490();
};
struct BattleObjectManagerResetView { void reset_battle_render_state_and_signal_465f70(); };
struct BattleAudioSetupView {
    void set_stage_music_433860(int, int);
};
extern int g_match_identifier;
extern GlobalBattlePairState g_global_battle_setup_state;

void CBattleManagerStory::slot_04(MatchSetup *setup)
{
    char path[260];
    if (get_game_mode() == 0 && get_session_setup_option() == 0)
        set_session_setup_option(1);
    if (get_session_setup_option() == 2)
        get_player2_input()->load_battle_setup_slot(0, setup);

    info_8c = reinterpret_cast<StoryInfoPhaseCounterView *>(g_info_manager);
    if (g_battle_phase_block) {
        g_battle_phase_block->initialize_character_story_script_458f10(
            setup->sides_08[0].character_key_00, get_selected_input(0), setup->match_identifier_00);
        g_battle_phase_block->parse_scenario_event_row_4591d0(&setup->sides_08[1]);
    }
    if (get_session_setup_option() == 1) {
        if (g_battle_phase_block) {
            signed char count = reinterpret_cast<NativeBattlePhaseBlock *>(g_battle_phase_block)->story_character_8e9;
            reinterpret_cast<BattleInputSlotConfigView *>(get_player2_input())->configure_session_input_slots(count, get_game_mode());
        } else
            reinterpret_cast<BattleInputSlotConfigView *>(get_player2_input())->configure_session_input_slots(1, get_game_mode());
        get_player2_input()->save_battle_setup_slot(0, setup);
    }
    mt19937_seed_u32(setup->seed_48);
    g_match_identifier = setup->match_identifier_00;
    reinterpret_cast<BattleObjectManagerResetView *>(g_battle_object_manager)->reset_battle_render_state_and_signal_465f70();
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->initialize_slot(0, &setup->sides_08[0], false);
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->initialize_slot(1, &setup->sides_08[1], false);
    reinterpret_cast<ArcadePairSetupView *>(this)->initialize_battle_fighter_pair_46a490();
    if (g_battle_phase_block)
        g_battle_phase_block->advance_scenario_script_page_458d10();
    else {
        if (setup->sides_08[0].character_key_00 == 6)
            setup->stage_04 = 16;
        else
            setup->stage_04 = get_stage_for_character(setup->sides_08[1].character_key_00);
        setup->bgm_id_05 = get_bgm_for_character(setup->sides_08[1].character_key_00);
        reinterpret_cast<BattleAudioSetupView *>(&frame_counter_04)->set_stage_music_433860(setup->stage_04, 0);
        wsprintfA(path,"data/bgm/st%02d.ogg",setup->bgm_id_05);
        play_bgm(path);
        transition_slot_34(1);
    }
    get_score_data()->clear_record_keys();
    continue_count_a0 = 3;
    continue_active_a4 = 0;
    reinterpret_cast<NativeTransitionFighter *>(fighter_0c)->terminal_delay_573 = 3;
    g_global_battle_setup_state.update_second();
}
}
