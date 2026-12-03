#include "RenderModeManager.hpp"

namespace th123 {

void RenderModeManager::set_mode(int mode)
{
    if (state_0c.sampler_mode_04 == mode)
        return;

    switch (mode) {
    case 1:
        device_04->SetSamplerState(0, 5, 1);
        device_04->SetSamplerState(0, 6, 1);
        device_04->SetSamplerState(0, 7, 1);
        break;
    case 2:
        device_04->SetSamplerState(0, 5, 2);
        device_04->SetSamplerState(0, 6, 2);
        device_04->SetSamplerState(0, 7, 2);
        break;
    }

    state_0c.sampler_mode_04 = mode;
}

} // namespace th123
