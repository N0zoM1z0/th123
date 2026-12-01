#include <math.h>
#include <stddef.h>

namespace th123 {

float __cdecl lookup_orientation_sine(int angle);
float __cdecl lookup_orientation_cosine(int angle);

struct LocalAabb {
    int left;
    int top;
    int right;
    int bottom;
};

struct CollisionGeometryObject {
    unsigned char unknown_000[0xec];
    float x_ec;
    float y_f0;
    unsigned char unknown_f4[0x10];
    signed char facing_104;

    void transform_box_from_local_frame(LocalAabb *record, LocalAabb *out_box);
    void transform_box_from_local_frame_flipped_y(LocalAabb *record, LocalAabb *out_box);
    void build_oriented_box_and_descriptor(
        int *record, short angle, short pivot_x, short pivot_y,
        int *out_box, int *out_descriptor);
};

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

} // namespace th123
