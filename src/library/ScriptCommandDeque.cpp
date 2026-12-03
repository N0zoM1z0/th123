#include "battle/ScriptCommandRegistry.hpp"

// Out-of-line VC8 checked cursor access used by CScript::next_command.
template CCommandBase *const &std::_Deque_const_iterator<
    CCommandBase *, std::allocator<CCommandBase *>, true>::operator*() const;
