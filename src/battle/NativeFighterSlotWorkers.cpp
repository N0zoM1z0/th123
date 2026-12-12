#include "NativeFighterSlotContext.hpp"

namespace th123 {

struct FighterPhaseOwnedHandle {
    virtual ~FighterPhaseOwnedHandle();
};

void NativeFighterSlotContext::pending_worker_loop()
{
    while (running_0c) {
        WaitForSingleObject(wake_20, INFINITE);
        while (pending_00.size() != 0) {
            reinterpret_cast<FighterPhaseContextRuntimeView *>(this)
                ->initialize_slot_sync_4642f0(pending_00.front().slot, pending_00.front().side);
            pending_00.pop_front();
        }
    }
}

void NativeFighterSlotContext::released_worker_loop()
{
    while (running_0c) {
        WaitForSingleObject(done_24, INFINITE);
        while (released_4c.size() != 0) {
            FighterPhaseObjectView *fighter = released_4c.front();
            if (fighter)
                delete reinterpret_cast<FighterPhaseOwnedHandle *>(fighter);
            released_4c.pop_front();
        }
    }
}

}
