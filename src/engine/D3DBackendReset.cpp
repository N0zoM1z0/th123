#include "RenderModeManager.hpp"

namespace th123 {

bool reset_application_d3d_device()
{
    const long device_lost = static_cast<long>(0x88760868);
    const unsigned format_x8r8g8b8 = 22;
    if (!g_d3d_backend.direct3d_01c || !g_d3d_backend.device_020 ||
        g_d3d_backend.cooperative_result_1a4 == device_lost)
        return false;

    g_d3d_backend.presentation_158.back_buffer_format_08 =
        g_d3d_backend.presentation_158.windowed_20 ? g_d3d_backend.display_mode_190.format_0c : format_x8r8g8b8;
    EnterCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
    for (std::list<DeviceResetListener *>::iterator it = g_d3d_backend.reset_listeners_1ac.begin();
         it != g_d3d_backend.reset_listeners_1ac.end(); ++it)
        (*it)->on_device_lost();

    if (g_d3d_backend.swap_chain_024) {
        g_d3d_backend.swap_chain_024->Release();
        g_d3d_backend.swap_chain_024 = 0;
    }
    if (g_d3d_backend.device_020->Reset(&g_d3d_backend.presentation_158) < 0) {
        LeaveCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
        return false;
    }
    g_d3d_backend.device_020->GetSwapChain(0, reinterpret_cast<void **>(&g_d3d_backend.swap_chain_024));
    for (std::list<DeviceResetListener *>::iterator it = g_d3d_backend.reset_listeners_1ac.begin();
         it != g_d3d_backend.reset_listeners_1ac.end(); ++it)
        (*it)->on_device_reset();
    LeaveCriticalSection(&g_d3d_backend.critical_section_000.critical_section_04);
    return true;
}

} // namespace th123
