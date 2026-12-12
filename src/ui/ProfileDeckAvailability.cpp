#include "ProfileDeckEdit.hpp"
#include "config/ScoreData.hpp"
#include <map>
#include <algorithm>
namespace th123 {
typedef std::map<int, SpellRecordView> SpellMap;
typedef std::deque<SpellMap::iterator> SpellIteratorDeque;
typedef std::map<int, int> ScoreCountMap;
int CProfileDeckEdit::available_count_for_index_448df0(int index)
{
    SpellMap::iterator &spell = filtered_49c[index];
    ScoreCountMap::iterator found;
    found = get_score_data()
                ->character_counts_a8[character_08].find(spell->first);
    if (found != get_score_data()
                     ->character_counts_a8[character_08].end()) {
        return found->second < 999 ? found->second : 999;
    }
    SpellMap::iterator &fallback_spell = filtered_49c[index];
    ScoreCountMap::iterator fallback;
    fallback = get_score_data()
                   ->common_counts_9c.find(fallback_spell->first);
    if (fallback != get_score_data()
                        ->common_counts_9c.end())
        return fallback->second < 999 ? fallback->second : 999;
    return 0;
}
}
