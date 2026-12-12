#pragma once
#include "battle/FighterPhaseContext.hpp"
#include <windows.h>
#include <list>

namespace th123 {
// Native four-slot context. The legacy three-slot views elsewhere in the
// repository still require layout review before a whole-program build.
struct NativeFighterSlotContext {
    unsigned char unknown_00[0x24];
    HANDLE done_24;
    FighterPhaseObjectView *owned_28[4];
    unsigned char active_38[4];
    std::vector<FighterPhaseObjectView *> fighters_3c;
    std::list<FighterPhaseObjectView *> released_4c;
    FighterPhaseObjectView *get_slot(unsigned slot);
    unsigned char slot_active(unsigned slot);
    void swap_slots(unsigned first, unsigned second);
    void rebuild_active_slots();
    void release_slot(unsigned slot);
    bool activate_slot(unsigned slot);
};
typedef char ActiveSlotsOffset[offsetof(NativeFighterSlotContext,active_38)==0x38?1:-1];
typedef char FighterVectorOffset[offsetof(NativeFighterSlotContext,fighters_3c)==0x3c?1:-1];
typedef char ReleasedListOffset[offsetof(NativeFighterSlotContext,released_4c)==0x4c?1:-1];
}
