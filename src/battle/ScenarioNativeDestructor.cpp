#include "ScenarioNativeLifetime.hpp"

namespace th123 {
ScenarioPendingOwner::~ScenarioPendingOwner() {}
ScenarioNativeLifetime::~ScenarioNativeLifetime()
{
    script_36c.clear_commands();
    layers_4c8.release_all();
}
bool ScenarioNativeLifetime::load_page(const char *path)
{
    text_entries_33c.clear();
    reset_runtime();
    result_3a0.hide_and_reset();
    return script_36c.load(path, 0);
}
}
