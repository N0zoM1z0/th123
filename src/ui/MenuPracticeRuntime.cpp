#include "MenuPractice.hpp"

#include "../input/InputManager.hpp"

extern "C" th123::CInputManager *g_active_menu_input;

namespace th123 {

static inline void bind_practice_horizontal_cursor(
    MenuCursorState *cursor, CInputManager *input, int count)
{
    if (input)
        cursor->input_counter = &input->hold.horizontal;
    else
        cursor->input_counter = 0;
    cursor->selection = 0;
    cursor->window_start = 0;
    cursor->item_count = count;
    cursor->page_size = 0;
}

void CMenuPractice::configure_subcursor(int category)
{
    switch (category) {
    default:
        if (groups_1bc[category].size()) {
            cursors_25c[1].bind_horizontal(g_active_menu_input,
                static_cast<int>(groups_1bc[category].size()), 0);
            cursors_25c[1].selection = settings_004->category_value_028[category];
        } else {
            cursors_25c[1].bind_horizontal(g_active_menu_input, 1, 0);
        }
        return;
    case 4:
        bind_practice_horizontal_cursor(&cursors_25c[1], g_active_menu_input, 17);
        cursors_25c[1].selection = settings_004->category_value_028[4];
        return;
    case 1:
        bind_practice_horizontal_cursor(&cursors_25c[1], g_active_menu_input, 20);
        cursors_25c[1].selection = settings_004->category_value_028[1];
        return;
    }
}

CMenuPractice::~CMenuPractice()
{
    g_title_resource_manager.release_title_resource_handle(texture_0b4);
    design_160.virtual_cleanup();
}

} // namespace th123
