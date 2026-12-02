#pragma once

#include "EffectSprite.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"

#include <stddef.h>
#include <vector>

namespace th123 {

//466670 allocates108h, constructs this CSpriteEx member at zero, and writes
// the frame offsets/scales/angle below. Youmu entry code accesses x/y/facing.
// Composition reproduces the observed CSpriteEx RTTI and ordinary lifetime;
// it does not claim recovery of the original wrapper's source declaration.
struct AuxiliarySpriteRuntimeView {
    void render_auxiliary();

    CSpriteEx sprite_000;
    float x_e8;
    float y_ec;
    float frame_x_f0;
    float frame_y_f4;
    float field_f8;
    float field_fc;
    float angle_100;
    signed char facing_104;
};

// Pointer-only native frame view; replacement indexes records with stride A8.
struct AuxiliarySpriteFrameView {
    unsigned unknown_00;
    short pivot_x_bits_04;
    short pivot_y_bits_06;
    short duration_bits_08;
    short texture_index_bits_0a;
    short texture_x_bits_0c;
    short texture_y_bits_0e;
    short texture_width_bits_10;
    short texture_height_bits_12;
    unsigned char unknown_14[0xa8 - 0x14];
};
struct AuxiliarySpriteSequenceView {
    std::vector<AuxiliarySpriteFrameView> records_00;
};
typedef std::map<int, AuxiliarySpriteSequenceView *> AuxiliarySpriteSequenceMap;
typedef char AuxiliarySpriteFrame_size[sizeof(AuxiliarySpriteFrameView) == 0xa8 ? 1 : -1];
typedef char AuxiliarySpriteFrame_pivot_offset[offsetof(AuxiliarySpriteFrameView, pivot_x_bits_04) == 4 ? 1 : -1];
typedef char AuxiliarySpriteFrame_texture_offset[offsetof(AuxiliarySpriteFrameView, texture_index_bits_0a) == 0xa ? 1 : -1];
typedef char AuxiliarySpriteFrame_height_offset[offsetof(AuxiliarySpriteFrameView, texture_height_bits_12) == 0x12 ? 1 : -1];
typedef char AuxiliarySpriteSequence_records_offset[offsetof(AuxiliarySpriteSequenceView, records_00) == 0 ? 1 : -1];

struct AnimationAuxiliarySpriteOwnerView {
    unsigned char unknown_000[0x130];
    std::vector<unsigned int> *texture_handles_130;
    unsigned char unknown_134[0x20];
    AuxiliarySpriteRuntimeView *aux_renderer_154;
    unsigned char unknown_158[8];
    AuxiliarySpriteSequenceMap *sequence_tree_160;

    void replace_auxiliary_sprite(short resource_id);
};

typedef char AuxiliarySpriteRuntimeView_size[
    sizeof(AuxiliarySpriteRuntimeView) == 0x108 ? 1 : -1];
typedef char AuxiliarySpriteRuntimeView_x_offset[
    offsetof(AuxiliarySpriteRuntimeView, x_e8) == 0xe8 ? 1 : -1];
typedef char AuxiliarySpriteRuntimeView_frame_x_offset[
    offsetof(AuxiliarySpriteRuntimeView, frame_x_f0) == 0xf0 ? 1 : -1];
typedef char AuxiliarySpriteRuntimeView_facing_offset[
    offsetof(AuxiliarySpriteRuntimeView, facing_104) == 0x104 ? 1 : -1];
typedef char AnimationAuxiliarySpriteOwnerView_textures_offset[
    offsetof(AnimationAuxiliarySpriteOwnerView, texture_handles_130) == 0x130 ? 1 : -1];
typedef char AnimationAuxiliarySpriteOwnerView_aux_offset[
    offsetof(AnimationAuxiliarySpriteOwnerView, aux_renderer_154) == 0x154 ? 1 : -1];
typedef char AnimationAuxiliarySpriteOwnerView_sequences_offset[
    offsetof(AnimationAuxiliarySpriteOwnerView, sequence_tree_160) == 0x160 ? 1 : -1];

} // namespace th123
