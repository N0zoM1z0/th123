#pragma once
#include <stddef.h>

namespace th123 {

// This pointer-only object view owns the two derived motion parameters.
struct ObjectRibbonArcView {
    unsigned char unknown_000[0x38c];
    float heading_38c;
    float magnitude_390;

    void setup_ribbon_arc(float angle, float magnitude, float rotation,
        float x_scale, float y_scale);
};

typedef char RibbonHeadingOffset[offsetof(ObjectRibbonArcView, heading_38c) == 0x38c ? 1 : -1];
typedef char RibbonMagnitudeOffset[offsetof(ObjectRibbonArcView, magnitude_390) == 0x390 ? 1 : -1];

} // namespace th123
