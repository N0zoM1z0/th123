#include "NativeFighterSlotContext.hpp"

namespace th123 {
void NativeFighterSlotContext::rebuild_active_slots()
{
    fighters_3c.clear();
    for(int i=0;i<4;++i)
        if(owned_28[i]!=0 && active_38[i])
            fighters_3c.push_back(owned_28[i]);
}
}

template void std::list<th123::FighterPhaseObjectView *>::push_back(th123::FighterPhaseObjectView * const &);
