#include "ui/CNumberRuntime.hpp"
#include "input/InputSelection.hpp"

namespace th123 {

struct BattleNetworkDiagnosticsView {
    virtual void slot_00();
    virtual void slot_04();
    virtual void slot_08();
    virtual void slot_0c();
    virtual void slot_10();
    virtual void slot_14();
    virtual void slot_18();
    virtual void slot_1c();
    virtual void slot_20();
    virtual void slot_24();
    virtual void slot_28();
    virtual void slot_2c();
    virtual void slot_30();
    virtual void slot_34();
    virtual signed char diagnostic_value_38();
};

extern unsigned char g_battle_diagnostics_enabled;
extern int g_battle_diagnostics_value;
extern CNumber g_battle_diagnostics_number;
extern CNetworkBase *g_network_session;

void __cdecl render_battle_debug_overlay()
{
    if (g_battle_diagnostics_enabled) {
        g_battle_diagnostics_number.render(g_battle_diagnostics_value, 640.0f, 466.0f, 0, 0);
        if (g_network_session) {
            g_battle_diagnostics_number.render(
                reinterpret_cast<BattleNetworkDiagnosticsView *>(g_network_session)->diagnostic_value_38(),
                10.0f, 466.0f, 0, 0);
        }
    }
}

} // namespace th123
