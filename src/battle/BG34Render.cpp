#include "battle/BackgroundDerived.hpp"
#include "battle/BattleBackgroundLayout.hpp"
#include "battle/AnimationRenderVirtuals.hpp"
#include "engine/RenderModeManager.hpp"
#include <math.h>

namespace th123 {
void BG34::slot_10()
{
    g_render_mode_manager.set_blend_mode(1);
    g_render_mode_manager.set_mode(1);
    g_render_mode_manager.set_sampler_state(0,1,3);
    g_render_mode_manager.set_sampler_state(0,2,3);
    float y = value_48 > 1200.0f
        ? static_cast<float>(fmod(static_cast<double>(value_48),1200.0))+1200.0
        : value_48;
    float wrapped_y = y-1200.0;
    for (int i=0; i<30; ++i) {
        CSpriteEx &sprite = sprites_a_14[i];
        sprite.reset_transform();
        sprite.translate(value_44,wrapped_y,0.0f);
        g_battle_background_layout.place_sprite(&sprite,1.0f,1.0f);
        if (sprite.working_quad_0b0[3].x < 0.0f) {
        } else if (sprite.working_quad_0b0[0].x > 640.0f) {
        } else if (sprite.working_quad_0b0[3].y < 0.0f) {
            i+=5;
        } else if (sprite.working_quad_0b0[0].y > 480.0) {
            goto overlays;
        } else {
            reinterpret_cast<SpriteRenderEffectView *>(&sprite)->render_rgb(value_50,value_54,value_58);
        }
    }
    for (int i=0; i<60; ++i) {
        CSpriteEx &sprite = sprites_a_14[i];
        sprite.reset_transform();
        sprite.translate(value_44,y,0.0f);
        g_battle_background_layout.place_sprite(&sprite,1.0f,1.0f);
        if (sprite.working_quad_0b0[3].x < 0.0f) {
        } else if (sprite.working_quad_0b0[0].x > 640.0f) {
        } else if (sprite.working_quad_0b0[3].y < 0.0f) {
            i+=5;
        } else if (sprite.working_quad_0b0[0].y > 480.0) {
            goto overlays;
        } else {
            reinterpret_cast<SpriteRenderEffectView *>(&sprite)->render_rgb(value_50,value_54,value_58);
        }
    }
overlays:
    g_render_mode_manager.set_mode(2);
    g_render_mode_manager.set_blend_mode(1);
    sprites_b_34[2].reset_transform();
    sprites_b_34[2].set_color(0x80ffffffu);
    {
        CSpriteEx &sprite = sprites_b_34[2];
        sprite.scale_x(2.0f); sprite.scale_y(2.0f); sprite.scale_z(1.0f);
    }
    sprites_b_34[2].translate(0.0f,y,0.0f);
    g_battle_background_layout.place_sprite(&sprites_b_34[2],1.0f,1.0f);
    reinterpret_cast<SpriteRenderEffectView *>(&sprites_b_34[2])->render_rgb(value_50,value_54,value_58);
    sprites_b_34[2].reset_transform();
    sprites_b_34[2].set_color(0x80ffffffu);
    {
        CSpriteEx &sprite = sprites_b_34[2];
        sprite.scale_x(-2.0f); sprite.scale_y(2.0f); sprite.scale_z(1.0f);
    }
    sprites_b_34[2].translate(0.0f,y,0.0f);
    g_battle_background_layout.place_sprite(&sprites_b_34[2],1.0f,1.0f);
    reinterpret_cast<SpriteRenderEffectView *>(&sprites_b_34[2])->render_rgb(value_50,value_54,value_58);
    g_render_mode_manager.set_blend_mode(2);
    int frame = state_64 % 60 / 2 + 4;
    sprites_b_34[frame].reset_transform();
    double offset = y / 100.0 > 10.0 ? 10.0 : y / 100.0;
    sprites_b_34[frame].translate(0.0f,static_cast<float>(-offset),0.0f);
    {
        CSpriteEx &sprite = sprites_b_34[frame];
        sprite.scale_x(3.0f); sprite.scale_y(3.0f); sprite.scale_z(1.0f);
    }
    g_battle_background_layout.place_sprite(&sprites_b_34[frame],1.0f,1.0f);
    reinterpret_cast<SpriteRenderEffectView *>(&sprites_b_34[frame])->render_rgb(value_50,value_54,value_58);
    g_render_mode_manager.set_blend_mode(2);
    sprites_b_34[1].reset_transform();
    {
        CSpriteEx &sprite = sprites_b_34[1];
        sprite.scale_x(2.0f); sprite.scale_y(2.0f); sprite.scale_z(1.0f);
    }
    g_battle_background_layout.place_sprite(&sprites_b_34[1],1.0f,1.0f);
    reinterpret_cast<SpriteRenderEffectView *>(&sprites_b_34[1])->render_rgb(value_50,value_54,value_58);
    sprites_b_34[1].reset_transform();
    {
        CSpriteEx &sprite = sprites_b_34[1];
        sprite.scale_x(-2.0f); sprite.scale_y(2.0f); sprite.scale_z(1.0f);
    }
    g_battle_background_layout.place_sprite(&sprites_b_34[1],1.0f,1.0f);
    reinterpret_cast<SpriteRenderEffectView *>(&sprites_b_34[1])->render_rgb(value_50,value_54,value_58);
    g_render_mode_manager.set_mode(1);
    g_render_mode_manager.set_blend_mode(1);
    int alpha;
    if (y < 50.0)
        alpha = 255;
    else if (y < 177.0f)
        alpha = static_cast<int>(255.0 - (y - 50.0)*2.0);
    else
        alpha = 0;
    sprites_b_34[0].reset_transform();
    sprites_b_34[0].set_color((alpha << 24) | 0x00ffffffu);
    sprites_b_34[0].translate(0.0f,y,0.0f);
    g_battle_background_layout.place_sprite(&sprites_b_34[0],1.0f,1.0f);
    reinterpret_cast<SpriteRenderEffectView *>(&sprites_b_34[0])->render_rgb(value_50,value_54,value_58);
    sprites_b_34[0].reset_transform();
    sprites_b_34[0].set_color((alpha << 24) | 0x00ffffffu);
    {
        CSpriteEx &sprite = sprites_b_34[0];
        sprite.scale_x(-1.0f); sprite.scale_y(1.0f); sprite.scale_z(1.0f);
    }
    sprites_b_34[0].translate(0.0f,y,0.0f);
    g_battle_background_layout.place_sprite(&sprites_b_34[0],1.0f,1.0f);
    reinterpret_cast<SpriteRenderEffectView *>(&sprites_b_34[0])->render_rgb(value_50,value_54,value_58);
    g_render_mode_manager.set_blend_mode(1);
    g_render_mode_manager.set_sampler_state(0,1,1);
    g_render_mode_manager.set_sampler_state(0,2,1);
}
}
