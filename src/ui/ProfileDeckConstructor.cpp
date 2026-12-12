#include "ui/ProfileDeckEdit.hpp"
#include "ui/PlayerSlotDeckAccess.hpp"
#include "ui/DesignObjects.hpp"
#include "assets/TextFontOwner.hpp"
#include "assets/TextureManagerLifetime.hpp"
#include "assets/String28Operations.hpp"
#include "input/InputManager.hpp"
#include <string>
#include <string.h>

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *,const char *,...);
extern "C" CInputManager *g_active_menu_input;

namespace th123 {
static inline void bind_cursor(MenuCursorState &cursor,CInputManager *input,int count)
{
    if(input)cursor.input_counter=&input->hold.horizontal;
    else cursor.input_counter=0;
    cursor.selection=0;
    cursor.window_start=0;
    cursor.item_count=count;
    cursor.page_size=0;
}

const char *__cdecl character_key_to_name(int);
extern TextFontOwner194 g_profile_deck_font;
static inline void lookup_deck_object(CDesignBase &design,UiDesignObject **object,int id)
{
    std::map<unsigned,UiDesignObject *>::iterator it=design.object_tree_20.find(id);
    if(it==design.object_tree_20.end()) *object=0;
    else *object=it->second;
}


CProfileDeckEdit::CProfileDeckEdit(
    PlayerSlotRecord *player, int character, CSprite *stand)
    : texture_94(0), field_12c(0), texture_258(0), texture_300(0), mood_texture_398(0)
{
    player_04 = player;
    character_08 = character;
    stand_0c = stand;

    char path[260];
    wsprintfA(path, "data/profile/deck2/name/%s.bmp", character_key_to_name(character));
    unsigned width, height;
    texture_300 = g_texture_manager.load_texture(path, &width, &height);
    sprite_304.set_texture(texture_300, 0, 0, width, height);

    mood_texture_398=g_texture_manager.load_texture("data/scene/select/character/kidoairaku.bmp",&width,&height);
    mood_tile_39c.set_texture(mood_texture_398,0,0,32,32);

    TextFontConfig128 config;
    strcpy_s(config.face_000, 256, "\x82l\x82r \x83S\x83V\x83" "b\x83N");
    config.height_108 = 14;
    config.weight_10c = 300;
    config.colors_100[0] = 255;
    config.colors_100[2] = 255;
    config.colors_100[4] = 255;
    config.colors_100[1] = 128;
    config.colors_100[3] = 128;
    config.colors_100[5] = 255;
    config.spacing_x_120 = 0;
    config.spacing_y_124 = 2;
    config.outline_111 = 1;
    config.wrap_112 = 1;
    g_profile_deck_font.configure(&config);

    std::string digits;
    char text[1024];
    for (int i = 0; i < 10; ++i) {
        wsprintfA(text, "%d  <color FF8080>%d</color>  /%d <color FF8080>/%d</color><br>", i, i, i, i);
        digits.append(text, strlen(text));
    }
    digits.append("<color 808080>\x81H\x81H\x81H\x81H\x81H\x81H\x81H\x81H</color>",38);
    texture_258 = g_title_resource_manager.create_text_texture(
        digits.c_str(), &g_profile_deck_font, 256, 256, 0, 0).value;
    tile_25c.set_texture(texture_258, 0, 0, 21, 16);

    design_10.load("data/profile/deck2/deck2.dat");
    design_10.bind_object_alt(&objects_44[0], 100);
    design_10.bind_object_alt(&objects_44[1], 106);
    design_10.bind_object_alt(&objects_44[2], 121);
    design_10.bind_object_alt(&objects_44[3], 141);
    for (int i = 1; i < 4; ++i)
        objects_44[i]->enabled = true;
    lookup_deck_object(design_10,&objects_44[5],124);
    lookup_deck_object(design_10,&objects_44[6],123);
    for (int i = 0; i < 5; ++i)
        design_10.bind_object_alt(&objects_44[12+i], 200+i);
    for (int i = 0; i < 5; ++i)
        design_10.bind_object_alt(&objects_44[7+i], 101+i);
    lookup_deck_object(design_10,&objects_44[17],130);
    reinterpret_cast<CDesignNumber *>(objects_44[17])->number_18.bind_value(&color_4b0);
    objects_44[17]->enabled = true;
    lookup_deck_object(design_10,&objects_44[18],1002);
    objects_44[18]->enabled = true;
    reinterpret_cast<CDesignNumber *>(objects_44[18])->number_18.bind_value(&total_4b1);
    lookup_deck_object(design_10,&objects_44[19],1001);
    reinterpret_cast<CDesignNumber *>(objects_44[19])->number_18.bind_value(&total_4b1);

    ProfileDeckRefreshFacade refresh;
    refresh.clear_common_resources();
    refresh.reload_common_resources(96, 96, 255);
    reinterpret_cast<SpellDataOwner *>(&resources_440)->load_spell_csv_via_32e20(character_08,0,1);
    local_tree_460 = &resources_440.tree_14;
    common_tree_464 = reinterpret_cast<ProfileDeckSpellMap *>(&g_common_spell_tree);
    flags_4f0[1]=0;
    flags_4f0[2]=0;
    flags_4f0[3]=0;
    flags_4f0[4]=0;
    flags_4f0[0]=0;
    for(int i=0;i<4;++i)
        import_deck_counts(*reinterpret_cast<PlayerSlotDeckAccess *>(player_04)->get_deck(0,character_08,static_cast<signed char>(i)),&counts_46c[i]);
    guides_4f8[0].load(13);
    guides_4f8[1].load(14);
    guides_4f8[2].load(2);
    guides_4f8[3].load(10);
    guides_4f8[4].load(23);
    bind_cursor(cursor_4c8,g_active_menu_input,5);
    bind_cursor(cursor_4dc,g_active_menu_input,4);
    active_counts_468=&counts_46c[0];
    total_4b1=count_cards(active_counts_468);
    select_filter(0);
}
}
