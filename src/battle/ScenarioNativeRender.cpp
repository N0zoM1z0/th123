#include "ScenarioNativeLifetime.hpp"
#include "engine/RenderModeManager.hpp"

namespace th123 {

void ScenarioNativeLifetime::render()
{
    g_render_mode_manager.set_blend_mode(1);

    std::list<ScenarioRenderEntry9C>::iterator render_it;
    render_it = render_entries_348.begin();
    for (; render_it != render_entries_348.end(); ++render_it)
        render_it->sprite_004.render(0.0f, 0.0f);

    render_it = render_entries_354.begin();
    for (; render_it != render_entries_354.end(); ++render_it)
        render_it->sprite_004.render(0.0f, 0.0f);

    std::map<std::string, ScenarioTextEntryDC>::iterator it;
    for (it = text_entries_33c.begin(); it != text_entries_33c.end(); ++it) {
        if (it->second.resource_handle_000 != 0) {
            if (it->second.flag_0d7 == 0)
                it->second.render_dynamic();
        }
    }

    for (it = text_entries_33c.begin(); it != text_entries_33c.end(); ++it) {
        if (it->second.resource_handle_000 != 0) {
            if (it->second.flag_0d7 != 0)
                it->second.render_dynamic();
        }
    }

    system_effects_004.render_each(&SystemEffectObjectBase::render_effect);
    g_render_mode_manager.set_blend_mode(1);

    layers_4c8.render();

    if (window_state_334 != 0) {
        if (window_color_338 != 0) {
            const float right = static_cast<float>(
                window_state_334 * 2.0 + window_y_32c);
            g_render_mode_manager.draw_rect(
                window_x_328, window_y_32c, window_x_328 + window_width_330, right,
                static_cast<unsigned>(window_color_338), 1);

            if (state_841 != 0) {
                render_it = render_entries_360.begin();
                for (; render_it != render_entries_360.end(); ++render_it) {
                    CSprite *sprite = &render_it->sprite_004;
                    float scale = static_cast<float>(
                        static_cast<double>(window_state_334) / 40.0);
                    sprite->scale_x_88 = 1.0f;
                    sprite->scale_y_8c = scale;
                    render_it->sprite_004.render(window_x_328 - 8.0, window_y_32c + 2.0);
                }
            }
        } else if (state_841 != 0) {
            render_it = render_entries_360.begin();
            for (; render_it != render_entries_360.end(); ++render_it) {
                CSprite *sprite = &render_it->sprite_004;
                sprite->scale_x_88 = 1.0f;
                sprite->scale_y_8c = 1.0f;
                render_it->sprite_004.render(window_x_328 - 8.0, window_y_32c);
            }
        }
    }

    result_3a0.render();
}

} // namespace th123
