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


extern template std::list<th123::ScenarioBalloonEntry>::iterator std::list<th123::ScenarioBalloonEntry>::erase(std::list<th123::ScenarioBalloonEntry>::iterator);
extern template void std::list<th123::ScenarioBalloonEntry>::_Incsize(std::list<th123::ScenarioBalloonEntry>::size_type);

#include "ui/Title.hpp"
#include "assets/TextFontOwner.hpp"

namespace th123 {
void ScenarioSpriteLayerOwner::create_balloon(const char *text, TextFontOwner194 *font, int type, int slot, float x, float y)
{
    // -2 is the no-previous-balloon sentinel, not a selectable slot.
    int previous_slot = -2;
    int previous_width;
    if (!entries_308.empty()) {
        previous_slot = entries_308.front().slot_0a4;
        previous_width = entries_308.front().width_0c0;
        entries_308.erase(entries_308.begin());
    }
    entries_308.push_back(ScenarioBalloonEntry());
    ScenarioBalloonEntry &entry = entries_308.back();
    unsigned width,height;
    entry.texture_000 = g_title_resource_manager.create_text_texture(text,font,1024,128,&width,&height);
    entry.sprite_004.set_texture(entry.texture_000,0,0,width+4,height+4);
    entry.text_width_0a8 = width;
    entry.text_height_0ac = height;
    entry.x_0b0 = x;
    entry.y_0b4 = y;
    entry.type_098 = type;
    entry.slot_0a4 = slot;
    entry.alpha_0b8 = 0;
    entry.sprite_004.set_color(0);
    int current_width = entry.text_width_0a8 - right_width_2fc - left_width_2f8 + 64;
    entry.target_width_0bc = current_width;
    if (previous_slot == slot) {
        current_width = previous_width;
        entry.age_09c = 0;
        entry.resize_timer_0a0 = 6;
    } else {
        entry.age_09c = 10;
        entry.resize_timer_0a0 = 0;
    }
    entry.width_0c0 = current_width;
}
}
