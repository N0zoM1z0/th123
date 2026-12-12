#include "battle/BackgroundDerived.hpp"
#include "ui/Title.hpp"
namespace th123 {
BG12::BG12() : BackgroundBase()
{
    initialize_common_4664a0(12,86,0);
    handles_b_24.assign(2,0);
    sprites_b_34.assign(2,CEffectSprite());
    unsigned width,height;
    {
        unsigned result;
        handles_b_24[0] = *g_title_resource_manager.load_texture(
            &result, "data/background/BG12/tori1.bmp", &width, &height);
    }
    sprites_b_34[0].set_texture_options(handles_b_24[0],0,0,width,height,width/2,height);
    {
        unsigned result;
        handles_b_24[1] = *g_title_resource_manager.load_texture(
            &result, "data/background/BG12/tori2.bmp", &width, &height);
    }
    sprites_b_34[1].set_texture_options(handles_b_24[1],0,0,width,height,width/2,height);
    state_64=0;
}
}
