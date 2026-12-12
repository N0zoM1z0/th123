#include "ui/MenuSelect.hpp"
#include "ui/ProfileMenuBaseDataLifetime.hpp"
#include "ui/Title.hpp"
#include "assets/TextFontOwner.hpp"

namespace th123 {

void PlayerSlotRecord::set_profile_color(unsigned char red, unsigned char green, unsigned char blue)
{
    ProfileMenuBaseDataLifetime *slot = reinterpret_cast<ProfileMenuBaseDataLifetime *>(this);
    TextFontOwner194 text_owner;
    // Long displayed names reduce the font size and shift the text origin.
    int adjustment = __max(0, (static_cast<int>(slot->string_0b4.size()) - 16) / 2 + 1);
    TextFontConfig128 config;
    config.set_face("\x82l\x82r \x83S\x83V\x83" "b\x83N");
    config.height_108 = 14 - adjustment;
    config.weight_10c = 300;
    config.colors_100[0]=255;
    config.colors_100[2]=255;
    config.colors_100[4]=255;
    config.colors_100[1]=red;
    config.colors_100[3]=green;
    config.colors_100[5]=blue;
    config.origin_x_118 = 0;
    config.origin_y_11c = adjustment;
    config.spacing_x_120 = 0;
    config.spacing_y_124 = 2;
    config.outline_111 = 1;
    text_owner.configure(&config);
    g_title_resource_manager.release_title_resource_handle(slot->texture_000);
    slot->texture_000 = g_title_resource_manager.create_text_texture(
        slot->string_0b4.c_str(), &text_owner, 256, 64, 0, 0).value;
    slot->sprite_004.set_texture(slot->texture_000, 0, 0, 256, 32);
}

}
