// TH123 JP 1.10a balloon renderer at 0x0045B0D0. Not yet byte-exact.
#include "battle/ScenarioSpriteLayerOwner.hpp"
#include "battle/NativeFighterSlotContext.hpp"
#include "battle/Collision.hpp"

namespace th123 {

extern float g_secondary_animation_scale;
extern float g_secondary_animation_x_offset;
extern float g_secondary_animation_y_origin;

static __forceinline void set_balloon_piece(CSprite &sprite,
    double pivot_x, float pivot_y, float scale)
{
    sprite.pivot_x_80 = static_cast<float>(pivot_x);
    sprite.pivot_y_84 = pivot_y;
    sprite.set_scale(scale, scale);
}

void ScenarioSpriteLayerOwner::render_entry(ScenarioBalloonEntry *entry)
{
    const int inner_width = __max(0, entry->width_0c0);
    const float total_width = static_cast<int>(right_width_2fc) +
        static_cast<int>(left_width_2f8) + inner_width;
    float x, left, top, height;
    if (entry->slot_0a4 >= 0 && entry->slot_0a4 <= 3) {
        NativeFighterSlotContext *context =
            reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context);
        Fighter *fighter = reinterpret_cast<Fighter *>(context->get_slot(entry->slot_0a4));
        left = (fighter->x_ec + entry->x_0b0 + g_secondary_animation_x_offset) *
            g_secondary_animation_scale;
        x = left;
        left -= total_width * 0.5;
        const float right_limit = 640.0 - total_width - 16.0;
        const float left_limit = 16.0f;
        if (left < left_limit) {
            if (right_limit < 16.0)
                left = (right_limit + 16.0) * 0.5;
            else
                left = left_limit;
        } else if (right_limit < left) {
            if (right_limit < 16.0)
                left = (right_limit + 16.0) * 0.5;
            else
                left = right_limit;
        }
        if (x < 48.0f)
            x = 48.0f;
        else if (x > static_cast<unsigned>(592 - center_width_300))
            x = 640.0 - static_cast<float>(center_width_300) - 32.0 - 16.0;

        height = static_cast<float>(loop_height_304);
        top = (entry->y_0b4 - fighter->y_f0 + g_secondary_animation_y_origin -
            height / g_secondary_animation_scale) * g_secondary_animation_scale;
        height += top;
    } else {
        left = entry->x_0b0;
        top = entry->y_0b4;
        x = total_width * 0.5 + left;
        height = static_cast<float>(loop_height_304 / 2);
        height += top;
    }

    const float y = height;
    int grow = 10 - entry->age_09c;
    float scale = grow <= 0 ? 0.0f : grow >= 10 ? 1.0f : grow / 10.0;
    const float pivot_y = static_cast<float>(loop_height_304);
    double pivot = static_cast<double>(x) - left;
    set_balloon_piece(sprites_14[0], pivot, pivot_y, scale);
    sprites_14[0].render(x, y);
    if (entry->target_width_0bc > 0) {
        sprites_14[2].set_texture(textures_00[2], 0, 0,
            entry->width_0c0, loop_height_304);
        set_balloon_piece(sprites_14[2], pivot - static_cast<int>(left_width_2f8),
            static_cast<float>(loop_height_304), scale);
        sprites_14[2].render(x, y);
        set_balloon_piece(sprites_14[1], pivot - static_cast<int>(left_width_2f8) - entry->width_0c0,
            static_cast<float>(loop_height_304), scale);
        sprites_14[1].render(x, y);
        left += 32.0;
    } else {
        set_balloon_piece(sprites_14[1], pivot - static_cast<int>(left_width_2f8),
            static_cast<float>(loop_height_304), scale);
        sprites_14[1].render(x, y);
        left = left + 32.0 - static_cast<float>(entry->target_width_0bc / 2);
    }
    if (entry->type_098 == 1) {
        set_balloon_piece(sprites_14[3], 0.0f, static_cast<float>(loop_height_304), scale);
        sprites_14[3].render(x, y);
    } else if (entry->type_098 == 2) {
        set_balloon_piece(sprites_14[4], 0.0f, static_cast<float>(loop_height_304), scale);
        sprites_14[4].render(x, y);
    }
    entry->sprite_004.render(left, top + 28.0);
}

} // namespace th123
