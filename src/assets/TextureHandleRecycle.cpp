#include "ui/Title.hpp"
#include "engine/D3DTextureQuery.hpp"
#include <string.h>
#include <vector>
#include <list>
#include <deque>

namespace th123 {

// Checked generation/free-list view of the manager shared by texture loaders.
struct TextureTokenManager {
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

void TextureTokenManager::recycle(ResourceHandleToken token)
{
    EnterCriticalSection(&lock_48.critical_section_04);
    if (generations_28[token.slot_00] == token.generation_02) {
        generations_28[token.slot_00] = 0;
        free_slots_38.push_back(token.slot_00);
    }
    LeaveCriticalSection(&lock_48.critical_section_04);
}

unsigned char TitleResourceManager::release_title_resource_handle(DesignTextureHandle handle)
{
    if (handle == 0)
        return 0;
    for (int stage = 0; stage < 8; ++stage) {
        if (cached_handles_64[stage] == handle) {
            g_d3d_backend.device_020->SetTexture(stage, 0);
            cached_handles_64[stage] = 0;
        }
    }
    void **cell = lookup_token(handle);
    if (*cell != 0) {
        static_cast<D3DUnknown *>(*cell)->Release();
        *cell = 0;
    }
    ResourceHandleToken token;
    memcpy(&token, &handle.value, sizeof(token));
    reinterpret_cast<TextureTokenManager *>(this)->recycle(token);
    return 1;
}

} // namespace th123
