#pragma once

#include "GuideOverlay.hpp"
#include "FileList.hpp"
#include "Menu.hpp"
#include "MenuCursor.hpp"
#include "SelectScenario.hpp"
#include "Title.hpp"
#include "UiPrimitives.hpp"

namespace th123 {

// The native list extends the file-list base with a character id and four
// parallel result containers. Its allocator/iterator layout is VC8's STL.
class ResultList : public CFileList {
public:
    ResultList();
    virtual void populate();

    void set_character_id(int character_id) { character_id_b4 = character_id; }

private:
    friend class CMenuResult;
    int character_id_b4;
    std::deque<std::string> indices_b8;
    std::deque<int> labels_cc;
    std::deque<int> values_e0;
    std::deque<short> metadata_f4;
};

class CMenuResult : public Menu {
public:
    CMenuResult();
    virtual ~CMenuResult();
    virtual bool update();
    virtual void render();

private:
    void refresh_selected_character();
    bool update_active();

    DesignTextureHandle texture_004;
    CSprite character_sprite_008;
    SelectIntVector16 available_characters_09c;
    int character_count_0ac;
    MenuCursorState character_cursor_0b0;
    int selected_character_0c4;
    ResultList results_0c8[20];
    bool initialized_1568[20];
    TitleDesignResource design_157c;
    UiDesignObject *selection_15b0;
    int reserved_15b4;
    MenuCursorState result_cursor_15b8;
    GuideOverlay guide_15cc;
};

typedef char ResultList_size_must_be_0x108[
    sizeof(ResultList) == 0x108 ? 1 : -1];
typedef char CMenuResult_size_must_be_0x1674[
    sizeof(CMenuResult) == 0x1674 ? 1 : -1];

} // namespace th123
