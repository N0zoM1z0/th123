#include "battle/FighterCardRuntime.hpp"

namespace th123 {
struct InfoManager;
extern InfoManager *g_info_manager;

void FighterCardRuntimeView::consume_card(signed char index, signed char count, int source_token)
{
    if (resource_level_5e6 == 0)
        return;
    std::deque<FighterSequenceSlot>::iterator it = cards_5e8.begin() + index;
    if (count != 0) {
        index = __max(1, count - (weather_52c == 2));
    } else {
        index = __max(1, it->field_02 - (weather_52c == 2));
    }
    if (it->record_id_00 >= 200 && source_token > 0)
        sequence_effect_3ec.reset_and_set_color();
    reinterpret_cast<PlayerIndexedCallbackView *>(
        reinterpret_cast<unsigned char *>(g_info_manager) +
        static_cast<int>(player_350) * 0x154 + 0x1d4)
        ->invoke_indexed_record(it->record_id_00, source_token);
    history_5fc.push_back(it->record_id_00);
    for (signed char i=0;i<index && it!=cards_5e8.end();++i)
        it=cards_5e8.erase(it);
    resource_level_5e6=static_cast<signed char>(cards_5e8.size());
}
}
