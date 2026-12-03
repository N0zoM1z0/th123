#include "ScriptCommandRegistry.hpp"

// The read uses the shared checked const dereference.
extern template CCommandBase *const &std::_Deque_const_iterator<
    CCommandBase *, std::allocator<CCommandBase *>, true>::operator*() const;

CCommandBase *CScript::next_command()
{
    if (current_28 == pending_14.end())
        return 0;
    const PendingCommands::const_iterator &current = current_28;
    CCommandBase *command = *current;
    ++current_28;
    return command;
}
