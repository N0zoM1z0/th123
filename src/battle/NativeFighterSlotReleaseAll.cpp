#include "NativeFighterSlotContext.hpp"

namespace th123 {
void NativeFighterSlotContext::release_slots_and_signal()
{
    for (int i = 0; i < 4; ++i) {
        active_38[i] = 0;
        if (owned_28[i]) {
            released_4c.push_back(owned_28[i]);
            owned_28[i] = 0;
        }
    }
    fighters_3c.clear();
    SetEvent(done_24);
}
}
