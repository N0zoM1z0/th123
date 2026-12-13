#include "RenderModeManager.hpp"

namespace th123 {

D3DHResult RenderModeManager::submit_primitive(
    unsigned primitive_type,
    unsigned primitive_count,
    const void *vertices,
    unsigned stride,
    unsigned fvf)
{
    device_04->SetFVF(fvf);
    return device_04->DrawPrimitiveUP(
        primitive_type, primitive_count, vertices, stride);
}

} // namespace th123
