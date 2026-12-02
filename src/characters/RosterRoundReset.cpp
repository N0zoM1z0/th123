#include <stddef.h>

namespace th123 {

// Pointer-only views of fighter slot +0x44 and its shared reset tail.
struct RemiliaRoundResetView {
    unsigned char unknown_000[0x138];
    float field_138;
    unsigned char unknown_13c[0x754];
    short field_890;

    void reset_character_state();
    void reset_common_character_state();
};

struct NamazuRoundResetView {
    unsigned char unknown_000[0x138];
    float field_138;
    unsigned char unknown_13c[0x754];
    int field_890;
    int field_894;
    int field_898;
    int field_89c;

    void reset_character_state();
    void reset_common_character_state();
};

typedef char RemiliaRoundReset_derived_offset[
    offsetof(RemiliaRoundResetView, field_890) == 0x890 ? 1 : -1];
typedef char NamazuRoundReset_derived_offset[
    offsetof(NamazuRoundResetView, field_89c) == 0x89c ? 1 : -1];

void RemiliaRoundResetView::reset_character_state()
{
    field_138 = -6.0f;
    field_890 = 0;
    reset_common_character_state();
}

void NamazuRoundResetView::reset_character_state()
{
    field_138 = -6.0f;
    field_890 = 0;
    field_894 = 0;
    field_898 = 0;
    field_89c = 0;
    reset_common_character_state();
}

} // namespace th123
