#include "ObjectRibbonArc.hpp"
#include <math.h>

namespace th123 {

float __cdecl lookup_orientation_cosine_quantized_abs(float phase);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl atan2_degrees(float y, float x);

void ObjectRibbonArcView::setup_ribbon_arc(
    float angle, float magnitude, float rotation, float x_scale, float y_scale)
{
    float x = lookup_orientation_cosine_quantized_abs(angle) * magnitude;
    x *= x_scale;
    angle = lookup_orientation_sine_quantized_abs(angle) * magnitude;
    magnitude = angle * y_scale;
    angle = -rotation;
    x_scale = static_cast<float>(
        static_cast<double>(lookup_orientation_cosine_quantized_abs(angle)) * x -
        static_cast<double>(lookup_orientation_sine_quantized_abs(angle)) * magnitude);
    double const rotated_y_component =
        static_cast<double>(lookup_orientation_cosine_quantized_abs(angle)) * magnitude;
    angle = static_cast<float>(
        rotated_y_component + static_cast<double>(lookup_orientation_sine_quantized_abs(angle)) * x);
    heading_38c = atan2_degrees(angle, x_scale);
    double const squared_y = static_cast<double>(magnitude) * magnitude;
    magnitude_390 = sqrtf(static_cast<float>(squared_y + static_cast<double>(x) * x));
}

} // namespace th123
