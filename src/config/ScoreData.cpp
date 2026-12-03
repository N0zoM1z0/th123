#include "ScoreData.hpp"

namespace th123 {

ScoreData g_score_data;

ScoreData *get_score_data()
{
    return &g_score_data;
}

bool ScoreData::has_available_item(int item)
{
    return available_items_50.find(item) != available_items_50.end();
}

} // namespace th123
