#include "battle/BackgroundDerived.hpp"
#include "battle/BattleBackgroundLayout.hpp"
#include "battle/AnimationRenderVirtuals.hpp"
#include "engine/RenderModeManager.hpp"
namespace th123 {
void BG33::slot_10()
{
    g_render_mode_manager.set_blend_mode(1);
    g_render_mode_manager.set_mode(1);
    g_render_mode_manager.set_sampler_state(0,1,3);
    g_render_mode_manager.set_sampler_state(0,2,3);
    for (int i=0;i<30;++i) {
        int index=i+(state_64/256)*6;
        int offset=-state_64;
        if (index>=24) {
            offset+=1024;
            index%=24;
        }
        CSpriteEx &sprite=sprites_a_14[index];
        sprite.reset_transform();
        sprite.translate(value_44,static_cast<float>(offset)+value_48,0.0f);
        g_battle_background_layout.place_sprite(&sprite,1.0f,1.0f);
        if(sprite.working_quad_0b0[3].x < 0.0f) {
        } else if(sprite.working_quad_0b0[0].x > 640.0f) {
        } else if(sprite.working_quad_0b0[3].y < 0.0f) {
        } else if(sprite.working_quad_0b0[0].y > 480.0) {
        } else {
            reinterpret_cast<SpriteRenderEffectView *>(&sprite)->render_rgb(value_50,value_54,value_58);
        }
    }
    g_render_mode_manager.set_blend_mode(2);
    sprites_b_34[1].reset_transform();
    {
        CSpriteEx &sprite=sprites_b_34[1];
        sprite.scale_x(2.0f); sprite.scale_y(2.0f); sprite.scale_z(1.0f);
    }
    g_battle_background_layout.place_sprite(&sprites_b_34[1],1.0f,1.0f);
    reinterpret_cast<SpriteRenderEffectView *>(&sprites_b_34[1])->render_rgb(value_50,value_54,value_58);
    sprites_b_34[1].reset_transform();
    {
        CSpriteEx &sprite=sprites_b_34[1];
        sprite.scale_x(-2.0f); sprite.scale_y(2.0f); sprite.scale_z(1.0f);
    }
    g_battle_background_layout.place_sprite(&sprites_b_34[1],1.0f,1.0f);
    reinterpret_cast<SpriteRenderEffectView *>(&sprites_b_34[1])->render_rgb(value_50,value_54,value_58);
    g_render_mode_manager.set_blend_mode(1);
    sprites_b_34[0].reset_transform();
    g_battle_background_layout.place_sprite(&sprites_b_34[0],1.0f,1.0f);
    reinterpret_cast<SpriteRenderEffectView *>(&sprites_b_34[0])->render_rgb(value_50,value_54,value_58);
    g_render_mode_manager.set_blend_mode(1);
    g_render_mode_manager.set_sampler_state(0,1,1);
    g_render_mode_manager.set_sampler_state(0,2,1);
}
}
