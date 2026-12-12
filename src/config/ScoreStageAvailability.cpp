#include "ScoreStageAvailability.hpp"
#include "input/InputSelection.hpp"


namespace th123 {
void ScoreStageAvailabilityView::mark_stage_available(int stage)
{
    if (get_session_setup_option() != 2 && get_network_session() == 0)
        available_items_50.insert(static_cast<unsigned>(stage));
}
}
