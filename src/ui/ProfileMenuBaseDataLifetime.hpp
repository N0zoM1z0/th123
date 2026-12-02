#pragma once

#include <deque>
#include <string>
#include <stddef.h>
#include "engine/Sprite.hpp"
#include "input/InputManager.hpp"

namespace th123 {

typedef ::CInputManager ProfileInputManagerLifetime;
typedef ::CInputManagerEx ProfileInputManagerExLifetime;

struct ProfileMenuBaseDataLifetime {
    DesignTextureHandle texture_000;
    CSprite sprite_004;
    std::string string_098;
    std::string string_0b4;
    ProfileInputManagerExLifetime input_0d0;
    ProfileInputManagerExLifetime *input_owner_138;
    unsigned char flag_13c;
    unsigned char reserved_13d[3];
    InputBindings bindings_140;
    InputBindings bindings_174;
    unsigned char flag_1a8;
    unsigned char reserved_1a9[3];
    std::deque<unsigned short> decks_1ac[20][4];

    ProfileMenuBaseDataLifetime();
    ~ProfileMenuBaseDataLifetime();
    void initialize_defaults();
    std::deque<unsigned short> *load_character_deck(
        std::deque<unsigned short> *, int);
};

typedef char ProfileBaseData_input_offset[
    offsetof(ProfileMenuBaseDataLifetime, input_0d0) == 0xd0 ? 1 : -1];
typedef char ProfileBaseData_decks_offset[
    offsetof(ProfileMenuBaseDataLifetime, decks_1ac) == 0x1ac ? 1 : -1];
typedef char ProfileBaseData_size[
    sizeof(ProfileMenuBaseDataLifetime) == 0x7ec ? 1 : -1];

} // namespace th123
