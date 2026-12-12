#include "DescriptorSegment.hpp"

namespace th123 {

// Native candidate for 0x479F90. The cross-product tests are restored;
// VC8 register allocation and stack layout still differ from the target.
int DescriptorSegmentView::test_segments(
    int x1, int y1, int x2, int y2,
    int x3, int y3, int x4, int y4)
{
    int dy1 = y2 - y1;
    int dx1 = x2 - x1;
    int dy2 = y4 - y3;
    int dx2 = x4 - x3;
    int side1 = (x1 - x3) * dy2 - (y1 - y3) * dx2;
    int side2 = (x2 - x3) * dy2 - (y2 - y3) * dx2;
    int side3 = (x3 - x1) * dy1 - (y3 - y1) * dx1;
    int side4 = (x4 - x1) * dy1 - (y4 - y1) * dx1;
    return ((side1 ^ side2) >> 31) & ((side3 ^ side4) >> 31);
}

} // namespace th123
