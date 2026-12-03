#pragma once

#include "FixedSlotEnvelope.hpp"
#include <vector>

namespace th123 {
typedef std::vector<FixedSlotEnvelope> ReplaySlots;
}

// These SDK members have their own native owners and compile contexts.
extern template void th123::ReplaySlots::clear();
extern template void th123::ReplaySlots::_Assign_n(
    th123::ReplaySlots::size_type, const th123::FixedSlotEnvelope &);
