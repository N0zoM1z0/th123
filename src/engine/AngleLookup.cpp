#include <math.h>

#pragma function(fabs, cos)
#pragma float_control(except, off, push)

namespace th123 {
float g_orientation_cosine_table[3600];
void __cdecl mt19937_seed_u32(unsigned seed);

// The startup constructor populates the ten-samples-per-degree table,
// corrects the four cardinal entries, and seeds the shared PRNG.
struct MathStartup {
    MathStartup();
};
MathStartup::MathStartup()
{
    for (int i = 0; i < 3600; ++i)
        g_orientation_cosine_table[i] = static_cast<float>(
            cos(static_cast<double>(i) / 10.0 * 3.1415926535 / 180.0));
    g_orientation_cosine_table[0] = 1.0f;
    g_orientation_cosine_table[900] = 0.0f;
    g_orientation_cosine_table[1800] = -1.0f;
    g_orientation_cosine_table[2700] = 0.0f;
    mt19937_seed_u32(0);
}
MathStartup g_math_startup;

float __cdecl lookup_orientation_sine_quantized_abs(float phase)
{
    const float scaled = phase * 10.0f - 900.0f;
    const float magnitude = static_cast<float>(fabs(static_cast<double>(scaled)));
    int index = static_cast<int>(magnitude + 0.5f);
    return g_orientation_cosine_table[index % 3600];
}

float __cdecl lookup_orientation_cosine_quantized_abs(float phase)
{
    const float scaled = phase * 10.0f;
    const float magnitude = static_cast<float>(fabs(static_cast<double>(scaled)));
    int index = static_cast<int>(magnitude + 0.5f);
    return g_orientation_cosine_table[index % 3600];
}
}

#pragma float_control(pop)
