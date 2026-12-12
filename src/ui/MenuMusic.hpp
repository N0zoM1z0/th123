#pragma once

#include "FileList.hpp"
#include "GuideOverlay.hpp"
#include "Menu.hpp"
#include "MenuCursor.hpp"
#include "DesignBaseLifetime.hpp"

#include <deque>
#include <string>

namespace th123 {

class MusicList : public CFileList {
public:
    MusicList();
    virtual void populate();

private:
    friend class CMenuMusic;
    std::deque<std::string> paths_b4;
    std::deque<std::string> titles_c8;
};

class CMenuMusic : public Menu {
public:
    CMenuMusic();
    virtual ~CMenuMusic();
    virtual bool update();
    virtual void render();

private:
    bool update_primary();

    MusicList music_list_004;
    CDesignBase design_0e0;
    UiDesignObject *row_anchor_114;
    unsigned int reserved_118;
    MenuCursorState cursors_11c[2];
    int track_count_144;
    int column_rows_148;
    GuideOverlay guide_14c;
};

typedef char MusicList_size_must_be_0xdc[
    sizeof(MusicList) == 0xdc ? 1 : -1];
typedef char CMenuMusic_size_must_be_0x1f4[
    sizeof(CMenuMusic) == 0x1f4 ? 1 : -1];

} // namespace th123
