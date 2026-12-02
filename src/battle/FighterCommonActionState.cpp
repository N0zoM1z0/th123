#include <stddef.h>
#include <deque>
#include "battle/Collision.hpp"
#include "battle/SpellRuntime.hpp"

namespace th123 {

int __cdecl selector_random_roll(int limit);
extern int g_fighter_state_4b8_default;
extern int g_secondary_event_effect_id;
extern short g_info_mode_value_6fa88c;

struct FighterActionScratchView { void reset(); };

// Target4399C0 is the checked VC8 deque member (94 canonical bytes).
typedef std::deque<FighterSequenceSlot> CommonNativeSequenceDeque;
typedef char CommonNativeSequenceDeque_size[(sizeof(CommonNativeSequenceDeque)==0x14)?1:-1];

// Canonical TH123 JP1.10a RTTI names this shared Fighter layer CharacterEx.
struct PairEmbeddedModeView {
    void select_pair_mode(int mode, int flag);
};

struct FighterFrameDataView {
    unsigned char pad_000[0x98];
    int offset_x_98;
    int offset_y_9c;
};

struct FighterTargetView {
    unsigned char pad_000[0x7cc];
    unsigned char state_7cc;
    void apply_guard_crush_damage(int amount);
};

class CharacterEx {
public:
    virtual void slot_00();
    virtual void slot_04();
    virtual int set_action(short action);
    virtual int set_sequence(int sequence);
    virtual void slot_10();
    virtual unsigned char next_sequence_block();

    unsigned char resolve_stage_surface_landing_transition();
    unsigned char advance_frame_and_dispatch();
    signed char classify_fighter_x_boundary();
    void publish_battle_layout_scalar(float value);
    void dispatch_indexed_event_member(unsigned index);
    void emit_fighter_effect_433cc0(int effect_code, float x, float y, unsigned char direction, int trailing_value);
    void spawn_owned_object(int object_id, float x, float y, unsigned char direction, int layer, const float *params, int count);
    void zero_velocity_acceleration();
    int has_crossed_stage_surface_while_descending();
    float stage_surface_height_at_x();
    void copy_action_word_176_to_174();
    void update_common_action_state();

    FighterActionScratchView *action_scratch()
    {
        return reinterpret_cast<FighterActionScratchView *>(reserved_004);
    }

    unsigned char reserved_004[0xe8];
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    float acceleration_x_fc;
    float acceleration_y_100;
    signed char facing_104;
    unsigned char reserved_105[3];
    float float_108;
    float float_10c;
    unsigned char reserved_110[3];
    unsigned char byte_113;
    unsigned char reserved_114[0x18];
    float angle_12c;
    EventSubobject130 event_130;
    short action_13c;
    short sequence_13e;
    short frame_index_140;
    short frame_timer_142;
    int frame_counter_144;
    unsigned char reserved_148[4];
    short frame_limit_14c;
    unsigned char reserved_14e[0xa];
    FighterFrameDataView *frame_data_158;
    unsigned char reserved_15c[0x14];
    FighterTargetView *target_170;
    unsigned char reserved_174[0x10];
    short health_184;
    unsigned char reserved_186[0xa];
    int phase_state_190;
    unsigned char reserved_194[0x306];
    unsigned char byte_47e; // +0x49a
    unsigned char reserved_49b[5];
    short counter_482; // +0x4a0
    unsigned char reserved_4a2[2];
    short word_484; // +0x4a4
    short word_488; // +0x4a6
    unsigned char reserved_4a8[4];
    unsigned char unknown_490; // +0x4ac
    unsigned char reserved_4ad[0x17];
    unsigned char byte_4c4; // +0x4c4
    unsigned char reserved_4c5[0x57];
    short word_51c; // +0x51c
    unsigned char reserved_51e[2];
    short word_520; // +0x520
    unsigned char reserved_522[6];
    short word_4b4; // +0x528
    unsigned char byte_4b6; // +0x52a
    unsigned char reserved_52b;
    int weather_52c; // +0x52c
    unsigned char reserved_530[0x44];
    unsigned char terminal_pending_4e9; // +0x574
    unsigned char reserved_575;
    unsigned char terminal_finalize_4eb; // +0x576
    unsigned char byte_4ec; // +0x577
    unsigned char reserved_578[0x6c];
    short counter_558; // +0x5e4
    signed char state_55a; // +0x5e6
    signed char state_55b; // +0x5e7
    CommonNativeSequenceDeque sequence_controller_55c; // +0x5e8
    unsigned char reserved_5fc[0x150];
    float peer_component_6ac; // +0x74c
    unsigned char reserved_750[4];
    int field_6b4; // +0x754
    int field_6b8; // +0x758
    int field_6bc; // +0x75c
    int field_6c0; // +0x760
    int field_6c4; // +0x764
    int field_6c8; // +0x768
    unsigned char reserved_76c[0x60];
    unsigned char state_72c; // +0x7cc
    unsigned char reserved_7cd[3];
    short word_730; // +0x7d0
    short word_732; // +0x7d2
    unsigned char reserved_7d4[4];
    short word_738; // +0x7d8
    unsigned char reserved_7da[2];
    float float_73c; // +0x7dc
    unsigned char reserved_7e0[0x2c];
    unsigned char byte_80c; // +0x80c
    unsigned char reserved_80d[0x1d];
    short flag_776; // +0x82a
    unsigned char reserved_82c[0x1c];
    float float_848; // +0x848
    short word_84c; // +0x84c
    unsigned char reserved_84e[6];
    float motion_x_778; // +0x854
    float motion_y_77c; // +0x858
    float policy_x_780; // +0x85c
    float policy_y_784; // +0x860
    float policy_scale_788; // +0x864
    unsigned char byte_868; // +0x868
    unsigned char reserved_869[0x17];
    unsigned char byte_880; // +0x880
    unsigned char reserved_881[0xb];
    short word_7a0; // +0x88c
    short word_7a2; // +0x88e
};

#define OFFCHECK(field, off) typedef char FighterCommonActionState_##field[(offsetof(CharacterEx, field)==off)?1:-1]
OFFCHECK(frame_data_158, 0x158); OFFCHECK(target_170, 0x170); OFFCHECK(health_184, 0x184); OFFCHECK(phase_state_190, 0x190);
OFFCHECK(byte_47e, 0x49a); OFFCHECK(counter_482, 0x4a0); OFFCHECK(word_484, 0x4a4); OFFCHECK(word_488, 0x4a6);
OFFCHECK(unknown_490, 0x4ac); OFFCHECK(byte_4c4, 0x4c4); OFFCHECK(word_51c, 0x51c); OFFCHECK(word_520, 0x520);
OFFCHECK(word_4b4, 0x528); OFFCHECK(byte_4b6, 0x52a); OFFCHECK(weather_52c, 0x52c);
OFFCHECK(terminal_pending_4e9, 0x574); OFFCHECK(terminal_finalize_4eb, 0x576); OFFCHECK(byte_4ec, 0x577);
OFFCHECK(counter_558, 0x5e4); OFFCHECK(state_55a, 0x5e6); OFFCHECK(sequence_controller_55c, 0x5e8);
OFFCHECK(peer_component_6ac, 0x74c); OFFCHECK(field_6b4, 0x754); OFFCHECK(state_72c, 0x7cc);
OFFCHECK(word_730, 0x7d0); OFFCHECK(word_738, 0x7d8); OFFCHECK(float_73c, 0x7dc);
OFFCHECK(byte_80c, 0x80c); OFFCHECK(flag_776, 0x82a); OFFCHECK(float_848, 0x848); OFFCHECK(word_84c, 0x84c);
OFFCHECK(motion_x_778, 0x854); OFFCHECK(policy_scale_788, 0x864); OFFCHECK(byte_868, 0x868);
OFFCHECK(byte_880, 0x880); OFFCHECK(word_7a0, 0x88c); OFFCHECK(word_7a2, 0x88e);
#undef OFFCHECK

void CharacterEx::update_common_action_state()
{
  double v30; // st7
  int v32; // eax
  int v33; // ecx
  int v34; // eax
  __int16 v35; // ax
  int v36; // eax
  unsigned __int8 v37; // al
  __int16 v40; // ax
  __int16 v41; // ax
  char v42; // al
  int v45; // edx
  __int16 v46; // ax
  __int16 v48; // ax
  char v50; // al
  int v52; // eax
  double v53; // st7
  int v57; // ecx
  double v58; // st7
  int v62; // ecx
  double v63; // st7
  float v65; // [esp+8h] [ebp-1Ch]
  float v80; // [esp+20h] [ebp-4h]
  int v85; // [esp+20h] [ebp-4h]
  int v86; // [esp+20h] [ebp-4h]
  float v87; // [esp+20h] [ebp-4h]
  float v88; // [esp+20h] [ebp-4h]
  float v89; // [esp+20h] [ebp-4h]
  float v90; // [esp+20h] [ebp-4h]
  float v91; // [esp+20h] [ebp-4h]
  float v92; // [esp+20h] [ebp-4h]
  float v93; // [esp+20h] [ebp-4h]
  float v94; // [esp+20h] [ebp-4h]
  float v95; // [esp+20h] [ebp-4h]
  float v96; // [esp+20h] [ebp-4h]
  float v97; // [esp+20h] [ebp-4h]
  float v98; // [esp+20h] [ebp-4h]
  float v107; // [esp+20h] [ebp-4h]
  float v108; // [esp+20h] [ebp-4h]
  float v109; // [esp+20h] [ebp-4h]
  float v110; // [esp+20h] [ebp-4h]
  float v111; // [esp+20h] [ebp-4h]
  float v112; // [esp+20h] [ebp-4h]
  float v113; // [esp+20h] [ebp-4h]
  float v114; // [esp+20h] [ebp-4h]
  float v115; // [esp+20h] [ebp-4h]
  float v117; // [esp+20h] [ebp-4h]
  float v118; // [esp+20h] [ebp-4h]
  float v119; // [esp+20h] [ebp-4h]
  float v120; // [esp+20h] [ebp-4h]
  const int action = action_13c;
  switch (action) {
      // The switch exit keeps this clamp ahead of the later copies.
      case 50:
        resolve_stage_surface_landing_transition();
        if (velocity_x_f4 < 0.0) {
          if ((velocity_x_f4 = static_cast<float>(velocity_x_f4 + 3.0)) > 0.0f)
            velocity_x_f4 = 0.0f;
        }
        if (classify_fighter_x_boundary() && unknown_490)
          peer_component_6ac = static_cast<float>(velocity_x_f4 * 0.75);
        if (advance_frame_and_dispatch())
          set_action(0);
        break;

      case 51:
        resolve_stage_surface_landing_transition();
        if (velocity_x_f4 < 0.0) {
          const float adjusted = static_cast<float>(velocity_x_f4 + 3.0);
          velocity_x_f4 = adjusted;
          if (adjusted > 0.0f)
            velocity_x_f4 = 0.0f;
        }
        if (classify_fighter_x_boundary() && unknown_490)
          peer_component_6ac = static_cast<float>(velocity_x_f4 * 0.75);
        if (advance_frame_and_dispatch())
          set_action(0);
        break;

      case 52:
        resolve_stage_surface_landing_transition();
        if (velocity_x_f4 < 0.0) {
          float adjusted;
          adjusted = static_cast<float>(velocity_x_f4 + 3.0);
          velocity_x_f4 = adjusted;
          if (adjusted > 0.0f)
            velocity_x_f4 = 0.0f;
        }
        if (classify_fighter_x_boundary() && unknown_490)
          peer_component_6ac = static_cast<float>(velocity_x_f4 * 0.75);
        if (advance_frame_and_dispatch())
          set_action(0);
        break;

      case 53:
      case 59:
      case 65:
        resolve_stage_surface_landing_transition();
        if (velocity_x_f4 < 0.0 && word_732 == 0) {
          if ((velocity_x_f4 = static_cast<float>(velocity_x_f4 + 1.5)) > 0.0)
            velocity_x_f4 = 0.0f;
        }
        if (velocity_x_f4 > 0.0 && word_732 == 1) {
          if ((velocity_x_f4 = static_cast<float>(velocity_x_f4 - 0.75)) < 0.0)
            velocity_x_f4 = 0.0f;
        }
        if (classify_fighter_x_boundary() && velocity_x_f4 < -8.0f) {
          velocity_x_f4 = -velocity_x_f4;
          word_732 = 1;
          publish_battle_layout_scalar(2.0f);
          dispatch_indexed_event_member(0x16u);
        }
        if (advance_frame_and_dispatch())
          set_action(0);
        break;

      case 54:
      case 60:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
          set_action(0);
        return;

      case 55:
      case 61:
        resolve_stage_surface_landing_transition();
        if (velocity_x_f4 > 0.0f) {
          if ((velocity_x_f4 = static_cast<float>(velocity_x_f4 - 1.5)) > 0.0f)
            velocity_x_f4 = 0.0f;
        }
        if (classify_fighter_x_boundary() && unknown_490)
          peer_component_6ac = static_cast<float>(velocity_x_f4 * 0.75);
        if (advance_frame_and_dispatch())
          set_action(0);
        break;

      case 56:
      case 57:
      case 58:
        resolve_stage_surface_landing_transition();
        if (velocity_x_f4 < 0.0f) {
          if ((velocity_x_f4 = static_cast<float>(velocity_x_f4 + 1.5)) > 0.0f)
            velocity_x_f4 = 0.0f;
        }
        if (classify_fighter_x_boundary() && unknown_490)
          peer_component_6ac = static_cast<float>(velocity_x_f4 * 0.75);
        if (advance_frame_and_dispatch())
          set_action(0);
        break;

      case 62:
        resolve_stage_surface_landing_transition();
        if (velocity_x_f4 < 0.0f) {
          if ((velocity_x_f4 = static_cast<float>(velocity_x_f4 + 1.5)) > 0.0f)
            velocity_x_f4 = 0.0f;
        }
        if (classify_fighter_x_boundary() && unknown_490)
          peer_component_6ac = static_cast<float>(velocity_x_f4 * 0.75);
        if (advance_frame_and_dispatch())
          set_action(2);
        break;

      case 63:
        resolve_stage_surface_landing_transition();
        if (velocity_x_f4 < 0.0f) {
          if ((velocity_x_f4 = static_cast<float>(velocity_x_f4 + 1.5)) > 0.0f)
            velocity_x_f4 = 0.0f;
        }
        if (classify_fighter_x_boundary() && unknown_490)
          peer_component_6ac = static_cast<float>(velocity_x_f4 * 0.75);
        if (advance_frame_and_dispatch())
          set_action(2);
        break;

      case 64:
        resolve_stage_surface_landing_transition();
        if (velocity_x_f4 < 0.0f) {
          if ((velocity_x_f4 = static_cast<float>(velocity_x_f4 + 1.5)) > 0.0f)
            velocity_x_f4 = 0.0f;
        }
        if (classify_fighter_x_boundary() && unknown_490)
          peer_component_6ac = static_cast<float>(velocity_x_f4 * 0.75);
        if (advance_frame_and_dispatch())
          set_action(2);
        break;

      case 66:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
          set_action(2);
        break;

      case 67:
        resolve_stage_surface_landing_transition();
        if (velocity_x_f4 > 0.0f) {
          if ((velocity_x_f4 = static_cast<float>(velocity_x_f4 - 1.5)) > 0.0f)
            velocity_x_f4 = 0.0f;
        }
        if (classify_fighter_x_boundary() && unknown_490)
          peer_component_6ac = static_cast<float>(velocity_x_f4 * 0.75);
        if (advance_frame_and_dispatch())
          set_action(2);
        break;

      case 70: {
        const short direction = word_730;
        if (direction > 0) {
          if (velocity_x_f4 > 2.0f)
            velocity_x_f4 = static_cast<float>(velocity_x_f4 - 0.5);
          if (velocity_x_f4 < 2.0f)
            velocity_x_f4 = 2.0f;
        }
        if (direction < 0) {
          if (velocity_x_f4 < -2.0f)
            velocity_x_f4 = static_cast<float>(velocity_x_f4 + 0.5);
          if (velocity_x_f4 > -2.0f)
            velocity_x_f4 = -2.0f;
        }
        velocity_y_f8 -= acceleration_y_100;
        if (classify_fighter_x_boundary() && velocity_x_f4 < 0.0f) {
          if ((velocity_x_f4 = static_cast<float>(velocity_x_f4 + 1.0)) > 0.0f)
            velocity_x_f4 = 0.0f;
          if (unknown_490)
            peer_component_6ac = velocity_x_f4;
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
          zero_velocity_acceleration();
          y_f0 = 0.0f;
          set_action(10);
          return;
        }
        if (advance_frame_and_dispatch())
          set_action(9);
        return;
      }

      case 71:
        // The switch exit keeps this landing sequence as the shared copy.
        if (sequence_13e == 1 && velocity_y_f8 < 2.0) {
          next_sequence_block();
          return;
        }
        v80 = velocity_y_f8 - acceleration_y_100;
        velocity_y_f8 = v80;
        if (v80 > 0.0)
          velocity_y_f8 = v80 - acceleration_y_100;
        if ((unsigned __int8)has_crossed_stage_surface_while_descending()) {
          if (byte_80c) {
            if (weather_52c == 18)
              g_info_mode_value_6fa88c = static_cast<short>(g_info_mode_value_6fa88c * 0.75);
            word_730 = 100 * (int)velocity_x_f4;
            word_732 = 100 * (int)velocity_y_f8;
            zero_velocity_acceleration();
            y_f0 = stage_surface_height_at_x();
            set_action(89);
            publish_battle_layout_scalar(5.0f);
            dispatch_indexed_event_member(0x16u);
          } else {
            word_730 = 100 * (int)velocity_x_f4;
            word_732 = 100 * (int)velocity_y_f8;
            zero_velocity_acceleration();
            y_f0 = stage_surface_height_at_x();
            set_action(97);
            publish_battle_layout_scalar(2.0f);
            dispatch_indexed_event_member(0x16u);
          }
          break;
        }
        if (word_730 > 0)
          --word_730;
        if (classify_fighter_x_boundary() && velocity_x_f4 < 0.0) {
          if ((velocity_x_f4 = static_cast<float>(velocity_x_f4 + 1.0)) > 0.0f)
            velocity_x_f4 = 0.0f;
          if (unknown_490)
            peer_component_6ac = static_cast<float>((double)word_730 * -2.0);
        }
        advance_frame_and_dispatch();
        return;

      case 72:
        if (sequence_13e == 1 && velocity_y_f8 < 2.0) {
          next_sequence_block();
          return;
        }
        velocity_y_f8 -= acceleration_y_100;
        if ((unsigned __int8)has_crossed_stage_surface_while_descending()) {
          if (byte_80c) {
            if (weather_52c == 18)
              g_info_mode_value_6fa88c = static_cast<short>(g_info_mode_value_6fa88c * 0.75);
            word_730 = 100 * (int)velocity_x_f4;
            word_732 = 100 * (int)velocity_y_f8;
            zero_velocity_acceleration();
            y_f0 = stage_surface_height_at_x();
            set_action(89);
            publish_battle_layout_scalar(5.0f);
            dispatch_indexed_event_member(0x16u);
          } else {
            word_730 = 100 * (int)velocity_x_f4;
            word_732 = 100 * (int)velocity_y_f8;
            zero_velocity_acceleration();
            y_f0 = 0.0;
            set_action(97);
            publish_battle_layout_scalar(2.0f);
            dispatch_indexed_event_member(0x16u);
          }
          break;
        }
        if (classify_fighter_x_boundary() && velocity_x_f4 < 0.0) {
          if ((velocity_x_f4 = static_cast<float>(velocity_x_f4 + 1.0)) > 0.0f)
            velocity_x_f4 = 0.0f;
          if (unknown_490)
            peer_component_6ac = velocity_x_f4;
        }
        advance_frame_and_dispatch();
        return;

      case 73:
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
          if (byte_80c) {
            if (weather_52c == 18)
              g_info_mode_value_6fa88c = static_cast<short>(g_info_mode_value_6fa88c * 0.75);
            word_730 = 100 * (int)velocity_x_f4;
            word_732 = 100 * (int)velocity_y_f8;
            zero_velocity_acceleration();
            y_f0 = stage_surface_height_at_x();
            set_action(89);
            publish_battle_layout_scalar(5.0f);
            dispatch_indexed_event_member(0x16u);
          } else {
            word_730 = 100 * (int)velocity_x_f4;
            word_732 = 100 * (int)velocity_y_f8;
            zero_velocity_acceleration();
            y_f0 = 0.0;
            set_action(97);
            publish_battle_layout_scalar(5.0f);
            dispatch_indexed_event_member(0x16u);
          }
          break;
        }
        advance_frame_and_dispatch();
        if (!frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 1 && velocity_y_f8 != 0.0f) {
          if (velocity_x_f4 == 0.0f)
            set_sequence(3);
          else
            set_sequence(2);
          break;
        }
        if (--word_730 < 0)
          word_730 = 0;
        if (classify_fighter_x_boundary() && velocity_x_f4 < 0.0) {
          if ((velocity_x_f4 = static_cast<float>(velocity_x_f4 + 2.5)) > 0.0f)
            velocity_x_f4 = 0.0f;
          if (unknown_490)
            peer_component_6ac = static_cast<float>((double)word_730 * -2.0);
        }
        return;

      case 74:
        if (sequence_13e == 1 && velocity_y_f8 < 2.0) {
          next_sequence_block();
          return;
        }
        if (classify_fighter_x_boundary() && (velocity_x_f4 <= -25.0 || byte_80c)) {
          if (weather_52c == 18)
            g_info_mode_value_6fa88c = static_cast<short>(g_info_mode_value_6fa88c * 0.75);
          set_action(76);
          break;
        }
        if (classify_fighter_x_boundary() && velocity_x_f4 <= -15.0) {
          set_action(78);
          break;
        }
        velocity_y_f8 -= acceleration_y_100;
        if ((unsigned __int8)has_crossed_stage_surface_while_descending()) {
          if (byte_80c) {
            if (weather_52c == 18)
              g_info_mode_value_6fa88c = static_cast<short>(g_info_mode_value_6fa88c * 0.75);
            word_730 = 100 * (int)velocity_x_f4;
            word_732 = 100 * (int)velocity_y_f8;
            zero_velocity_acceleration();
            y_f0 = stage_surface_height_at_x();
            set_action(89);
            publish_battle_layout_scalar(5.0f);
            dispatch_indexed_event_member(0x16u);
          } else {
            word_730 = 100 * (int)velocity_x_f4;
            word_732 = 100 * (int)velocity_y_f8;
            zero_velocity_acceleration();
            y_f0 = 0.0;
            set_action(97);
            publish_battle_layout_scalar(2.0f);
            dispatch_indexed_event_member(0x16u);
          }
        } else {
          advance_frame_and_dispatch();
        }
        break;

      case 75:
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
          if (byte_80c) {
            if (weather_52c == 18)
              g_info_mode_value_6fa88c = static_cast<short>(g_info_mode_value_6fa88c * 0.75);
            word_730 = 100 * (int)velocity_x_f4;
            word_732 = 100 * (int)velocity_y_f8;
            zero_velocity_acceleration();
            y_f0 = stage_surface_height_at_x();
            set_action(89);
            publish_battle_layout_scalar(5.0f);
            dispatch_indexed_event_member(0x16u);
          } else {
            word_730 = 100 * (int)velocity_x_f4;
            word_732 = 100 * (int)velocity_y_f8;
            zero_velocity_acceleration();
            y_f0 = 0.0;
            set_action(97);
            publish_battle_layout_scalar(5.0f);
            dispatch_indexed_event_member(0x16u);
          }
          break;
        }
        if (classify_fighter_x_boundary() && (velocity_x_f4 <= -25.0 || byte_80c)) {
          if (weather_52c == 18)
            g_info_mode_value_6fa88c = static_cast<short>(g_info_mode_value_6fa88c * 0.75);
          set_action(76);
          break;
        }
        if (classify_fighter_x_boundary() && velocity_x_f4 <= -15.0) {
          set_action(78);
          break;
        }
        advance_frame_and_dispatch();
        if (frame_counter_144) {
finish_common_action:
          return;
        }
        if (frame_timer_142)
          return;
        if (frame_index_140)
          return;
        if (sequence_13e != 1)
          return;
        if (velocity_y_f8 == 0.0f)
          return;
        if (velocity_x_f4 == 0.0f)
          set_sequence(3);
        else
          set_sequence(2);
        break;

      case 76:
        if (sequence_13e > 0)
          angle_12c -= 30.0f;
        velocity_y_f8 -= acceleration_y_100;
        if ((unsigned __int8)has_crossed_stage_surface_while_descending()) {
          dispatch_indexed_event_member(0x16u);
          word_730 = 100 * (int)velocity_x_f4;
          word_732 = 100 * (int)velocity_y_f8;
          zero_velocity_acceleration();
          y_f0 = 0.0f;
          set_action(97);
          angle_12c = 0.0f;
          publish_battle_layout_scalar(2.0f);
          action_scratch()->reset();
          return;
        }
        advance_frame_and_dispatch();
        if (!frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 1) {
          velocity_x_f4 = -3.0f;
          velocity_y_f8 = 10.0f;
          acceleration_y_100 = 0.5f;
          facing_104 = -facing_104;
        }
        break;

      case 77:
        angle_12c -= 30.0f;
        velocity_y_f8 -= acceleration_y_100;
        if ((unsigned __int8)has_crossed_stage_surface_while_descending()) {
          if (byte_80c) {
            word_730 = 100 * (int)velocity_x_f4;
            word_732 = 100 * (int)velocity_y_f8;
            zero_velocity_acceleration();
            y_f0 = stage_surface_height_at_x();
            set_action(89);
            angle_12c = 0.0f;
            publish_battle_layout_scalar(2.0f);
            action_scratch()->reset();
            dispatch_indexed_event_member(0x16u);
          } else {
            dispatch_indexed_event_member(0x16u);
            word_730 = 100 * (int)velocity_x_f4;
            word_732 = 100 * (int)velocity_y_f8;
            zero_velocity_acceleration();
            y_f0 = stage_surface_height_at_x();
            set_action(97);
            angle_12c = 0.0f;
            publish_battle_layout_scalar(2.0f);
            action_scratch()->reset();
          }
          break;
        }
        advance_frame_and_dispatch();
        return;

      case 78:
        velocity_y_f8 -= acceleration_y_100;
        if ((unsigned __int8)has_crossed_stage_surface_while_descending()) {
          dispatch_indexed_event_member(0x16u);
          word_730 = 100 * (int)velocity_x_f4;
          word_732 = 100 * (int)velocity_y_f8;
          zero_velocity_acceleration();
          y_f0 = 0.0;
          set_action(97);
          publish_battle_layout_scalar(2.0f);
          return;
        }
        advance_frame_and_dispatch();
        if (!frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 1) {
          velocity_x_f4 = -5.0f;
          velocity_y_f8 = 3.0f;
          acceleration_y_100 = 0.5f;
          facing_104 = -facing_104;
        }
        break;

      case 88:
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
          word_730 = 100 * (int)velocity_x_f4;
          word_732 = 100 * (int)velocity_y_f8;
          zero_velocity_acceleration();
          y_f0 = stage_surface_height_at_x();
          set_action(89);
          publish_battle_layout_scalar(5.0f);
          dispatch_indexed_event_member(0x16u);
          break;
        }
        advance_frame_and_dispatch();
        if (!frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 1 && velocity_y_f8 != 0.0f) {
          if (velocity_x_f4 == 0.0f)
            set_sequence(3);
          else
            set_sequence(2);
          break;
        }
        if (--word_730 < 0)
          word_730 = 0;
        if (classify_fighter_x_boundary() && velocity_x_f4 < 0.0) {
          if ((velocity_x_f4 = static_cast<float>(velocity_x_f4 + 2.5)) > 0.0f)
            velocity_x_f4 = 0.0f;
          if (unknown_490)
            peer_component_6ac = static_cast<float>((double)word_730 * -2.0);
        }
        return;
      case 89:
        if ( sequence_13e > 0
          && (angle_12c = angle_12c - 40.0,
              velocity_y_f8 = velocity_y_f8 - acceleration_y_100,
              (unsigned __int8)has_crossed_stage_surface_while_descending()) )
        {
          v30 = velocity_y_f8;
          word_730 = 100 * (int)velocity_x_f4;
          word_732 = 100 * (int)v30;
          zero_velocity_acceleration();y_f0 = 0.0;
          set_action(97);
          angle_12c = 0.0;
          publish_battle_layout_scalar(2.0);
          action_scratch()->reset();
          dispatch_indexed_event_member(0x16u);
          return;
        }
        {
          advance_frame_and_dispatch();
          if ( !frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 1 )
          {
            v32 = word_7a0;
            v33 = word_7a2;
            v85 = -word_732;
            velocity_x_f4 = (double)word_730 * 0.0025f;
            velocity_y_f8 = 0.0025f * v85;
            acceleration_y_100 = 0.25;
            float_108 = (float)v32;
            float_10c = (float)v33;
          }
        }
        break;
      case 96:
      case 97:
        // These input dwords use unsigned thresholds (JA/JBE), not signed
        // comparisons; retain that interpretation independently of storage.
        if ( sequence_13e == 3 )
          resolve_stage_surface_landing_transition();
        v34 = field_6b4 * facing_104;
        if ( v34 > 0
          && (static_cast<unsigned>(field_6bc) > 0
            || static_cast<unsigned>(field_6c0) > 0
            || static_cast<unsigned>(field_6c4) > 0
            || static_cast<unsigned>(field_6c8) > 0) )
        {
          word_730 = 1;
        }
        if ( v34 < 0
          && (static_cast<unsigned>(field_6bc) > 0
            || static_cast<unsigned>(field_6c0) > 0
            || static_cast<unsigned>(field_6c4) > 0
            || static_cast<unsigned>(field_6c8) > 0) )
        {
          word_730 = 2;
        }
        v35 = sequence_13e;
        if ( (v35 == 1 || v35 == 2)
          && (velocity_y_f8 = velocity_y_f8 - acceleration_y_100, (unsigned __int8)has_crossed_stage_surface_while_descending()) )
        {
          y_f0 = stage_surface_height_at_x();
          zero_velocity_acceleration();
          set_sequence(3);
        }
        else
        {
          if (advance_frame_and_dispatch())
          {
            set_action(98);
            if ( terminal_pending_4e9 || byte_880 )
              set_action(99);
          }
          if ( !frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 1 )
          {
            v86 = -word_732;
            velocity_x_f4 = (double)word_730 * 0.005f;
            velocity_y_f8 = 0.005f * v86;
            acceleration_y_100 = 2.0;
          }
        }
        return;
      case 98:
        resolve_stage_surface_landing_transition();
        if (weather_52c != 15) {
          v36 = field_6b4 * facing_104;
          if ( v36 > 0
            && (static_cast<unsigned>(field_6bc) > 0
              || static_cast<unsigned>(field_6c0) > 0
              || static_cast<unsigned>(field_6c4) > 0
              || static_cast<unsigned>(field_6c8) > 0) )
          {
            word_730 = 1;
          }
          if ( v36 < 0
            && (static_cast<unsigned>(field_6bc) > 0
              || static_cast<unsigned>(field_6c0) > 0
              || static_cast<unsigned>(field_6c4) > 0
              || static_cast<unsigned>(field_6c8) > 0) )
          {
            word_730 = 2;
          }
        } else {
          if (g_info_mode_value_6fa88c > 10)
            g_info_mode_value_6fa88c -= 10;
          if (health_184 > 0) {
            if (health_184 > 50)
              health_184 -= 50;
            else
              health_184 = 1;
          }
        }
        if (advance_frame_and_dispatch())
        {
          set_action(199);
          if ( word_730 == 1 )
            set_action(197);
          if ( word_730 == 2 )
            set_action(198);
        }
        return;
      case 99:
        resolve_stage_surface_landing_transition();
        if ( sequence_13e == 3 )
        {
          v37 = byte_113;
          event_130.storage_00[5] = 0;
          if ( v37 > 3u )
            byte_113 = v37 - 3;
          else
            byte_113 = 0;
        }
        advance_frame_and_dispatch();
        if ( !frame_counter_144
          && !frame_timer_142
          && !frame_index_140
          && sequence_13e == 2 )
        {
          if ( !terminal_finalize_4eb && !byte_880 )
          {
            if ( state_55a > 0
              && state_72c == 2
              && sequence_controller_55c[0].record_id_00 >= 248 )
            {
              copy_action_word_176_to_174();
              byte_868 = 0;
            }
            set_action(199);
            terminal_pending_4e9 = 0;
            byte_4ec = 1;
          }
          byte_880 = 0;
        }
        return;
      case 112:
      case 113:
        advance_frame_and_dispatch();
        return;
      case 115:
        angle_12c = static_cast<float>(angle_12c - 30.0);
        advance_frame_and_dispatch();
        return;
      case 140:
        resolve_stage_surface_landing_transition();
        if ( velocity_x_f4 < 0.0 )
        {
          v87 = velocity_x_f4 + 0.6000000238418579;
          velocity_x_f4 = v87;
          if ( v87 > 0.0 )
            velocity_x_f4 = 0.0;
        }
        if ( classify_fighter_x_boundary() && unknown_490 )
          peer_component_6ac = velocity_x_f4 * 0.75;
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 143:
        resolve_stage_surface_landing_transition();
        if ( velocity_x_f4 < 0.0 )
        {
          v88 = velocity_x_f4 + 0.6000000238418579;
          velocity_x_f4 = v88;
          if ( v88 > 0.0 )
            velocity_x_f4 = 0.0;
        }
        if (sequence_13e == 1 && frame_counter_144 >= 40) {
          next_sequence_block();
          return;
        }
        if ( classify_fighter_x_boundary() && unknown_490 )
          peer_component_6ac = velocity_x_f4 * 0.75;
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 144:
        resolve_stage_surface_landing_transition();
        if ( velocity_x_f4 < 0.0 )
        {
          v89 = velocity_x_f4 + 0.6000000238418579;
          velocity_x_f4 = v89;
          if ( v89 > 0.0 )
            velocity_x_f4 = 0.0;
        }
        if ( classify_fighter_x_boundary() && unknown_490 )
          peer_component_6ac = velocity_x_f4 * 0.75;
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 145:
        if (sequence_13e == 1 && velocity_y_f8 < 2.0) {
          next_sequence_block();
          return;
        }
        velocity_y_f8 = velocity_y_f8 - acceleration_y_100;
        if ((unsigned __int8)has_crossed_stage_surface_while_descending()) {
          word_730 = 100 * (int)velocity_x_f4;
          word_732 = 100 * (int)velocity_y_f8;
          zero_velocity_acceleration();
          y_f0 = 0.0f;
          set_action(97);
          publish_battle_layout_scalar(2.0f);
          dispatch_indexed_event_member(0x16u);
        } else if (advance_frame_and_dispatch()) {
          set_sequence(5);
        }
        break;
      case 149:
        angle_12c = static_cast<float>(angle_12c - 30.0);
        if (velocity_y_f8 > 0.0)
          velocity_y_f8 -= acceleration_y_100;
        else
          velocity_y_f8 = static_cast<float>(velocity_y_f8 - acceleration_y_100 * 0.25);
        if ((unsigned __int8)has_crossed_stage_surface_while_descending()) {
          dispatch_indexed_event_member(0x16u);
          word_730 = 100 * (int)velocity_x_f4;
          word_732 = 100 * (int)velocity_y_f8;
          zero_velocity_acceleration();
          y_f0 = 0.0f;
          set_action(97);
          angle_12c = 0.0f;
          publish_battle_layout_scalar(2.0f);
          action_scratch()->reset();
          return;
        }
        advance_frame_and_dispatch();
        return;
      case 150:
        resolve_stage_surface_landing_transition();
        if ( velocity_x_f4 < 0.0 )
        {
          v90 = velocity_x_f4 + 0.6000000238418579;
          velocity_x_f4 = v90;
          if ( v90 > 0.0 )
            velocity_x_f4 = 0.0;
        }
        if ( classify_fighter_x_boundary() && unknown_490 )
          peer_component_6ac = velocity_x_f4 * 0.75;
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 151:
        resolve_stage_surface_landing_transition();
        if ( velocity_x_f4 < 0.0 )
        {
          v91 = velocity_x_f4 + 0.6000000238418579;
          velocity_x_f4 = v91;
          if ( v91 > 0.0 )
            velocity_x_f4 = 0.0;
        }
        if ( classify_fighter_x_boundary() && unknown_490 )
          peer_component_6ac = velocity_x_f4 * 0.75;
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 152:
        resolve_stage_surface_landing_transition();
        if ( velocity_x_f4 < 0.0 )
        {
          v92 = velocity_x_f4 + 0.6000000238418579;
          velocity_x_f4 = v92;
          if ( v92 > 0.0 )
            velocity_x_f4 = 0.0;
        }
        if ( classify_fighter_x_boundary() && unknown_490 )
          peer_component_6ac = velocity_x_f4 * 0.75;
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 153:
        resolve_stage_surface_landing_transition();
        if ( velocity_x_f4 < 0.0 )
        {
          v93 = velocity_x_f4 + 0.6000000238418579;
          velocity_x_f4 = v93;
          if ( v93 > 0.0 )
            velocity_x_f4 = 0.0;
        }
        if ( classify_fighter_x_boundary() && unknown_490 )
          peer_component_6ac = velocity_x_f4 * 0.75;
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 154:
        resolve_stage_surface_landing_transition();
        if ( velocity_x_f4 < 0.0 )
        {
          v94 = velocity_x_f4 + 0.6000000238418579;
          velocity_x_f4 = v94;
          if ( v94 > 0.0 )
            velocity_x_f4 = 0.0;
        }
        if ( classify_fighter_x_boundary() && unknown_490 )
          peer_component_6ac = velocity_x_f4 * 0.75;
        if (advance_frame_and_dispatch())
          set_action(2);
        return;
      case 155:
        resolve_stage_surface_landing_transition();
        if ( velocity_x_f4 < 0.0 )
        {
          v95 = velocity_x_f4 + 0.6000000238418579;
          velocity_x_f4 = v95;
          if ( v95 > 0.0 )
            velocity_x_f4 = 0.0;
        }
        if ( classify_fighter_x_boundary() && unknown_490 )
          peer_component_6ac = velocity_x_f4 * 0.75;
        if (advance_frame_and_dispatch())
          set_action(2);
        return;
      case 156:
        resolve_stage_surface_landing_transition();
        if ( velocity_x_f4 < 0.0 )
        {
          v96 = velocity_x_f4 + 0.6000000238418579;
          velocity_x_f4 = v96;
          if ( v96 > 0.0 )
            velocity_x_f4 = 0.0;
        }
        if ( classify_fighter_x_boundary() && unknown_490 )
          peer_component_6ac = velocity_x_f4 * 0.75;
        if (advance_frame_and_dispatch())
          set_action(2);
        return;
      case 157:
        resolve_stage_surface_landing_transition();
        if ( velocity_x_f4 < 0.0 )
        {
          v97 = velocity_x_f4 + 0.6000000238418579;
          velocity_x_f4 = v97;
          if ( v97 > 0.0 )
            velocity_x_f4 = 0.0;
        }
        if ( classify_fighter_x_boundary() && unknown_490 )
          peer_component_6ac = velocity_x_f4 * 0.75;
        if (advance_frame_and_dispatch())
          set_action(2);
        return;
      case 158:
        velocity_y_f8 = velocity_y_f8 - acceleration_y_100;
        if ( (unsigned __int8)has_crossed_stage_surface_while_descending() )
        {
          set_action(10);
          y_f0 = 0.0;
          zero_velocity_acceleration();
          return;
        }
        v40 = word_730;
        if ( v40 > 0 )
          word_730 = v40 - 1;
        if ( classify_fighter_x_boundary() && velocity_x_f4 < 0.0 )
        {
          v98 = velocity_x_f4 + 1.0;
          velocity_x_f4 = v98;
          if ( v98 > 0.0 )
            velocity_x_f4 = 0.0;
          if ( unknown_490 )
            peer_component_6ac = (double)word_730 * -2.0;
        }
        if (advance_frame_and_dispatch())
          set_action(9);
        break;
      case 159:
      case 160:
      case 161:
      case 162:
        resolve_stage_surface_landing_transition();
        if (velocity_x_f4 < 0.0) {
          v107 = velocity_x_f4 + 0.6000000238418579;
          velocity_x_f4 = v107;
          if (v107 > 0.0)
            velocity_x_f4 = 0.0;
        }
        if (classify_fighter_x_boundary() && unknown_490)
          peer_component_6ac = velocity_x_f4 * 0.75;
        if (advance_frame_and_dispatch())
          set_action(0);
        break;
      case 163:
      case 164:
      case 165:
      case 166:
        resolve_stage_surface_landing_transition();
        if (velocity_x_f4 < 0.0) {
          v108 = velocity_x_f4 + 0.6000000238418579;
          velocity_x_f4 = v108;
          if (v108 > 0.0)
            velocity_x_f4 = 0.0;
        }
        if (classify_fighter_x_boundary() && unknown_490)
          peer_component_6ac = velocity_x_f4 * 0.75;
        if (advance_frame_and_dispatch())
          set_action(2);
        return;
      case 167:
        velocity_y_f8 = velocity_y_f8 - acceleration_y_100;
        if ( (unsigned __int8)has_crossed_stage_surface_while_descending() )
        {
          set_action(10);
          y_f0 = 0.0;
          zero_velocity_acceleration();
          return;
        }
        v41 = word_730;
        if ( v41 > 0 )
          word_730 = v41 - 1;
        if ( classify_fighter_x_boundary() && velocity_x_f4 < 0.0 )
        {
          v115 = velocity_x_f4 + 1.0;
          velocity_x_f4 = v115;
          if ( v115 > 0.0 )
            velocity_x_f4 = 0.0;
          if ( unknown_490 )
            peer_component_6ac = (double)word_730 * -2.0;
        }
        if (advance_frame_and_dispatch())
          set_action(9);
        break;
      case 180:
      case 181:
        velocity_y_f8 = velocity_y_f8 - acceleration_y_100;
        v42 = has_crossed_stage_surface_while_descending();
        if (v42) {
LABEL_357:
          set_action(10);
          y_f0 = 0.0;
          zero_velocity_acceleration();
          return;
        }
        advance_frame_and_dispatch();
        if (!frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 1 && byte_4c4)
          set_action(9);
        return;
      case 690:
        // VC8 merges this landing path into case 54.
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
          set_action(0);
        return;

      case 691: {
        resolve_stage_surface_landing_transition();
        if (sequence_13e == 1 && word_730 == 14) {
          word_51c = 1;
          word_520 = 1;
          if (!(frame_counter_144 % 7))
            emit_fighter_effect_433cc0(135, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1);
          if (!(frame_counter_144 % 5))
            emit_fighter_effect_433cc0(
                136,
                static_cast<float>(static_cast<unsigned int>(selector_random_roll(200)))
                    + x_ec - 100.0,
                y_f0,
                static_cast<unsigned char>(facing_104),
                1);
        }
        if (advance_frame_and_dispatch()) {
          set_action(0);
          switch (word_730) {
          case 2: {
            float params[3];
            params[0] = 0.0f;
            params[1] = 0.0f;
            params[2] = 1.0f;
            word_84c = 50;
            word_488 = 2;
            spawn_owned_object(1002, 640.0f, 480.0f, 1, -2, params, 3);
            dispatch_indexed_event_member(0x49u);
            break;
          }
          default:
            break;
          }
        }
        if (!frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 1) {
          switch (word_730) {
          case 6: {
            float params[3];
            params[0] = 0.0f;
            params[1] = 0.0f;
            params[2] = 1.0f;
            spawn_owned_object(1006, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, params, 3);
            break;
          }
          case 7: {
            for (float i = 0.0f; i < 3.0f; i = static_cast<float>(i + 1.0)) {
              float params[3];
              params[0] = static_cast<float>(-105.0 - 30.0 * i);
              params[1] = static_cast<float>(i * 3.0 + 10.0);
              params[2] = 1.0f;
              spawn_owned_object(
                  1007, x_ec, static_cast<float>(y_f0 + 125.0),
                  static_cast<unsigned char>(facing_104), 1, params, 3);
            }
            break;
          }
          case 14: {
            word_51c = 2;
            word_520 = 2;
            emit_fighter_effect_433cc0(70, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1);
            if (g_fighter_state_4b8_default == 21) {
              g_info_mode_value_6fa88c = 999;
              if (g_secondary_event_effect_id != 21)
                reinterpret_cast<PairEmbeddedModeView *>(&event_130)->select_pair_mode(g_secondary_event_effect_id, 1);
            } else {
              byte_4b6 = 1;
            }
            break;
          }
          case 16: {
            float params[3];
            params[0] = 0.0f;
            params[1] = 0.0f;
            params[2] = 1.0f;
            spawn_owned_object(
                1016, static_cast<float>(x_ec + 200 * facing_104), y_f0,
                facing_104, 1, params, 3);
            break;
          }
          case 20: {
            float params[3];
            params[0] = 0.0f;
            params[1] = 0.0f;
            params[2] = 1.0f;
            spawn_owned_object(
                1020, static_cast<float>(x_ec + 200 * facing_104), static_cast<float>(y_f0 + 1024.0),
                facing_104, -1, params, 3);
            break;
          }
          default:
            break;
          }
        }
        break;
      }
      case 692:
        resolve_stage_surface_landing_transition();
        if ( sequence_13e == 1 )
        {
          v45 = frame_counter_144 % 15;
          counter_558 += 15;
          if ( !v45 )
            emit_fighter_effect_433cc0(153, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1);
          if ( !(frame_counter_144 % 10) )
            emit_fighter_effect_433cc0(152, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1);
          if (frame_counter_144 >= 33) {
            next_sequence_block();
            return;
          }
        }
        if (advance_frame_and_dispatch())
          set_action(0);
        if ( !frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 1 ) {
          counter_558 += 500;
          dispatch_indexed_event_member(0x38u);
        }
        break;
      case 693:
        resolve_stage_surface_landing_transition();
        if (sequence_13e == 1 && frame_counter_144 >= 40) {
          next_sequence_block();
          return;
        }
        if (advance_frame_and_dispatch())
          set_action(0);
        if ( !frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 1 )
        {
          word_4b4 = 250;
          dispatch_indexed_event_member(0x38u);
        }
        break;
      case 694:
        resolve_stage_surface_landing_transition();
        if ( sequence_13e == 1 )
        {
          if ( counter_482 < 1000 )
            word_484 = 4799;
          if ( frame_counter_144 >= 20 )
          {
            next_sequence_block();
            return;
          }
        }
        if (advance_frame_and_dispatch())
          set_action(0);
        if ( !frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 1 )
        {
          dispatch_indexed_event_member(0x38u);
          float_848 = 360.0f;
        }
        break;
      case 697:
        resolve_stage_surface_landing_transition();
        if (sequence_13e == 1 && frame_counter_144 >= 25) {
          velocity_x_f4 = 15.0f;
          next_sequence_block();
          return;
        }
        if (sequence_13e >= 2) {
          velocity_x_f4 = static_cast<float>(velocity_x_f4 - 0.5);
          if (velocity_x_f4 < 0.0f)
            velocity_x_f4 = 0.0f;
        }
        if (advance_frame_and_dispatch())
          set_action(0);
        if (!frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 1) {
          dispatch_indexed_event_member(0x48u);
          emit_fighter_effect_433cc0(
              138,
              static_cast<float>(facing_104 * frame_data_158->offset_x_98 + x_ec),
              static_cast<float>(y_f0 - frame_data_158->offset_y_9c),
              facing_104,
              1);
        }
        if (!frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 3)
          dispatch_indexed_event_member(0x1du);
        break;
      case 698:
        resolve_stage_surface_landing_transition();
        if (sequence_13e >= 1) {
          velocity_x_f4 = static_cast<float>(velocity_x_f4 - 0.5);
          if (velocity_x_f4 < 0.0f)
            velocity_x_f4 = 0.0f;
        }
        if (sequence_13e == 2 && !word_730 && (phase_state_190 == 1 || phase_state_190 == 7)
            && target_170->state_7cc != 2) {
          target_170->apply_guard_crush_damage(500);
          ++word_730;
        }
        if (advance_frame_and_dispatch())
          set_action(0);
        if (!frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 1)
          velocity_x_f4 = 10.0f;
        if (!frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 2)
          dispatch_indexed_event_member(0x1du);
        break;
      case 700:
        resolve_stage_surface_landing_transition();
        if (!velocity_x_f4)
          byte_47e = 0;
        if (!byte_47e) {
          zero_velocity_acceleration();
          advance_frame_and_dispatch();
          return;
        }
        if (velocity_x_f4 > 0.0) {
          velocity_x_f4 = static_cast<float>(velocity_x_f4 - 0.5);
          if (velocity_x_f4 < 0.0) {
            zero_velocity_acceleration();
            byte_47e = 0;
          }
        }
        if (!(velocity_x_f4 < 0.0f)
          || (v118 = velocity_x_f4 + 0.5,
              velocity_x_f4 = v118,
              !(v118 > 0.0f))) {
          advance_frame_and_dispatch();
          return;
        }
        zero_velocity_acceleration();
        byte_47e = 0;
        advance_frame_and_dispatch();
        return;
      case 701:
      case 702:
      case 703:
        if (!sequence_13e) {
          resolve_stage_surface_landing_transition();
        if (sequence_13e == 1 && velocity_y_f8 < 4.0)
          next_sequence_block();
        advance_frame_and_dispatch();
        if (!frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 1) {
          velocity_x_f4 = policy_x_780;
          velocity_y_f8 = policy_y_784;
          acceleration_y_100 = policy_scale_788;
        }
        return;
        }
        velocity_y_f8 = velocity_y_f8 - acceleration_y_100;
        if ((unsigned __int8)has_crossed_stage_surface_while_descending()) {
          set_action(700);
          y_f0 = stage_surface_height_at_x();
          zero_velocity_acceleration();
          return;
        }
        if (sequence_13e == 1 && velocity_y_f8 < 4.0)
          next_sequence_block();
        advance_frame_and_dispatch();
        if (!frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 1) {
          velocity_x_f4 = policy_x_780;
          velocity_y_f8 = policy_y_784;
          acceleration_y_100 = policy_scale_788;
        }
        return;
      case 704:
        velocity_y_f8 = velocity_y_f8 - acceleration_y_100;
        v50 = has_crossed_stage_surface_while_descending();
        if ( v50 )
        {
          set_action(709);
          zero_velocity_acceleration();
          y_f0 = stage_surface_height_at_x();
        }
        else
        {
          advance_frame_and_dispatch();
        }
        break;
      case 705:
        resolve_stage_surface_landing_transition();
        velocity_x_f4 = motion_x_778;
        advance_frame_and_dispatch();
        break;
      case 706:
        resolve_stage_surface_landing_transition();
        velocity_x_f4 = motion_y_77c;
        advance_frame_and_dispatch();
        break;
      case 709:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
          set_action(700);
        return;
      case 789:
        zero_velocity_acceleration();
        advance_frame_and_dispatch();
        if ( !frame_index_140 && !frame_timer_142 && flag_776 )
        {
          set_action(0);
          flag_776 = 0;
        }
        break;
      case 790:
        if ( sequence_13e == 1 )
        {
          if ( y_f0 > 1580.0 )
          {
            velocity_y_f8 = 0.0;
            y_f0 = 1580.0;
          }
          if ( word_730 == 1 )
          {facing_104 = 1;
            next_sequence_block();
          }
        }
        if ( sequence_13e == 2
          && (velocity_y_f8 = velocity_y_f8 - acceleration_y_100, (unsigned __int8)has_crossed_stage_surface_while_descending()) )
        {
          dispatch_indexed_event_member(0x1Eu);
          set_sequence(3);
          y_f0 = stage_surface_height_at_x();
          zero_velocity_acceleration();
        }
        else
        {
          if (advance_frame_and_dispatch()) {
            set_action(0);
            return;
          }
          if ( !frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 1 )
          {
            v52 = static_cast<unsigned char>(facing_104);
            velocity_y_f8 = 25.0;
            v53 = y_f0;
            word_738 = 0;
            v65 = v53;
            emit_fighter_effect_433cc0(63, x_ec, v65, v52, 1);
          }
        }
        break;
      case 796:
        if (sequence_13e > 0
          && sequence_13e < 4
          && (velocity_y_f8 = velocity_y_f8 - acceleration_y_100, (unsigned __int8)has_crossed_stage_surface_while_descending()))
        {
          dispatch_indexed_event_member(0x1Eu);
          x_ec = 800.0;facing_104 = -1;
          set_sequence(4);
          y_f0 = stage_surface_height_at_x();
          zero_velocity_acceleration();
        }
        else if (advance_frame_and_dispatch())
        {
          set_action(700);
        }
        else if ( !frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 1 )
        {
          v57 = facing_104;
          v58 = 800.0 - x_ec;
          byte_47e = 0;
          v119 = v58;
          float_73c = v119;
          velocity_x_f4 = v119 / 90.0 * (double)v57;
          velocity_y_f8 = 11.5;
          acceleration_y_100 = 0.25555557;
        }
        break;
      case 799:
        if (sequence_13e > 0
          && sequence_13e < 4
          && (velocity_y_f8 = velocity_y_f8 - acceleration_y_100, (unsigned __int8)has_crossed_stage_surface_while_descending()))
        {
          dispatch_indexed_event_member(0x1Eu);
          x_ec = 480.0;facing_104 = 1;
          set_sequence(4);
          y_f0 = stage_surface_height_at_x();
          zero_velocity_acceleration();
        }
        else if (advance_frame_and_dispatch())
        {
          set_action(789);
        }
        else if ( !frame_counter_144 && !frame_timer_142 && !frame_index_140 && sequence_13e == 1 )
        {
          v62 = facing_104;
          v63 = 480.0 - x_ec;
          byte_47e = 0;
          v120 = v63;
          float_73c = v120;
          velocity_x_f4 = v120 / 90.0 * (double)v62;
          velocity_y_f8 = 11.5;
          acceleration_y_100 = 0.25555557;
        }
        break;
      default:
        goto finish_common_action;
  }
}

} // namespace th123
