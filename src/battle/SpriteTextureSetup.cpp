#include "battle/EffectSprite.hpp"
#include "ui/Title.hpp"

#pragma float_control(except, off, push)
void CSpriteEx::set_texture_options(unsigned handle, int x, int y,
    int width, int height, int pivot_x, int pivot_y)
{
    value_04 = handle;
    if (handle) {
        unsigned texture_width;
        unsigned texture_height;
        th123::g_title_resource_manager.get_texture_size(
            handle, &texture_width, &texture_height);
        texture_width_78 = static_cast<float>(texture_width);
        texture_height_7c = static_cast<float>(texture_height);
    } else {
        texture_width_78 = texture_height_7c = 0.0f;
    }
    source_quad_080[0].z = source_quad_080[1].z =
        source_quad_080[2].z = source_quad_080[3].z = 0.0f;
    vertices_08[0].color = vertices_08[1].color =
        vertices_08[2].color = vertices_08[3].color = ~0u;
    transform_six(static_cast<float>(x), static_cast<float>(y),
        static_cast<float>(width), static_cast<float>(height),
        static_cast<float>(pivot_x), static_cast<float>(pivot_y));
}

// Native 0x00406D30 uses the existing member receiver and six float arguments.
void CSpriteEx::transform_six(float x, float y,
    float width, float height, float pivot_x, float pivot_y)
{
    if (value_04) {
        float u = width / texture_width_78;
        extra_e0 = u;
        float v = height / texture_height_7c;
        extra_e4 = v;
        float left = x / texture_width_78;
        vertices_08[0].u = left;
        float top = y / texture_height_7c;
        vertices_08[0].v = top;
        float right = u + left;
        vertices_08[1].u = right;
        vertices_08[1].v = top;
        vertices_08[2].u = left;
        float bottom = v + top;
        vertices_08[2].v = bottom;
        vertices_08[3].v = bottom;
        vertices_08[3].u = right;
    } else {
        extra_e0 = extra_e4 = 0.0f;
    }
    float left = -pivot_x;
    source_quad_080[0].x = left;
    float top = -pivot_y;
    source_quad_080[0].y = top;
    float right = width - pivot_x;
    source_quad_080[1].x = right;
    source_quad_080[1].y = top;
    source_quad_080[2].x = left;
    float bottom = height - pivot_y;
    source_quad_080[2].y = bottom;
    source_quad_080[3].y = bottom;
    source_quad_080[3].x = right;
}
#pragma float_control(pop)
