#include "ScenarioNativeLifetime.hpp"
#include "NativeFighterSlotContext.hpp"
#include "assets/String28Operations.hpp"

extern template void std::list<th123::ScenarioRenderEntry9C>::clear();

namespace th123 {
void ScenarioNativeLifetime::configure(CInputManager *input)
{
    input_064=input;
    TextFontConfig128 *config=&config_1fc;
    window_color_338=0x80000000u;
    config->set_colors(255,255,255,200,200,200);
    font_068.configure(config);
    result_3a0.reset();
}

void ScenarioNativeLifetime::clear_runtime()
{
    text_entries_33c.clear();
    system_effects_004.release_all_tracked_objects();
}

void ScenarioNativeLifetime::reset_runtime()
{
    std::map<std::string,ScenarioTextEntryDC>::iterator it=text_entries_33c.begin();
    for (;it!=text_entries_33c.end();++it) {
        ScenarioTextEntryDC &entry=it->second;
        entry.value_0cc=30;
        entry.value_0c0=400;
        entry.value_0c4=0;
        entry.value_0c8=0;
        entry.flag_0d9=0;
        entry.flag_0d6=0;
        entry.flag_0d7=0;
        entry.flag_0d8=0;
    }
    state_840=0;
    state_841=0;
    state_843=0;
    state_842=0;
    state_844=0;
    state_845=0;
    layers_4c8.clear_entries();
    layers_4c8.field_314=0;
    field_848=0;
    string_7e8.assign("",0u);
    string_804.assign("",0u);
    string_820.assign("",0u);
    window_x_328=8.0f;
    window_y_32c=392.0f;
    window_width_330=624;
    window_state_334=0;
    field_84c=0;
    field_850=0;
    field_854=20;
    render_entries_348.clear();
    render_entries_354.clear();
    render_entries_360.clear();
    system_effects_004.release_all_tracked_objects();
    reinterpret_cast<NativeFighterSlotContext *>(g_fighter_phase_context)->release_slot(3);
}
}
