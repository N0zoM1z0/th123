#pragma once

#include <deque>
#include <stddef.h>

namespace th123 {

struct NativeTransitionFighter {
    unsigned char prefix_000[0x184];
    short health_184, max_health_186;
    unsigned char fields_188[0x1c4];
    int character_key_34c;
    unsigned char fields_350[0x14e];
    short resource_49e, resource_4a0, round_value_4a2, round_value_4a4;
    unsigned char fields_4a6[0xcd];
    signed char terminal_delay_573;
    unsigned char terminal_pending_574, terminal_secondary_575, terminal_finalize_576;
    unsigned char round_complete_577;
    unsigned char fields_578[0x84];
    std::deque<short> cards_5fc;
    unsigned char fields_610[0x130];
    short round_value_740;
    void reset_round_counters();
};

typedef char NativeTransitionFighterResourceOffset[offsetof(NativeTransitionFighter, resource_49e)==0x49e?1:-1];
typedef char NativeTransitionFighterRoundValueOffset[offsetof(NativeTransitionFighter, round_value_740)==0x740?1:-1];

} // namespace th123
