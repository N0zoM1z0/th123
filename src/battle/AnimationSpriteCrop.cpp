#include "AnimationRenderVirtuals.hpp"

namespace th123 {

void AnimationRenderObjectView::set_crop_rect(float a, float b, float c, float d)
{
    sprite_004.sprite_000.transform_six(a, b, c, d,
        -static_cast<float>(frame_150->crop_x_0c),
        -static_cast<float>(frame_150->crop_y_0e));
}

} // namespace th123
