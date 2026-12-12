#include "ScenarioData.hpp"
#include "ui/Title.hpp"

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
