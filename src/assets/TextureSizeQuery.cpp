#include "assets/ResourceHandleManager.hpp"
#include "engine/D3DTextureQuery.hpp"
#include "ui/Title.hpp"

#include <vector>
#include <string.h>

namespace th123 {
namespace {

struct ScopedResourceLock {
    CriticalSectionWrapper *lock;
    explicit ScopedResourceLock(CriticalSectionWrapper &section) : lock(&section)
    {
        lock->enter();
    }
    ~ScopedResourceLock()
    {
        lock->leave();
    }
};

} // namespace

void **CHandleManager4::lookup_token(unsigned token)
{
    typedef std::vector<void **> SlotVector;
    typedef std::vector<unsigned> GenerationVector;
    typedef char slot_size[sizeof(SlotVector) == sizeof(stable_resource_slot_vector_18) ? 1 : -1];
    typedef char generation_size[sizeof(GenerationVector) == sizeof(generation_vector_28) ? 1 : -1];
    typedef char lock_size[sizeof(CriticalSectionWrapper) == sizeof(lock_48) ? 1 : -1];

    ScopedResourceLock guard(*reinterpret_cast<CriticalSectionWrapper *>(lock_48));
    GenerationVector &generations = *reinterpret_cast<GenerationVector *>(generation_vector_28);
    SlotVector &slots = *reinterpret_cast<SlotVector *>(stable_resource_slot_vector_18);
    ResourceHandleToken fields;
    memcpy(&fields, &token, sizeof(fields));
    if (fields.slot_00 >= generations.size() || generations[fields.slot_00] != fields.generation_02)
        return 0;
    return slots.at(fields.slot_00);
}

void TitleResourceManager::bind_texture(DesignTextureHandle handle, int stage)
{
    if (!handle) {
        g_d3d_backend.device_020->SetTexture(stage, 0);
        cached_handles_64[stage] = 0;
    } else if (cached_handles_64[stage] != handle) {
        g_d3d_backend.device_020->SetTexture(stage, *lookup_token(handle));
        cached_handles_64[stage] = handle;
    }
}

void TitleResourceManager::get_texture_size(unsigned handle, unsigned *width, unsigned *height)
{
    if (!handle) {
        *width = 256;
        *height = 256;
        return;
    }

    g_d3d_backend.critical_section_000.enter();
    D3DSurface9 *surface;
    static_cast<D3DTexture9 *>(*lookup_token(handle))->GetSurfaceLevel(0, &surface);
    D3DSurfaceDescription32 description;
    surface->GetDesc(&description);
    *width = description.width_18;
    *height = description.height_1c;
    surface->Release();
    g_d3d_backend.critical_section_000.leave();
}

} // namespace th123

// Keep the real handle-release caller visible to VC8 whole-program codegen.
#include "TextureHandleRecycle.cpp"
