#pragma once
#include "battle/FighterPhaseContext.hpp"
#include "battle/FighterPhaseContextRuntime.hpp"
#include <windows.h>
#include <list>

namespace th123 {
// Native four-slot context. The legacy three-slot views elsewhere in the
// repository still require layout review before a whole-program build.
struct NativeFighterSlotContext {
    std::list<FighterPhaseInitRequest> pending_00;
    unsigned char unknown_0c[0x14];
    HANDLE wake_20;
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
    void initialize_slot(unsigned slot, MatchSetup::Side *side, bool asynchronous);
};
typedef char WakeOffset[offsetof(NativeFighterSlotContext,wake_20)==0x20?1:-1];
typedef char ActiveSlotsOffset[offsetof(NativeFighterSlotContext,active_38)==0x38?1:-1];
typedef char FighterVectorOffset[offsetof(NativeFighterSlotContext,fighters_3c)==0x3c?1:-1];
typedef char ReleasedListOffset[offsetof(NativeFighterSlotContext,released_4c)==0x4c?1:-1];
}
