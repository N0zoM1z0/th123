#include "battle/ScriptCommandRegistry.hpp"

// Keep the checked increment out of line. LTCG sees its actual map callers.
template void CScript::CommandMap::const_iterator::_Inc();
