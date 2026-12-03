#include "assets/FileReaderInline.hpp"
#include "assets/ReplayHeader.hpp"
#include "battle/ReplayRecordingState.hpp"
#include "ui/ReplayHeaderService.hpp"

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
    state.last_slot_140 = state.header_e8.slot_count_07 - 1;
    state.slots_f4.clear();
    {
        FixedSlotEnvelope empty;
        state.slots_f4.assign(state.header_e8.slot_count_07, empty);
    }
    for (int slot = 0; slot < state.header_e8.slot_count_07; ++slot) {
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
