#include "battle/BattleManagerVirtuals.hpp"
#include "battle/EventSubobject130.hpp"

namespace th123 {
extern int g_current_weather_id;
extern int g_secondary_event_effect_id;
extern short g_info_mode_value_6fa88c;
extern unsigned g_frame_counter;
int selector_random_roll(int limit);
struct PairEmbeddedModeView {
    void select_pair_mode(int mode,int flag);
};
struct BattlePresentationView {
    void update_presentation();
};

void CBattleManager::update_event_effect_timer_472a70()
{
    if (phase_88 == 2) {
        if (g_current_weather_id != 21) {
            g_info_mode_value_6fa88c -= (g_frame_counter & 1);
            if (g_info_mode_value_6fa88c <= 0) {
                g_info_mode_value_6fa88c = 0;
                reinterpret_cast<PairEmbeddedModeView *>(&frame_counter_04)->select_pair_mode(21,1);
            }
        } else {
            ++g_info_mode_value_6fa88c;
            if (g_secondary_event_effect_id == 21 && g_info_mode_value_6fa88c >= 0) {
                reinterpret_cast<EventSubobject130 *>(&frame_counter_04)->trigger_secondary_event_effect(selector_random_roll(20));
            } else if (g_info_mode_value_6fa88c >= 999) {
                g_info_mode_value_6fa88c = 999;
                reinterpret_cast<PairEmbeddedModeView *>(&frame_counter_04)->select_pair_mode(g_secondary_event_effect_id,1);
                switch (g_current_weather_id) {
                case 8: g_info_mode_value_6fa88c = static_cast<short>(g_info_mode_value_6fa88c * 0.75); break;
                case 13: g_info_mode_value_6fa88c = static_cast<short>(g_info_mode_value_6fa88c * 0.75); break;
                case 5: g_info_mode_value_6fa88c = static_cast<short>(g_info_mode_value_6fa88c * 0.5); break;
                case 10: g_info_mode_value_6fa88c = static_cast<short>(g_info_mode_value_6fa88c * 0.5); break;
                case 12: g_info_mode_value_6fa88c = static_cast<short>(g_info_mode_value_6fa88c * 0.75); break;
                }
            }
        }
    }
    reinterpret_cast<BattlePresentationView *>(this)->update_presentation();
}
}
