#ifndef TH123_OBJECT_SECONDARY_ANIMATION_HPP
#define TH123_OBJECT_SECONDARY_ANIMATION_HPP

#include "battle/SecondaryAnimationRender.hpp"

#include <map>
#include <stddef.h>
#include <vector>

namespace th123 {

// Character-object frames have a 0xa8-byte stride in both replacement helpers.
// Only the render prefix is consumed by SecondaryAnimationRenderRuntimeView.
struct ObjectSecondaryFrameView {
    SecondaryAnimationFrameRuntimeView render;
    unsigned char unknown_014[0x94];
};

struct ObjectSecondarySequenceView {
    std::vector<ObjectSecondaryFrameView> frames_00;
};

typedef std::map<int, ObjectSecondarySequenceView *> ObjectSecondarySequenceMap;

// Pointer-only receiver view. These functions do not construct the owner.
struct ObjectSecondaryAnimationView {
    unsigned char unknown_000[0x160];
    ObjectSecondarySequenceMap *sequence_tree_160;
    unsigned char unknown_164[0x1f0];
    SecondaryAnimationRenderRuntimeView *secondary_354;

    void set_secondary_alpha(unsigned char alpha);
    void release_secondary();
    void replace_secondary(int action, float half_width, int subdivisions,
                           int bands, int blend);
};

typedef char ObjectSecondaryFrameView_size[
    sizeof(ObjectSecondaryFrameView) == 0xa8 ? 1 : -1];
typedef char ObjectSecondaryAnimationView_tree_offset[
    offsetof(ObjectSecondaryAnimationView, sequence_tree_160) == 0x160 ? 1 : -1];
typedef char ObjectSecondaryAnimationView_renderer_offset[
    offsetof(ObjectSecondaryAnimationView, secondary_354) == 0x354 ? 1 : -1];

} // namespace th123

#endif
