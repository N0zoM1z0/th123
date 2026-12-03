#include "InputCluster.hpp"
#include "InputSelection.hpp"
#include "config/GameConfig.hpp"
#include "ui/ProfileMenuBaseDataLifetime.hpp"

namespace th123 {

extern GameConfig g_game_config;
extern ProfileMenuBaseDataLifetime g_player_slot_profiles[2];
extern PlayerInput *g_selected_inputs[2];
extern signed char g_selected_input_sources[2];
extern CInputManagerCluster g_combined_menu_input;
extern PlayerInput g_player2_input;
extern unsigned g_session_setup_option;
extern CNetworkBase *g_network_session;

GameConfig *get_game_config()
{
    return &g_game_config;
}

PlayerSlotRecord *get_player_slot_record(unsigned slot)
{
    return reinterpret_cast<PlayerSlotRecord *>(&g_player_slot_profiles[slot]);
}

void invalidate_selected_input(unsigned slot)
{
    g_selected_inputs[slot] = 0;
    g_selected_input_sources[slot] = -2;
}

PlayerInput *get_selected_input(unsigned slot)
{
    return g_selected_inputs[slot];
}

MenuInput *get_combined_menu_input()
{
    return reinterpret_cast<MenuInput *>(&g_combined_menu_input);
}

signed char *get_combined_menu_input_counters()
{
    return reinterpret_cast<signed char *>(&g_combined_menu_input.hold);
}

signed char get_selected_input_source(unsigned slot)
{
    return g_selected_input_sources[slot];
}

signed char get_active_input_source_43b050()
{
    return g_combined_menu_input.get_active_source();
}

PlayerInput *get_player2_input()
{
    return &g_player2_input;
}

unsigned get_session_setup_option()
{
    return g_session_setup_option;
}

void set_session_setup_option(unsigned value)
{
    g_session_setup_option = value;
}

CNetworkBase *get_network_session()
{
    return g_network_session;
}

} // namespace th123
