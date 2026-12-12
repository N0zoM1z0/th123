#include "battle/EventEffectStateData.hpp"
#include "assets/CsvReader.hpp"
#include "assets/TextureManagerLifetime.hpp"
#include <windows.h>

extern template void std::vector<unsigned>::_Assign_n(std::vector<unsigned>::size_type, const unsigned &);
extern template void std::vector<CEffectSprite>::_Assign_n(std::vector<CEffectSprite>::size_type, const CEffectSprite &);

namespace th123 {
extern int g_event_runtime_state;
extern int g_event_runtime_zero;

void EventEffectStateData::initialize_effect_runtime()
{
    emitter_48.load_effect_resource_and_preallocate("data/weather/effect/effect.pat", 0);
    resources_08.assign(22, 0);
    sprites_18.assign(22, CEffectSprite());
    for (int i = 0; i < 22; ++i) {
        char path[260];
        wsprintfA(path, "data/weather/%02d.bmp", i);
        unsigned width, height;
        resources_08[i] = g_texture_manager.load_texture(path, &width, &height).value;
        sprites_18[i].set_texture_options(resources_08[i], 0, 0, width, height, width >> 1, height);
    }
    CsvReader reader;
    reader.load("data/csv/background/sky.csv");
    for (;;) {
        signed char key = static_cast<signed char>(reader.next_int());
        std::vector<unsigned char> row;
        row.assign(22, 0);
        for (int i = 0; i <= 21; ++i)
            row[i] = static_cast<unsigned char>(reader.next_int());
        stage_rows_3c.insert(std::pair<signed char, std::vector<unsigned char> >(key, row));
        if (!reader.advance_row())
            break;
    }
    emitter_48.release_all_tracked_objects();
    current_stage_04 = -2;
    current_event_id_00 = 21;
    g_event_runtime_state = 21;
    g_event_runtime_zero = 0;
    runtime_scale_dc = 1.0f;
    background_entries_28.clear();
    publish_stage_state_469d50(g_battle_transition_mode);
    runtime_x_e0 = 0.0f;
    runtime_y_e4 = 0.0f;
    runtime_z_e8 = 0.0f;
}
}
