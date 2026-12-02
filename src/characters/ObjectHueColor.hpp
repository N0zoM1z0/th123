#pragma once
#include <stddef.h>

namespace th123 {

// Pointer-only animation prefix; B/G/R bytes independently verified in TH123.
struct ObjectHueColorView {
    unsigned char unknown_000[0x110];
    unsigned char blue_110;
    unsigned char green_111;
    unsigned char red_112;

    void set_hue_color(int phase);
};

typedef char HueBlueOffset[offsetof(ObjectHueColorView, blue_110) == 0x110 ? 1 : -1];
typedef char HueGreenOffset[offsetof(ObjectHueColorView, green_111) == 0x111 ? 1 : -1];
typedef char HueRedOffset[offsetof(ObjectHueColorView, red_112) == 0x112 ? 1 : -1];

} // namespace th123
