#include "battle/InfoComboRuntime.hpp"
#include "battle/CollisionPhaseRuntime.hpp"

namespace th123 {

void InfoComboResourceRuntimeView::render_combo_46a660(
    float x,
    float y,
    Fighter *fighter,
    std::deque<InfoComboEntry> *entries)
{
    collision_phase::PhaseFighter *state=reinterpret_cast<collision_phase::PhaseFighter *>(fighter);
    value_60=state->hit_quantity_4b6;
    value_5c = state->hit_count_4b4 > 99 ? 99 : state->hit_count_4b4;
    value_64 = static_cast<float>(state->quantity_factor_4b0 * 100.0);
    value_68 = state->published_limit_4b8;

    float item_y = 0.0f;
    for (int i = 0; i < 6; ++i)
        items_44[i]->enabled_14 = 0;

    for (std::deque<InfoComboEntry>::iterator it = entries->begin();
         it != entries->end(); ++it) {
        items_44[it->item_index_08]->enabled_14 = 1;
        items_44[it->item_index_08]->base_x_04 = it->value_00;
        items_44[it->item_index_08]->base_y_08 = item_y;
        item_y += 12.0;
    }

    design_00.render_offset(x, y);
}

} // namespace th123
