#include "TextureFileLoading.hpp"
#include "TextureManagerLifetime.hpp"
#include <string.h>

namespace {
struct AcquireSection {
    th123::Win32CriticalSection24 *section;
    explicit AcquireSection(CCriticalSection &lock) : section(&lock.section)
    {
        th123::EnterCriticalSection(section);
    }
    ~AcquireSection() { th123::LeaveCriticalSection(section); }
};
}

template <class T> T *CHandleManager<T>::acquire(th123::ResourceHandleToken &token)
{
    AcquireSection guard(lock);
    unsigned slot;
    if (free_slots.empty()) {
        slot = cells.size();
        if (++generation > 0xffff)
            generation = 1;
        token.slot_00 = static_cast<unsigned short>(slot);
        token.generation_02 = static_cast<unsigned short>(generation);
        T cell = 0;
        cells.push_back(cell);
        slots.push_back(&cells.back());
        generations.push_back(token.generation_02);
    } else {
        slot = free_slots.back();
        if (++generation > 0xffff)
            generation = 1;
        token.slot_00 = static_cast<unsigned short>(slot);
        token.generation_02 = static_cast<unsigned short>(generation);
        free_slots.pop_back();
        generations[slot] = token.generation_02;
    }
    return slots.at(slot);
}

th123::DesignTextureHandle TextureManager::load_texture(const char *path, unsigned *width, unsigned *height)
{
    th123::ResourceHandleToken token;
    memset(&token, 0, sizeof(token));
    IDirect3DTexture9 **cell = handles.acquire(token);
    *cell = 0;
    if (th123::TextureFileLoading::load(height, path, reinterpret_cast<th123::DdsTexture9 **>(cell), width) < 0) {
        handles.recycle(token);
        return th123::DesignTextureHandle();
    }
    unsigned packed;
    memcpy(&packed, &token, sizeof(packed));
    return th123::DesignTextureHandle(packed);
}
