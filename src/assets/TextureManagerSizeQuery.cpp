#include "TextureManagerLifetime.hpp"
#include "engine/D3DTextureQuery.hpp"

void TextureManager::get_texture_size(unsigned handle, unsigned *width, unsigned *height)
{
    if (!handle) {
        *width = 256;
        *height = 256;
        return;
    }

    th123::D3DBackend &backend = th123::g_d3d_backend;
    backend.critical_section_000.enter();
    th123::D3DSurface9 *surface;
    reinterpret_cast<th123::D3DTexture9 *>(*handles.lookup(handle))->GetSurfaceLevel(0, &surface);
    th123::D3DSurfaceDescription32 description;
    surface->GetDesc(&description);
    *width = description.width_18;
    *height = description.height_1c;
    surface->Release();
    backend.critical_section_000.leave();
}
