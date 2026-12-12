#include "battle/GameMode.hpp"
#include "battle/PracticeInputState.hpp"
#include "battle/FighterObjectQueries.hpp"
#include "battle/NativeTransitionFighter.hpp"
#include "input/InputSelection.hpp"
#include "ui/MenuPractice.hpp"

namespace th123 {
extern int g_current_weather_id;
extern short g_info_mode_value_6fa88c;
extern PracticeBattleSettingsView *g_practice_settings;
struct PairEmbeddedModeView {
    void select_pair_mode(int,int);
};
struct PlayerSlotRecordScenarioView {
    void select_deck(unsigned char);
};
#define QUERY(f) reinterpret_cast<FighterObjectQueryView *>(f)
#define STATE(f) reinterpret_cast<NativeTransitionFighter *>(f)
#define PRACTICE reinterpret_cast<PracticeInputState *>(g_practice_settings)
// Complete first-pass native practice state update. The current object
// has the native 684-byte extent including its switch table, but the
// register assignment differs. This owner is not yet exact.
void PracticeInputState::update_practice_state()
{
    PreResetFighterView *first = g_scene_renderer->fighters_0c[0];
    PreResetFighterView *second = g_scene_renderer->fighters_0c[1];
    PreResetFighterView *fighters[2] = {first, second};
    if (get_game_mode() == GAME_MODE_PRACTICE) {
        switch (recovery_mode_3c) {
        case 4:
            if (!static_cast<unsigned char>(QUERY(second)->is_in_recovery_action())) {
                if (static_cast<unsigned char>(QUERY(second)->is_in_hitstun())) {
                    unknown_0c = 1;
                    break;
                }
                if (!static_cast<unsigned char>(QUERY(first)->is_idle_or_moving()) ||
                    !static_cast<unsigned char>(QUERY(second)->is_idle_or_moving()))
                    break;
            }
            unknown_0c = 0;
            break;
        case 0:
        case 2:
        case 3:
            unknown_0c = 1;
            break;
        case 1:
            unknown_0c = 0;
            break;
        }
        if (static_cast<unsigned char>(QUERY(first)->is_idle_or_moving())) {
            STATE(first)->health_184 = STATE(first)->max_health_186;
            STATE(first)->resource_4a0 = 1000;
            STATE(first)->resource_49e = 1000;
            STATE(first)->round_value_4a2 = 0;
            STATE(first)->round_value_4a4 = 0;
        }
        if (static_cast<unsigned char>(QUERY(second)->is_idle_or_moving())) {
            STATE(second)->health_184 = __max(1, STATE(second)->max_health_186 - position_mode_04 * 10000 / 10);
            if (PRACTICE->unknown_30 <= 5) {
                STATE(second)->resource_49e = __min(STATE(second)->resource_49e, PRACTICE->unknown_30 * 1000 / 5);
                STATE(second)->resource_4a0 = PRACTICE->unknown_30 * 1000 / 5;
                STATE(second)->round_value_4a4 = 0;
            } else {
                STATE(first)->resource_4a0 = 1000;
                STATE(first)->resource_49e = 1000;
                STATE(first)->round_value_4a2 = 0;
                STATE(second)->round_value_4a4 = 0;
            }
        }
        int weather;
        if (control_mode_2c) {
            weather = control_mode_2c - 1;
            g_info_mode_value_6fa88c = 999;
        } else {
            weather = 21;
            g_info_mode_value_6fa88c = 0;
        }
        if (weather != g_current_weather_id)
            reinterpret_cast<PairEmbeddedModeView *>(this)->select_pair_mode(weather, 1);
        if (practice_mode_34 == 3) {
            if (!second->link_750) {
                rebind_selected_input_43b640(1,1);
                if (get_selected_input(1)) {
                    reinterpret_cast<PlayerSlotRecordScenarioView *>(get_player_slot_record(1))->select_deck(get_selected_input_source(1));
                    second->link_750 = reinterpret_cast<PracticeInputLink *>(reinterpret_cast<unsigned char *>(get_player_slot_record(1)) + 0x138);
                }
            }
        } else {
            second->link_750 = 0;
        }
        return;
    }
    if (weather_override_08)
        g_info_mode_value_6fa88c = 999;
    if (position_mode_04 == 1) {
        for (int i = 0; i < 2; ++i) {
            PreResetFighterView *fighter = fighters[i];
            if (!static_cast<unsigned char>(QUERY(fighter)->is_in_hitstun()))
                STATE(fighter)->health_184 = STATE(fighter)->max_health_186;
            if (static_cast<unsigned char>(QUERY(fighter)->is_idle_or_moving())) {
                STATE(fighter)->resource_4a0 = 1000;
                STATE(fighter)->resource_49e = 1000;
                STATE(fighter)->round_value_4a2 = 0;
                STATE(fighter)->round_value_4a4 = 0;
            }
        }
    }
}
}
