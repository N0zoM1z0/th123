#include <list>

class CharacterObject;

// This specialization uses ordinary COFF codegen, unlike the integer list
// size check whose native frame requires the LTCG context.
template void std::list<CharacterObject *>::_Incsize(
    std::list<CharacterObject *>::size_type);
