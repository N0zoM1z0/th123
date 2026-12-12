#include "battle/GameMode.hpp"
#include "battle/PracticeInputState.hpp"
#include "ui/MenuPractice.hpp"
#include "input/InputManager.hpp"
#include "battle/FighterCardRuntime.hpp"
#include "battle/CollisionPhaseRuntime.hpp"
#include <deque>

namespace th123 {
struct CNetworkBase;
CNetworkBase *get_network_session();
GameMode get_game_mode();
bool __cdecl is_menu_initial_press(unsigned char,bool,bool,bool);
extern short g_info_mode_value_6fa88c;
extern int g_current_weather_id;
struct PairEmbeddedModeView {
    void select_pair_mode(int,int);
};
struct PracticeSceneView {
    unsigned char prefix_00[0xc];
    PreResetFighterView *fighters_0c[2];
};
extern PracticeSceneView *g_scene_renderer;
struct FighterObjectQueryView {
    int is_in_hitstun();
};

#define PRESS(k) is_menu_initial_press(static_cast<unsigned char>(k),false,false,false)
#define SECOND g_scene_renderer->fighters_0c[1]
#define FIRST g_scene_renderer->fighters_0c[0]
void PracticeInputState::update_local_practice_battle_controls_427190()
{
    if (get_network_session())
        return;
    if (get_game_mode()==2 || get_game_mode()==3) {
        if (PRESS(65)) {
            weather_override_08=0;
            g_info_mode_value_6fa88c=0;
            reinterpret_cast<PairEmbeddedModeView *>(this)->select_pair_mode(21,1);
        }
        if (PRESS(64)) {
            weather_override_08=1;
            reinterpret_cast<PairEmbeddedModeView *>(this)->select_pair_mode((g_current_weather_id+18)%19,1);
        }
        if (PRESS(63)) {
            weather_override_08=1;
            reinterpret_cast<PairEmbeddedModeView *>(this)->select_pair_mode((g_current_weather_id+1)%19,1);
        }
        if (PRESS(59))
            position_mode_04=(position_mode_04+1)%2;
    }
    if (get_game_mode()==8) {
        if (PRESS(59))
            position_mode_04=(position_mode_04+1)%11;
        if (SECOND->link_750) {
            if (PRESS(65)) {
                record_mode_10=2;
                CInputManagerEx *input=SECOND->link_750->input_00;
                input->use_injected_input=true;
                input->injected_mask=0;
            }
            if (PRESS(64)) {
                record_mode_10=0;
                SECOND->link_750->input_00->use_injected_input=false;
            }
            if (PRESS(63)) {
                record_mode_10=1;
                recording_18.clear();
                SECOND->link_750->input_00->use_injected_input=false;
            }
        }
    }
    if (get_game_mode()==2 || get_game_mode()==3 || get_game_mode()==8) {
        if (static_cast<unsigned char>(reinterpret_cast<FighterObjectQueryView *>(FIRST)->is_in_hitstun())==0 &&
            static_cast<unsigned char>(reinterpret_cast<FighterObjectQueryView *>(SECOND)->is_in_hitstun())==0) {
            if (PRESS(61)) {
                int count=5;
                do {
                    reinterpret_cast<collision_phase::PhaseFighter *>(FIRST)->advance_resource_sequence();
                    reinterpret_cast<collision_phase::PhaseFighter *>(SECOND)->advance_resource_sequence();
                } while (--count);
                reinterpret_cast<FighterCardRuntimeView *>(FIRST)->spell_data_57c.set_sequence_mode(1);
                reinterpret_cast<FighterCardRuntimeView *>(SECOND)->spell_data_57c.set_sequence_mode(1);
            }
            if (PRESS(60)) {
                int count=5;
                do {
                    reinterpret_cast<FighterCardRuntimeView *>(FIRST)->draw_card();
                    reinterpret_cast<FighterCardRuntimeView *>(SECOND)->draw_card();
                } while (--count);
            }
        }
    }
}
}
