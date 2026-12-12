#include "battle/BackgroundDerived.hpp"
#include "ui/DesignBaseLifetime.hpp"
#include "ui/Title.hpp"

namespace th123 {
BG04::BG04() : BackgroundBase()
{
    initialize_common_4664a0(4,0,0);
    handles_b_24.assign(1,0);
    sprites_b_34.assign(1,CEffectSprite());
    unsigned width,height;
    {
        unsigned result;
        handles_b_24[0] = *g_title_resource_manager.load_texture(
            &result, "data/background/BG04/cloud2.bmp", &width, &height);
    }
    sprites_b_34[0].set_texture_options(handles_b_24[0],0,0,640,192,320,80);
    state_64=0;
}
}
