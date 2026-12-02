#pragma once

#include "CpuActionPolicies.hpp"

namespace th123 {

// Namazu's +0x58 override only prepares the shared CPU controls and counters.
struct NamazuCpuActionPolicyView : CpuActionPolicyView {
    void update_cpu_action_policy();
};

} // namespace th123
