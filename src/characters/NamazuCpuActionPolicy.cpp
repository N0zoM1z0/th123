#include "NamazuCpuActionPolicy.hpp"

namespace th123 {

void NamazuCpuActionPolicyView::update_cpu_action_policy()
{
    command_flags_7c4 = 0;
    command_flags_7c8 = 0;
    --policy_counter_81c;
    control_75c = 0;
    control_760 = 0;
    control_764 = 0;
    control_768 = 0;
    control_76c = 0;
    control_770 = 0;

    if (action_13c > 49 && action_13c < 150) {
        policy_counter_820 = 0;
        policy_counter_81e = 0;
        policy_counter_81a = 0;
        policy_counter_81c = 0;
        policy_counter_818 = 0;
        if (mt19937_next_u32() % 100 <= 10) {
            control_75c = 1;
            control_754 = selector_random_roll(3) - 1;
        }
    }

    if (action_13c <= 199) {
        policy_counter_820 = 0;
        policy_counter_818 = 0;
    }
    policy_random_822 = static_cast<short>(selector_random_roll(1000));
}

} // namespace th123
