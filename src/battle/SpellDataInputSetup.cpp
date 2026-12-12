#include "SpellData.hpp"
#include "characters/CharacterSpellResource.hpp"

#include <deque>

namespace th123 {

typedef std::deque<short> NativeShortDeque;

// 0x004324F0 preserves a nullable Side+0x08 payload boundary.  The two
// destination fields are the native 0x14-byte VC8 deque representation; use
// its real assignment rather than a raw-header copy so ownership is retained.
void CharacterSpellResources::initialize_side_payload(
    const ShortDeque8 *payload)
{
    if (payload) {
        loaded =
            *reinterpret_cast<const NativeShortDeque *>(payload);
        selection =
            *reinterpret_cast<const NativeShortDeque *>(payload);
    }
}

void SpellDataOwner::set_sequence_mode(unsigned char value)
{
    selection_ids_34 = loaded_spell_ids_20;
    if (value == 0)
        return;

    // TH123 checks the twenty-card deck before entering the shuffle path.
    if (selection_ids_34.size() != 20) {
        selection_ids_34.clear();
        goto shuffle;
    }
    for (int i = 0; i < 20; ++i) {
        int repeats = 0;
        for (int j = 0; j < 20; ++j) {
            if (selection_ids_34[i] == selection_ids_34[j])
                ++repeats;
        }
        if (repeats >= 5) {
            selection_ids_34.clear();
            goto shuffle;
        }
    }

shuffle:
    shuffle_selection();
}

} // namespace th123
