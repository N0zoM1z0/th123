#include "engine/D3DBackend.hpp"

namespace th123 {

D3DBackend::D3DBackend()
{
    direct3d_01c = 0;
    device_020 = 0;
    swap_chain_024 = 0;
    unknown_1a8 = 0;
}

D3DBackend::~D3DBackend()
{
    shutdown_d3d_backend();
}

D3DBackend g_d3d_backend;

} // namespace th123
