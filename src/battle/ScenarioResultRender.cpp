#include "battle/ScenarioData.hpp"
#include "ui/Title.hpp"
#include "engine/RenderModeManager.hpp"
namespace th123 {
void draw_profile_overlay(unsigned char alpha);
void ScenarioResultResource::render()
{
    if (state_000 == 0)
        return;
    if (alpha_124 != 0) {
        g_render_mode_manager.draw_rect(0.0f,0.0f,640.0f,480.0f, (3 * alpha_124 / 4) << 24,1);
        draw_profile_overlay(alpha_124);
    }
    primary_03c[0]->set_color(
        (static_cast<unsigned>(alpha_124) << 24) | 0x00ffffffu);
    reinterpret_cast<TitleDesignResource *>(&design_008)->render();

    CTile *tile = &tile_05c;
    for (unsigned int index = 0; index < 3; ++index) {
        tile->set_color(colors_10c[index]);
        const float current_scale = scales_118[index];
        tile->scale_x_88 = current_scale;
        tile->scale_y_8c = current_scale;

        ScenarioResultSecondaryObject *secondary =
            secondary_04c[index];
        ScenarioResultPositionObject *primary =
            primary_03c[index + 1];
        const int mode = values_100[index];
        tile->render(
            primary->x_04 + secondary->x_0c,
            secondary->y_10,
            mode,
            0);
    }
}

} // namespace th123
