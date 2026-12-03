#include <math.h>
#include <stdlib.h>

namespace th123 {

extern float g_orientation_cosine_table[3600];
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);

float __cdecl atan2_degrees(float y, float x)
{
    return atan2f(y, x) * 180.0f / 3.1415927f;
}

float __cdecl square_float_value(float value)
{
    double const promoted = value;
    return static_cast<float>(promoted * promoted);
}

int __cdecl square_int_value(int value)
{
    return value * value;
}

#pragma float_control(except, off, push)

float __cdecl lookup_orientation_sine(int angle)
{
    int scaled = angle * 5 - 450;
    scaled += scaled;
    return g_orientation_cosine_table[abs(scaled) % 3600];
}

float __cdecl lookup_orientation_cosine(int angle)
{
    int scaled = angle * 5;
    scaled += scaled;
    return g_orientation_cosine_table[abs(scaled) % 3600];
}

float __cdecl lookup_orientation_ratio_quantized_abs(int angle)
{
    int scaled = angle * 5;
    scaled += scaled;
    float const denominator = g_orientation_cosine_table[abs(scaled) % 3600];
    if (denominator != 0.0f) {
        scaled = angle * 5 - 450;
        scaled += scaled;
        float const numerator = g_orientation_cosine_table[abs(scaled) % 3600];
        return numerator / denominator;
    }
    return 0.0f;
}

float __cdecl lookup_orientation_tangent(float phase)
{
    float cosine = static_cast<float>(lookup_orientation_cosine_quantized_abs(phase));
    if (cosine == 0.0f)
        return 0.0f;
    return static_cast<float>(lookup_orientation_sine_quantized_abs(phase) / cosine);
}

#pragma float_control(pop)

} // namespace th123
