#include "FighterPatLoading.hpp"
#include "PatResourceContracts.hpp"

// Out-of-line VC8 container operations called by the fighter PAT loader.
namespace std {

template void vector<th123::PatTextureHandle>::resize(size_type, th123::PatTextureHandle);
template vector<th123::PatRaw16> &vector<th123::PatRaw16>::operator=(
    const vector<th123::PatRaw16> &);
template void vector<th123::PatRaw16 *>::_Insert_n(
    iterator, size_type, th123::PatRaw16 *const &);

template void deque<th123::PatGroup>::_Tidy();
template deque<th123::PatGroup>::~deque();

} // namespace std
