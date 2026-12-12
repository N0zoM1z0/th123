#pragma once
#include "battle/NativeTransitionFighter.hpp"

namespace th123 {
struct BattlePresentationView {
    unsigned char prefix_00[0xc];
    NativeTransitionFighter *first_0c, *second_10;
    void update_presentation();
};
} // namespace th123
