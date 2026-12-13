#include <math.h>
#include <stdlib.h>

namespace th123 {

extern float g_orientation_cosine_table[3600];

#pragma float_control(except, off, push)

float __cdecl absolute_scalar_float(float value)
{
    __declspec(align(64)) const float input = value;
    return fabsf(input);
}

float __cdecl lookup_orientation_sine_quantized_abs(float phase)
{
    float magnitude = phase * 10.0f - 900.0f;
    magnitude = abs(magnitude);
    __declspec(align(64)) int index = static_cast<int>(magnitude + 0.5f);
    int divisor = 3600;
    return g_orientation_cosine_table[index % divisor];
}

float __cdecl lookup_orientation_cosine_quantized_abs(float phase)
{
    float magnitude = phase * 10.0f;
    magnitude = abs(magnitude);
    __declspec(align(64)) int index = static_cast<int>(magnitude + 0.5f);
    int divisor = 3600;
    return g_orientation_cosine_table[index % divisor];
}

#pragma float_control(pop)

} // namespace th123
