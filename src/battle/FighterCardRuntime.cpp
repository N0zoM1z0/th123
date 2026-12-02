#include "FighterCardRuntime.hpp"
#include "config/ScoreData.hpp"

namespace th123 {

struct InfoManager;
extern InfoManager *g_info_manager;

bool FighterCardRuntimeView::is_card_entry_ready(signed char index)
{
    if (resource_level_5e6 <= index)
        return false;
    const int required = __max(
        1, cards_5e8[index].field_02 - (weather_52c == 2));
    if (resource_level_5e6 >= required)
        return true;
    if (resource_level_5e6 > 0 && weather_52c == 11)
        return true;
    return false;
}

void FighterCardRuntimeView::select_front_card(int source_token)
{
    if (resource_level_5e6 != 0) {
        if (source_token != 0) {
            if (post_advance_value_6f0 >= 0)
                statistic_candidate_6ec = post_advance_value_6f0;
            get_score_data()->record_sequence_result_42c060(
                other_170->record_key_34c, record_key_34c,
                cards_5e8[0].record_id_00);
            sequence_effect_3ec.reset_and_set_color();
        }
        reinterpret_cast<PlayerIndexedCallbackView *>(
            reinterpret_cast<unsigned char *>(g_info_manager) +
            static_cast<int>(player_350) * 0x154 + 0x1d4)
            ->invoke_indexed_record(cards_5e8[0].record_id_00, source_token);
    }
}

} // namespace th123
