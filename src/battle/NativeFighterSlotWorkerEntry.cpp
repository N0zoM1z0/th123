#include "NativeFighterSlotContext.hpp"
#include <objbase.h>

namespace th123 {
DWORD WINAPI native_pending_worker_entry(void *context)
{
    if (CoInitialize(0) >= 0) {
        static_cast<NativeFighterSlotContext *>(context)->pending_worker_loop();
        CoUninitialize();
    }
    return 0;
}

DWORD WINAPI native_released_worker_entry(void *context)
{
    if (CoInitialize(0) >= 0) {
        static_cast<NativeFighterSlotContext *>(context)->released_worker_loop();
        CoUninitialize();
    }
    return 0;
}
}
