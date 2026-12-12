#include "DesignBaseLifetime.hpp"
#include "Menu.hpp"
#include "MenuEnd.hpp"
#include "battle/GameMode.hpp"
#include "config/ScoreData.hpp"

namespace th123 {

struct ContinueOwnerView {
    unsigned char unknown_000[0xa4];
    unsigned char active_a4;
};

struct ContinueGameConfigView {
    unsigned char unknown_000[0x73];
    unsigned char replay_save_mode_73;
};

ContinueGameConfigView *get_game_config_for_continue();
void refresh_continue_network_state();
struct CNetworkBase;
CNetworkBase *get_network_session_for_menu_end();
extern unsigned char g_menu_end_flag;
extern int g_result_menu_counter;

class CMenuContinue : public Menu {
public:
    explicit CMenuContinue(void *owner);
    virtual ~CMenuContinue();
    virtual void unknown_menu_method();
    virtual bool update();
    virtual void render();

private:
    unsigned char state_04;
    CDesignBase design_08;
    void *owner_3c;
};

CMenuContinue::CMenuContinue(void *owner) : owner_3c(owner)
{
    design_08.load("data/menu/continue/continue.dat");
    ContinueOwnerView *owner_view = static_cast<ContinueOwnerView *>(owner);
    if (owner_view->active_a4 == 0) {
        if (get_game_config_for_continue()->replay_save_mode_73 == 0 ||
            get_game_config_for_continue()->replay_save_mode_73 == 1)
            refresh_continue_network_state();
        else if (get_game_config_for_continue()->replay_save_mode_73 != 2 &&
                 get_game_config_for_continue()->replay_save_mode_73 != 3) {
            state_04 = 0;
            return;
        }
    }
    state_04 = 10;
}

CMenuContinue::~CMenuContinue()
{
    design_08.virtual_cleanup();
}

CMenuEnd::CMenuEnd(void *owner) : owner_3c(owner)
{
    design_08.load("data/menu/result/result.dat");
    if (get_game_mode() == 7) {
        state_04 = 1;
        g_result_menu_counter = 0;
        get_score_data()->clear_record_keys();
    } else {
        state_04 = 0;
        initialize_runtime_4404f0();
    }
    hide_profile_message_43f8d0();
    if (get_network_session_for_menu_end() != 0)
        g_menu_end_flag = 1;
}

CMenuEnd::~CMenuEnd()
{
    g_menu_end_flag = 0;
    design_08.virtual_cleanup();
}

typedef char CMenuContinue_size_must_be_0x40[
    sizeof(CMenuContinue) == 0x40 ? 1 : -1];

} // namespace th123
