#include "ProfileMenuBaseDataLifetime.hpp"
#include "assets/String28Operations.hpp"
#include <cstring>

namespace th123 {

void ProfileMenuBaseDataLifetime::initialize_defaults()
{
    string_098.assign("", 0u);
    string_0b4.assign("", 0u);
    std::memset(&bindings_140, 0, sizeof(bindings_140));
    bindings_140.source_id = -1;
    bindings_140.up = 200;
    bindings_140.down = 208;
    bindings_140.left = 203;
    bindings_140.right = 205;
    bindings_140.buttons[0] = 44;
    bindings_140.buttons[1] = 45;
    bindings_140.buttons[2] = 46;
    bindings_140.buttons[3] = 30;
    bindings_140.buttons[4] = 31;
    bindings_140.buttons[5] = 32;
    bindings_140.buttons[6] = 16;
    std::memset(&bindings_174, 0, sizeof(bindings_174));
    bindings_174.source_id = 0;
    bindings_174.buttons[0] = 0;
    bindings_174.buttons[1] = 1;
    bindings_174.buttons[2] = 2;
    bindings_174.buttons[3] = 3;
    bindings_174.buttons[4] = 4;
    bindings_174.buttons[5] = 5;
    bindings_174.buttons[6] = 6;
    flag_13c = 0;
    flag_1a8 = 0xff;
    for (int character = 0; character < 20; ++character)
        for (int deck = 0; deck < 4; ++deck)
            decks_1ac[character][deck].clear();
    for (int character = 0; character < 20; ++character)
        for (int deck = 0; deck < 4; ++deck)
            load_character_deck(&decks_1ac[character][deck], character);
}


} // namespace th123
