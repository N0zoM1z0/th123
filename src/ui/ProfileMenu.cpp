#include "ui/ProfileMenu.hpp"

#include "input/InputManager.hpp"

extern "C" unsigned char profile_editor_records[];
extern "C" th123::CInputManager *g_active_menu_input;
extern "C" void __cdecl reset_profile_menu_data();
extern "C" void __stdcall render_menu_list(bool alternate);

namespace th123 {
void render_menu_cursor(float,float,float);

CProfileMenu::CProfileMenu()
{
    editor_860.initialize(profile_editor_records, 0x18);
    design_7f8.load("data/profile/profile.dat");

    if (g_active_menu_input != 0)
        cursor_84c.input_counter = &g_active_menu_input->hold.vertical;
    else
        cursor_84c.input_counter = 0;
    cursor_84c.selection = 0;
    cursor_84c.window_start = 0;
    cursor_84c.item_count = 7;
    cursor_84c.page_size = 0;

    design_7f8.bind_object_alt(&label_82c, 20);
    int index = 0;
    do {
        design_7f8.bind_object_alt(&items_830[index], index + 100);
        items_830[index]->enabled = true;
        ++index;
    } while (index < 7);

    initialize_profile_menu();
    guides_a54[0].load(8);
    guides_a54[1].load(9);
    guides_a54[2].load(10);
    guides_a54[3].load(2);
    guides_a54[4].load(11);
    state_7f0 = 0;
}

CProfileMenu::~CProfileMenu()
{
    design_7f8.virtual_cleanup();
    editor_860.shutdown();
    reinterpret_cast<ProfileMenuBaseData &>(base_data_004).cleanup();
    reset_profile_menu_data();
}

void CProfileMenu::render()
{
    if (state_7f0 == 0 || state_7f0 == 1) {
        render_menu_list(false);
        UiDesignObject *item = items_830[cursor_84c.selection];
        render_menu_cursor(item->x, item->y + 5.0f, 256.0f);
    } else {
        render_menu_list(true);
    }

    design_7f8.render();
    editor_860.render(label_82c->x + 116.0f, label_82c->y + 25.0f);

    GuideOverlay *guide = guides_a54;
    int count = 5;
    do {
        guide->render();
        ++guide;
        --count;
    } while (count != 0);

    render_profile_menu_footer();
}

} // namespace th123
