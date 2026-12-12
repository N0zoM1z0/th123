#include "EventSubobject130.hpp"
#include "InfoEffectEmitter.hpp"

namespace th123 {

extern int g_current_weather_id;
extern int g_secondary_event_effect_id;
int __cdecl lookup_event_effect_record(int event_id);
int __cdecl selector_random_roll(int limit);
void __cdecl dispatch_indexed_event(unsigned index);

struct PairEmbeddedModeView {
    void select_pair_mode(int mode, int flag);
};

void PairEmbeddedModeView::select_pair_mode(int mode, int flag)
{
    if (static_cast<unsigned char>(flag))
        reinterpret_cast<EventSubobject130 *>(this)->trigger_global_effect(mode);
    if (mode != 21) {
        dispatch_indexed_event(0x35);
        g_info_effect_emitter->emit_effect(
            lookup_event_effect_record(mode) + 2,
            320.0f, 32.0f, 1, 1);
    }
    g_secondary_event_effect_id = mode;
    g_current_weather_id = mode;
    if (mode == 19)
        g_current_weather_id = selector_random_roll(19);
}

} // namespace th123
