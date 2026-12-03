#pragma once

namespace th123 {

// The list at CSelect +0x98 stores the numeric character keys used in
// name_%02d.bmp. Key 20 is admitted even when the score unlock flag is clear.
// An enum keeps the SDK's element-wise construction path for these DWORDs.
enum SelectCharacterKey {
    SELECT_CHARACTER_FIRST = 0,
    SELECT_CHARACTER_ALWAYS_AVAILABLE = 20,
};
typedef char SelectCharacterKey_size[sizeof(SelectCharacterKey) == 4 ? 1 : -1];

} // namespace th123
