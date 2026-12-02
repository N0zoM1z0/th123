#include "AnimationAuxiliarySprite.hpp"

namespace th123 {

void AnimationAuxiliarySpriteOwnerView::replace_auxiliary_sprite(short resource_id)
{
    if (aux_renderer_154)
        delete aux_renderer_154;
    aux_renderer_154 = new AuxiliarySpriteRuntimeView;

    AuxiliarySpriteFrameView &frame = sequence_tree_160->find(resource_id)->second->records_00[0];
    const int height = frame.texture_height_bits_12;
    const int width = frame.texture_width_bits_10;
    const int texture_y = frame.texture_y_bits_0e;
    const int texture_index = frame.texture_index_bits_0a;
    const int texture_x = frame.texture_x_bits_0c;
    const unsigned texture = texture_handles_130->at(texture_index);
    aux_renderer_154->sprite_000.set_texture_options(
        texture, texture_x, texture_y, width, height, 0, 0);

    aux_renderer_154->frame_x_f0 = static_cast<float>(static_cast<short>(frame.pivot_x_bits_04));
    aux_renderer_154->frame_y_f4 = static_cast<float>(static_cast<short>(frame.pivot_y_bits_06));
    aux_renderer_154->field_fc = 1.0f;
    aux_renderer_154->field_f8 = 1.0f;
    aux_renderer_154->angle_100 = 0.0f;
}

} // namespace th123
