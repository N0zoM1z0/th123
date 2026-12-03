#pragma once

#include "ResourceHandleManager.hpp"
#include "engine/CriticalSectionWrapper.hpp"
#include <deque>
#include <list>
#include <vector>

namespace th123 {

// Checked generation/free-list view of the manager shared by texture loaders.
struct TextureTokenManager {
    void **acquire(ResourceHandleToken &token);
    void recycle(ResourceHandleToken token);
    void *vtable_00;
    std::deque<void *> cells_04;
    std::vector<void **> slots_18;
    std::vector<unsigned> generations_28;
    std::list<unsigned> free_slots_38;
    unsigned generation_44;
    CriticalSectionWrapper lock_48;
};

typedef char TokenManagerCells[offsetof(TextureTokenManager, cells_04) == 0x04 ? 1 : -1];
typedef char TokenManagerSlots[offsetof(TextureTokenManager, slots_18) == 0x18 ? 1 : -1];
typedef char TokenManagerGenerations[offsetof(TextureTokenManager, generations_28) == 0x28 ? 1 : -1];
typedef char TokenManagerFreeSlots[offsetof(TextureTokenManager, free_slots_38) == 0x38 ? 1 : -1];
typedef char TokenManagerLock[offsetof(TextureTokenManager, lock_48) == 0x48 ? 1 : -1];
typedef char TokenManagerPrefix[sizeof(TextureTokenManager) == 0x64 ? 1 : -1];

} // namespace th123
