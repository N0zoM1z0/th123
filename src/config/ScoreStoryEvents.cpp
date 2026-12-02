#include "ScoreData.hpp"
#include "input/InputSelection.hpp"

namespace th123 {

void ScoreData::clear_record_keys()
{
    record_keys_198.clear();
}

void ScoreData::record_story_event(int event_id, int selected_column)
{
    if (get_session_setup_option() == 2)
        return;
    if (get_network_session() != 0)
        return;

    flags_04 |= 1u << selected_column;
    event_columns_08[event_id] |= static_cast<unsigned char>(1u << selected_column);
    refresh_story_progress();
    persist_score_data();
}

} // namespace th123
