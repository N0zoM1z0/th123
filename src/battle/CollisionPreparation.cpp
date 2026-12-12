#include "Collision.hpp"

#include <math.h>
#include <stddef.h>
#include <vector>

namespace th123 {

float __cdecl lookup_orientation_sine(int angle);
float __cdecl lookup_orientation_cosine(int angle);

struct OrientedRecord {
    LocalAabb box;
    short angle_10;
    short pivot_x_12;
    short pivot_y_14;
};

struct FrameGeometry {
    unsigned char unknown_00[0x4c];
    unsigned flags_4c;
    unsigned char unknown_50[4];
    LocalAabb *primary_54;
    std::vector<LocalAabb> group_b_58;
    std::vector<LocalAabb> group_a_68;
    std::vector<ShapeWords *> group_a_descriptors_78;
    unsigned char unknown_88[0x20];
};

struct CollisionGeometryObject {
    unsigned char unknown_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char unknown_f4[0x10];
    signed char facing_104;
    unsigned char unknown_105[3];
    float pivot_x_108;
    float pivot_y_10c;
    unsigned char unknown_110[0x1c];
    float angle_12c;
    unsigned char unknown_130[0x0c];
    unsigned short live_action_13c;
    unsigned char unknown_13e[0x1a];
    FrameGeometry *live_frame_158;
    void *live_sequence_15c;
    unsigned char unknown_160[0x24];
    unsigned short live_state_184;
    unsigned char unknown_186[0x0a];
    unsigned live_result_190;
    unsigned char live_result_slot_194;
    unsigned char unknown_195[0x1b];
    OrientedRecord *extension_1b0;
    short snapshot_state_1b4;
    unsigned snapshot_result_1b8;
    unsigned char snapshot_result_slot_1bc;
    unsigned char unknown_snapshot_padding[3];
    FrameGeometry *prepared_frame_1c0;
    void *snapshot_sequence_1c4;
    short snapshot_action_1c8;
    signed char snapshot_facing_1ca;
    signed char prepared_group_a_count_1cb;
    signed char prepared_group_b_count_1cc;
    unsigned char unknown_1cd[3];
    LocalAabb prepared_group_b_1d0[5];
    LocalAabb prepared_group_a_220[5];
    ShapeWords prepared_group_a_shapes_270[5];
    ShapeWords prepared_group_b_shapes_2c0[5];
    LocalAabb prepared_primary_310;
    ShapeWords *prepared_group_a_shape_ptrs_320[5];
    ShapeWords *prepared_group_b_shape_ptrs_334[5];
    LocalAabb *prepared_primary_ptr_348;

    void transform_box_from_local_frame(LocalAabb *record, LocalAabb *out_box);
    void transform_box_from_local_frame_flipped_y(LocalAabb *record, LocalAabb *out_box);
    void build_oriented_box_and_descriptor(
        int *record, short angle, short pivot_x, short pivot_y,
        int *out_box, int *out_descriptor);
};

typedef char FrameGeometry_size[sizeof(FrameGeometry) == 0xa8 ? 1 : -1];
typedef char FrameGeometry_group_b_offset[
    offsetof(FrameGeometry, group_b_58) == 0x58 ? 1 : -1];
typedef char FrameGeometry_group_a_offset[
    offsetof(FrameGeometry, group_a_68) == 0x68 ? 1 : -1];
typedef char FrameGeometry_descriptors_offset[
    offsetof(FrameGeometry, group_a_descriptors_78) == 0x78 ? 1 : -1];
typedef char CollisionGeometryObject_size[
    sizeof(CollisionGeometryObject) == 0x34c ? 1 : -1];
typedef char CollisionGeometryObject_frame_offset[
    offsetof(CollisionGeometryObject, live_frame_158) == 0x158 ? 1 : -1];
typedef char CollisionGeometryObject_cached_frame_offset[
    offsetof(CollisionGeometryObject, prepared_frame_1c0) == 0x1c0 ? 1 : -1];
typedef char CollisionGeometryObject_group_a_shapes_offset[
    offsetof(CollisionGeometryObject, prepared_group_a_shapes_270) == 0x270 ? 1 : -1];
typedef char CollisionGeometryObject_shape_pointers_offset[
    offsetof(CollisionGeometryObject, prepared_group_a_shape_ptrs_320) == 0x320 ? 1 : -1];

void CollisionGeometryObject::transform_box_from_local_frame(
    LocalAabb *record,
    LocalAabb *out_box)
{
    if (facing_104 == 1) {
        out_box->left =
            static_cast<int>(static_cast<float>(ceil(x_ec))) + record->left;
        out_box->right =
            static_cast<int>(static_cast<float>(ceil(x_ec))) + record->right;
    } else {
        out_box->left =
            static_cast<int>(static_cast<float>(ceil(x_ec))) - record->right;
        out_box->right =
            static_cast<int>(static_cast<float>(ceil(x_ec))) - record->left;
    }
    out_box->top =
        record->top - static_cast<int>(static_cast<float>(ceil(y_f0)));
    out_box->bottom =
        record->bottom - static_cast<int>(static_cast<float>(ceil(y_f0)));
}

void CollisionGeometryObject::transform_box_from_local_frame_flipped_y(
    LocalAabb *record,
    LocalAabb *out_box)
{
    if (facing_104 == 1) {
        out_box->left =
            static_cast<int>(static_cast<float>(ceil(x_ec))) + record->left;
        out_box->right =
            static_cast<int>(static_cast<float>(ceil(x_ec))) + record->right;
        out_box->top =
            record->top - static_cast<int>(static_cast<float>(ceil(y_f0)));
        out_box->bottom =
            record->bottom - static_cast<int>(static_cast<float>(ceil(y_f0)));
        return;
    }

    out_box->left =
        static_cast<int>(static_cast<float>(ceil(x_ec))) - record->right;
    out_box->right =
        static_cast<int>(static_cast<float>(ceil(x_ec))) - record->left;
    out_box->top =
        record->bottom - static_cast<int>(static_cast<float>(ceil(y_f0)));
    out_box->bottom =
        record->top - static_cast<int>(static_cast<float>(ceil(y_f0)));
}

void CollisionGeometryObject::build_oriented_box_and_descriptor(
    int *record,
    short angle,
    short pivot_x,
    short pivot_y,
    int *out_box,
    int *out_descriptor)
{
    float cosine = lookup_orientation_cosine(angle);
    float sine = lookup_orientation_sine(angle);

    if (sine >= 0.0f) {
        if (cosine >= 0.0f) {
            out_box[0] =
                static_cast<int>((record[0] - pivot_x) * cosine) -
                static_cast<int>((record[3] - pivot_y) * sine) + pivot_x;
            out_box[1] =
                static_cast<int>((record[0] - pivot_x) * sine) +
                static_cast<int>((record[3] - pivot_y) * cosine) + pivot_y;
            out_box[2] =
                static_cast<int>((record[2] - pivot_x) * cosine) -
                static_cast<int>((record[1] - pivot_y) * sine) + pivot_x;
            out_box[3] =
                static_cast<int>((record[2] - pivot_x) * sine) +
                static_cast<int>((record[1] - pivot_y) * cosine) + pivot_y;
            out_descriptor[0] =
                static_cast<int>((record[3] - record[1]) * sine);
            out_descriptor[1] =
                -static_cast<int>((record[3] - record[1]) * cosine);
            out_descriptor[2] =
                static_cast<int>((record[2] - record[0]) * cosine);
            out_descriptor[3] =
                static_cast<int>((record[2] - record[0]) * sine);
        } else {
            out_box[0] =
                static_cast<int>((record[2] - pivot_x) * cosine) -
                static_cast<int>((record[3] - pivot_y) * sine) + pivot_x;
            out_box[1] =
                static_cast<int>((record[2] - pivot_x) * sine) +
                static_cast<int>((record[3] - pivot_y) * cosine) + pivot_y;
            out_box[2] =
                static_cast<int>((record[0] - pivot_x) * cosine) -
                static_cast<int>((record[1] - pivot_y) * sine) + pivot_x;
            out_box[3] =
                static_cast<int>((record[0] - pivot_x) * sine) +
                static_cast<int>((record[1] - pivot_y) * cosine) + pivot_y;
            out_descriptor[0] =
                -static_cast<int>((record[2] - record[0]) * cosine);
            out_descriptor[1] =
                -static_cast<int>((record[2] - record[0]) * sine);
            out_descriptor[2] =
                static_cast<int>((record[3] - record[1]) * sine);
            out_descriptor[3] =
                -static_cast<int>((record[3] - record[1]) * cosine);
        }
    } else {
        if (cosine >= 0.0f) {
            out_box[0] =
                static_cast<int>((record[0] - pivot_x) * cosine) -
                static_cast<int>((record[1] - pivot_y) * sine) + pivot_x;
            out_box[1] =
                static_cast<int>((record[0] - pivot_x) * sine) +
                static_cast<int>((record[1] - pivot_y) * cosine) + pivot_y;
            out_box[2] =
                static_cast<int>((record[2] - pivot_x) * cosine) -
                static_cast<int>((record[3] - pivot_y) * sine) + pivot_x;
            out_box[3] =
                static_cast<int>((record[2] - pivot_x) * sine) +
                static_cast<int>((record[3] - pivot_y) * cosine) + pivot_y;
            out_descriptor[0] =
                static_cast<int>((record[2] - record[0]) * cosine);
            out_descriptor[1] =
                static_cast<int>((record[2] - record[0]) * sine);
            out_descriptor[2] =
                -static_cast<int>((record[3] - record[1]) * sine);
            out_descriptor[3] =
                static_cast<int>((record[3] - record[1]) * cosine);
        } else {
            out_box[0] =
                static_cast<int>((record[2] - pivot_x) * cosine) -
                static_cast<int>((record[1] - pivot_y) * sine) + pivot_x;
            out_box[1] =
                static_cast<int>((record[2] - pivot_x) * sine) +
                static_cast<int>((record[1] - pivot_y) * cosine) + pivot_y;
            out_box[2] =
                static_cast<int>((record[0] - pivot_x) * cosine) -
                static_cast<int>((record[3] - pivot_y) * sine) + pivot_x;
            out_box[3] =
                static_cast<int>((record[0] - pivot_x) * sine) +
                static_cast<int>((record[3] - pivot_y) * cosine) + pivot_y;
            out_descriptor[0] =
                -static_cast<int>((record[3] - record[1]) * sine);
            out_descriptor[1] =
                static_cast<int>((record[3] - record[1]) * cosine);
            out_descriptor[2] =
                -static_cast<int>((record[2] - record[0]) * cosine);
            out_descriptor[3] =
                -static_cast<int>((record[2] - record[0]) * sine);
        }
    }
}

// The complete frame-preparation owner is still pending byte acceptance.
void __fastcall prepare_collision_geometry_from_frame(void *raw_object)
{
    CollisionGeometryObject *self =
        static_cast<CollisionGeometryObject *>(raw_object);
    // Snapshot live actor state for collision processing. Refresh cached
    // frame counts and descriptor pointers when the current frame changes;
    // the box geometry below is transformed on each preparation.
    self->snapshot_state_1b4 = static_cast<short>(self->live_state_184);
    self->snapshot_result_1b8 = self->live_result_190;
    self->snapshot_result_slot_1bc = self->live_result_slot_194;
    self->snapshot_action_1c8 = static_cast<short>(self->live_action_13c);
    self->snapshot_facing_1ca = self->facing_104;
    self->snapshot_sequence_1c4 = self->live_sequence_15c;

    // Refresh frame-dependent pointers/counts only when the live frame changes.
    // Per-call geometry below still uses the current position and facing.
    if (self->prepared_frame_1c0 != self->live_frame_158) {
        self->prepared_frame_1c0 = self->live_frame_158;
        self->prepared_group_a_count_1cb =
            static_cast<signed char>(self->live_frame_158->group_a_68.size());
        self->prepared_group_b_count_1cc =
            static_cast<signed char>(self->live_frame_158->group_b_58.size());

        for (int i = 0; i < self->prepared_group_a_count_1cb; ++i) {
            if (self->live_frame_158->group_a_descriptors_78[i] == 0 &&
                (self->live_frame_158->flags_4c & 0x400000) == 0) {
                self->prepared_group_a_shape_ptrs_320[i] = 0;
            } else {
                self->prepared_group_a_shape_ptrs_320[i] =
                    &self->prepared_group_a_shapes_270[i];
            }
        }
        for (int i = 0; i < self->prepared_group_b_count_1cc; ++i) {
            if ((self->live_frame_158->flags_4c & 0x800000) != 0) {
                self->prepared_group_b_shape_ptrs_334[i] =
                    &self->prepared_group_b_shapes_2c0[i];
            } else {
                self->prepared_group_b_shape_ptrs_334[i] = 0;
            }
        }
    }

    LocalAabb local_box;
    ShapeWords local_shape;
    int index;
    for (index = 0;
         index < static_cast<int>(self->live_frame_158->group_a_68.size());
         ++index) {
        if (self->live_frame_158->group_a_descriptors_78[index] != 0) {
            self->transform_box_from_local_frame_flipped_y(
                &self->live_frame_158->group_a_68.at(index),
                &self->prepared_group_a_220[index]);
            if (self->facing_104 > 0) {
                *self->prepared_group_a_shape_ptrs_320[index] =
                    *self->live_frame_158->group_a_descriptors_78[index];
            } else {
                self->prepared_group_a_shape_ptrs_320[index]->x0 =
                    self->live_frame_158->group_a_descriptors_78[index]->x1;
                self->prepared_group_a_shape_ptrs_320[index]->y0 =
                    -self->live_frame_158->group_a_descriptors_78[index]->y1;
                self->prepared_group_a_shape_ptrs_320[index]->x1 =
                    self->live_frame_158->group_a_descriptors_78[index]->x0;
                self->prepared_group_a_shape_ptrs_320[index]->y1 =
                    -self->live_frame_158->group_a_descriptors_78[index]->y0;
            }
        } else if ((self->live_frame_158->flags_4c & 0x400000) != 0) {
            self->build_oriented_box_and_descriptor(
                reinterpret_cast<int *>(
                    &self->live_frame_158->group_a_68.at(index)),
                static_cast<short>(self->angle_12c),
                static_cast<short>(self->pivot_x_108),
                -static_cast<short>(self->pivot_y_10c),
                reinterpret_cast<int *>(&local_box),
                reinterpret_cast<int *>(&local_shape));
            self->transform_box_from_local_frame_flipped_y(
                &local_box,
                &self->prepared_group_a_220[index]);
            if (self->facing_104 > 0) {
                *self->prepared_group_a_shape_ptrs_320[index] = local_shape;
            } else {
                self->prepared_group_a_shape_ptrs_320[index]->x0 = local_shape.x1;
                self->prepared_group_a_shape_ptrs_320[index]->y0 = -local_shape.y1;
                self->prepared_group_a_shape_ptrs_320[index]->x1 = local_shape.x0;
                self->prepared_group_a_shape_ptrs_320[index]->y1 = -local_shape.y0;
            }
        } else {
            self->transform_box_from_local_frame(
                &self->live_frame_158->group_a_68.at(index),
                &self->prepared_group_a_220[index]);
        }
    }

    if ((self->live_frame_158->flags_4c & 0x800000) != 0) {
        for (index = 0;
             index < static_cast<int>(self->live_frame_158->group_b_58.size());
             ++index) {
            self->build_oriented_box_and_descriptor(
                reinterpret_cast<int *>(
                    &self->live_frame_158->group_b_58.at(index)),
                static_cast<short>(self->angle_12c),
                static_cast<short>(self->pivot_x_108),
                -static_cast<short>(self->pivot_y_10c),
                reinterpret_cast<int *>(&local_box),
                reinterpret_cast<int *>(&local_shape));
            self->transform_box_from_local_frame_flipped_y(
                &local_box,
                &self->prepared_group_b_1d0[index]);
            if (self->facing_104 > 0) {
                *self->prepared_group_b_shape_ptrs_334[index] = local_shape;
            } else {
                self->prepared_group_b_shape_ptrs_334[index]->x0 =
                    local_shape.x1;
                self->prepared_group_b_shape_ptrs_334[index]->y0 =
                    -local_shape.y1;
                self->prepared_group_b_shape_ptrs_334[index]->x1 =
                    local_shape.x0;
                self->prepared_group_b_shape_ptrs_334[index]->y1 =
                    -local_shape.y0;
            }
        }
    } else {
        for (index = 0;
             index < static_cast<int>(self->live_frame_158->group_b_58.size());
             ++index) {
            self->transform_box_from_local_frame(
                &self->live_frame_158->group_b_58.at(index),
                &self->prepared_group_b_1d0[index]);
        }
    }

    if (self->extension_1b0 != 0) {
        signed char a_count = static_cast<signed char>(
            self->live_frame_158->group_a_68.size());
        self->prepared_group_a_count_1cb = static_cast<signed char>(a_count + 1);
        if (self->extension_1b0->angle_10 != 0) {
            self->prepared_group_a_shape_ptrs_320[a_count] =
                &self->prepared_group_a_shapes_270[a_count];
            self->build_oriented_box_and_descriptor(
                reinterpret_cast<int *>(self->extension_1b0),
                self->extension_1b0->angle_10,
                self->extension_1b0->pivot_x_12,
                self->extension_1b0->pivot_y_14,
                reinterpret_cast<int *>(&local_box),
                reinterpret_cast<int *>(&local_shape));
            self->transform_box_from_local_frame_flipped_y(
                &local_box,
                &self->prepared_group_a_220[a_count]);
            if (self->facing_104 > 0) {
                *self->prepared_group_a_shape_ptrs_320[a_count] = local_shape;
            } else {
                self->prepared_group_a_shape_ptrs_320[a_count]->x0 = local_shape.x1;
                self->prepared_group_a_shape_ptrs_320[a_count]->y0 = -local_shape.y1;
                self->prepared_group_a_shape_ptrs_320[a_count]->x1 = local_shape.x0;
                self->prepared_group_a_shape_ptrs_320[a_count]->y1 = -local_shape.y0;
            }
        } else {
            self->prepared_group_a_shape_ptrs_320[a_count] = 0;
            self->transform_box_from_local_frame(
                &self->extension_1b0->box,
                &self->prepared_group_a_220[a_count]);
        }
        if ((self->live_frame_158->flags_4c & 0x1000000) != 0) {
            int b_count = static_cast<int>(self->live_frame_158->group_b_58.size());
            self->prepared_group_b_count_1cc = static_cast<signed char>(a_count + 1);
            self->prepared_group_b_1d0[b_count] = self->prepared_group_a_220[a_count];
            self->prepared_group_b_shape_ptrs_334[b_count] =
                self->prepared_group_a_shape_ptrs_320[a_count];
        }
    }

    if (self->live_frame_158->primary_54 != 0) {
        self->prepared_primary_ptr_348 = &self->prepared_primary_310;
        self->transform_box_from_local_frame(
            self->live_frame_158->primary_54,
            self->prepared_primary_ptr_348);
    } else {
        self->prepared_primary_ptr_348 = 0;
    }
}

} // namespace th123
