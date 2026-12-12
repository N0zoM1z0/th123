#include "PracticeInputState.hpp"

namespace th123 {

void PracticeInputState::reset()
{
    flag_48 = 0;
    flag_4a = 0;
    enabled_00 = 1;
    position_mode_04 = 0;
    weather_override_08 = 0;
    unknown_0c = 0;
    control_mode_2c = 0;
    unknown_30 = 5;
    practice_mode_34 = 0;
    unknown_38 = 16;
    recovery_mode_3c = 1;
    option_40 = 1;
    option_44 = 3;
    record_mode_10 = 0;
    playback_position_14 = 0;
}

}
