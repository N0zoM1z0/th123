#include "config/ScoreMusicLookup.hpp"
#include "ui/MenuMusic.hpp"

#include "ui/ProfileMenu.hpp"
#include "config/ScoreData.hpp"
#include "input/InputManager.hpp"

#include <set>
extern template std::string &std::deque<std::string>::operator[](std::deque<std::string>::size_type);

extern "C" void __cdecl dispatch_indexed_event(unsigned index);
extern "C" bool __cdecl is_menu_initial_press(
    int primary, int modifier_a, int modifier_b, int modifier_c);
extern "C" void __cdecl play_bgm(const char *path);
extern "C" th123::CInputManager *g_active_menu_input;

namespace th123 {

void __cdecl install_menu_object(void *object);
void render_menu_cursor(float x, float y, float width);


CMenuMusic::CMenuMusic()
{
    design_0e0.load("data/menu/musicroom/musicroom.dat");
    design_0e0.bind_object_alt(&row_anchor_114, 100);
    row_anchor_114->enabled = true;
    guide_14c.load(21);
    guide_14c.visible = true;
    music_list_004.populate();

    track_count_144 = music_list_004.item_count();
    int rows = (track_count_144 + 1) / 2;
    column_rows_148 = rows;
    if (track_count_144 != 0) {
        CInputManager *input = g_active_menu_input;
        if (input != 0)
            cursors_11c[0].input_counter = &input->hold.horizontal;
        else
            cursors_11c[0].input_counter = 0;
        cursors_11c[0].selection = 0;
        cursors_11c[0].window_start = 0;
        cursors_11c[0].item_count = 2;
        cursors_11c[0].page_size = 2;

        if (input != 0)
            cursors_11c[1].input_counter = &input->hold.vertical;
        else
            cursors_11c[1].input_counter = 0;
        cursors_11c[1].selection = 0;
        cursors_11c[1].window_start = 0;
        cursors_11c[1].item_count = rows;
        cursors_11c[1].page_size = 16;
    }
}

CMenuMusic::~CMenuMusic()
{
    music_list_004.shutdown();
    design_0e0.virtual_cleanup();
}

bool CMenuMusic::update_primary()
{
    HoldCounters *input = &g_active_menu_input->hold;
    MenuCursorState *cursor = cursors_11c;
    unsigned char row_change =
        static_cast<unsigned char>(cursor[1].update());
    row_change += row_change;
    const int zero = 0;
    if (cursor[0].update() | row_change) {
        if ((track_count_144 & 1) && cursors_11c[1].selection == column_rows_148 - 1)
            cursors_11c[0].selection = zero;
        dispatch_indexed_event(0x27);
    }

    if (input->buttons[0] == 1) {
        unsigned index = static_cast<unsigned>(
            cursors_11c[1].selection + column_rows_148 * cursors_11c[0].selection);
        const std::string &path = music_list_004.paths_b4[index];
        if (reinterpret_cast<ScoreMusicLookupView *>(get_score_data())
                ->contains_bgm_path(path.c_str()))
            play_bgm(music_list_004.paths_b4[index].c_str());
    } else if (input->buttons[2] == 1) {
        dispatch_indexed_event(0x28);
        install_menu_object(new CProfileMenu());
    } else if (input->buttons[1] == 1 ||
               is_menu_initial_press(1, zero, zero, zero)) {
        dispatch_indexed_event(0x29);
        play_bgm("data/bgm/op2.ogg");
        return false;
    }
    return true;
}

bool CMenuMusic::update()
{
    guide_14c.update();
    if (music_list_004.item_count() == 0)
        return false;
    return update_primary();
}

// Complete native scrolling logic; two operand-order bytes still differ.
// The renderer is deliberately not entered in the exact-match ledger.
void CMenuMusic::render()
{
    if (music_list_004.item_count() == 0)
        return;

    const float left_x = static_cast<float>(
        static_cast<double>(row_anchor_114->x) + 4.0);
    const float top_y = row_anchor_114->y;
    const float cursor_x = static_cast<float>(
        static_cast<double>(cursors_11c[0].selection) * 256.0 +
        static_cast<double>(row_anchor_114->x));
    const float cursor_y = static_cast<float>(
        static_cast<double>(cursors_11c[1].selection - cursors_11c[1].window_start) * 16.0 +
        static_cast<double>(row_anchor_114->y));
    render_menu_cursor(cursor_x, cursor_y, 256.0f);

    int rows = column_rows_148 < 16 ? column_rows_148 : 16;
    for (int row = 0; row < rows; ++row) {
        const float right_x = static_cast<float>(static_cast<double>(left_x) + 256.0);
        const float y = static_cast<float>(
            static_cast<float>(row) * 16.0 +
            static_cast<double>(top_y));
        music_list_004.render_item(left_x, y, row + cursors_11c[1].window_start);
        music_list_004.render_item(right_x, y, column_rows_148 + cursors_11c[1].window_start + row);
    }

    design_0e0.render();
    guide_14c.render();
}

} // namespace th123
