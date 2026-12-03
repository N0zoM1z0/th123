#include "engine/D3DBackend.hpp"
#include <windows.h>

namespace th123 {

bool reset_application_d3d_device();

void toggle_application_window_mode()
{
    g_d3d_backend.presentation_158.windowed_20 = !g_d3d_backend.presentation_158.windowed_20;
    if (!reset_application_d3d_device()) {
        g_d3d_backend.presentation_158.windowed_20 = !g_d3d_backend.presentation_158.windowed_20;
        return;
    }

    if (g_d3d_backend.presentation_158.windowed_20) {
        int width = static_cast<int>(g_d3d_backend.presentation_158.back_buffer_width_00)
            + GetSystemMetrics(SM_CXBORDER) + GetSystemMetrics(SM_CXDLGFRAME) + GetSystemMetrics(SM_CXEDGE);
        int height = static_cast<int>(g_d3d_backend.presentation_158.back_buffer_height_04)
            + GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYBORDER)
            + GetSystemMetrics(SM_CYDLGFRAME) + GetSystemMetrics(SM_CYEDGE);
        int x = (GetSystemMetrics(SM_CXSCREEN) - width) / 2;
        int y = (GetSystemMetrics(SM_CYSCREEN) - height) / 2;
        SetWindowPos(static_cast<HWND>(g_d3d_backend.presentation_158.device_window_1c),
                     HWND_NOTOPMOST, x, y, width, height, SWP_FRAMECHANGED);
    } else {
        // The native fullscreen path also reads these metrics before computing offsets.
        GetSystemMetrics(SM_CXEDGE);
        GetSystemMetrics(SM_CXDLGFRAME);
        GetSystemMetrics(SM_CXBORDER);
        GetSystemMetrics(SM_CYEDGE);
        GetSystemMetrics(SM_CYDLGFRAME);
        GetSystemMetrics(SM_CYBORDER);
        GetSystemMetrics(SM_CYCAPTION);
        int x = -(GetSystemMetrics(SM_CXBORDER) + GetSystemMetrics(SM_CXDLGFRAME) + GetSystemMetrics(SM_CXEDGE)) / 2;
        int y = -(GetSystemMetrics(SM_CYBORDER) + GetSystemMetrics(SM_CYDLGFRAME) + GetSystemMetrics(SM_CYEDGE)) / 2
            - GetSystemMetrics(SM_CYCAPTION);
        SetWindowPos(static_cast<HWND>(g_d3d_backend.presentation_158.device_window_1c),
                     NULL, x, y, 0, 0, SWP_FRAMECHANGED | SWP_NOSIZE);
    }
}

} // namespace th123
