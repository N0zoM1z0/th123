#include "TextureTokenManager.hpp"
#include "ui/Title.hpp"
#include "engine/D3DTextureQuery.hpp"
#include <string.h>

namespace th123 {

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
