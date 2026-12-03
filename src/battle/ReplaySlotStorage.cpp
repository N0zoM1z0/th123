#include "FixedSlotEnvelope.hpp"
#include <vector>

// Use the SDK's checked clear/erase path for the recording slot vector.
template void std::vector<th123::FixedSlotEnvelope>::clear();
