#include "battle/BackgroundDerived.hpp"
#include "battle/BattleBackgroundLayout.hpp"
#include "battle/AnimationRenderVirtuals.hpp"
#include "engine/RenderModeManager.hpp"

namespace th123 {

extern int g_current_weather_id;

void BG12::slot_04()
{
    if (g_current_weather_id == 14)
        return;
    ++state_64;
    if (g_current_weather_id == 10 || g_current_weather_id == 11)
        state_64 += 3;
    if (g_current_weather_id == 13)
        state_64 += 10;
}

void BG12::slot_10()
{
    render_base_sprites_4659e0();
    g_render_mode_manager.set_mode(2);
    for (int i = 0; i < 2; ++i) {
        sprites_b_34[i].reset_transform();
        sprites_b_34[i].rotate_xyz(0.0f, static_cast<float>((state_64 + i * 45) * 2), 0.0f, 0.0f, 0.0f, 0.0f);
        sprites_b_34[i].rotate_xyz(0.0f, 0.0f, -8.0f, 0.0f, 0.0f, 0.0f);
        sprites_b_34[i].translate(492.0f, -401.0f, 0.0f);
        sprites_b_34[i].translate(value_44, value_48, 0.0f);
        g_battle_background_layout.place_sprite(&sprites_b_34[i], 1.0f, 1.0f);
        reinterpret_cast<SpriteRenderEffectView *>(&sprites_b_34[i])->render_rgb(value_50, value_54, value_58);
    }
    g_render_mode_manager.set_mode(1);
}

void BG33::slot_04()
{
    state_64 = (state_64 + 1) & 0x3ff;
}

void BG34::slot_04()
{
    ++state_64;
}

void BG36::slot_04()
{
    ++state_64;
    scroll_x_68 -= 1.5;
    if (scroll_x_68 < -1200.0f)
        scroll_x_68 = 800.0f;
    scroll_y_6c -= 1.0;
    if (scroll_y_6c < -800.0)
        scroll_y_6c = 800.0f;
}

void BG37::slot_04()
{
    ++state_64;
    scroll_x_68 -= 1.5;
    if (scroll_x_68 < -1200.0f)
        scroll_x_68 = 800.0f;
    scroll_y_6c -= 1.0;
    if (scroll_y_6c < -800.0)
        scroll_y_6c = 800.0f;
}

void BG38::slot_04()
{
    scroll_x_68 -= 1.5;
    if (scroll_x_68 < -1200.0f)
        scroll_x_68 = 800.0f;
    scroll_y_6c -= 1.0;
    if (scroll_y_6c < -800.0)
        scroll_y_6c = 800.0f;
}

} // namespace th123
