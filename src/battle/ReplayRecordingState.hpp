#pragma once

#include "battle/FixedSlotEnvelope.hpp"
#include <string>
#include <vector>

namespace th123 {

struct ReplayRecordingHeader {
    unsigned char reserved_00[2];
    unsigned char month_02;
    unsigned char day_03;
    unsigned char reserved_04[3];
    signed char slot_count_07;
    unsigned char saved_token_mask_08;
    unsigned char reserved_09;
};

struct ReplayRecordingState {
    unsigned retained_tokens_00[2];
    unsigned char reserved_08[0x60];
    unsigned short sequence_68;
    unsigned short reserved_6a;
    bool sequence_ready_6c;
    unsigned char reserved_6d[0x63];
    unsigned short frame_d0;
    unsigned short reserved_d2;
    bool frame_ready_d4;
    unsigned char reserved_d5[0x13];
    ReplayRecordingHeader header_e8;
    unsigned short reserved_f2;
    std::vector<FixedSlotEnvelope> slots_f4;
    unsigned reserved_104;
    std::string path_108;
    unsigned char reserved_124[0x1c];
    signed char last_slot_140;
};

typedef char CheckReplayHeader[sizeof(ReplayRecordingHeader) == 10 ? 1 : -1];
typedef char CheckReplayHeaderOffset[offsetof(ReplayRecordingState, header_e8) == 0xe8 ? 1 : -1];
typedef char CheckReplaySlots[offsetof(ReplayRecordingState, slots_f4) == 0xf4 ? 1 : -1];
typedef char CheckReplayPath[offsetof(ReplayRecordingState, path_108) == 0x108 ? 1 : -1];
typedef char CheckReplayLastSlot[offsetof(ReplayRecordingState, last_slot_140) == 0x140 ? 1 : -1];

} // namespace th123
