#include "ScenarioSpriteLayerOwner.hpp"

namespace th123 {
void ScenarioSpriteLayerOwner::update()
{
    for(std::list<ScenarioBalloonEntry>::iterator it=entries_308.begin(); it!=entries_308.end(); ++it) {
        if (it->age_09c != 0)
            --it->age_09c;
        else if (it->resize_timer_0a0 != 0)
            --it->resize_timer_0a0;
        else {
            if (it->alpha_0b8 < 225)
                it->alpha_0b8 += 30;
            else
                it->alpha_0b8 = 255;
            it->sprite_004.set_color((static_cast<unsigned>(it->alpha_0b8) << 24) | 0xffffffu);
        }
        int width = it->target_width_0bc < 0 ? 0 : it->target_width_0bc;
        if (it->resize_timer_0a0)
            it->width_0c0 -= (it->width_0c0 - width) / it->resize_timer_0a0;
        else
            it->width_0c0 = width;
    }
}
}
