#include "battle/BackgroundDerived.hpp"
#include "battle/BattleBackgroundLayout.hpp"
#include "battle/AnimationRenderVirtuals.hpp"
#include "engine/RenderModeManager.hpp"
namespace th123 {
static inline int clamp_color(int value)
{
    return value >= 0 && value > 255 ? 255 : (value >= 0 ? value : 0);
}
void BG36::slot_10()
{
    sprites_a_14[17].reset_transform();
    sprites_a_14[17].translate(value_44,value_48,0.0f);
    g_battle_background_layout.place_sprite(&sprites_a_14[17],1.0f,1.0f);
    {
        int red=clamp_color(126-static_cast<int>(value_50 * -255.0));
        int green=clamp_color(206-static_cast<int>(value_54 * -255.0));
        int blue=clamp_color(244-static_cast<int>(value_58 * -255.0));
        g_render_mode_manager.draw_rect(0.0f,0.0f,640.0f,sprites_a_14[17].working_quad_0b0[3].y,0xff000000u | (red<<16) | (green<<8) | blue,1);
    }
    g_render_mode_manager.set_mode(2);
    sprites_b_34[2].reset_transform();
    sprites_b_34[2].translate(scroll_x_68,-750.0f,0.0f);
    sprites_b_34[2].translate(value_44,value_48,0.0f);
    g_battle_background_layout.place_sprite(&sprites_b_34[2],1.0f,1.0f);
    reinterpret_cast<SpriteRenderEffectView *>(&sprites_b_34[2])->render_rgb(value_50,value_54,value_58);
    sprites_b_34[3].reset_transform();
    sprites_b_34[3].translate(scroll_y_6c,-320.0f,0.0f);
    sprites_b_34[3].translate(value_44,value_48,0.0f);
    g_battle_background_layout.place_sprite(&sprites_b_34[3],1.0f,1.0f);
    reinterpret_cast<SpriteRenderEffectView *>(&sprites_b_34[3])->render_rgb(value_50,value_54,value_58);
    g_render_mode_manager.set_mode(1);
    render_base_sprites_4659e0();
    g_render_mode_manager.set_mode(2);
    for (int i=0;i<2;++i) {
        sprites_b_34[i].reset_transform();
        sprites_b_34[i].rotate_xyz(0.0f,static_cast<float>((state_64+i*45)*2),0.0f,0.0f,0.0f,0.0f);
        sprites_b_34[i].rotate_xyz(0.0f,0.0f,-8.0f,0.0f,0.0f,0.0f);
        sprites_b_34[i].translate(492.0f,-401.0f,0.0f);
        sprites_b_34[i].translate(value_44,value_48,0.0f);
        g_battle_background_layout.place_sprite(&sprites_b_34[i],1.0f,1.0f);
        reinterpret_cast<SpriteRenderEffectView *>(&sprites_b_34[i])->render_rgb(value_50,value_54,value_58);
    }
    g_render_mode_manager.set_mode(1);
}
}
