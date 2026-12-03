#include "assets/FileReaderInline.hpp"
#include "assets/ReplayHeader.hpp"
#include "battle/FixedSlotEnvelope.hpp"
#include "ui/ReplayHeaderService.hpp"
#include <string>
#include <vector>

namespace th123 {

struct ReplayRecordingHeader {
    unsigned char prefix[7];
    signed char slot_count;
    unsigned char suffix[2];
};

typedef std::vector<FixedSlotEnvelope> ReplaySlots;

struct ReplayRecordingState {
    unsigned char reserved_00[0x68];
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
    ReplaySlots slots_f4;
    unsigned reserved_104;
    std::string path_108;
    unsigned char reserved_124[0x1c];
    signed char last_slot_140;
};

typedef char CheckReplayHeader[sizeof(ReplayRecordingHeader) == 10 ? 1 : -1];
typedef char CheckReplaySlots[offsetof(ReplayRecordingState, slots_f4) == 0xf4 ? 1 : -1];
typedef char CheckReplayPath[offsetof(ReplayRecordingState, path_108) == 0x108 ? 1 : -1];
typedef char CheckReplayLastSlot[offsetof(ReplayRecordingState, last_slot_140) == 0x140 ? 1 : -1];

} // namespace th123

extern template void std::vector<th123::FixedSlotEnvelope>::clear();

namespace th123 {

bool ReplayHeaderServiceView::load_recording(const char *path)
{
    ReplayRecordingState &state = *reinterpret_cast<ReplayRecordingState *>(this);
    std::string filename("");
    filename.append(path);
    CFileReader file(filename.c_str());
    if (!file.is_open()) {
        state.path_108.assign("");
        return false;
    }
    state.path_108.assign(path);
    int code;
    file.read(&code, sizeof(code));
    if (!get_replay_header_variant())
        code &= 0xffff;
    if (code != get_current_replay_header_code()) {
        state.path_108.assign("");
        return false;
    }
    file.read(&state.header_e8, sizeof(ReplayRecordingHeader));
    state.last_slot_140 = state.header_e8.slot_count - 1;
    state.slots_f4.clear();
    {
        FixedSlotEnvelope empty;
        state.slots_f4.assign(state.header_e8.slot_count, empty);
    }
    for (int slot = 0; slot < state.header_e8.slot_count; ++slot) {
        if (!state.slots_f4[slot].deserialize_fixed_slot_envelope(&file))
            return false;
    }
    state.sequence_ready_6c = true;
    state.sequence_68 = 0;
    state.frame_ready_d4 = true;
    state.frame_d0 = 0;
    return true;
}

} // namespace th123
