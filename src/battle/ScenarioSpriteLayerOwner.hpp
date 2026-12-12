#pragma once

#include "engine/Sprite.hpp"
#include <list>

namespace th123 {
struct ScenarioBalloonEntry {
    DesignTextureHandle texture_000;
    CSprite sprite_004;
    unsigned char unknown_098[0x2c];
    ~ScenarioBalloonEntry();
};
struct ScenarioSpriteLayerOwner {
    DesignTextureHandle textures_00[5];
    CSprite sprites_14[5];
    unsigned left_width_2f8, right_width_2fc, center_width_300, loop_height_304;
    std::list<ScenarioBalloonEntry> entries_308;
    int field_314;
    unsigned char unknown_318[8];
    ScenarioSpriteLayerOwner();
    ~ScenarioSpriteLayerOwner();
    void initialize();
    void render();
    void render_entry(ScenarioBalloonEntry *entry);
    void release_all();
    void clear_entries();
};
typedef char LayerSize[sizeof(ScenarioSpriteLayerOwner)==0x320?1:-1];
typedef char EntrySize[sizeof(ScenarioBalloonEntry)==0xc4?1:-1];
}
