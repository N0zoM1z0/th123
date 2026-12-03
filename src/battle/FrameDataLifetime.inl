#pragma once

#include "PatResourceContracts.hpp"

#include <cstring>

namespace th123 {

inline FrameData::FrameData()
{
    // The real temporary clears the complete object. In the derived PAT
    // construction context VC8 removes overwritten base/vptr stores.
    std::memset(this, 0, sizeof(*this));
    tag_14 = 0;
    optional_mode_payload_18 = 0;
}

inline FrameData::~FrameData()
{
    if (optional_mode_payload_18 != 0)
        delete optional_mode_payload_18;
}

} // namespace th123
