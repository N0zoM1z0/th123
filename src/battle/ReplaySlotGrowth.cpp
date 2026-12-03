// The native vector growth owners use VC8's strict /GS checks. Keep this
// policy local to the SDK instantiation; the callers use their own profile.
#pragma strict_gs_check(on)
#include "FixedSlotEnvelope.hpp"
#include <vector>

typedef std::vector<th123::FixedSlotEnvelope> ReplaySlots;
template void ReplaySlots::_Assign_n(ReplaySlots::size_type, const th123::FixedSlotEnvelope &);
