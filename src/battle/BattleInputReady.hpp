#pragma once

#include "engine/CriticalSectionWrapper.hpp"
#include <stddef.h>

namespace th123 {

struct SynchronizedInputState;

struct BattleInputReadyView {
    unsigned char reserved_000[0x104];
    SynchronizedInputState *input_104;
    unsigned char reserved_108[0x1c];
    CriticalSectionWrapper lock_124;
    unsigned char published_140;
    unsigned char consumed_141;

    unsigned char is_ready_4712b0();
};

typedef char BattleInputReadyInputOffset[
    offsetof(BattleInputReadyView, input_104) == 0x104 ? 1 : -1];
typedef char BattleInputReadyLockOffset[
    offsetof(BattleInputReadyView, lock_124) == 0x124 ? 1 : -1];
typedef char BattleInputReadyPublishedOffset[
    offsetof(BattleInputReadyView, published_140) == 0x140 ? 1 : -1];

} // namespace th123
