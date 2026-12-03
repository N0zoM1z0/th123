#include "assets/TextureManagerLifetime.hpp"
#include "engine/D3DTextureQuery.hpp"
#include <string.h>

namespace {
struct ScopedSection {
    CCriticalSection *lock;
    explicit ScopedSection(CCriticalSection &section) : lock(&section)
    {
        th123::EnterCriticalSection(&lock->section);
    }
    ~ScopedSection() { th123::LeaveCriticalSection(&lock->section); }
};
}

template <class T> T *CHandleManager<T>::lookup(unsigned token)
{
    ScopedSection guard(lock);
    th123::ResourceHandleToken fields;
    memcpy(&fields, &token, sizeof(fields));
    if (generations.size() > fields.slot_00 && generations[fields.slot_00] == fields.generation_02)
        return slots.at(fields.slot_00);
    return 0;
}

template <class T> void CHandleManager<T>::recycle(th123::ResourceHandleToken token)
{
    th123::EnterCriticalSection(&lock.section);
    if (generations[token.slot_00] == token.generation_02) {
        generations[token.slot_00] = 0;
        free_slots.push_back(token.slot_00);
    }
    th123::LeaveCriticalSection(&lock.section);
}

void TextureManager::bind(th123::DesignTextureHandle handle, int stage)
{
    if (!handle) {
        th123::g_d3d_backend.device_020->SetTexture(stage, 0);
        cached_handles[stage] = 0;
    } else if (cached_handles[stage] != handle) {
        th123::g_d3d_backend.device_020->SetTexture(stage, *handles.lookup(handle));
        cached_handles[stage] = handle;
    }
}

unsigned char TextureManager::release(th123::DesignTextureHandle handle)
{
    if (!handle)
        return 0;
    for (int stage = 0; stage < 8; ++stage) {
        if (cached_handles[stage] == handle) {
            th123::g_d3d_backend.device_020->SetTexture(stage, 0);
            cached_handles[stage] = 0;
        }
    }
    IDirect3DTexture9 **cell = handles.lookup(handle);
    if (*cell) {
        reinterpret_cast<th123::D3DUnknown *>(*cell)->Release();
        *cell = 0;
    }
    th123::ResourceHandleToken token;
    memcpy(&token, &handle.value, sizeof(token));
    handles.recycle(token);
    return 1;
}
