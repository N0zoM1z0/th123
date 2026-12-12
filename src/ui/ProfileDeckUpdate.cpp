#include "ProfileDeckEdit.hpp"
#include "ui/PlayerSlotDeckAccess.hpp"
#include "ui/ProfileMenu.hpp"
#include "input/InputManager.hpp"

extern "C" CInputManager *g_active_menu_input;
namespace th123 {
void __cdecl dispatch_indexed_event(unsigned index);
bool __cdecl is_menu_initial_press(unsigned char key, bool modifier0, bool modifier1, bool modifier2);
// These legacy dialog entry points receive ECX but do not read the receiver.
// Keep their observed member-call ABI.
struct DeckDialogView {
    int update_confirmation();
    int update_message();
};

#define SPELL_KEY static_cast<short>(static_cast<unsigned short>(filtered_49c[cursor_4b4.selection]->first))
#define MENU_VIEW reinterpret_cast<DeckDialogView *>(this)
#define EXIT_MESSAGE "\x8d\x5c\x92\x7a\x82\xf0\x8f\x49\x97\xb9\x82\xb5\x82\xdc\x82\xb7\x81\x42\x95\xd2\x8f\x57\x93\xe0\x97\x65\x82\xf0\x83\x5a\x81\x5b\x83\x75\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48"

bool CProfileDeckEdit::update()
{
    int repeat_interval=6;
    for(int i=0;i<5;++i) {
        guides_4f8[i].update();
        guides_4f8[i].visible=false;
    }
    if(flags_4f0[1]) {
        guides_4f8[3].visible=true;
        if(MENU_VIEW->update_confirmation())
            flags_4f0[1]=0;
        return true;
    }
    if(flags_4f0[2]) {
        guides_4f8[2].visible=true;
        switch(MENU_VIEW->update_message()) {
        case 3:
            for(int i=0;i<4;++i) {
                if(count_cards(&counts_46c[i])!=20) {
                    show_profile_result("\x83\x66\x83\x62\x83\x4c\x82\xaa\x32\x30\x96\x87\x82\xc5\x82\xcd\x82\xa0\x82\xe8\x82\xdc\x82\xb9\x82\xf1");
                    flags_4f0[1]=1;
                    flags_4f0[2]=0;
                    return true;
                }
            }
            for(int i=0;i<4;++i)
                export_deck_counts(reinterpret_cast<PlayerSlotDeckAccess *>(player_04)->get_deck(0,character_08,static_cast<signed char>(i)),&counts_46c[i]);
            reinterpret_cast<ProfileMenuBaseData *>(player_04)->save_to_profile(0);
            return false;
        case 2:
            flags_4f0[2]=0;
            return true;
        case 4:
            return false;
        default:
            return true;
        }
    }
    if(flags_4f0[4]) {
        guides_4f8[4].visible=true;
        int vertical=g_active_menu_input->hold.vertical;
        if(vertical==-1 || (vertical%repeat_interval==0 && vertical<-30)) {
            if(cursor_4b4.selection==0) {
                cursor_4b4.update();
                refresh_selected_record();
            }
            flags_4f0[4]=0;
            dispatch_indexed_event(39);
        } else if(vertical==1 || (vertical%repeat_interval==0 && vertical>30)) {
            if(cursor_4b4.selection!=0) {
                cursor_4b4.update();
                refresh_selected_record();
            }
            flags_4f0[4]=0;
            dispatch_indexed_event(39);
        } else if(g_active_menu_input->hold.buttons[1]==1 || is_menu_initial_press(1,false,false,false)) {
            dispatch_indexed_event(41);
            show_profile_message(EXIT_MESSAGE,false);
            flags_4f0[2]=1;
        } else if(cursor_4dc.update()) {
            select_deck(cursor_4dc.selection);
            dispatch_indexed_event(39);
        }
        return true;
    }

    ProfileDeckCountMap::iterator count;
    const short key=SPELL_KEY;
    count=active_counts_468->find(key);
    if(g_active_menu_input->hold.buttons[0]==1) {
        if(available_count_for_index_448df0(cursor_4b4.selection)) {
            dispatch_indexed_event(40);
            flags_4f0[3]=!flags_4f0[3];
        } else if(count!=active_counts_468->end() && count->second) {
            dispatch_indexed_event(40);
            flags_4f0[3]=!flags_4f0[3];
        }
    } else if(g_active_menu_input->hold.buttons[1]==1 || is_menu_initial_press(1,false,false,false)) {
        dispatch_indexed_event(41);
        if(flags_4f0[3])
            flags_4f0[3]=0;
        else {
            show_profile_message(EXIT_MESSAGE,false);
            flags_4f0[2]=1;
        }
    }
    if(flags_4f0[3]) {
        guides_4f8[1].visible=true;
        if(g_active_menu_input->hold.horizontal==1 || g_active_menu_input->hold.vertical==-1) {
            dispatch_indexed_event(39);
            if(count==active_counts_468->end()) {
                active_counts_468->insert(std::make_pair(SPELL_KEY,static_cast<signed char>(0)));
                count=active_counts_468->find(SPELL_KEY);
            }
            if(count->second<available_count_for_index_448df0(cursor_4b4.selection) && count->second<4) {
                ++count->second;
                ++total_4b1;
            }
        } else if(g_active_menu_input->hold.horizontal==-1 || g_active_menu_input->hold.vertical==1) {
            dispatch_indexed_event(39);
            if(count!=active_counts_468->end() && count->second>0) {
                --count->second;
                --total_4b1;
            }
        }
        return true;
    }
    if(is_menu_initial_press(0x3b,false,false,false)) {
        for(ProfileDeckCountMap::iterator it=active_counts_468->begin();it!=active_counts_468->end();++it)
            it->second=0;
        total_4b1=0;
        dispatch_indexed_event(41);
    }
    guides_4f8[0].visible=true;
    if(cursor_4b4.selection==0 && g_active_menu_input->hold.vertical<0) {
        int vertical=g_active_menu_input->hold.vertical;
        if(vertical==-1 || (vertical%repeat_interval==0 && vertical<-30)) {
            dispatch_indexed_event(39);
            flags_4f0[4]=1;
        }
    } else if(cursor_4b4.selection==static_cast<int>(filtered_49c.size())-1 && g_active_menu_input->hold.vertical>0) {
        int vertical=g_active_menu_input->hold.vertical;
        if(vertical==1 || (vertical%repeat_interval==0 && vertical>30)) {
            dispatch_indexed_event(39);
            flags_4f0[4]=1;
        }
    } else {
        if(cursor_4b4.update()) {
            refresh_selected_record();
            dispatch_indexed_event(39);
        }
        if(cursor_4c8.update()) {
            select_filter(static_cast<signed char>(cursor_4c8.selection));
            dispatch_indexed_event(39);
        }
    }
    return true;
}
#undef SPELL_KEY
#undef MENU_VIEW
#undef EXIT_MESSAGE
}
