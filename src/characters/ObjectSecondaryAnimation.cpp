#include "ObjectSecondaryAnimation.hpp"

namespace th123 {

void ObjectSecondaryAnimationView::set_secondary_alpha(unsigned char alpha)
{
    if (secondary_354)
        secondary_354->set_vertex_color(
            (static_cast<unsigned int>(alpha) << 24) | 0x00ffffff);
}

void ObjectSecondaryAnimationView::release_secondary()
{
    if (secondary_354) {
        delete secondary_354;
        secondary_354 = 0;
    }
}

void ObjectSecondaryAnimationView::replace_secondary(
    int action, float half_width, int subdivisions, int bands, int blend)
{
    if (secondary_354)
        delete secondary_354;
    secondary_354 = new SecondaryAnimationRenderRuntimeView;

    action = static_cast<short>(action);
    ObjectSecondarySequenceView const *const sequence =
        sequence_tree_160->find(action)->second;
    ObjectSecondaryFrameView const &frame = sequence->frames_00[0];
    secondary_354->initialize(
        reinterpret_cast<SecondaryAnimationOwnerRuntimeView *>(this),
        &frame.render, half_width, subdivisions, bands, blend);
}

} // namespace th123
