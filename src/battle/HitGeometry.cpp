#include "Collision.hpp"
#include "DescriptorSegment.hpp"

namespace th123 {

void CollisionContext::accumulate_descriptor_extents(
    const CollisionAabb *first,
    const ShapeWords *descriptor,
    const CollisionAabb *second)
{
    CollisionAabb local;
    local.left = first->left;
    local.right = first->right;
    local.top = descriptor->y0 + first->top;
    local.bottom = descriptor->y1 + first->top;
    accumulate_collision_extents(&local, second);
}

void CollisionContext::accumulate_descriptor_pair_extents(
    const CollisionAabb *first,
    const ShapeWords *first_descriptor,
    const CollisionAabb *second,
    const ShapeWords *second_descriptor)
{
    CollisionAabb first_local;
    CollisionAabb second_local;
    first_local.left = first->left;
    first_local.right = first->right;
    first_local.top = first_descriptor->y0 + first->top;
    first_local.bottom = first_descriptor->y1 + first->top;
    second_local.left = second->left;
    second_local.right = second->right;
    second_local.top = second_descriptor->y0 + second->top;
    second_local.bottom = second_descriptor->y1 + second->top;
    accumulate_collision_extents(&first_local, &second_local);
}

int CollisionContext::test_descriptor_point_inside(
    const CollisionAabb *aabb,
    const ShapeWords *descriptor,
    int x,
    int y)
{
    const int q0 = descriptor->y0 * (aabb->top - y) - 1 +
        descriptor->x0 * (aabb->left - x);
    const int q1 = descriptor->y0 * (y - aabb->bottom) - 1 +
        descriptor->x0 * (x - aabb->right);
    const int q2 = (aabb->top - y) * descriptor->y1 - 1 +
        (aabb->left - x) * descriptor->x1;
    const int q3 = descriptor->y1 * (y - aabb->bottom) - 1 +
        descriptor->x1 * (x - aabb->right);
    // Each sign mask is -1 for a negative edge value; the point is inside when
    // all four are negative.
    return (q0 >> 31) & (q1 >> 31) & (q2 >> 31) & (q3 >> 31);
}

// Native 479E10 candidate: corrected four edge cross products,
// but instruction scheduling is not yet exact.
int CollisionContext::test_aabb_against_descriptor_shape(
    const CollisionAabb *first,
    const ShapeWords *descriptor,
    const CollisionAabb *second)
{
    const int second_bottom = second->bottom;
    const int first_y1 = descriptor->y1;
    const int first_y0 = descriptor->y0;
    const int first_left = first->left;
    const int second_right = second->right;
    const int second_top = second->top;
    const int second_left_delta = second->left - first->right;
    unsigned overlap = static_cast<unsigned>(first_y0) - second_bottom + first->top;
    overlap &= static_cast<unsigned>(second_top) - first_y1 - first->top;
    overlap &= static_cast<unsigned>(first_left) - second_right;
    overlap &= static_cast<unsigned>(second_left_delta);
    if ((overlap & 0x80000000u) == 0)
        return 0;

    const int right_delta = second_right - first_left;
    if ((second_bottom - first->top) * descriptor->x0 - right_delta * first_y0 < 0)
        return 0;
    if (right_delta * descriptor->y1 - (second_top - first->top) * descriptor->x1 < 0)
        return 0;
    const int first_bottom = first->bottom;
    if (second_left_delta * descriptor->y1 - (second_bottom - first_bottom) * descriptor->x1 > 0)
        return 0;
    if ((second_top - first_bottom) * descriptor->x0 - second_left_delta * first_y0 > 0)
        return 0;

    accumulate_descriptor_extents(first, descriptor, second);
    return 1;
}

// Native candidate for 0x47A110; complete edge-pair coverage is restored,
// but the compiler does not yet reproduce the target instruction schedule.
int CollisionContext::test_descriptor_shapes_overlap(
    const CollisionAabb *first,
    const ShapeWords *first_descriptor,
    const CollisionAabb *second,
    const ShapeWords *second_descriptor)
{
    // The native broad phase combines the four signed endpoint differences.
    unsigned broad_phase = static_cast<unsigned>(first_descriptor->y0) -
        second_descriptor->y1 - second->top + first->top;
    broad_phase &= static_cast<unsigned>(second_descriptor->y0) -
        first_descriptor->y1 - first->top + second->top;
    broad_phase &= static_cast<unsigned>(second->left) - first->right;
    broad_phase &= static_cast<unsigned>(first->left) - second->right;
    if ((broad_phase & 0x80000000u) == 0)
        return 0;

    if (test_descriptor_point_inside(
            second, second_descriptor, first->left, first->top) ||
        test_descriptor_point_inside(
            first, first_descriptor, second->left, second->top)) {
        accumulate_descriptor_pair_extents(
            first, first_descriptor, second, second_descriptor);
        return 1;
    }

    // Each descriptor describes the other two corners relative to the
    // origin of its AABB. Test every edge pair, including crossing shapes
    // for which neither tested origin lies inside the other shape.
    DescriptorSegmentView *segments = reinterpret_cast<DescriptorSegmentView *>(this);
    const int ax1 = first->left + first_descriptor->x0;
    const int bx1 = second->left + second_descriptor->x0;
    const int by1 = second->top + second_descriptor->y0;
    const int ay1 = first->top + first_descriptor->y0;
    if (segments->test_segments(first->left, first->top, ax1, ay1,
                               second->left, second->top, bx1, by1))
        goto crossing;
    {
        const int bx2 = second->left + second_descriptor->x1;
        const int by2 = second->top + second_descriptor->y1;
        const int ax2 = first->left + first_descriptor->x1;
        const int ay2 = first->top + first_descriptor->y1;
        if (segments->test_segments(first->left, first->top, ax1, ay1,
                                   second->left, second->top, bx2, by2))
            goto crossing;
        if (segments->test_segments(first->left, first->top, ax1, ay1,
                                   second->right, second->bottom, bx1, by1))
            goto crossing;
        if (segments->test_segments(first->left, first->top, ax1, ay1,
                                   second->right, second->bottom, bx2, by2))
            goto crossing;
        if (segments->test_segments(first->left, first->top, ax2, ay2,
                                   second->left, second->top, bx1, by1))
            goto crossing;
        if (segments->test_segments(first->left, first->top, ax2, ay2,
                                   second->left, second->top, bx2, by2))
            goto crossing;
        if (segments->test_segments(first->left, first->top, ax2, ay2,
                                   second->right, second->bottom, bx1, by1))
            goto crossing;
        if (segments->test_segments(first->left, first->top, ax2, ay2,
                                   second->right, second->bottom, bx2, by2))
            goto crossing;
        if (segments->test_segments(first->right, first->bottom, ax1, ay1,
                                   second->left, second->top, bx1, by1))
            goto crossing;
        if (segments->test_segments(first->right, first->bottom, ax1, ay1,
                                   second->left, second->top, bx2, by2))
            goto crossing;
        if (segments->test_segments(first->right, first->bottom, ax1, ay1,
                                   second->right, second->bottom, bx1, by1))
            goto crossing;
        if (segments->test_segments(first->right, first->bottom, ax1, ay1,
                                   second->right, second->bottom, bx2, by2))
            goto crossing;
        if (segments->test_segments(first->right, first->bottom, ax2, ay2,
                                   second->left, second->top, bx1, by1))
            goto crossing;
        if (segments->test_segments(first->right, first->bottom, ax2, ay2,
                                   second->left, second->top, bx2, by2))
            goto crossing;
        if (segments->test_segments(first->right, first->bottom, ax2, ay2,
                                   second->right, second->bottom, bx1, by1))
            goto crossing;
        if (segments->test_segments(first->right, first->bottom, ax2, ay2,
                                   second->right, second->bottom, bx2, by2))
            goto crossing;
    }
    return 0;

crossing:
    accumulate_descriptor_pair_extents(
        first, first_descriptor, second, second_descriptor);
    return 1;
}

} // namespace th123
