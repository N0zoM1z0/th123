#pragma once
#include "battle/FighterInputSnapshot.hpp"
#include "battle/PracticeInputState.hpp"
#include <deque>
#include <stddef.h>
namespace th123 {
struct NativeScriptedInputView {
#define SLOT(n) virtual void slot_##n();
    SLOT(00) SLOT(04) SLOT(08) SLOT(0c) SLOT(10) SLOT(14) SLOT(18) SLOT(1c)
    SLOT(20) SLOT(24) SLOT(28) SLOT(2c) SLOT(30) SLOT(34) SLOT(38) SLOT(3c)
    SLOT(40) SLOT(44) SLOT(48) SLOT(4c) SLOT(50)
#undef SLOT
    virtual void bound_policy();
    virtual void cpu_policy();
    virtual void alternate_policy();
    unsigned char unknown_004[0xe8];
    float x_ec;
    unsigned char unknown_f0[0x4c];
    short action_13c;
    unsigned char unknown_13e[0x612];
    PracticeInputLink *link_750;
    int horizontal_754, vertical_758;
    int buttons_75c[6];
    FighterInputSnapshotValues snapshot_774;
    int edge_794[6];
    signed char timer_7ac;
    std::deque<short> history_7b0;
    unsigned state_7c4, state_7c8;
    signed char mode_7cc;
    void sample_input();
    void update_cpu_input();
    void update_scripted_input();
    void reset_history();
};
typedef char NativeInputLinkOffset[offsetof(NativeScriptedInputView,link_750)==0x750?1:-1];
typedef char NativeInputSnapshotOffset[offsetof(NativeScriptedInputView,snapshot_774)==0x774?1:-1];
typedef char NativeInputTimerOffset[offsetof(NativeScriptedInputView,timer_7ac)==0x7ac?1:-1];
typedef char NativeInputHistoryOffset[offsetof(NativeScriptedInputView,history_7b0)==0x7b0?1:-1];
typedef char NativeInputModeOffset[offsetof(NativeScriptedInputView,mode_7cc)==0x7cc?1:-1];
}
