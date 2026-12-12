#pragma once

#include <deque>
#include <map>
#include "DesignBaseLifetime.hpp"
#include "ProfileDeckResourceLifetime.hpp"

#include "Menu.hpp"
#include "MenuCursor.hpp"
#include "GuideOverlay.hpp"
#include "Title.hpp"
#include "Tile.hpp"
#include "../battle/EffectSprite.hpp"
#include "../battle/SpellData.hpp"

namespace th123 {

typedef std::map<short, signed char> ProfileDeckCountMap;
typedef std::deque<short> ProfileDeckKeyDeque;
typedef std::map<int,SpellRecordView> ProfileDeckSpellMap;
typedef std::deque<ProfileDeckSpellMap::iterator> ProfileDeckIteratorDeque;

// Legacy resource-operation view; the native editor owns the actual
// ProfileDeckResourceGroupNative20 at +0x440.
struct ProfileDeckResourceGroup20 {
    DwordDeque4 handles_00;
    SpellTree tree_14;

    ~ProfileDeckResourceGroup20();
    void clear_resources();
};

// CProfileDeckEdit::~CProfileDeckEdit creates one one-byte local receiver and
// uses the same address for the two calls below. The callees do not require
// payload fields from this receiver.
struct ProfileDeckRefreshFacade {
    void clear_common_resources();
    unsigned char reload_common_resources(
        unsigned char red, unsigned char green, unsigned char blue);
};

class CProfileDeckEdit : public Menu {
public:
    CProfileDeckEdit(PlayerSlotRecord *player,int character,CSprite *stand);
    virtual ~CProfileDeckEdit();
    virtual bool update();
    virtual void render();

    void import_deck_counts(const ProfileDeckKeyDeque &source, ProfileDeckCountMap *destination);
    void export_deck_counts(ProfileDeckKeyDeque *destination, ProfileDeckCountMap *counts);
    void select_deck(int index);
    int count_cards(ProfileDeckCountMap *counts);
    void select_filter(signed char category);
    void show_record(SpellRecordView *record);
    void refresh_selected_record();
    int available_count_for_index_448df0(int index);

private:
    PlayerSlotRecord *player_04;
    int character_08;
    CSprite *stand_0c;
    CDesignBase design_10;
    UiDesignObject *objects_44[20];
    DesignTextureHandle texture_94;
    CSprite sprite_98;
    unsigned field_12c;
    CSprite sprite_130;
    CSprite sprite_1c4;
    DesignTextureHandle texture_258;
    CTile tile_25c;
    DesignTextureHandle texture_300;
    CSprite sprite_304;
    DesignTextureHandle mood_texture_398;
    CTile mood_tile_39c;
    ProfileDeckResourceGroupNative20 resources_440;
    ProfileDeckSpellMap *local_tree_460;
    ProfileDeckSpellMap *common_tree_464;
    ProfileDeckCountMap *active_counts_468;
    ProfileDeckCountMap counts_46c[4];
    ProfileDeckIteratorDeque filtered_49c;
    signed char color_4b0, total_4b1;
    MenuCursorState cursor_4b4;
    MenuCursorState cursor_4c8;
    MenuCursorState cursor_4dc;
    unsigned char flags_4f0[5];
    GuideOverlay guides_4f8[5];
};

typedef char CSprite_size_must_be_0x94[
    sizeof(CSprite) == 0x94 ? 1 : -1];
typedef char CTile_size_must_be_0xa4[
    sizeof(CTile) == 0xA4 ? 1 : -1];
typedef char ProfileDeckResourceGroup20_size_must_be_0x20[
    sizeof(ProfileDeckResourceGroup20) == 0x20 ? 1 : -1];
typedef char CProfileDeckEdit_size_must_be_0x840[
    sizeof(CProfileDeckEdit) == 0x840 ? 1 : -1];

} // namespace th123
