#include "ScenarioNativeLifetime.hpp"
#include "ui/Title.hpp"

extern template void std::list<th123::ScenarioRenderEntry9C>::_Incsize(std::list<th123::ScenarioRenderEntry9C>::size_type);

namespace th123 {

ScenarioRenderEntry9C::~ScenarioRenderEntry9C()
{
    g_title_resource_manager.release_title_resource_handle(
        resource_handle_000);
}

void CScenarioData::trim_render_entries_and_begin_fade_455cd0()
{
    int fade_step = 20;
    if (state_511)
        fade_step = 4;

    while (render_entries_350.size() > 1)
        render_entries_350.pop_front();

    if (!render_entries_350.empty())
        render_entries_350.front().delta_099 = -fade_step;
}

} // namespace th123

// The native scene teardown uses this complete checked-SDK specialization.
template void std::list<th123::ScenarioRenderEntry9C>::clear();

template std::list<th123::ScenarioRenderEntry9C>::iterator std::list<th123::ScenarioRenderEntry9C>::erase(std::list<th123::ScenarioRenderEntry9C>::iterator);

namespace th123 {
void ScenarioNativeLifetime::trim_text_layers()
{
    int fade_step = 20;
    if (state_845)
        fade_step = 4;
    while (render_entries_360.size() > 1)
        render_entries_360.pop_front();
    if (!render_entries_360.empty())
        render_entries_360.front().delta_099 = -fade_step;
}

void ScenarioNativeLifetime::rebuild_text(std::string *text)
{
    if (layers_4c8.field_314 != 0) {
        state_841 = 0;
        render_entries_360.clear();
        layers_4c8.create_balloon(text->c_str(), &font_068, layers_4c8.field_314,
            balloon_slot_83c, layers_4c8.balloon_x_318, layers_4c8.balloon_y_31c);
    } else {
        while (render_entries_360.size() > 1)
            render_entries_360.pop_front();
        render_entries_360.push_back(ScenarioRenderEntry9C());
        unsigned width, height;
        render_entries_360.back().resource_handle_000 = g_title_resource_manager.create_text_texture(
            text->c_str(), &font_068, 1024, 128, &width, &height);
        render_entries_360.back().sprite_004.set_texture_options(
            render_entries_360.back().resource_handle_000, 0, 0, 640, height + 4, -32, 0);
        render_entries_360.back().sprite_004.set_color(0x00ffffffu);
        render_entries_360.back().delta_099 = static_cast<signed char>(field_854);
    }
}
}
