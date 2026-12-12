#include "ResultMenu.hpp"
#include "assets/TextureManagerLifetime.hpp"

#include "input/InputManager.hpp"

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *buffer, const char *format, ...);
extern "C" const char *__cdecl character_key_to_name(int scenario_id);
extern "C" th123::CInputManager *g_active_menu_input;

namespace th123 {

void CMenuResult::refresh_selected_character()
{
    char path[260];

    g_title_resource_manager.release_texture(texture_004);
    if (selected_character_0c4 != 20) {
        wsprintfA(
            path,
            "data/stand/%s.bmp",
            character_key_to_name(selected_character_0c4));
        texture_004 = g_texture_manager.load_texture(path, 0, 0);
        if (texture_004 != 0) {
            character_sprite_008.set_texture(
                texture_004, 0, 0, 0x200, 0x1E0);
            character_sprite_008.set_color(0xFF808080);
        }
    }

    if (!initialized_1568[selected_character_0c4]) {
        initialized_1568[selected_character_0c4] = true;
        ResultList *list = &results_0c8[selected_character_0c4];
        list->set_character_id(selected_character_0c4);
        list->populate();
    }

    if (results_0c8[selected_character_0c4].entry_count() != 0) {
        int count = results_0c8[selected_character_0c4].entry_count();
        if (g_active_menu_input != 0)
            result_cursor_15b8.input_counter = &g_active_menu_input->hold.vertical;
        else
            result_cursor_15b8.input_counter = 0;
        result_cursor_15b8.selection = 0;
        result_cursor_15b8.window_start = 0;
        result_cursor_15b8.item_count = count;
        result_cursor_15b8.page_size = 16;
    }
}

} // namespace th123
