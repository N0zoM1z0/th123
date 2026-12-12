#include "ScenarioSpriteLayerOwner.hpp"
#include "assets/TextureManagerLifetime.hpp"

namespace th123 {
ScenarioBalloonEntry::~ScenarioBalloonEntry()
{
    if (texture_000.value)
        g_texture_manager.release(texture_000);
}
ScenarioSpriteLayerOwner::ScenarioSpriteLayerOwner() {}
ScenarioSpriteLayerOwner::~ScenarioSpriteLayerOwner() {}
void ScenarioSpriteLayerOwner::initialize()
{
    unsigned width,height;
    textures_00[0] = g_texture_manager.load_texture("data/scenario/effect/windowLeft.bmp", &width,&height);
    sprites_14[0].set_texture(textures_00[0],0,0,width,height);
    left_width_2f8=width;
    textures_00[1] = g_texture_manager.load_texture("data/scenario/effect/windowRight.bmp", &width,&height);
    sprites_14[1].set_texture(textures_00[1],0,0,width,height);
    right_width_2fc=width;
    textures_00[2] = g_texture_manager.load_texture("data/scenario/effect/windowLoop.bmp", &width,&loop_height_304);
    textures_00[3] = g_texture_manager.load_texture("data/scenario/effect/windowCenter.bmp", &center_width_300,&height);
    sprites_14[3].set_texture(textures_00[3],0,0,center_width_300,height);
    textures_00[4] = g_texture_manager.load_texture("data/scenario/effect/windowCenterB.bmp", &width,&height);
    sprites_14[4].set_texture(textures_00[4],0,0,width,height);
}
void ScenarioSpriteLayerOwner::release_all()
{
    entries_308.clear();
    for(int i=0;i<5;++i) {
        g_texture_manager.release(textures_00[i]);
        textures_00[i]=0;
    }
}
void ScenarioSpriteLayerOwner::clear_entries() { entries_308.clear(); }
}
