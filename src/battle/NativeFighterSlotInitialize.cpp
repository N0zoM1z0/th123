#include "NativeFighterSlotContext.hpp"

extern template void std::list<th123::FighterPhaseInitRequest>::push_back(const th123::FighterPhaseInitRequest &);

namespace th123 {
void NativeFighterSlotContext::initialize_slot(unsigned slot, MatchSetup::Side *side, bool asynchronous)
{
    if (slot <= 3) {
        release_slot(slot);
        if (asynchronous) {
            FighterPhaseInitRequest request;
            request.slot = slot;
            request.side = side;
            pending_00.push_back(request);
            SetEvent(wake_20);
        } else {
            reinterpret_cast<FighterPhaseContextRuntimeView *>(this)->initialize_slot_sync_4642f0(slot, side);
        }
    }
}
}
