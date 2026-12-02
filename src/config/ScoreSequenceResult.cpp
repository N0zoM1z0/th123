#include "ScoreData.hpp"
#include "battle/GameMode.hpp"
#include "input/InputSelection.hpp"

namespace th123 {

void ScoreData::record_sequence_result_42c060(
    int range_selector, int key_00, int key_08)
{
    if (get_game_mode() != 0 || get_session_setup_option() == 2)
        return;

    for (std::vector<ObservedRecord24>::iterator record =
             records_1a4[range_selector].begin();
         record != records_1a4[range_selector].end();
         ++record) {
        if (record->key_00 == key_00 && record->key_08 == key_08) {
            ++record->sequence_result_count_0c;
            return;
        }
    }
}

} // namespace th123
