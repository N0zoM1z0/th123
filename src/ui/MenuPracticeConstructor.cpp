#include "ui/MenuPractice.hpp"
#include "input/InputManager.hpp"
#include "assets/TextureManagerLifetime.hpp"

namespace th123 {
static inline void find_practice_object(CDesignBase &design, UiDesignObject **object, int object_id)
{
    std::map<unsigned int, UiDesignObject *>::iterator it =
        design.object_tree_20.find(object_id);
    if (it == design.object_tree_20.end())
        *object = 0;
    else
        *object = it->second;
}

extern "C" CInputManager *g_active_menu_input;
extern PracticeBattleSettingsView *g_practice_settings;
static inline void bind_cursor(MenuCursorState &cursor, CInputManager *input, bool vertical, int count)
{
    if (input)
        cursor.input_counter = vertical ? &input->hold.vertical : &input->hold.horizontal;
    else
        cursor.input_counter = 0;
    cursor.selection = 0;
    cursor.window_start = 0;
    cursor.item_count = count;
    cursor.page_size = 0;
}

CMenuPractice::CMenuPractice(PracticeOwnerView *owner) : texture_0b4(0)
{
    owner_284 = owner;
    settings_004 = g_practice_settings;
    bind_cursor(cursors_25c[0],g_active_menu_input,true,10);
    design_160.load("data/menu/practice/practice.dat");
    int counts[10] = {0, 1, 7, 4, 2, 5, 2, 4, 0, 0};
    for (int category = 0; category < 10; ++category) {
        design_160.bind_object_alt(&category_items_194[category], category * 100 + 1000);
        category_items_194[category]->enabled = true;
        for (int i = 0; i < counts[category]; ++i) {
            UiDesignObject *object;
            find_practice_object(design_160,&object,i + category * 100);
            groups_1bc[category].push_back(object);
            groups_1bc[category][i]->enabled = true;
        }
    }
    unsigned width, height;
    texture_0b4 = g_texture_manager.load_texture("data/menu/practice/Weather_list.bmp",&width,&height);
    weather_tile_0b8.set_texture(texture_0b4, 0, 0, width, 24);
    guide_008.load(7);
    guide_008.visible = true;
    field_0b0 = 0;
    if (groups_1bc[0].size()) {
        bind_cursor(cursors_25c[1],g_active_menu_input,false,groups_1bc[0].size());
        cursors_25c[1].selection = settings_004->category_value_028[0];
    } else {
        bind_cursor(cursors_25c[1],g_active_menu_input,false,1);
    }
    g_scene_mode = 22;
}
}
