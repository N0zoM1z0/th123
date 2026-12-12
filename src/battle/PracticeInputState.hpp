#pragma once

#include "input/InputManager.hpp"
#include <deque>
#include <stddef.h>

namespace th123 {

struct PracticeInputLink {
    CInputManagerEx *input_00;
    unsigned char direct_04;
};
struct PreResetFighterView {
    unsigned char prefix_000[0x750];
    PracticeInputLink *link_750;
    void update_scripted_input_state_462e20();
};
struct PracticeSceneView {
    unsigned char prefix_00[0xc];
    PreResetFighterView *fighters_0c[2];
};
extern PracticeSceneView *g_scene_renderer;

struct PracticeInputState {
    unsigned char enabled_00;
    unsigned char unknown_01[3];
    int position_mode_04;
    int weather_override_08;
    int unknown_0c;
    int record_mode_10;
    unsigned playback_position_14;
    std::deque<short> recording_18;
    int control_mode_2c;
    int unknown_30;
    int practice_mode_34;
    int unknown_38;
    int recovery_mode_3c;
    int option_40;
    int option_44;
    unsigned char flag_48;
    unsigned char unknown_49;
    unsigned char flag_4a;
    void reset();
    void update_local_practice_battle_controls_427190();
    void update_practice_state();
};
typedef char PracticeInputLinkOffset[offsetof(PreResetFighterView,link_750)==0x750?1:-1];
typedef char PracticeRecordModeOffset[offsetof(PracticeInputState,record_mode_10)==0x10?1:-1];
typedef char PracticeRecordingOffset[offsetof(PracticeInputState,recording_18)==0x18?1:-1];
typedef char PracticeModeOffset[offsetof(PracticeInputState,practice_mode_34)==0x34?1:-1];

} // namespace th123
