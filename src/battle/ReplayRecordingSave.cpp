#include "assets/FileReader.hpp"
#include "assets/ReplayHeader.hpp"
#include "battle/ReplayRecordingState.hpp"
#include "platform/SystemUtilities.hpp"
#include "ui/ReplayHeaderService.hpp"

#include <mbstring.h>
#include <time.h>

extern "C" __declspec(dllimport) int __stdcall MakeSureDirectoryPathExists(const char *);

namespace th123 {

void ReplayHeaderServiceView::save_recording(const char *path)
{
    ReplayRecordingState &state = *reinterpret_cast<ReplayRecordingState *>(this);
    unsigned char directory[260];
    char filename[260];
    g_module_path_text.split_path_components(path, reinterpret_cast<char *>(directory), filename);
    for (unsigned char *slash = _mbschr(directory, '/'); slash; slash = _mbschr(directory, '/'))
        *slash = '\\';
    const unsigned char *dot = _mbschr(directory, '.');
    if (dot) {
        if (dot[1] == '.' && dot[2] == '\\')
            return;
        // Preserve the original second multibyte scan for this path.
        _mbschr(directory, '.');
    }
    if (!MakeSureDirectoryPathExists(reinterpret_cast<const char *>(directory)))
        return;

    CFileWriter writer(path);
    const int code = get_current_replay_header_code();
    writer.write(&code, sizeof(code));
    __time64_t now;
    _time64(&now);
    tm local;
    _localtime64_s(&local, &now);
    state.header_e8.day_03 = local.tm_mday;
    state.header_e8.month_02 = local.tm_mon + 1;
    state.header_e8.slot_count_07 = state.last_slot_140 + 1;
    state.header_e8.saved_token_mask_08 =
        (state.retained_tokens_00[1] != 0) * 2 + (state.retained_tokens_00[0] != 0);
    writer.write(&state.header_e8, sizeof(state.header_e8));
    for (int slot = 0; slot < state.header_e8.slot_count_07; ++slot)
        state.slots_f4[slot].serialize_fixed_slot_envelope(&writer);
}

} // namespace th123
