#include "battle/BackgroundDerived.hpp"
#include "battle/BattleBackgroundLayout.hpp"
#include "battle/AnimationRenderVirtuals.hpp"
#include "engine/RenderModeManager.hpp"
#include <math.h>

namespace th123 {
void BG34::render_sprite(CSpriteEx *sprite)
{
    sprite->scale_x(1.0f);
    sprite->scale_y(0.05f);
    sprite->scale_z(1.0f);
    sprite->rotate_xyz(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    sprite->set_color(0);
}
void BG34::slot_08()
{
    float y = value_48 > 1200.0f
        ? static_cast<float>(fmod(static_cast<double>(value_48), 1200.0)) + 1200.0
        : value_48;
    sprites_b_34[3].reset_transform();
    {
        CSpriteEx &sprite = sprites_b_34[3];
        sprite.scale_x(20.0f);
        sprite.scale_y(3.0f);
        sprite.scale_z(1.0f);
    }
    sprites_b_34[3].translate(0.0f, y, 0.1f);
    g_battle_background_layout.place_sprite(&sprites_b_34[3], 1.0f, 1.0f);
    g_render_mode_manager.set_gate_states(1, 0);
    g_render_mode_manager.set_state_23(5);
    g_render_mode_manager.set_sampler_state(0, 1, 3);
    g_render_mode_manager.set_sampler_state(0, 2, 3);
    g_render_mode_manager.set_mode(2);
    g_render_mode_manager.set_blend_mode(2);
    reinterpret_cast<SpriteRenderEffectView *>(&sprites_b_34[3])->render_rgb(value_50, value_54, value_58);
    g_render_mode_manager.set_sampler_state(0, 1, 1);
    g_render_mode_manager.set_sampler_state(0, 2, 1);
    g_render_mode_manager.set_mode(1);
    g_render_mode_manager.set_blend_mode(1);
    g_render_mode_manager.set_state_23(8);
    g_render_mode_manager.set_gate_states(0, 0);
}
}
