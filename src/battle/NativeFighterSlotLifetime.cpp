#include "NativeFighterSlotContext.hpp"
#include <string.h>

namespace th123 {

DWORD WINAPI native_pending_worker_entry(void *context);
DWORD WINAPI native_released_worker_entry(void *context);

NativeFighterSlotContext::NativeFighterSlotContext()
{
    BattleThreadHandle *pending_worker = &worker0_10;
    BattleThreadHandle *released_worker = &worker1_18;
    g_fighter_phase_context = reinterpret_cast<FighterPhaseContext *>(this);
    running_0c = 1;
    wake_20 = CreateEventA(0, FALSE, FALSE, 0);
    done_24 = CreateEventA(0, FALSE, FALSE, 0);
    pending_worker->start(native_pending_worker_entry, this);
    released_worker->start(native_released_worker_entry, this);
    released_worker->set_priority(THREAD_PRIORITY_IDLE);
    memset(owned_28, 0, sizeof(owned_28));
    memset(active_38, 0, sizeof(active_38));
}

struct FighterPhaseOwnedHandle {
    virtual ~FighterPhaseOwnedHandle();
};

NativeFighterSlotContext::~NativeFighterSlotContext()
{
    running_0c = 0;
    SetEvent(wake_20);
    SetEvent(done_24);
    worker0_10.wait_for_exit();
    worker1_18.wait_for_exit();
    CloseHandle(wake_20);
    CloseHandle(done_24);

    while (released_4c.size() != 0) {
        FighterPhaseObjectView *fighter = released_4c.front();
        if (fighter)
            delete reinterpret_cast<FighterPhaseOwnedHandle *>(fighter);
        released_4c.pop_front();
    }
    for (int i = 0; i < 4; ++i) {
        if (owned_28[i]) {
            delete reinterpret_cast<FighterPhaseOwnedHandle *>(owned_28[i]);
            owned_28[i] = 0;
        }
    }
}

}
