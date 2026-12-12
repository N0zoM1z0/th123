#include "ScoreData.hpp"
#include "input/InputSelection.hpp"

namespace th123 {

void ScoreData::mark_secondary_available(int character)
{
    if (get_session_setup_option() != 2 && !get_network_session() && character < 20)
        secondary_available_30[character] = 1;
}

} // namespace th123
