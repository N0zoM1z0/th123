#pragma once

#include "engine/CriticalSectionWrapper.hpp"
#include "engine/TextureHandleValue.hpp"
#include "assets/ResourceHandleManager.hpp"
#include <deque>
#include <list>
#include <vector>

struct IDirect3DTexture9;

// Native RTTI at 0x871074 and 0x871008. The outer texture owner is
// non-polymorphic; its handle manager and cache occupy +0x00 and +0x64.
class CCriticalSection {
public:
    CCriticalSection() { th123::InitializeCriticalSection(&section); }
    virtual ~CCriticalSection() { th123::DeleteCriticalSection(&section); }

    th123::Win32CriticalSection24 section;
};

template <class T> class CHandleManager {
public:
    CHandleManager();
    virtual ~CHandleManager();
    T *lookup(unsigned token);
    T *acquire(th123::ResourceHandleToken &token);
    void recycle(th123::ResourceHandleToken token);

    std::deque<T> cells;
    std::vector<T *> slots;
    std::vector<unsigned> generations;
    std::list<unsigned> free_slots;
    unsigned generation;
    CCriticalSection lock;
};

struct TextureManager {
    TextureManager();
    th123::DesignTextureHandle load_texture(const char *path, unsigned *width, unsigned *height);
    void get_texture_size(unsigned handle, unsigned *width, unsigned *height);
    unsigned char release(th123::DesignTextureHandle handle);
    void bind(th123::DesignTextureHandle handle, int stage);

    CHandleManager<IDirect3DTexture9 *> handles;
    unsigned cached_handles[8];
};

// The method-only TitleResourceManager view is not a definition of this
// storage. Its callers continue to be verified separately for now.
extern TextureManager g_texture_manager;

typedef CHandleManager<IDirect3DTexture9 *> TextureHandleManager;
typedef char TextureCellsOffset[offsetof(TextureHandleManager, cells) == 0x04 ? 1 : -1];
typedef char TextureSlotsOffset[offsetof(TextureHandleManager, slots) == 0x18 ? 1 : -1];
typedef char TextureGenerationsOffset[offsetof(TextureHandleManager, generations) == 0x28 ? 1 : -1];
typedef char TextureFreeSlotsOffset[offsetof(TextureHandleManager, free_slots) == 0x38 ? 1 : -1];
typedef char TextureGenerationOffset[offsetof(TextureHandleManager, generation) == 0x44 ? 1 : -1];
typedef char TextureLockOffset[offsetof(TextureHandleManager, lock) == 0x48 ? 1 : -1];
typedef char TextureCacheOffset[offsetof(TextureManager, cached_handles) == 0x64 ? 1 : -1];
typedef char TextureManagerSize[sizeof(TextureManager) == 0x84 ? 1 : -1];
