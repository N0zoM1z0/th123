#include "battle/NativeBattlePhaseBlock.hpp"
#include "battle/BattleController.hpp"
#include "battle/ScenarioTransition.hpp"
#include "config/ScoreData.hpp"
#include <windows.h>

namespace th123 {

int __cdecl resolve_scenario_event_name(std::string value);
const char *__cdecl character_key_to_name(int key);

signed char BattlePhaseBlock::run_scenario_step()
{
    return reinterpret_cast<NativeBattlePhaseBlock *>(this)->scenario_068.update();
}

void BattlePhaseBlock::render_scenario()
{
    reinterpret_cast<NativeBattlePhaseBlock *>(this)->scenario_068.render();
}

void BattlePhaseBlock::advance_scenario_script_page_458d10()
{
    NativeBattlePhaseBlock *state = reinterpret_cast<NativeBattlePhaseBlock *>(this);
    char path[260];
    wsprintfA(path,"data/scenario/%s/%03d.txt",state->character_name_000.c_str(),state->page_index_8e8);
    state->scenario_068.load_page(path);
    state->scenario_068.advance_until_ready_454f10();
    ++state->page_index_8e8;
}

int ScenarioTransitionView::consume_transition_code_458d90()
{
    NativeBattlePhaseBlock *state = reinterpret_cast<NativeBattlePhaseBlock *>(this);
    int value = state->destination_values_8f8.front();
    state->destination_values_8f8.erase(state->destination_values_8f8.begin());
    return value;
}

void NativeBattlePhaseBlock::finish_story()
{
    get_score_data()->record_story_event(resolve_scenario_event_name(character_name_000),selected_column_8e4);
    char path[260];
    wsprintfA(path,"data/scenario/%s/ed.txt",character_name_000.c_str());
    scenario_068.load_page(path);
    scenario_068.advance_until_ready_454f10();
}

void BattlePhaseBlock::initialize_character_story_script_458f10(
    int character_key, void *selected_input, int selected_column)
{
    NativeBattlePhaseBlock *state = reinterpret_cast<NativeBattlePhaseBlock *>(this);
    state->character_name_000 = character_key_to_name(character_key);
    state->selected_input_8e0 = selected_input;
    state->selected_column_8e4 = selected_column;
    state->page_index_8e8 = 0;
    std::string path = "data/csv/" + state->character_name_000 + "/story.csv";
    state->reader_038.load(path.c_str());
    state->story_character_8e9 = static_cast<signed char>(state->reader_038.next_int());
    state->reader_038.advance_row();
    state->scenario_068.configure(static_cast<CInputManager *>(state->selected_input_8e0));
}

}
