#include "battle/ScenarioTransition.hpp"
#include "battle/NativeBattlePhaseBlock.hpp"

namespace th123 {

unsigned char ScenarioTransitionView::dispatch_owned_string_458e80(
    String28 value)
{
    return reinterpret_cast<NativeBattlePhaseBlock *>(this)->scenario_068.select_label(String28(value, 0, static_cast<unsigned int>(-1)));
}

} // namespace th123
