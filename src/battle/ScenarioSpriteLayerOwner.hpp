#pragma once

#include "engine/Sprite.hpp"
#include <list>

namespace th123 {
struct TextFontOwner194;
struct ScenarioBalloonEntry {
    DesignTextureHandle texture_000;
    CSprite sprite_004;
    int type_098;
    int age_09c, resize_timer_0a0;
    int slot_0a4;
    unsigned text_width_0a8, text_height_0ac;
    float x_0b0, y_0b4;
    unsigned char alpha_0b8;
    unsigned char unknown_0b9[3];
    int target_width_0bc, width_0c0;
    __forceinline ScenarioBalloonEntry() { texture_000 = 0; }
    ~ScenarioBalloonEntry();
};
struct ScenarioSpriteLayerOwner {
    DesignTextureHandle textures_00[5];
    CSprite sprites_14[5];
    unsigned left_width_2f8, right_width_2fc, center_width_300, loop_height_304;
    std::list<ScenarioBalloonEntry> entries_308;
    int field_314;
    float balloon_x_318, balloon_y_31c;
    ScenarioSpriteLayerOwner();
    ~ScenarioSpriteLayerOwner();
    void initialize();
    void render();
    void update();
    void create_balloon(const char *text, TextFontOwner194 *font, int type, int slot, float x, float y);
    void render_entry(ScenarioBalloonEntry *entry);
    void release_all();
    void clear_entries();
};
typedef char LayerSize[sizeof(ScenarioSpriteLayerOwner)==0x320?1:-1];
typedef char EntrySize[sizeof(ScenarioBalloonEntry)==0xc4?1:-1];
}
