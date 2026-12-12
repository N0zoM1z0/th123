#include "engine/Sprite.hpp"
#include "engine/RenderModeManager.hpp"

namespace th123 {
extern CSprite g_menu_cursor_sprite;
extern CSprite g_menu_cursor_arrow_a;
extern CSprite g_menu_cursor_arrow_b;
extern float g_menu_cursor_phase;

void render_menu_cursor(float x,float y,float width)
{
    g_menu_cursor_sprite.scale_x_88=width/512.0;
    g_menu_cursor_sprite.scale_y_8c=1.0f;
    const double left=x-7.0;
    g_menu_cursor_sprite.render(static_cast<float>(left),y);
    g_render_mode_manager.set_mode(2);
    g_menu_cursor_arrow_a.angle_90=g_menu_cursor_phase*4.0;
    g_menu_cursor_arrow_a.render(static_cast<float>(left),static_cast<float>(y+8.0));
    g_menu_cursor_arrow_b.angle_90=-g_menu_cursor_phase*4.0;
    g_menu_cursor_arrow_b.render(static_cast<float>(left-14.0),static_cast<float>(y-1.0));
    g_render_mode_manager.set_mode(1);
}
}
