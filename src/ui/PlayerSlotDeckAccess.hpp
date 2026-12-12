#pragma once
#include <deque>
#include <stddef.h>
namespace th123 {
// Pointer-only native signed spell-id view. The public profile lifetime
// still uses unsigned shorts for serialization of the same 16-bit values.
struct PlayerSlotDeckAccess {
    unsigned char unknown_000[0x1ac];
    std::deque<short> decks_1ac[20][4];
    std::deque<short> *get_deck(std::deque<short> *destination,int character,signed char index);
};
typedef char PlayerDeckArrayOffset[offsetof(PlayerSlotDeckAccess,decks_1ac)==0x1ac?1:-1];
}
