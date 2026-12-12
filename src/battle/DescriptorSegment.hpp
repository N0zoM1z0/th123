#pragma once

namespace th123 {

// The native helper uses the collision context as its receiver, but reads
// only the two directed segments passed on the stack.
struct DescriptorSegmentView {
    int test_segments(int x1, int y1, int x2, int y2,
                      int x3, int y3, int x4, int y4);
};

} // namespace th123
