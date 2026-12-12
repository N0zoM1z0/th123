#include "battle/InfoManagerResources.hpp"
#include "battle/FighterCardRuntime.hpp"
#include "engine/RenderModeManager.hpp"
#include "ui/UiPrimitives.hpp"

extern template th123::FighterSequenceSlot &std::deque<th123::FighterSequenceSlot>::operator[](std::deque<th123::FighterSequenceSlot>::size_type);

namespace th123 {

void BattleInfoRecordF8::render_470710(float shift)
{
    if (reinterpret_cast<unsigned char *>(fighter_18)[0x570])
        return;

    g_render_mode_manager.set_blend_mode(1);
    int index = reinterpret_cast<FighterCardRuntimeView *>(fighter_18)->resource_level_5e6 - 1;
    if (index < 0)
        return;
    do {
        float x;
        if (index > 0) {
            if (mode_00 == 0)
                x = group_88[index]->x;
            else
                x = group_88[index]->x - height_ratio_08 * primary_height_04;
            float scale = height_ratio_08;
            CSprite &sprite = reinterpret_cast<FighterCardRuntimeView *>(fighter_18)->cards_5e8[index].sprite_04;
            sprite.scale_x_88 = scale;
            sprite.scale_y_8c = scale;
        } else {
            if (mode_00 == 0)
                x = group_88[index]->x;
            else
                x = group_88[index]->x - primary_height_04;
            CSprite &sprite = reinterpret_cast<FighterCardRuntimeView *>(fighter_18)->cards_5e8[index].sprite_04;
            sprite.scale_x_88 = 1.0f;
            sprite.scale_y_8c = 1.0f;
        }
        (reinterpret_cast<FighterCardRuntimeView *>(fighter_18)->cards_5e8.begin()+index)->sprite_04.render(
            x, group_88[index]->y + shift);
        --index;
    } while (index >= 0);
}

}
