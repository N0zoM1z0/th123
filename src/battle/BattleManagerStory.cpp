#include "BattleManagerStory.hpp"
#include "BattleController.hpp"
#include "GameMode.hpp"
#include "NativeTransitionFighter.hpp"
#include "NativeBattlePhaseBlock.hpp"
#include "ui/MenuEnd.hpp"
#include "config/ScoreData.hpp"
#include "config/GameConfig.hpp"
#include "../ui/SceneTransitionState.hpp"

namespace th123 {

extern "C" __declspec(dllimport) void *__stdcall CreateEventA(
    void *, int, int, const char *);
extern "C" __declspec(dllimport) unsigned __stdcall WaitForSingleObject(
    void *, unsigned);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

struct StoryEventWait {
    void *handle;
    unsigned wait_ms;

    StoryEventWait() : handle(CreateEventA(0, 0, 0, 0)), wait_ms(0x10) {}
    ~StoryEventWait() { CloseHandle(handle); }
    void wait() { WaitForSingleObject(handle, wait_ms); }
};

void __cdecl refresh_continue_network_state();
#define FIRST reinterpret_cast<NativeTransitionFighter *>(fighter_0c)
#define SECOND reinterpret_cast<NativeTransitionFighter *>(fighter_10)
#define STORY reinterpret_cast<NativeBattlePhaseBlock *>(g_battle_phase_block)

extern short g_info_mode_value_6fa88c;

void CBattleManagerStory::reset_info_mode_and_present_471580()
{
    g_info_mode_value_6fa88c = 0;
    update_presentation_46b160_view();
}

int CBattleManagerStory::run_scenario_gate_471590()
{
    reset_fighter_fields_6b4_728_view();
    if (!g_battle_phase_block->run_scenario_step())
        transition_slot_34(1);
    run_global_action_owned_phase_view();
    run_global_position_status_timer_phase_view();
    run_post_update_callbacks_view();
    return 0;
}

int CBattleManagerStory::run_countdown_pipeline_4715d0()
{
    if (info_8c->counter_494 != 0)
        --info_8c->counter_494;
    pre_reset_slot_40();
    reset_fighter_fields_6bc_728_view();
    run_global_action_owned_phase_view();
    resolve_fighter_body_collision();
    run_global_position_status_timer_phase_view();
    run_post_update_callbacks_view();
    if (pending_08 != 0)
        transition_slot_34(2);
    return 0;
}

int CBattleManagerStory::slot_18()
{
    if (info_8c->counter_494 != 0)
        --info_8c->counter_494;
    pre_reset_slot_40();
    run_global_action_owned_phase_view();
    run_attack_projectile_collision_phase();
    resolve_fighter_body_collision();
    run_global_position_status_timer_phase_view();
    run_post_update_callbacks_view();
    slot_30();
    return 0;
}

int CBattleManagerStory::run_threshold_pipeline_471670()
{
    unsigned threshold=0;
    switch (mode_90) {
    case 0: case 3: threshold = 0; break;
    case 1: case 4: threshold = 120; break;
    case 2: case 5: threshold = 180; break;
    }
    unsigned frame = frame_counter_04;
    if (frame >= threshold || (static_cast<unsigned char>(frame) & 3) == 0) {
        pre_reset_slot_40();
        if (mode_90 == 2 && frame_counter_04 > threshold)
            reset_fighter_fields_6b4_728_view();

        unsigned char was_pending = FIRST->terminal_pending_574;
        run_global_action_owned_phase_view();
        if (was_pending != 0 && FIRST->terminal_pending_574 == 0)
            FIRST->health_184 = FIRST->max_health_186;

        run_attack_projectile_collision_phase();
        resolve_fighter_body_collision();
        run_global_position_status_timer_phase_view();
    }
    run_post_update_callbacks_view();
    if ((SECOND->round_complete_577 & FIRST->round_complete_577) != 0)
        transition_slot_34(2);
    return 0;
}

int CBattleManagerStory::run_interlude_pipeline()
{
    reset_fighter_fields_6b4_728_view();
    if (info_8c->counter_494 < 30)
        ++info_8c->counter_494;
    if (!g_battle_phase_block->run_scenario_step())
        transition_slot_34(2);
    run_global_action_owned_phase_view();
    resolve_fighter_body_collision();
    run_global_position_status_timer_phase_view();
    run_post_update_callbacks_view();
    return 0;
}

int CBattleManagerStory::run_180_300_pipeline_471740()
{
    unsigned frame = frame_counter_04;
    if (frame > 180 || (static_cast<unsigned char>(frame) & 3) == 0 ||
        SECOND->terminal_pending_574 == 3) {
        pre_reset_slot_40();
        if (frame_counter_04 >= 180)
            reset_fighter_fields_6b4_728_view();
        run_global_action_owned_phase_view();
        run_attack_projectile_collision_phase();
        resolve_fighter_body_collision();
        run_global_position_status_timer_phase_view();
    }

    run_post_update_callbacks_view();
    if (frame_counter_04 > 300) {
        if (get_session_setup_option() == 2) {
            if (!g_battle_phase_block || FIRST->terminal_finalize_576 ||
                STORY->page_index_8e8 >= STORY->story_character_8e9)
                return 2;
        }
        if (static_cast<int>(get_game_mode()) == 7) {
            if (reinterpret_cast<unsigned char *>(get_game_config())[0x73] == 0 ||
                reinterpret_cast<unsigned char *>(get_game_config())[0x73] == 1) {
                refresh_continue_network_state();
            } else if (reinterpret_cast<unsigned char *>(get_game_config())[0x73] == 4) {
                get_score_data()->clear_record_keys();
                install_menu_object(new CMenuEnd(this));
                return 0;
            }
            return 2;
        }
        transition_slot_34(6);
    }
    return 0;
}

int CBattleManagerStory::run_story_pipeline_4717e0()
{
    reset_fighter_fields_6b4_728_view();

    if (info_8c->counter_494 < 30)
        ++info_8c->counter_494;

    if (g_battle_phase_block->run_scenario_step() <= 0) {
        if (FIRST->terminal_finalize_576 != 0 && FIRST->terminal_pending_574 != 3) {
            transition_slot_34(7);
            return 0;
        }
        if (STORY->page_index_8e8 >= STORY->story_character_8e9)
            return 3;

        StoryEventWait event;
        while (get_async_scene_load_request() != 0)
            event.wait();
        prepare_match_roster_470060();
    }

    run_global_action_owned_phase_view();
    resolve_fighter_body_collision();
    run_global_position_status_timer_phase_view();
    run_post_update_callbacks_view();
    return 0;
}

} // namespace th123
