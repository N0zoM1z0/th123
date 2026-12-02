#include "SpellRuntime.hpp"
#include <stddef.h>

namespace th123 {
namespace {

// Pointer-only display prefix; TH123 reads these resources at 54/5C.
struct SpellDisplayRecordView {
    String28 name_00;
    unsigned char unknown_1c[0x38];
    DesignTextureHandle batch_texture_handle_54;
    unsigned char unknown_58[4];
    int value_5c;
};

typedef char CheckDisplayTexture[offsetof(SpellDisplayRecordView, batch_texture_handle_54) == 0x54 ? 1 : -1];
typedef char CheckDisplayRow[offsetof(SpellDisplayRecordView, value_5c) == 0x5c ? 1 : -1];
typedef char CheckCallbackSprite[offsetof(PlayerIndexedCallbackView, display_sprite_098) == 0x98 ? 1 : -1];
typedef char CheckCallbackActive[offsetof(PlayerIndexedCallbackView, active_14c) == 0x14c ? 1 : -1];
typedef char CheckCallbackSource[offsetof(PlayerIndexedCallbackView, source_token_150) == 0x150 ? 1 : -1];

} // namespace

void PlayerIndexedCallbackView::invoke_indexed_record(
    int record_id, int source_token)
{
    if (source_token == 0) {
        active_14c = 0;
        return;
    }

    angle_start_134 = 0.0f;
    angle_end_138 = 360.0f;
    source_12c = 0;
    angle_step_13c = 12.0f;
    color_130 = 15;
    intensity_131 = 5;
    height_scale_144 = 7.0f;
    width_scale_140 = 21.0f;

    SpellDisplayRecordView *record = reinterpret_cast<SpellDisplayRecordView *>(
        spell_data_00->find_local_then_common_spell_record(record_id));
    int name_length = record->name_00.size();
    int unclamped_width = name_length * 8;
    int width = unclamped_width >= 272 ? 272 : unclamped_width;

    if (!alternate_alignment_132) {
        display_sprite_098.set_texture_options(
            record->batch_texture_handle_54, 0, record->value_5c,
            width, 16, 10, 9);
    } else {
        display_sprite_098.set_texture_options(
            record->batch_texture_handle_54, 0, record->value_5c,
            width, 16, name_length * 7 - 10, 9);
    }
    active_14c = 1;
    source_token_150 = source_token;
}

} // namespace th123
