#pragma once
#include "battle/FighterPhaseContext.hpp"
#include "battle/FighterPhaseContextRuntime.hpp"
#include "platform/BattleThreadHandle.hpp"
#include <windows.h>
#include <list>

namespace th123 {
// Native four-slot context. The legacy three-slot views elsewhere in the
// repository still require layout review before a whole-program build.
struct NativeFighterSlotContext {
    std::list<FighterPhaseInitRequest> pending_00;
    unsigned char running_0c;
    unsigned char reserved_0d[3];
    BattleThreadHandle worker0_10;
    BattleThreadHandle worker1_18;
    HANDLE wake_20;
    HANDLE done_24;
    FighterPhaseObjectView *owned_28[4];
    unsigned char active_38[4];
    std::vector<FighterPhaseObjectView *> fighters_3c;
    std::list<FighterPhaseObjectView *> released_4c;
    NativeFighterSlotContext();
    ~NativeFighterSlotContext();
    void pending_worker_loop();
    void released_worker_loop();
    FighterPhaseObjectView *get_slot(unsigned slot);
    unsigned char slot_active(unsigned slot);
    void swap_slots(unsigned first, unsigned second);
    void rebuild_active_slots();
    void release_slots_and_signal();
    void run_action_callbacks();
    void commit_physics_status_timers();
    void render_fighters();
    void render_owned_and_fighters();
    void render_owned_layer(int value);
    void render_trails();
    void finalize_render_state();
    void release_slot(unsigned slot);
    bool activate_slot(unsigned slot);
    void initialize_slot(unsigned slot, MatchSetup::Side *side, bool asynchronous);
};
typedef char NativeFighterContextSize[sizeof(NativeFighterSlotContext)==0x58?1:-1];
typedef char WakeOffset[offsetof(NativeFighterSlotContext,wake_20)==0x20?1:-1];
typedef char ActiveSlotsOffset[offsetof(NativeFighterSlotContext,active_38)==0x38?1:-1];
typedef char FighterVectorOffset[offsetof(NativeFighterSlotContext,fighters_3c)==0x3c?1:-1];
typedef char ReleasedListOffset[offsetof(NativeFighterSlotContext,released_4c)==0x4c?1:-1];
}
