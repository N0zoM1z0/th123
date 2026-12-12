#include "battle/Collision.hpp"
#include "battle/CollisionPhaseRuntime.hpp"

// Native geometry layout and three complete traversal candidates.
// These compile, but 47A040/47A5B0/47A740 are not exact yet.
namespace th123 { namespace collision_phase {
namespace {

struct PreparedGeometryView {
    unsigned char prefix_000[0x1cb];
    signed char count_a, count_b;
    unsigned char reserved_1cd[3];
    CollisionAabb boxes_b[5];
    CollisionAabb boxes_a[5];
    ShapeWords shapes_a[5];
    ShapeWords shapes_b[5];
    CollisionAabb primary_box_storage;
    ShapeWords *descriptors_a[5];
    ShapeWords *descriptors_b[5];
    CollisionAabb *primary_box;
};

typedef char CheckCountA[offsetof(PreparedGeometryView,count_a)==0x1cb?1:-1];
typedef char CheckCountB[offsetof(PreparedGeometryView,count_b)==0x1cc?1:-1];
typedef char CheckBoxesB[offsetof(PreparedGeometryView,boxes_b)==0x1d0?1:-1];
typedef char CheckDescriptorsB[offsetof(PreparedGeometryView,descriptors_b)==0x334?1:-1];
typedef char CheckBoxesA[offsetof(PreparedGeometryView,boxes_a)==0x220?1:-1];
typedef char CheckDescriptorsA[offsetof(PreparedGeometryView,descriptors_a)==0x320?1:-1];
typedef char CheckPrimary[offsetof(PreparedGeometryView,primary_box)==0x348?1:-1];

inline PreparedGeometryView *prepared(void *object)
{
    return static_cast<PreparedGeometryView *>(object);
}

}

int CollisionPhase::test_group_a_against_primary_box(void *first, void *second)
{
    int result = 0;
    if (prepared(second)->primary_box == 0)
        return 0;

    CollisionContext *context = reinterpret_cast<CollisionContext *>(this);
    for (signed char index = 0; index < prepared(first)->count_a; ++index) {
        ShapeWords *descriptor = prepared(first)->descriptors_a[index];
        CollisionAabb *box = &prepared(first)->boxes_a[index];
        int hit;
        if (descriptor) {
            hit = context->test_aabb_against_descriptor_shape(box,descriptor,prepared(second)->primary_box);
        } else {
            CollisionAabb *other = prepared(second)->primary_box;
            if (((other->top - box->bottom) & (box->top - other->bottom) &
                 (box->left - other->right) & (other->left - box->right)) < 0) {
                context->accumulate_collision_extents(box,other);
                hit = 1;
            } else {
                hit = 0;
            }
        }
        result |= hit;
    }
    return result;
}

int CollisionPhase::test_group_a_against_group_b(
    void *first,
    void *second)
{
    CollisionContext *context = reinterpret_cast<CollisionContext *>(this);
    int result = 0;
    for (signed char first_index = 0; first_index < prepared(first)->count_a; ++first_index) {
        if (prepared(first)->descriptors_a[first_index] != 0) {
            for (signed char second_index = 0; second_index < prepared(second)->count_b; ++second_index) {
                ShapeWords *second_descriptor =
                    prepared(second)->descriptors_b[second_index];
                if (second_descriptor != 0)
                    result |= context->test_descriptor_shapes_overlap(
                        (&prepared(first)->boxes_a[first_index]), prepared(first)->descriptors_a[first_index],
                        (&prepared(second)->boxes_b[second_index]), second_descriptor);
                else
                    result |= context->test_aabb_against_descriptor_shape(
                        (&prepared(first)->boxes_a[first_index]), prepared(first)->descriptors_a[first_index], (&prepared(second)->boxes_b[second_index]));
            }
        } else {
            for (signed char second_index = 0; second_index < prepared(second)->count_b; ++second_index) {
                ShapeWords *second_descriptor =
                    prepared(second)->descriptors_b[second_index];
                int hit;
                if (second_descriptor != 0) {
                    hit = context->test_aabb_against_descriptor_shape(
                        (&prepared(second)->boxes_b[second_index]), second_descriptor, (&prepared(first)->boxes_a[first_index]));
                } else {
                    CollisionAabb *second_box = (&prepared(second)->boxes_b[second_index]);
                    CollisionAabb *first_box = (&prepared(first)->boxes_a[first_index]);
                    unsigned overlap = static_cast<unsigned>(second_box->top) - first_box->bottom;
                    overlap &= static_cast<unsigned>(first_box->top) - second_box->bottom;
                    overlap &= static_cast<unsigned>(first_box->left) - second_box->right;
                    overlap &= static_cast<unsigned>(second_box->left) - first_box->right;
                    if ((overlap & 0x80000000u) != 0) {
                        context->accumulate_collision_extents(first_box, second_box);
                        hit = 1;
                    } else {
                        hit = 0;
                    }
                }
                result |= hit;
            }
        }
    }
    return result;
}

int CollisionPhase::test_group_b_against_group_b(
    void *first,
    void *second)
{
    CollisionContext *context = reinterpret_cast<CollisionContext *>(this);
    int result = 0;
    for (signed char first_index = 0; first_index < prepared(first)->count_b; ++first_index) {
        if (prepared(first)->descriptors_b[first_index] != 0) {
            for (signed char second_index = 0; second_index < prepared(second)->count_b; ++second_index) {
                ShapeWords *second_descriptor =
                    prepared(second)->descriptors_b[second_index];
                if (second_descriptor != 0)
                    result |= context->test_descriptor_shapes_overlap(
                        (&prepared(first)->boxes_b[first_index]), prepared(first)->descriptors_b[first_index],
                        (&prepared(second)->boxes_b[second_index]), second_descriptor);
                else
                    result |= context->test_aabb_against_descriptor_shape(
                        (&prepared(first)->boxes_b[first_index]), prepared(first)->descriptors_b[first_index],
                        (&prepared(second)->boxes_b[second_index]));
            }
        } else {
            for (signed char second_index = 0; second_index < prepared(second)->count_b; ++second_index) {
                ShapeWords *second_descriptor =
                    prepared(second)->descriptors_b[second_index];
                int hit;
                if (second_descriptor != 0) {
                    hit = context->test_aabb_against_descriptor_shape(
                        (&prepared(second)->boxes_b[second_index]), second_descriptor,
                        (&prepared(first)->boxes_b[first_index]));
                } else {
                    CollisionAabb *second_box = (&prepared(second)->boxes_b[second_index]);
                    CollisionAabb *first_box = (&prepared(first)->boxes_b[first_index]);
                    unsigned overlap = static_cast<unsigned>(second_box->top) - first_box->bottom;
                    overlap &= static_cast<unsigned>(first_box->top) - second_box->bottom;
                    overlap &= static_cast<unsigned>(first_box->left) - second_box->right;
                    overlap &= static_cast<unsigned>(second_box->left) - first_box->right;
                    if ((overlap & 0x80000000u) != 0) {
                        context->accumulate_collision_extents(first_box, second_box);
                        hit = 1;
                    } else {
                        hit = 0;
                    }
                }
                result |= hit;
            }
        }
    }
    return result;
}


}} // namespace th123::collision_phase
