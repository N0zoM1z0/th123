// TH123 JP 1.10a Sakuya object update at 0x00501BE0.
#include "SakuyaObjectUpdate.hpp"

namespace th123 {

enum SakuyaUpdateConstants {
    ALTERNATING_STOP_SCREEN_EFFECT = 851,
    CONTINUOUS_STOP_SCREEN_EFFECT = 854,
    DifficultyEasy = 0,
    DifficultyHard = 2,
    DifficultyLunatic = 3,
    DifficultyNormal = 1,
    FighterAirAttack2A = 308,
    FighterAirAttack8A = 309,
    FighterAirGuard = 158,
    FighterAttack3A = 304,
    FighterCrouchingGuardFirst = 154,
    FighterHitReactionLast = 149,
    FighterLastBeforeHitReaction = 49,
    FighterObjectGuardBarrier = 998,
    FighterObjectParticle = 980,
    FighterObjectStoryCarrier = 999,
    FighterSkillActionFirst = 500,
    FighterStandingGuardFirst = 150,
    SakuyaLevelSquareRicochet = 5,
    SakuyaObjectBounceNoBounce = 811,
    SakuyaObjectCloseUpMagic = 810,
    SakuyaObjectCloseUpMagicChild = 805,
    SakuyaObjectEternalMeek = 857,
    SakuyaObjectInscribeRedSoul = 852,
    SakuyaObjectKillingDoll = 850,
    SakuyaObjectLuminesRicochet = 858,
    SakuyaObjectMagicStarSword = 812,
    SakuyaObjectMelee = 849,
    SakuyaObjectNightMistMurderer = 853,
    SakuyaObjectPerfectMaidA = 818,
    SakuyaObjectPropellingSilver = 815,
    SakuyaObjectRikenNoKen = 817,
    SakuyaObjectShot2C = 802,
    SakuyaObjectShot6B = 800,
    SakuyaObjectShotCA = 801,
    SakuyaObjectShotCB = 803,
    SakuyaObjectSilverBound = 856,
    SakuyaObjectSoulSculpture = 855,
    SakuyaObjectSquareRicochet = 816,
    SakuyaObjectStopwatch = 859,
    SakuyaObjectVanishingEverythingB = 813,
    SakuyaSkillCloseUpMagic = 500,
    SakuyaSkillMagicStarSword = 540,
    SakuyaSkillRikenNoKen = 545,
    SakuyaSpellInscribeRedSoul = 602,
    SakuyaSpellSoulSculpture = 605,
    SakuyaStoryObjectSilverBound = 900,
    SakuyaStoryObjectStopwatch = 901,
    ScatterOnOwnerAirHit = 1,
    ScatterOnOwnerHit = 0,
    SkillAirborne = 2,
    SkillAirborneStrong = 3,
    SkillStrong = 1,
    SpawnParamDuration3 = 3,
    SpawnParamHeading = 0,
    SpawnParamRadius1 = 1,
    SpawnParamSpeed = 1,
    SpawnParamSpin1 = 1,
    TIME_STOP_KNIFE_RING = 930,
    TIME_STOP_KNIFE_VOLLEY = 920
};

enum CollisionResult {
    CollisionNone = 0,
    // The hit-reaction branch records a confirm. Some actions grant the
    // same confirm when they release an attack, without hitting anyone.
    CollisionHitConfirm = 1,
    CollisionGuardContact = 2,
    CollisionReversalContact = 3,
    CollisionClashInterrupted = 4,
    CollisionClashOverpowered = 5,
    CollisionGrazed = 6,
    CollisionHitBelowReactionThreshold = 7,
    CollisionClashResisted = 8,
    CollisionHitObject = 9
};

#define AS_DOUBLE(x) static_cast<double>(x)
#define MOVE() motion_004.set_components(params_35c[SpawnParamHeading],params_35c[SpawnParamSpeed])
#define STEP() { x_ec+=facing_104*velocity_x_f4;y_f0+=velocity_y_f8; }
#define RETIRE() {--lifetime_34c;return;}
#define FRAME_EXIT() {if(advance_frame())--lifetime_34c;return;}
#define OUTSIDE(xh,xl,yh,yl) (x_ec>xh || x_ec<xl || y_f0>yh || y_f0<yl)
#define CONTACT2468                                                       \
    (field_190 == th123::CollisionGuardContact ||     \
     field_190 == th123::CollisionClashInterrupted || \
     field_190 == th123::CollisionGrazed ||           \
     field_190 == th123::CollisionClashResisted)
#define CONTACT24768                                                               \
    (field_190 == th123::CollisionGuardContact ||              \
     field_190 == th123::CollisionClashInterrupted ||          \
     field_190 == th123::CollisionHitBelowReactionThreshold || \
     field_190 == th123::CollisionGrazed ||                    \
     field_190 == th123::CollisionClashResisted)
#define PARENTED(a, l, c)                                                                        \
    spawn_parented(a, x_ec, y_f0, static_cast<unsigned char>(facing_104), \
                                  l, payload, c)
#define random_float(limit) static_cast<float>(static_cast<unsigned>(selector_random_roll(limit)))

__forceinline void SakuyaObjectUpdateView::advance_orbit()
{
 params_35c[SpawnParamHeading] += 10.0;
 if (params_35c[SpawnParamHeading] > 360.0f) params_35c[SpawnParamHeading] -= 360.0;

 double facing_value = facing_104;
 x_ec = static_cast<float>(
     lookup_orientation_cosine_quantized_abs(params_35c[SpawnParamHeading]) * field_378 * facing_value +
     (facing_value * owner_398->velocity_x_f4 + owner_398->x_ec));

 y_f0 = static_cast<float>(
     lookup_orientation_sine_quantized_abs(params_35c[SpawnParamHeading]) * field_378 * 0.25 +
     (owner_398->y_f0 + 125.0 + owner_398->velocity_y_f8));

 if (params_35c[SpawnParamHeading] >= 0.0f && params_35c[SpawnParamHeading] <= 180.0f) {
  byte_358 = -1;
 } else {
  byte_358 = 1;
 }
}



static __forceinline void spawn_close_up_magic_child(
    SakuyaObjectUpdateView &object, const float (&parameters)[3])
{
 object.owner_398->spawn_owned_object_via_manager(
     SakuyaObjectCloseUpMagicChild, object.x_ec, object.y_f0, static_cast<unsigned char>(object.facing_104),
     -1, parameters, 3);
}

static __forceinline void spawn_night_mist_murderer_child(
    SakuyaObjectUpdateView &object, const float (&parameters)[4])
{
 object.spawn_unparented(SakuyaObjectNightMistMurderer, object.x_ec, object.y_f0,
                         static_cast<unsigned char>(object.facing_104), 1,
                         parameters, 4);
}

static __forceinline void advance_fade_scale(SakuyaObjectUpdateView &object)
{
 float const scale = object.scale_x_11c;
 object.scale_x_11c = scale + object.field_378;
 object.field_378 -= static_cast<double>(0.1f);
 if (object.field_378 <= 0.02f) object.field_378 = 0.02f;
}

void SakuyaObjectUpdateView::update_action_state()
{
 float *params;
 switch(action_id_13c) {
 case SakuyaObjectShot6B:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  if(sequence_index_13e<=2){
   if(frame_index_140==0 && emit_repeated(ScatterOnOwnerHit,0,2))RETIRE();
   if(frame_index_140<=1)MOVE();else velocity_y_f8-=0.5;
   params_35c[1]+=0.5;
   if(frame_index_140==0){
    if(field_190==6||field_190==2||field_190==4||field_190==8){
     owner_398->dispatch_character_wave_handle(3);
     set_sequence_frame(2);
     velocity_x_f4=-velocity_x_f4*(0.5-random_float(30)*AS_DOUBLE(0.01f));
     velocity_y_f8=static_cast<float>(random_float(30)*AS_DOUBLE(0.1f))+5.0;
     return;
    }
    if(field_190!=0){
     next_sequence_frame();
     return;
    }
   }
   if(frame_index_140==1){
    if(color_a_113>15)color_a_113-=15; else RETIRE();
   }
   if(frame_index_140==2){
    rotation_12c-=30.0;
    velocity_y_f8-=0.5;
    if(color_a_113>10)color_a_113-=10; else RETIRE();
   }
  }
  if(sequence_index_13e==3 || sequence_index_13e==7) {
   if(!related_39c)RETIRE();facing_104=related_39c->facing_104;if(related_39c->frame_index_140!=0)RETIRE();
   x_ec=related_39c->x_ec;y_f0=related_39c->y_f0;facing_104=related_39c->facing_104;
  }
  if(sequence_index_13e>=4 && sequence_index_13e<=6) {
   if(frame_index_140<2 && emit_repeated(ScatterOnOwnerHit,0,4))RETIRE();
   if(frame_timer_142==0 && frame_index_140==0)replace_secondary(994,4.0f,5,2,2);
   if (frame_index_140 < 2 && (field_190 == th123::CollisionGuardContact ||
                           field_190 == th123::CollisionClashInterrupted ||
                           field_190 == th123::CollisionClashResisted)) {
       owner_398->dispatch_character_wave_handle(3);
       set_sequence_frame(2);
       release_secondary();
       velocity_x_f4 = -velocity_x_f4 * (0.5 - random_float(30) * AS_DOUBLE(0.01f));
       velocity_y_f8 = static_cast<float>(random_float(30) * AS_DOUBLE(0.1f)) + 5.0;
   }
   if (frame_index_140 == 2) {
    rotation_12c -= 30.0;
    velocity_y_f8 -= 0.5;
    if(color_a_113>10)color_a_113-=10; else RETIRE();
   }
  }
  STEP();if(OUTSIDE(1380.0f,-100.0,1000.0,-160.0f))RETIRE();
  if(advance_frame())--lifetime_34c;if(frame_timer_142==0 && frame_index_140==2)--lifetime_34c;return;
 case SakuyaObjectShotCA:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  switch(sequence_index_13e){case 0:case 1:case 2: {
   if(frame_index_140<2 && emit_repeated(ScatterOnOwnerHit,0,4))RETIRE();
   if(frame_timer_142==0 && frame_index_140==0)replace_secondary(994,4.0f,10,2,2);
   if(frame_index_140<2) {
    advance_six(10);
    if (CONTACT2468) {
        byte_194 = 0;
        set_sequence_frame(2);
        owner_398->dispatch_character_wave_handle(3);
        time_counter_144 = 0;
        release_secondary();
        velocity_x_f4 = -velocity_x_f4 * 0.5;
        velocity_y_f8 = static_cast<float>(random_float(30) * AS_DOUBLE(0.1f)) + 5.0;
        return;
    }
   }
   if (frame_index_140 == 2) {
    rotation_12c -= 30.0;
    velocity_y_f8 -= 0.5;
    if(color_a_113>10)color_a_113-=10; else RETIRE();
   }
  } break; case 3: {
      if (!related_39c)
          RETIRE();
      facing_104 = related_39c->facing_104;
      if (related_39c->frame_index_140 != 0)
          RETIRE();
      x_ec = related_39c->x_ec;
      y_f0 = related_39c->y_f0;
      facing_104 = related_39c->facing_104;
  }
  break;}
  STEP();if(OUTSIDE(1380.0f,-100.0,1000.0,-160.0f))RETIRE();
  if(advance_frame())--lifetime_34c;if(frame_timer_142==0 && frame_index_140==2)--lifetime_34c;return;
 case SakuyaObjectShot2C:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  switch(sequence_index_13e){case 0:case 1:case 2: {
   if(frame_timer_142==0 && frame_index_140==0)replace_secondary(994,4.0f,10,2,2);
   if(frame_index_140<=2 && emit_repeated(ScatterOnOwnerHit,2,5))RETIRE();
   if(frame_index_140<3) {
    advance_six(5);
    if (CONTACT2468) {
        byte_194 = 0;
        set_sequence_frame(4);
        owner_398->dispatch_character_wave_handle(3);
        release_secondary();
        velocity_x_f4 = -velocity_x_f4 * (0.5 - random_float(30) * AS_DOUBLE(0.01f));
        velocity_y_f8 = static_cast<float>(random_float(30) * AS_DOUBLE(0.05f)) + 5.0;
    }
    if(frame_index_140==0 || frame_index_140==2)MOVE();
    if(frame_index_140==1)motion_004.set_components(params_35c[SpawnParamHeading],static_cast<float>(params_35c[SpawnParamSpeed]*AS_DOUBLE(0.05f)));
   }
   if(frame_index_140==4) {rotation_12c-=30.0;velocity_y_f8-=0.5;if(color_a_113>10)color_a_113-=10; else RETIRE();}
  } break; case 3: {
      if (!related_39c)
          RETIRE();
      facing_104 = related_39c->facing_104;
      if (related_39c->frame_index_140 != 2)
          RETIRE();
      x_ec = related_39c->x_ec;
      y_f0 = related_39c->y_f0;
      facing_104 = related_39c->facing_104;
  }
  break;}
  STEP();if(OUTSIDE(1380.0f,-100.0,1000.0,-160.0f))RETIRE();
  if(advance_frame())--lifetime_34c;if(frame_timer_142==0 && frame_index_140==3)--lifetime_34c;
  if (sequence_index_13e <= 2 && frame_timer_142 == 0 && frame_index_140 == 2) {
      replace_secondary(994, 4.0f, 10, 2, 2);
      float payload[3] = {params_35c[SpawnParamHeading], 0, 3};
      PARENTED(SakuyaObjectShot2C, -1, 3);
  }
  return;
 case SakuyaObjectShotCB:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  // VC8 shares the frame-index-1 update while retaining both alpha calls.
  switch(sequence_index_13e) {
  case 0:case 1:
   if(frame_index_140==0 && emit_repeated(ScatterOnOwnerHit,0,3))RETIRE();
   if(frame_timer_142==0 && frame_index_140==0)replace_secondary(994,4.0f,10,2,2);
   if(frame_index_140==0) {
       if (CONTACT24768) {
           release_secondary();
           set_sequence_frame(1);
           owner_398->dispatch_character_wave_handle(3);
           time_counter_144 = 0;
           velocity_x_f4 = -velocity_x_f4;
           velocity_y_f8 = static_cast<float>(random_float(40) * AS_DOUBLE(0.1f) + 6.0);
           return;
       }
    if (byte_194 <= 0) {
     field_37c -= 20.0;
     color_a_113 = static_cast<unsigned char>(field_37c);
     if (field_37c < 0) RETIRE();
     set_secondary_alpha(static_cast<unsigned char>(field_37c));
    } else if (sequence_index_13e == 0 && velocity_y_f8 < 0 &&
               y_f0 <= stage_surface_height()) {
        owner_398->dispatch_character_wave_handle(3);
        velocity_y_f8 = -velocity_y_f8;
        field_190 = 0;
        next_sequence_block();
        rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
    }
   }
   if (frame_index_140 == 1) {
    rotation_12c += 30.0;
    velocity_y_f8 -= 0.5;
    if (y_f0 + velocity_y_f8 <= 0 && velocity_y_f8 < 0)
     velocity_y_f8 = -velocity_y_f8 * 0.5;
    if (time_counter_144 >= 30) {
     if(color_a_113>20)color_a_113-=20; else RETIRE();
    }
   }
   goto step_shot_cb;
  case 2:
      if (!related_39c)
          RETIRE();
      facing_104 = related_39c->facing_104;
      x_ec = related_39c->x_ec;
      y_f0 = related_39c->y_f0;
      rotation_12c = related_39c->rotation_12c;
      if (!(related_39c->frame_index_140 <= 0 && related_39c->byte_194 > 0)) {
          if (color_a_113 < 20)
              goto retire_inline;
          color_a_113 -= 20;
      }
   goto step_shot_cb;
  case 3:case 4:
   if(frame_index_140==0 && emit_repeated(ScatterOnOwnerHit,0,3))RETIRE();
   if(frame_timer_142==0 && frame_index_140==0)replace_secondary(994,4.0f,10,2,2);
   if(frame_index_140==0) {
       if (CONTACT24768) {
           release_secondary();
           next_sequence_frame();
           owner_398->dispatch_character_wave_handle(3);
           time_counter_144 = 0;
           velocity_x_f4 = -velocity_x_f4;
           velocity_y_f8 = static_cast<float>(random_float(40) * AS_DOUBLE(0.1f) + 6.0);
           return;
       }
    if (byte_194 <= 0) {
     field_37c -= 20.0;
     color_a_113 = static_cast<unsigned char>(field_37c);
     if (field_37c < 0) RETIRE();
     set_secondary_alpha(static_cast<unsigned char>(field_37c));
    }
    else if(sequence_index_13e==3) {
        if (facing_104 * velocity_x_f4 > 0 && x_ec >= g_battle_camera.viewport_right) {
            owner_398->dispatch_character_wave_handle(3);
            velocity_x_f4 = -velocity_x_f4;
            field_190 = 0;
            next_sequence_block();
            rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
        }
        if (facing_104 * velocity_x_f4 < 0 && x_ec <= g_battle_camera.viewport_left) {
            owner_398->dispatch_character_wave_handle(3);
            velocity_x_f4 = -velocity_x_f4;
            field_190 = 0;
            next_sequence_block();
            rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
        }
    }
   }
   if (frame_index_140 == 1) {
    rotation_12c += 30.0;
    velocity_y_f8 -= 0.5;
    if (y_f0 + velocity_y_f8 <= 0 && velocity_y_f8 < 0)
     velocity_y_f8 = -velocity_y_f8 * 0.5;
    if (time_counter_144 >= 30) {
     if(color_a_113>20)color_a_113-=20; else RETIRE();
    }
   }
   goto step_shot_cb;
  default:goto step_shot_cb;
  }
 step_shot_cb:
  STEP();
  if (advance_frame()) {
  retire_inline:
   --lifetime_34c;
   return;
  }
  return;
 case 804: {
  if (field_190 == th123::CollisionClashOverpowered ||
      (owner_398->action_id_13c > FighterLastBeforeHitReaction && owner_398->action_id_13c < FighterStandingGuardFirst &&
       sequence_index_13e == 0)) {
   --lifetime_34c;
   return;
  }

  if (time_counter_144 == 0 && frame_timer_142 == 0 &&
      frame_index_140 == 0 && sequence_index_13e == 0) {
   byte_194 = 1;
   word_36c = 0;
  }

  if (sequence_index_13e == 0) {
   if (frame_index_140 == 0) {
    rotation_12c -= 30.0;
    params_35c[SpawnParamSpeed] -= 2.5;
    if (params_35c[SpawnParamSpeed] < 0) params_35c[SpawnParamSpeed] = 0;
   }
   if (frame_index_140 == 1) {
    if (frame_timer_142 == 0) {
     replace_secondary(994, 6.0f, 20, 1, 2);
     turn_heading(0, 180.0f, 100.0f);
    }
    params_35c[SpawnParamSpeed] += 2.5;
    rotation_12c = params_35c[SpawnParamHeading];
    motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
    if (field_190 == th123::CollisionGrazed) {
     ++byte_194;
     field_190 = 0;
    }
    if (field_190 != 0) {
     if (byte_194 > 0) {
      field_190 = 0;
     } else {
      next_sequence_block();
      scale_y_120 = scale_x_11c = 2.0f;
     }
    }
   }
   motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
   x_ec += facing_104 * velocity_x_f4;
   y_f0 += velocity_y_f8;
   if (frame_index_140 == 1) {
    float payload[3] = {params_35c[SpawnParamHeading], 0, 2};
    owner_398->spawn_owned_object_via_manager(804, x_ec, y_f0, static_cast<unsigned char>(facing_104),
                           -1, payload, 3);
   }
  }

  if (sequence_index_13e == 1) {
   scale_x_11c += AS_DOUBLE(0.1f);
   scale_y_120 *= AS_DOUBLE(0.65f);
   motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
   x_ec += facing_104 * velocity_x_f4;
   y_f0 += velocity_y_f8;
  }
  if (x_ec > 1680.0 || x_ec < -400.0 || y_f0 > 960.0 || y_f0 < -120.0) {
   --lifetime_34c;
   return;
  }
  if (advance_frame()) --lifetime_34c;
  if (time_counter_144 == 0 && frame_timer_142 == 0 &&
      frame_index_140 == 0 && sequence_index_13e == 1) {
   --lifetime_34c;
  }
  if (time_counter_144 == 0 && frame_timer_142 == 0 &&
      frame_index_140 == 0 && sequence_index_13e == 2) {
   --lifetime_34c;
  }
  return;
 }
 case SakuyaObjectCloseUpMagicChild: {
  if (field_190 == th123::CollisionClashOverpowered ||
      (owner_398->action_id_13c > FighterLastBeforeHitReaction && owner_398->action_id_13c < FighterStandingGuardFirst &&
       frame_index_140 < 2)) {
   --lifetime_34c;
   return;
  }
  if (time_counter_144 == 0 && frame_timer_142 == 0 &&
      frame_index_140 == 0 && sequence_index_13e == 0) {
   byte_194 = 1;
   word_36c = 25;
   word_36e = 0;
  }

  if (sequence_index_13e == 0) {
   word_36e += word_36c;
   word_36c -= 5;
   if (word_36c < 0) word_36c = 0;

   SakuyaUpdateFighterView *owner = owner_398;
   double cosine = lookup_orientation_cosine_quantized_abs(params_35c[SpawnParamHeading]);
   x_ec = cosine * word_36e * facing_104 + owner->x_ec;
   double owner_y = owner->y_f0;
   y_f0 = owner_y - lookup_orientation_sine_quantized_abs(params_35c[SpawnParamHeading]) * word_36e + 130.0;

   if (owner_398->action_id_13c == SakuyaSkillMagicStarSword && owner_398->sequence_index_13e == 2) {
    next_sequence_block();
    replace_secondary(994, 6.0f, 10, 1, 2);
   }
   if (owner_398->action_id_13c != SakuyaSkillMagicStarSword) select_sequence(2);

   float payload[3] = {params_35c[SpawnParamHeading], 0, 3};
   spawn_close_up_magic_child(*this, payload);
  }

  if (sequence_index_13e == 1) {
   motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
   params_35c[SpawnParamSpeed] += 1.0;
   x_ec += facing_104 * velocity_x_f4;
   y_f0 += velocity_y_f8;

   float payload[3] = {params_35c[SpawnParamHeading], 0, 3};
   spawn_close_up_magic_child(*this, payload);
   if (field_190 == th123::CollisionGrazed) {
    ++byte_194;
    field_190 = 0;
   }
   if (field_190 != 0) {
    if (byte_194 > 0) {
     field_190 = 0;
    } else {
     next_sequence_block();
    }
   }
  }

  if (sequence_index_13e == 2) {
   release_secondary();
   if (color_a_113 <= 10) {
    --lifetime_34c;
    return;
   }
   color_a_113 -= 10;
  }
  if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 960.0 || y_f0 < -120.0) {
   --lifetime_34c;
   return;
  }
  if (advance_frame()) --lifetime_34c;
  if (time_counter_144 == 0 && frame_timer_142 == 0 &&
      frame_index_140 == 0 && sequence_index_13e == 3) {
   --lifetime_34c;
  }
  return;
 }
 case SakuyaObjectCloseUpMagic:
  if(sequence_index_13e<=1) {
      if (owner_398->action_id_13c < FighterSkillActionFirst ||
          owner_398->action_id_13c > SakuyaSkillCloseUpMagic + SkillAirborneStrong ||
          sequence_index_13e > 2) {
          if (color_a_113 > 20)
              color_a_113 -= 20;
          else
              RETIRE();
      } else {
          x_ec = facing_104 * owner_398->velocity_x_f4 + owner_398->x_ec;
          y_f0 = owner_398->velocity_y_f8 + owner_398->y_f0;
      }
   rotation_12c+=10.0;
  }
  if(sequence_index_13e==2){rotation_12c-=40.0;field_378+=15.0;if(field_378>params_35c[SpawnParamRadius1])field_378=params_35c[SpawnParamRadius1];
      if (owner_398->action_id_13c < FighterSkillActionFirst ||
          owner_398->action_id_13c > SakuyaSkillCloseUpMagic + SkillAirborneStrong ||
          owner_398->sequence_index_13e > 2) {
          advance_orbit();
          if(color_a_113>20)color_a_113-=20; else RETIRE();
      } else {
          advance_orbit();
      }
  }
  if(sequence_index_13e==3){rotation_12c-=20.0;field_378+=15.0;if(field_378>params_35c[SpawnParamRadius1])field_378=params_35c[SpawnParamRadius1];
      if (owner_398->action_id_13c < FighterSkillActionFirst ||
          owner_398->action_id_13c > SakuyaSkillCloseUpMagic + SkillAirborneStrong ||
          owner_398->sequence_index_13e > 2) {
          advance_orbit();
          if(color_a_113>20)color_a_113-=20; else RETIRE();
      } else {
          advance_orbit();
      }
  }
  if(advance_frame())--lifetime_34c;if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1)--lifetime_34c;return;
 case SakuyaObjectBounceNoBounce:
  if(field_190==th123::CollisionClashOverpowered || is_outside_wide())RETIRE();
  if(sequence_index_13e<=2 && frame_index_140<2 && emit_repeated(ScatterOnOwnerHit,0,3))RETIRE();
  if(sequence_index_13e==0 || sequence_index_13e==1 || sequence_index_13e==2) {
   if(frame_index_140==0) {
       if (CONTACT24768) {
           next_sequence_frame();
           owner_398->dispatch_character_wave_handle(3);
           time_counter_144 = 0;
           velocity_x_f4 = -velocity_x_f4 * 0.5;
           velocity_y_f8 = static_cast<float>(random_float(40) * AS_DOUBLE(0.1f) + 6.0);
           return;
       }
    if(byte_194<=0){field_37c-=20.0;color_a_113=static_cast<unsigned char>(field_37c);if(field_37c<0)RETIRE();}
    else if(sequence_index_13e<2) {
        if (facing_104 * velocity_x_f4 > 0 && x_ec >= g_battle_camera.viewport_right) {
            velocity_x_f4 = -velocity_x_f4;
            owner_398->dispatch_character_wave_handle(3);
            field_190 = 0;
            next_sequence_block();
            rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
        }
        if (facing_104 * velocity_x_f4 < 0 && x_ec <= g_battle_camera.viewport_left) {
            velocity_x_f4 = -velocity_x_f4;
            owner_398->dispatch_character_wave_handle(3);
            field_190 = 0;
            next_sequence_block();
            rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
        }
        if (velocity_y_f8 > 0 && y_f0 >= g_battle_camera.viewport_top) {
            velocity_y_f8 = -velocity_y_f8;
            owner_398->dispatch_character_wave_handle(3);
            field_190 = 0;
            next_sequence_block();
            rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
        }
    }
   }
   if (frame_index_140 == 1) {
       rotation_12c += 30.0;
       velocity_y_f8 -= 0.5;
       if (y_f0 + velocity_y_f8 <= 0 && velocity_y_f8 < 0)
           velocity_y_f8 = -velocity_y_f8 * 0.5;
       if (time_counter_144 >= 30) {
           if(color_a_113>20)color_a_113-=20; else RETIRE();
       }
   }
  }
  if (sequence_index_13e == 3) {
      if (!related_39c)
          RETIRE();
      facing_104 = related_39c->facing_104;
      x_ec = related_39c->x_ec;
      y_f0 = related_39c->y_f0;
      rotation_12c = related_39c->rotation_12c;
      if (related_39c->byte_194 <= 0) {
          if (color_a_113 < 20)
              RETIRE();
          color_a_113 -= 20;
      }
      if (related_39c->frame_index_140 > 0)
          RETIRE();
  }
  STEP();FRAME_EXIT();
 case SakuyaObjectMagicStarSword:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==0)replace_secondary(994,6.0f,30,2,2);
  if (sequence_index_13e == 0) {
      if (frame_index_140 == 0) {
          if (emit_repeated(ScatterOnOwnerHit, 2, 2))
              RETIRE();
          MOVE();
          advance_six(10);
          if (field_190 == th123::CollisionGuardContact ||
              field_190 == th123::CollisionClashInterrupted ||
              field_190 == th123::CollisionHitBelowReactionThreshold ||
              field_190 == th123::CollisionClashResisted) {
              release_secondary();
              next_sequence_frame();
              owner_398->dispatch_character_wave_handle(3);
              time_counter_144 = 0;
              velocity_x_f4 = -velocity_x_f4 * 0.25;
              velocity_y_f8 = static_cast<float>(random_float(40) * AS_DOUBLE(0.1f) + 6.0);
              return;
          }
      } else {
          velocity_y_f8 -= AS_DOUBLE(0.35f);
          rotation_12c -= 30.0;
          if(color_a_113>10)color_a_113-=10; else RETIRE();
      }
  }
  if (sequence_index_13e == 1) {
      if (!related_39c)
          RETIRE();
      facing_104 = related_39c->facing_104;
      x_ec = related_39c->x_ec;
      y_f0 = related_39c->y_f0;
      rotation_12c = related_39c->rotation_12c;
      if (related_39c->frame_index_140 > 0)
          RETIRE();
  }
  STEP();if(OUTSIDE(1680.0,-400.0,1000.0,-160.0f))RETIRE();
  if(advance_frame())--lifetime_34c;if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1)--lifetime_34c;return;
 case SakuyaObjectVanishingEverythingB:
  if (sequence_index_13e <= 5) {
   velocity_y_f8 -= AS_DOUBLE(0.1f);
   y_f0 += velocity_y_f8;
   x_ec += facing_104 * velocity_x_f4;
   if (word_36c < 5) rotation_12c += word_372;
   if (word_36c > 4) rotation_12c -= word_372;
   if (word_36e < 5) rotation_x_124 += word_374;
   if (word_36e > 4) rotation_x_124 -= word_374;
   if (word_370 < 5) rotation_y_128 += word_374;
   if (word_370 > 4) rotation_y_128 -= word_374;
   if(color_a_113>8)color_a_113-=8; else RETIRE();
  }
  if (sequence_index_13e == 6 || sequence_index_13e == 7) {
      velocity_x_f4 *= AS_DOUBLE(0.9f);
      y_f0 += velocity_y_f8;
      x_ec += facing_104 * velocity_x_f4;
      if (frame_index_140 > 0) {
          if(color_a_113>10)color_a_113-=10; else RETIRE();
      }
  }
  if (sequence_index_13e == 8) {
      field_378 -= AS_DOUBLE(0.2f);
      if (field_378 < 0.001f)
          field_378 = 0.01f;
      {float scale=scale_x_11c;scale_y_120=scale_x_11c=scale+field_378;}
      if (time_counter_144 >= 5) {
          if(color_a_113>10)color_a_113-=10; else RETIRE();
      }
  }
  if (sequence_index_13e == 9 || sequence_index_13e == 10) {
      velocity_x_f4 *= AS_DOUBLE(0.9f);
      y_f0 += velocity_y_f8;
      x_ec += facing_104 * velocity_x_f4;
      if(color_a_113>20)color_a_113-=20; else RETIRE();
  }
  FRAME_EXIT();
 case SakuyaObjectPropellingSilver:
  switch(sequence_index_13e){
  case 0:
   if(emit_repeated(ScatterOnOwnerHit,0,2))RETIRE();
   rotation_12c-=27.0;
   if(frame_index_140<=1){
    if(word_372==0){
     field_378=params_35c[1]+field_378;
     params_35c[1]-=0.5;
     if(params_35c[1]<=1.0f)params_35c[1]=1.0f;
    }else{
     params_35c[1]-=0.5;
     field_378=params_35c[1]+field_378;
     if(field_378<=0.0f)field_378=0.0f;
    }
    field_37c+=facing_104*3;
    x_ec=lookup_orientation_cosine_quantized_abs(field_37c+params_35c[0])*field_378+word_36c;
    y_f0=lookup_orientation_sine_quantized_abs(params_35c[0]+field_37c)*field_378+word_36e;
    if(frame_index_140==1){
     if(frame_timer_142==0){
      float child[3]={0.0f,0.0f,1.0f};
      spawn_parented(815,x_ec,y_f0,facing_104,1,child,3);
     }
     if(params_35c[0]==0.0f && facing_104==1 && field_190!=0){
      if(++word_374>=5){
       word_374=0;
       field_190=0;
      }
     }
     if(time_counter_144>=owner_398->skill_levels_6a4[4]*15+static_cast<int>(params_35c[3]))word_372=1;
     if(byte_194<=0 || (field_378<=0.0f && word_372!=0)
        || ((owner_398->action_id_13c==505||owner_398->action_id_13c==506)
            && owner_398->sequence_index_13e==0 && owner_398->frame_index_140==0)){
      set_sequence_frame(3);
      owner_398->dispatch_character_wave_handle(3);
      time_counter_144=0;
      velocity_x_f4=static_cast<float>(static_cast<unsigned>(selector_random_roll(16)-8));
      velocity_y_f8=random_float(40)*AS_DOUBLE(0.1f)+6.0;
      return;
     }
    }
   }
   if(frame_index_140==2||frame_index_140==3){
    if(frame_timer_142==0 && frame_index_140==2){
     velocity_x_f4=static_cast<float>(static_cast<unsigned>(selector_random_roll(16)-8));
     velocity_y_f8=random_float(40)*AS_DOUBLE(0.1f)+6.0;
    }
    velocity_y_f8-=0.35f;
    rotation_12c+=10.0;
    x_ec=facing_104*velocity_x_f4+x_ec;
    y_f0=y_f0+velocity_y_f8;
    if(color_a_113>10)color_a_113-=10; else RETIRE();
   }
   break;
  case 1:{
   rotation_12c-=30.0;
   field_378+=15.0;
   if(!related_39c)RETIRE();
   float child[3]={rotation_12c,0.0f,5.0f};
   spawn_unparented(815,x_ec,y_f0,facing_104,1,child,3);
   facing_104=related_39c->facing_104;
   x_ec=facing_104*related_39c->velocity_x_f4+related_39c->x_ec;
   y_f0=related_39c->velocity_y_f8+related_39c->y_f0;
   if(related_39c->frame_index_140!=1)RETIRE();
   break;
  }
  case 2:
   {float scale=scale_x_11c;scale_x_11c=scale+field_378;}
   field_378-=AS_DOUBLE(0.1f);
   if(field_378<=0.02f)field_378=0.02f;
   if(time_counter_144<=3)scale_y_120+=0.5;
   else scale_y_120*=AS_DOUBLE(0.9f);
   if(time_counter_144>=5){
    if(color_g_111>=10){
     color_g_111-=10;
     color_b_110-=10;
    }else{
     color_g_111=0;
     color_b_110=0;
     if(color_a_113>=10)color_a_113-=10; else RETIRE();
    }
   }
   break;
  case 3:case 4:
   {float scale=scale_x_11c;scale_x_11c=scale+field_378;}
   field_378-=AS_DOUBLE(0.1f);
   if(field_378<=0.02f)field_378=0.02f;
   scale_y_120=scale_x_11c;
   {float angle=rotation_12c;rotation_12c=angle+params_35c[1];}
   params_35c[1]*=AS_DOUBLE(0.95f);
   if(time_counter_144>=5){
    if(color_g_111>=10){
     color_g_111-=10;
     color_b_110-=10;
    }else{
     color_g_111=0;
     color_b_110=0;
     if(color_a_113>=10)color_a_113-=10; else RETIRE();
    }
   }
   break;
  case 5:
   rotation_12c-=30.0;
   scale_y_120=scale_x_11c=scale_x_11c+0.25;
   if(color_a_113>=45)color_a_113-=45; else RETIRE();
   color_b_110-=45;
   color_g_111-=45;
   break;
  }
  if(advance_frame())--lifetime_34c;
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1)--lifetime_34c;
  return;
 case SakuyaObjectSquareRicochet:
  if(field_190==th123::CollisionClashOverpowered
     || (sequence_index_13e<=2 && frame_index_140<2 && emit_repeated(ScatterOnOwnerAirHit,3,5)))RETIRE();
  if(sequence_index_13e==0||sequence_index_13e==1||sequence_index_13e==2){
   if(frame_timer_142==0 && frame_index_140==0)replace_secondary(994,6.0f,40,2,2);
   if(frame_index_140==0){
    if(advance_six(15))byte_194=0;
    if(owner_398->skill_levels_6a4[5]<=1 && field_190!=0)byte_194=0;
    if((field_190==2||field_190==4||field_190==7||field_190==6||field_190==8) && byte_194<=0){
     next_sequence_frame();
     owner_398->dispatch_character_wave_handle(3);
     release_secondary();
     time_counter_144=0;
     velocity_x_f4=-velocity_x_f4;
     velocity_y_f8=random_float(40)*AS_DOUBLE(0.1f)+6.0;
     return;
    }
    if(byte_194>0 && !OUTSIDE(1380.0f,-100.0,900.0,-200.0)){
     if(sequence_index_13e<=2 && byte_194>1){
     if(facing_104*velocity_x_f4>0.0 && x_ec>=g_battle_camera.viewport_right){
      owner_398->dispatch_character_wave_handle(3);
      velocity_x_f4=-velocity_x_f4;
      if(field_190==0)--byte_194;
      field_190=0;
      rotation_12c=-atan2_degrees(velocity_y_f8,velocity_x_f4);
     }
     if(facing_104*velocity_x_f4<0.0 && x_ec<=g_battle_camera.viewport_left){
      owner_398->dispatch_character_wave_handle(3);
      velocity_x_f4=-velocity_x_f4;
      if(field_190==0)--byte_194;
      field_190=0;
      rotation_12c=-atan2_degrees(velocity_y_f8,velocity_x_f4);
     }
     if(velocity_y_f8>0.0f && y_f0>=g_battle_camera.viewport_top){
      owner_398->dispatch_character_wave_handle(3);
      velocity_y_f8=-velocity_y_f8;
      if(field_190==0)--byte_194;
      field_190=0;
      rotation_12c=-atan2_degrees(velocity_y_f8,velocity_x_f4);
     }
     if(velocity_y_f8<0.0f && y_f0<=g_battle_camera.viewport_bottom){
      owner_398->dispatch_character_wave_handle(3);
      velocity_y_f8=-velocity_y_f8;
      if(field_190==0)--byte_194;
      field_190=0;
      rotation_12c=-atan2_degrees(velocity_y_f8,velocity_x_f4);
     }
     }
    }else{
      field_37c-=20.0;
      color_a_113=static_cast<unsigned char>(field_37c);
      if(field_37c<0.0f)RETIRE();
      set_secondary_alpha(static_cast<unsigned char>(field_37c));
    }
   }
   if(frame_index_140==1){
    rotation_12c+=30.0;
    velocity_y_f8-=0.5;
    if(y_f0+velocity_y_f8<=0.0 && velocity_y_f8<0.0f)velocity_y_f8=-velocity_y_f8*0.5;
    if(time_counter_144>=30){
     if(color_a_113>20)color_a_113-=20; else RETIRE();
    }
   }
  }
  if(sequence_index_13e==3||sequence_index_13e==7){
   if(!related_39c)RETIRE();
   facing_104=related_39c->facing_104;
   x_ec=facing_104*related_39c->velocity_x_f4+related_39c->x_ec;
   y_f0=related_39c->velocity_y_f8+related_39c->y_f0;
   rotation_12c=related_39c->rotation_12c;
   if(related_39c->byte_194<=0){
    if(color_a_113<20)RETIRE();
    color_a_113-=20;
   }
   if(related_39c->frame_index_140>0)RETIRE();
   if(sequence_index_13e==3 && related_39c->sequence_index_13e==6){
    select_sequence(7);
    return;
   }
  }
  if(sequence_index_13e==4||sequence_index_13e==5||sequence_index_13e==6){
   if(frame_index_140<2 && emit_repeated(ScatterOnOwnerAirHit,3,5))RETIRE();
   if(frame_index_140==0){
    if(advance_six(15))byte_194=0;
    if((field_190==2||field_190==4||field_190==7||field_190==6||field_190==8)){
     if(field_190==6||field_190==4)byte_194=0;
     if(field_190==8)field_190=0;
     if(field_190!=0){
      if(++word_374>=0){
       word_374=0;
       field_190=0;
      }
     }
     if(byte_194<=0){
      next_sequence_frame();
      owner_398->dispatch_character_wave_handle(3);
      release_secondary();
      time_counter_144=0;
      velocity_x_f4*=-0.25;
      velocity_y_f8=random_float(40)*AS_DOUBLE(0.1f)+6.0;
      return;
     }
    }
    if(field_190==1){
     if(++word_374>=1){
      word_374=0;
      field_190=0;
     }
    }
    if(byte_194>0 && !OUTSIDE(1380.0f,-100.0,900.0,-600.0f)){
     if(sequence_index_13e==4||sequence_index_13e==5){
       if(facing_104*velocity_x_f4>0.0 && x_ec>=g_battle_camera.viewport_right){
        owner_398->dispatch_character_wave_handle(3);
        velocity_x_f4=-velocity_x_f4;
        rotation_12c=-atan2_degrees(velocity_y_f8,velocity_x_f4);
        next_sequence_block();
        if(sequence_index_13e==6){
         replace_secondary(994,6.0f,20,2,2);
         velocity_x_f4*=2.0;
         velocity_y_f8*=2.0;
         field_378=velocity_x_f4;
         field_37c=velocity_y_f8;
         params_35c[0]=rotation_12c;
         params_35c[1]=30.0f;
         turn_heading(0.0f,30.0f,100.0f);
         motion_004.set_components(params_35c[0],params_35c[1]);
         rotation_12c=params_35c[0];
        }
        field_190=0;
        return;
       }
       else if(facing_104*velocity_x_f4<0.0 && x_ec<=g_battle_camera.viewport_left){
        owner_398->dispatch_character_wave_handle(3);
        velocity_x_f4=-velocity_x_f4;
        rotation_12c=-atan2_degrees(velocity_y_f8,velocity_x_f4);
        next_sequence_block();
        if(sequence_index_13e==6){
         replace_secondary(994,6.0f,20,2,2);
         velocity_x_f4*=2.0;
         velocity_y_f8*=2.0;
         field_378=velocity_x_f4;
         field_37c=velocity_y_f8;
         params_35c[0]=rotation_12c;
         params_35c[1]=30.0f;
         turn_heading(0.0f,30.0f,100.0f);
         motion_004.set_components(params_35c[0],params_35c[1]);
         rotation_12c=params_35c[0];
        }
        field_190=0;
        return;
       }
       else if(velocity_y_f8>0.0f && y_f0>=g_battle_camera.viewport_top){
        owner_398->dispatch_character_wave_handle(3);
        velocity_y_f8=-velocity_y_f8;
        rotation_12c=-atan2_degrees(velocity_y_f8,velocity_x_f4);
        next_sequence_block();
        if(sequence_index_13e==6){
         replace_secondary(994,6.0f,20,2,2);
         velocity_x_f4*=2.0;
         velocity_y_f8*=2.0;
         field_378=velocity_x_f4;
         field_37c=velocity_y_f8;
         params_35c[0]=rotation_12c;
         params_35c[1]=30.0f;
         turn_heading(0.0f,30.0f,100.0f);
         motion_004.set_components(params_35c[0],params_35c[1]);
         rotation_12c=params_35c[0];
        }
        field_190=0;
        return;
       }
       else if(velocity_y_f8<0.0f && y_f0<=g_battle_camera.viewport_bottom){
        owner_398->dispatch_character_wave_handle(3);
        velocity_y_f8=-velocity_y_f8;
        rotation_12c=-atan2_degrees(velocity_y_f8,velocity_x_f4);
        next_sequence_block();
        if(sequence_index_13e==6){
         replace_secondary(994,6.0f,20,2,2);
         velocity_x_f4*=2.0;
         velocity_y_f8*=2.0;
         field_378=velocity_x_f4;
         field_37c=velocity_y_f8;
         params_35c[0]=rotation_12c;
         params_35c[1]=30.0f;
         turn_heading(0.0f,30.0f,100.0f);
         motion_004.set_components(params_35c[0],params_35c[1]);
         rotation_12c=params_35c[0];
        }
        field_190=0;
        return;
       }
     }else if(time_counter_144%3==0){
      float payload[3]={rotation_12c,0.3f,8.0f};
      spawn_unparented(816,x_ec,y_f0,facing_104,1,payload,3);
     }
    }else{
      field_37c-=20.0;
      color_a_113=static_cast<unsigned char>(field_37c);
      if(field_37c<0.0f)RETIRE();
      set_secondary_alpha(static_cast<unsigned char>(field_37c));
    }
   }
   if(frame_index_140==1){
    rotation_12c+=30.0;
    velocity_y_f8-=0.5;
    if(y_f0+velocity_y_f8<=0.0 && velocity_y_f8<0.0f)velocity_y_f8=-velocity_y_f8*0.5;
    if(time_counter_144>=30){
     if(color_a_113>20)color_a_113-=20; else RETIRE();
    }
   }
  }
  if(sequence_index_13e==8){
   scale_y_120=scale_x_11c=params_35c[1]+scale_x_11c;
   params_35c[1]*=AS_DOUBLE(0.95f);
   if(color_a_113>8)color_a_113-=8; else RETIRE();
   color_g_111-=8;
   color_r_112-=8;
  }
  STEP();
  FRAME_EXIT();
 case SakuyaObjectRikenNoKen:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  switch(sequence_index_13e){case 0:case 1:case 2:{
   if(frame_index_140<2 && emit_repeated(ScatterOnOwnerHit,2,5))RETIRE();
   if (frame_timer_142 == 0 && frame_index_140 == 2) {
       replace_secondary(994, 4.0f, 10, 2, 2);
       float payload[3] = {params_35c[SpawnParamHeading], 0, 3};
       PARENTED(SakuyaObjectRikenNoKen, -1, 3);
   }
   if(frame_index_140<3){
       if (CONTACT2468) {
           byte_194 = 0;
           owner_398->dispatch_character_wave_handle(3);
           set_sequence_frame(4);
           release_secondary();
           velocity_x_f4 = -velocity_x_f4 * (0.5 - random_float(30) * AS_DOUBLE(0.01f));
           velocity_y_f8 = static_cast<float>(random_float(30) * AS_DOUBLE(0.05f)) + 5.0;
       }
    if(frame_index_140==0 || frame_index_140==2)MOVE();
    if(frame_index_140==1){field_114=1;velocity_x_f4=0;velocity_y_f8=0;
        if ((owner_398->action_id_13c == SakuyaSkillRikenNoKen && owner_398->sequence_index_13e == 0 &&
             owner_398->frame_index_140 == 8) ||
            (owner_398->action_id_13c == SakuyaSkillRikenNoKen + SkillStrong && owner_398->sequence_index_13e == 0 &&
             owner_398->frame_index_140 == 8) ||
            (owner_398->action_id_13c == SakuyaSkillRikenNoKen + SkillAirborne && owner_398->sequence_index_13e == 0 &&
             owner_398->frame_index_140 == 8) ||
            (owner_398->action_id_13c == SakuyaSkillRikenNoKen + SkillAirborneStrong && owner_398->sequence_index_13e == 0 &&
             owner_398->frame_index_140 == 8)) {
            if(field_114==1)field_114=0;
            next_sequence_frame();
            return;
        }
    }
   }
   if(frame_index_140==4){rotation_12c-=30.0;velocity_y_f8-=0.5;if(color_a_113>10)color_a_113-=10; else RETIRE();}
  } break;
  case 3: {
      if (!related_39c)
          RETIRE();
      facing_104 = related_39c->facing_104;
      if (related_39c->frame_index_140 != 2)
          RETIRE();
      x_ec = facing_104 * related_39c->velocity_x_f4 + related_39c->x_ec;
      y_f0 = related_39c->velocity_y_f8 + related_39c->y_f0;
      facing_104 = related_39c->facing_104;
  } break;
  }
  STEP();
  if (OUTSIDE(1380.0f, -100.0, 1000.0, -160.0f))
      RETIRE();
  if (advance_frame())
      --lifetime_34c;
  if (frame_timer_142 == 0 && frame_index_140 == 3)
      --lifetime_34c;
  return;
 case SakuyaObjectPerfectMaidA:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  switch(sequence_index_13e){case 0:{
   if(frame_index_140<2 && emit_repeated(ScatterOnOwnerHit,0,3))RETIRE();
   if(frame_index_140==0)MOVE();
   if (frame_index_140 == 1) {
    if (owner_398->word_4a8 <= 0) {
     next_sequence_frame();
     word_360 = 0;
     replace_secondary(994, 4.0f, 10, 2, 2);
     float payload[3] = {params_35c[SpawnParamHeading], 0, 1};
     PARENTED(SakuyaObjectPerfectMaidA, -1, 3);
     return;
    }
    motion_004.set_components(params_35c[SpawnParamHeading], 0);
   }
   if (frame_index_140 == 2) {
       if (CONTACT2468) {
           byte_194 = 0;
           set_sequence_frame(4);
           owner_398->dispatch_character_wave_handle(3);
           release_secondary();
           velocity_x_f4 = -velocity_x_f4 * (0.5 - random_float(30) * AS_DOUBLE(0.01f));
           velocity_y_f8 = static_cast<float>(random_float(30) * AS_DOUBLE(0.05f)) + 5.0;
           return;
       }
       if (field_190 != 0) {
           next_sequence_frame();
           release_secondary();
           return;
       }
       MOVE();
   }
   if(frame_index_140==3){velocity_x_f4=0;velocity_y_f8=0;if(time_counter_144>=20)RETIRE();}
   if (frame_index_140 == 4) {
    rotation_12c -= 5.0;
    velocity_y_f8 -= 0.5;
    if(color_a_113>10)color_a_113-=10; else RETIRE();
   }
  } break;
  case 1: {
      if (!related_39c)
          RETIRE();
      facing_104 = related_39c->facing_104;
      if (related_39c->frame_index_140 != 2)
          RETIRE();
      x_ec = facing_104 * related_39c->velocity_x_f4 + related_39c->x_ec;
      y_f0 = related_39c->velocity_y_f8 + related_39c->y_f0;
      facing_104 = related_39c->facing_104;
  } break;
  case 2: {
      scale_x_11c -= AS_DOUBLE(0.15f);
      if (scale_x_11c < 1)
          scale_x_11c = 1;
      scale_y_120 = scale_x_11c;
      if (time_counter_144 >= 20)
          RETIRE();
  } break;
  }
  STEP();if(OUTSIDE(1580.0f,-300.0f,1200.0f,-300.0f))RETIRE();if(advance_frame())RETIRE();
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1)RETIRE();if(frame_timer_142==0 && frame_index_140==3)RETIRE();return;
 case 820:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  switch(sequence_index_13e){
  case 0:
   rotation_12c-=30.0;
   if(frame_index_140==0){
    if(emit_repeated(ScatterOnOwnerHit,0,5)){--owner_398->word_89a;RETIRE();}
    facing_104=owner_398->facing_104;
    params_35c[0]+=1.0;
    params_35c[1]+=field_378;
    field_378-=0.5;
    if(field_378<0.0f)field_378=0.0f;
    x_ec=lookup_orientation_cosine_quantized_abs(-params_35c[0])*params_35c[1]*facing_104+owner_398->opponent_168->x_ec;
    y_f0=owner_398->opponent_168->y_f0-lookup_orientation_sine_quantized_abs(-params_35c[0])*params_35c[1]+100.0;
    short command=owner_398->frame_data_158->command_a0;
    if(command==4){
     params_35c[0]=0.0f;
     params_35c[1]=30.0f;
     select_sequence(7);
     --owner_398->word_89a;
     owner_398->byte_89c=0;
     word_360=0;
     rotation_12c=params_35c[0];
     float payload[3]={params_35c[0],0.0f,2.0f};
     PARENTED(820,-1,3);
     replace_secondary(994,4.0f,8,2,2);
     return;
    }
    if(params_35c[3]==owner_398->word_89a && owner_398->byte_89c!=0){
     if(command==1){
      params_35c[0]=owner_398->frame_data_158->argument_a2;
      params_35c[1]=15.0f;
      select_sequence(1);
      --owner_398->word_89a;
      owner_398->byte_89c=0;
      word_360=0;
      rotation_12c=params_35c[0];
      replace_secondary(994,4.0f,4,2,2);
      return;
     }
     if(command==2){
      params_35c[0]=owner_398->frame_data_158->argument_a2;
      params_35c[1]=20.0f;
      select_sequence(5);
      --owner_398->word_89a;
      owner_398->byte_89c=0;
      word_360=0;
      rotation_12c=params_35c[0];
      float payload[3]={params_35c[0],0.0f,2.0f};
      PARENTED(820,-1,3);
      replace_secondary(994,4.0f,8,2,2);
      return;
     }
     if(command==3){
      params_35c[0]=owner_398->frame_data_158->argument_a2;
      params_35c[1]=25.0f;
      select_sequence(6);
      --owner_398->word_89a;
      owner_398->byte_89c=0;
      word_360=0;
      rotation_12c=params_35c[0];
      float payload[3]={params_35c[0],0.0f,2.0f};
      PARENTED(820,-1,3);
      replace_secondary(994,4.0f,8,2,2);
      return;
     }
    }
    if(owner_398->action_id_13c>=500 && owner_398->action_id_13c<=699 && owner_398->action_id_13c!=511 &&
       (owner_398->action_id_13c<510 || owner_398->action_id_13c>514 ||
        (owner_398->sequence_index_13e==0 && owner_398->frame_index_140==0))){
     --owner_398->word_89a;
     next_sequence_frame();
     return;
    }
   }else{
    velocity_y_f8-=0.35f;
    if(color_a_113>10)color_a_113-=10;
    else RETIRE();
   }
   break;
  case 1:case 5:case 6:case 7:
   if(frame_index_140==0){
    motion_004.set_components(params_35c[0],params_35c[1]);
    if(emit_repeated(ScatterOnOwnerHit,0,4))RETIRE();
    if(field_190==6||field_190==2||field_190==4||field_190==7||field_190==8){
     release_secondary();
     next_sequence_frame();
     owner_398->dispatch_character_wave_handle(3);
     time_counter_144=0;
     velocity_x_f4*=0.5;
     velocity_y_f8=random_float(40)*AS_DOUBLE(0.1f)+6.0;
     return;
    }
    if(byte_194<=0){
     release_secondary();
     scale_x_11c+=0.1f;
     scale_y_120*=0.98f;
     if(color_a_113>10)color_a_113-=10;
     else RETIRE();
    }
   }else{
    rotation_12c-=30.0;
    velocity_y_f8-=0.35f;
    if(color_a_113>10)color_a_113-=10;
    else RETIRE();
   }
   break;
  case 2:case 3:
   if(!related_39c)RETIRE();
   facing_104=related_39c->facing_104;
   x_ec=related_39c->x_ec;
   y_f0=related_39c->y_f0;
   rotation_12c=related_39c->rotation_12c;
   if(related_39c->frame_index_140>0)RETIRE();
   break;
  case 4:
   if(!related_39c)RETIRE();
   facing_104=related_39c->facing_104;
   x_ec=related_39c->x_ec;
   y_f0=related_39c->y_f0;
   rotation_12c-=10.0;
   if(related_39c->sequence_index_13e!=0||related_39c->frame_index_140!=0)RETIRE();
   break;
  }
  STEP();
  if(is_outside_wide())RETIRE();
  if(advance_frame())--lifetime_34c;
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1)--lifetime_34c;
  return;
 case 821:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  switch(sequence_index_13e){
  case 0:
   rotation_12c-=30.0;
   if(frame_index_140==0){
    if(emit_repeated(ScatterOnOwnerHit,2,2))RETIRE();
    if(field_190==2||field_190==4||field_190==7||field_190==8){
     next_sequence_frame();
     owner_398->dispatch_character_wave_handle(3);
     time_counter_144=0;
     velocity_x_f4=-3.0f;
     velocity_y_f8=random_float(40)*AS_DOUBLE(0.1f)+6.0;
     return;
    }
    params_35c[1]-=0.5;
    if(params_35c[1]<0.0f)params_35c[1]=0.0f;
    motion_004.set_components(params_35c[0],params_35c[1]);
    if(time_counter_144==60||time_counter_144==80){
     turn_heading(0.0f,180.0f,100.0f);
     owner_398->dispatch_character_wave_handle(17);
     double count=static_cast<float>(owner_398->skill_levels_6a4[9]>=2)+3.0+static_cast<float>(owner_398->skill_levels_6a4[9]>=4);
     float payload[3];
     payload[2]=1.0f;
     for(float i=0.0f;i<count;i+=1.0f){
      payload[0]=i*10.0+params_35c[0]+20.0-static_cast<float>(owner_398->skill_levels_6a4[9]*2);
      payload[1]=35.0-i*1.5;
      spawn_unparented(821,x_ec,y_f0,facing_104,1,payload,3);
      {float bonus=static_cast<float>(owner_398->skill_levels_6a4[9]*2);payload[0]=params_35c[0]-i*10.0-20.0+bonus;}
      spawn_unparented(821,x_ec,y_f0,facing_104,1,payload,3);
     }
     for(float i=0.0f;i<count-1.0;i+=1.0f){
      payload[0]=i*10.0+params_35c[0]+25.0-static_cast<float>(owner_398->skill_levels_6a4[9]*2);
      payload[1]=25.0-i*1.5;
      spawn_unparented(821,x_ec,y_f0,facing_104,1,payload,3);
      {float bonus=static_cast<float>(owner_398->skill_levels_6a4[9]*2);payload[0]=params_35c[0]-i*10.0-25.0+bonus;}
      spawn_unparented(821,x_ec,y_f0,facing_104,1,payload,3);
     }
     if(time_counter_144==60 && params_35c[3]==0.0f)RETIRE();
     if(time_counter_144>=80)RETIRE();
    }
   }else{
    velocity_y_f8-=0.35f;
    if(color_a_113>10)color_a_113-=10; else RETIRE();
   }
   break;
  case 1:
   if(frame_index_140==0){
    if(emit_repeated(ScatterOnOwnerHit,0,4))RETIRE();
    double height=y_f0;
    if(stage_surface_height()>=height||field_190==2||field_190==4||field_190==7||field_190==8){
     release_secondary();
     next_sequence_frame();
     owner_398->dispatch_character_wave_handle(3);
     time_counter_144=0;
     velocity_x_f4*=0.5;
     velocity_y_f8=random_float(40)*AS_DOUBLE(0.1f)+6.0;
     return;
    }
   }else{
    rotation_12c-=30.0;
    velocity_y_f8-=0.35f;
    if(color_a_113>10)color_a_113-=10; else RETIRE();
   }
   break;
  case 2:case 3:
   if(!related_39c)RETIRE();
   facing_104=related_39c->facing_104;
   x_ec=related_39c->x_ec;
   y_f0=related_39c->y_f0;
   rotation_12c=related_39c->rotation_12c;
   if(related_39c->frame_index_140>0)RETIRE();
   break;
  }
  STEP();
  if(is_outside_wide())RETIRE();
  if(advance_frame())--lifetime_34c;
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1)--lifetime_34c;
  return;
 case 822:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  if(sequence_index_13e==0){
   if(frame_index_140==0){
    if(emit_repeated(ScatterOnOwnerHit,1,2))RETIRE();
    rotation_12c=params_35c[0]+=params_35c[3];
    params_35c[1]+=0.25;
    motion_004.set_components(params_35c[0],params_35c[1]);
    if(owner_398->action_id_13c<550||owner_398->action_id_13c>554)RETIRE();
    if(owner_398->sequence_index_13e==0&&owner_398->frame_index_140==0)RETIRE();
    int interval=10;
    if(owner_398->skill_levels_6a4[10]>=2)interval=9;
    if(owner_398->skill_levels_6a4[10]>=3)interval=8;
    if(owner_398->skill_levels_6a4[10]>=4)interval=7;
    ++word_372;
    if(word_372>=word_374+interval-4){
     float payload[4]={params_35c[0],0.0f,2.0f,time_counter_144*0.04f};
     spawn_unparented(822,x_ec,y_f0,facing_104,1,payload,4);
     word_374+=2;
     word_372=0;
    }
   }
   if(frame_index_140==1){
    if(color_a_113>=10)color_a_113-=10; else RETIRE();
   }
   if(frame_index_140==2){
    velocity_y_f8-=0.35f;
    rotation_12c-=30.0;
    if(color_a_113>10)color_a_113-=10; else RETIRE();
   }
  }
  if(sequence_index_13e==2){
   if(frame_index_140==0){
    if(emit_repeated(ScatterOnOwnerHit,0,2))RETIRE();
   }
   if(frame_index_140<=1)motion_004.set_components(params_35c[0],params_35c[1]);
   else velocity_y_f8-=0.5;
   if(word_36c==1)params_35c[1]+=0.5;
   if(frame_index_140==0){
    if(word_36c==0){
     if(color_a_113<=252)color_a_113+=3;
     else{
      field_378=1.0f;
      field_114=0;
      replace_secondary(994,4.0f,8,2,2);
       color_a_113=255;
      word_36c=1;
      byte_194=1;
     }
    }
    if(field_190==6||field_190==2||field_190==4||field_190==8){
     release_secondary();
     owner_398->dispatch_character_wave_handle(3);
     set_sequence_frame(2);
     velocity_x_f4=-velocity_x_f4*(0.5-random_float(30)*AS_DOUBLE(0.01f));
     velocity_y_f8=static_cast<float>(random_float(30)*AS_DOUBLE(0.1f))+5.0;
     return;
    }
    if(field_190!=0){
     release_secondary();
     next_sequence_frame();
     return;
    }
   }
   if(frame_index_140==1){
    if(color_a_113>15)color_a_113-=15; else RETIRE();
   }
   if(frame_index_140==2){
    rotation_12c-=30.0;
    velocity_y_f8-=0.5;
    if(color_a_113>10)color_a_113-=10; else RETIRE();
   }
  }
  if(sequence_index_13e==3){
   if(!related_39c)RETIRE();
   facing_104=related_39c->facing_104;
   x_ec=related_39c->x_ec;
   y_f0=related_39c->y_f0;
   rotation_12c=related_39c->rotation_12c;
   if(related_39c->color_a_113>=255){
    if(color_a_113<=235)color_a_113+=20;
    else color_a_113=255;
   }
   if(related_39c->frame_index_140>0)RETIRE();
  }
  if(sequence_index_13e==4){
   if(!related_39c)RETIRE();
   facing_104=related_39c->facing_104;
   x_ec=facing_104*related_39c->velocity_x_f4+related_39c->x_ec;
   y_f0=related_39c->velocity_y_f8+related_39c->y_f0;
   rotation_12c=related_39c->rotation_12c;
   if(related_39c->frame_index_140>0)RETIRE();
  }
  STEP();
  if(is_outside_wide())RETIRE();
  if(advance_frame())--lifetime_34c;
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1)--lifetime_34c;
  return;
 case 823:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  if(sequence_index_13e<=5 && owner_398->action_id_13c!=570)RETIRE();
  if(sequence_index_13e>=6 && sequence_index_13e<=8 && owner_398->action_id_13c!=571)RETIRE();
  switch(sequence_index_13e){
  case 1:
   if(owner_398->action_id_13c==570){
    if(word_36c==0){
     if(owner_398->sequence_index_13e==2 && owner_398->word_7d0==1){
      next_sequence_block();
      return;
     }
     if(owner_398->sequence_index_13e==2 && owner_398->frame_index_140>=6)word_36c=1;
    }else{
     if(color_a_113>=15)color_a_113-=15; else RETIRE();
    }
   }
   break;
  case 3:case 7:
    if(time_counter_144>=15){
     next_sequence_block();
     return;
    }
    if(x_ec>target_170->x_ec && facing_104==-1 && x_ec-target_170->x_ec<=200.0){
     next_sequence_block();
     return;
    }
    if(x_ec<target_170->x_ec && facing_104==1 && target_170->x_ec-x_ec<=200.0){
     next_sequence_block();
     return;
    }
   break;
  case 4:case 8:
   if(frame_index_140>=0){
    velocity_x_f4-=0.5;
    if(velocity_x_f4<0.0f)velocity_x_f4=0.0f;
   }
   break;
  case 5:
   if(frame_index_140>=0){
    velocity_x_f4-=0.5;
    if(velocity_x_f4<0.0f)velocity_x_f4=0.0f;
   }
   if(color_a_113>=10)color_a_113-=10; else RETIRE();
   break;
  case 9:
   if(frame_index_140>=0){
    velocity_x_f4-=0.5;
    if(velocity_x_f4<0.0f)velocity_x_f4=0.0f;
   }
   if(color_a_113>9)color_a_113-=10; else RETIRE();
   break;
  }
  x_ec=facing_104*velocity_x_f4+x_ec;
  y_f0=velocity_y_f8+y_f0;
  if(advance_frame())--lifetime_34c;
  if(sequence_index_13e==2 && frame_timer_142==0 && frame_index_140==2)velocity_x_f4=17.5f;
  if(sequence_index_13e==4 && frame_timer_142==0 && frame_index_140==4)owner_398->dispatch_character_wave_handle(55);
  if(sequence_index_13e==6 && frame_timer_142==0 && frame_index_140==2)velocity_x_f4=17.5f;
  if(sequence_index_13e==8){
   if(field_190!=0 && field_190!=6 && owner_398->action_id_13c==571 && owner_398->sequence_index_13e==1){
    owner_398->next_sequence_block();
    return;
   }
   if(frame_timer_142==0 && frame_index_140==4)owner_398->dispatch_character_wave_handle(55);
  }
  return;
 case SakuyaObjectMelee:
     switch (sequence_index_13e) {
     case 0: {
         x_ec = owner_398->x_ec;
         y_f0 = owner_398->y_f0;
         if (owner_398->action_id_13c != FighterAirAttack2A)
             RETIRE();
     } break;
     case 1: {
         x_ec = owner_398->x_ec;
         y_f0 = owner_398->y_f0;
         if (owner_398->action_id_13c != FighterAttack3A && owner_398->action_id_13c != FighterAirAttack8A)
             RETIRE();
     } break;
     case 2: {
         MOVE();
         params = params_35c;
         params[1] -= 0.5;
         if (params[1] < 0.5f)
             params[1] = 0.5f;
         x_ec += facing_104 * velocity_x_f4;
         y_f0 += velocity_y_f8 * 0.25;
         rotation_12c += field_37c;
         scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + AS_DOUBLE(0.02f));
         if (time_counter_144 >= 0) {
             if(color_a_113>5)color_a_113-=5; else RETIRE();
         }
         x_ec += facing_104 * velocity_x_f4;
         y_f0 += velocity_y_f8 * 0.25;
     } break;
     }
  if(owner_398->hit_stop_196!=0)return;if(advance_frame())--lifetime_34c;
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1)--lifetime_34c;
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==2)--lifetime_34c;return;
 case SakuyaObjectKillingDoll:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  if(sequence_index_13e==0){params_35c[SpawnParamSpeed]-=2.0;if(params_35c[SpawnParamSpeed]<1){params_35c[SpawnParamSpeed]=1;next_sequence_block();}MOVE();}
  if (sequence_index_13e == 1) {
   rotation_12c += 40.0;
   MOVE();
   if (time_counter_144 >= params_35c[SpawnParamDuration3]) {
    next_sequence_block();
    const float heading = -atan2_degrees(
        static_cast<float>(target_170->y_f0 + 100.0 - y_f0),
        static_cast<float>(facing_104 * (target_170->x_ec - x_ec)));
    params_35c[SpawnParamHeading] = heading;
    rotation_12c = heading;

    float children[4] = {params_35c[SpawnParamHeading], 0, 4, 0};
    spawn_parented(SakuyaObjectKillingDoll, x_ec, y_f0, static_cast<unsigned char>(facing_104),
                                  -1, children, 4);
    children[2] = 5;
    spawn_parented(SakuyaObjectKillingDoll, x_ec, y_f0, static_cast<unsigned char>(facing_104),
                                  -1, children, 4);
    params_35c[SpawnParamSpeed] = 35.0f;
    return;
   }
  }
  if(sequence_index_13e==2){params_35c[SpawnParamSpeed]+=AS_DOUBLE(0.2f);MOVE();if(OUTSIDE(1680.0,-400.0,1300.0f,-360.0f))RETIRE();}
  if (sequence_index_13e == 4) {
      if (!related_39c)
          RETIRE();
      x_ec = facing_104 * related_39c->velocity_x_f4 + related_39c->x_ec;
      y_f0 = related_39c->velocity_y_f8 + related_39c->y_f0;
      rotation_12c = related_39c->rotation_12c;
      if (related_39c->frame_index_140 > 0)
          RETIRE();
  }
  if (sequence_index_13e == 5) {
      if (!related_39c)
          RETIRE();
      x_ec = facing_104 * related_39c->velocity_x_f4 + related_39c->x_ec;
      y_f0 = related_39c->velocity_y_f8 + related_39c->y_f0;
      rotation_12c = related_39c->rotation_12c;
      scale_x_11c += AS_DOUBLE(0.1f);
      scale_y_120 *= AS_DOUBLE(0.95f);
      if (related_39c->frame_index_140 > 0)
          RETIRE();
  }
  STEP();FRAME_EXIT();
 case ALTERNATING_STOP_SCREEN_EFFECT:
  rotation_12c += 0.25;
  if (owner_398->alternating_time_stop_ticks_892 <= 0 || word_36c != 0)
   word_36c = 1;
  else if (color_a_113 < 220)
   color_a_113 += 25;
  else
   color_a_113 = 255;
  if (word_36c == 1) {
   if (color_a_113 > 10)
    color_a_113 -= 10;
   else
    RETIRE();
  }
  return;
 case SakuyaObjectInscribeRedSoul:
  if(sequence_index_13e==0){scale_x_11c+=AS_DOUBLE(0.1f);scale_y_120+=AS_DOUBLE(0.02f);}
  if (sequence_index_13e == 1 &&
      ((owner_398->action_id_13c > FighterLastBeforeHitReaction && owner_398->action_id_13c < FighterStandingGuardFirst) ||
       owner_398->action_id_13c != SakuyaSpellInscribeRedSoul || time_counter_144 >= 15))
      RETIRE();
  STEP();FRAME_EXIT();
 case SakuyaObjectNightMistMurderer:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  switch(sequence_index_13e){
  case 0:
   rotation_12c+=40.0;
   params_35c[1]-=1.0;
   if(params_35c[1]<0.5f)params_35c[1]=0.5f;
   motion_004.set_components(params_35c[0],params_35c[1]);
   if(time_counter_144>=params_35c[3]){
    --lifetime_34c;
    float child[4];
    child[1]=30;
    child[2]=1;
    child[3]=90;
    owner_398->dispatch_character_wave_handle(13);
    for(float i=0.0f;i<3.0f;i+=1.0f){
     child[0]=(params_35c[0]+15.0)-i*15.0;
     spawn_unparented(853,x_ec,y_f0,facing_104,1,child,4);
    }
    child[2]=6;
    spawn_unparented(853,x_ec,y_f0,facing_104,1,child,4);
    child[2]=7;
    spawn_unparented(853,x_ec,y_f0,facing_104,1,child,4);
   }
   break;
  case 1:
   motion_004.set_components(params_35c[0],params_35c[1]);
   if(time_counter_144>=params_35c[3]){
    next_sequence_block();
    float *parameters=params_35c;
    parameters[0]=-atan2_degrees(target_170->y_f0+100.0-y_f0,facing_104*(target_170->x_ec-x_ec));
    parameters[1]=80.0f;
    rotation_12c=parameters[0];
    return;
   }
   break;
  case 2:
   MOVE();
   if(time_counter_144>=180)RETIRE();
   break;
  case 4:
   if(!related_39c)RETIRE();
   x_ec=facing_104*related_39c->velocity_x_f4+related_39c->x_ec;
   y_f0=related_39c->velocity_y_f8+related_39c->y_f0;
   rotation_12c=related_39c->rotation_12c;
   if(related_39c->frame_index_140>0)RETIRE();
   break;
  case 5:
   if(!related_39c)RETIRE();
   x_ec=facing_104*related_39c->velocity_x_f4+related_39c->x_ec;
   y_f0=related_39c->velocity_y_f8+related_39c->y_f0;
   rotation_12c=related_39c->rotation_12c;
   scale_x_11c+=AS_DOUBLE(0.1f);
   scale_y_120*=AS_DOUBLE(0.95f);
   if(related_39c->frame_index_140>0)RETIRE();
   break;
  case 6:
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c-AS_DOUBLE(0.01f));
   if(color_a_113>20)color_a_113-=20; else RETIRE();
   color_b_110-=20;
   color_g_111-=20;
   break;
  case 7:
   scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+AS_DOUBLE(0.2f));
   if(color_a_113>30)color_a_113-=30; else RETIRE();
   color_b_110-=30;
   color_g_111-=30;
   break;
  case 8:
   rotation_12c+=33.0;
   motion_004.set_components(params_35c[0],params_35c[1]);
   if(time_counter_144>=30){
    rotation_12c=params_35c[0];
    params_35c[1]=30.0f;
    next_sequence_block();
    float child[4];
    child[1]=30;
    child[2]=1;
    child[3]=90;
    owner_398->dispatch_character_wave_handle(13);
    child[2]=7;
    spawn_unparented(853,x_ec,y_f0,facing_104,1,child,4);
    child[0]=rotation_12c;
    child[2]=11;
    spawn_parented(853,x_ec,y_f0,facing_104,-1,child,4);
    return;
   }
   break;
  case 9:
   scale_x_11c+=AS_DOUBLE(0.025f);
   motion_004.set_components(params_35c[0],params_35c[1]);
   if(time_counter_144>=10){
    owner_398->dispatch_character_wave_handle(57);
    next_sequence_block();
    turn_heading(0.0f,180.0f,100.0f);
    rotation_12c=params_35c[0];
    field_190=0;
    byte_194=1;
    float child[4];
    child[1]=30;
    child[3]=90;
    child[2]=6;
    spawn_unparented(853,x_ec,y_f0,facing_104,1,child,4);
    child[2]=7;
    spawn_unparented(853,x_ec,y_f0,facing_104,1,child,4);
    return;
   }
   if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==9)
    replace_secondary_ex(990,1,5.0f,20,1,2);
   break;
  case 10:
   scale_x_11c+=AS_DOUBLE(0.025f);
   params_35c[1]+=2.0;
   motion_004.set_components(params_35c[0],params_35c[1]);
   if(time_counter_144>=120){
    if(x_ec>1580.0f||x_ec<-300.0f||y_f0<-500.0||y_f0>1000.0)RETIRE();
   }
   break;
  case 11:
   if(!related_39c)RETIRE();
   x_ec=facing_104*related_39c->velocity_x_f4+related_39c->x_ec;
   y_f0=related_39c->velocity_y_f8+related_39c->y_f0;
   rotation_12c=related_39c->rotation_12c;
   if(related_39c->sequence_index_13e!=9)RETIRE();
   break;
  }
  STEP();
  FRAME_EXIT();
 case CONTINUOUS_STOP_SCREEN_EFFECT:
  if (owner_398->continuous_time_stop_ticks_890 <= 0 || word_36c != 0) {
   word_36c = 1;
  } else if (color_a_113 < 220) {
   color_a_113 += 25;
  } else {
   color_a_113 = 255;
  }
  if (word_36c == 1) {
   if (color_a_113 > 10) color_a_113 -= 10;
   else RETIRE();
  }
  return;
 case SakuyaObjectSoulSculpture:
  if(sequence_index_13e==0){scale_x_11c+=0.5;scale_y_120+=AS_DOUBLE(0.02f);}
  if(sequence_index_13e==1){scale_x_11c+=0.5;scale_y_120*=AS_DOUBLE(0.98f);params_35c[SpawnParamSpeed]+=1.0;MOVE();if(time_counter_144>=120 || scale_y_120<=AS_DOUBLE(0.1f))RETIRE();}
  if (sequence_index_13e == 2 &&
      ((owner_398->action_id_13c > FighterLastBeforeHitReaction && owner_398->action_id_13c < FighterStandingGuardFirst) ||
       owner_398->action_id_13c != SakuyaSpellSoulSculpture || time_counter_144 >= 40))
      RETIRE();
  STEP();
  if (advance_frame())
      --lifetime_34c;
  if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1)
      --lifetime_34c;
  return;
 case SakuyaObjectSilverBound:
  if(field_190==th123::CollisionClashOverpowered || is_outside_wide())RETIRE();
  if(sequence_index_13e<=2){
   if(frame_index_140==0){
       if (CONTACT24768) {
           next_sequence_frame();
           owner_398->dispatch_character_wave_handle(3);
           time_counter_144 = 0;
           velocity_x_f4 = -velocity_x_f4 * 0.5;
           velocity_y_f8 = static_cast<float>(random_float(40) * AS_DOUBLE(0.1f) + 6.0);
           return;
       }
    if(byte_194<=0){field_37c-=20.0;color_a_113=static_cast<unsigned char>(field_37c);if(field_37c<0)RETIRE();}
    else if(sequence_index_13e<1){
        if (facing_104 * velocity_x_f4 > 0 && x_ec >= g_battle_camera.viewport_right) {
            velocity_x_f4 = -velocity_x_f4;
            owner_398->dispatch_character_wave_handle(3);
            field_190 = 0;
            next_sequence_block();
            rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
        }
        if (facing_104 * velocity_x_f4 < 0 && x_ec <= g_battle_camera.viewport_left) {
            velocity_x_f4 = -velocity_x_f4;
            owner_398->dispatch_character_wave_handle(3);
            field_190 = 0;
            next_sequence_block();
            rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
        }
        if (velocity_y_f8 > 0 && y_f0 >= g_battle_camera.viewport_top) {
            velocity_y_f8 = -velocity_y_f8;
            owner_398->dispatch_character_wave_handle(3);
            field_190 = 0;
            next_sequence_block();
            rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
        }
        if (velocity_y_f8 < 0 && y_f0 <= 0) {
            velocity_y_f8 = -velocity_y_f8;
            owner_398->dispatch_character_wave_handle(3);
            field_190 = 0;
            next_sequence_block();
            rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
        }
    }
   }
   if (frame_index_140 == 1) {
       rotation_12c += 30.0;
       velocity_y_f8 -= 0.5;
       if (y_f0 + velocity_y_f8 <= 0 && velocity_y_f8 < 0)
           velocity_y_f8 = -velocity_y_f8 * 0.5;
       if (time_counter_144 >= 30) {
           if(color_a_113>20)color_a_113-=20; else RETIRE();
       }
   }
  }
  if (sequence_index_13e == 3 || sequence_index_13e == 4) {
      if (!related_39c)
          RETIRE();
      if (sequence_index_13e == 3 && related_39c->sequence_index_13e >= 1)
          select_sequence(4);
      facing_104 = related_39c->facing_104;
      x_ec = related_39c->x_ec;
      y_f0 = related_39c->y_f0;
      rotation_12c = related_39c->rotation_12c;
      if (related_39c->byte_194 <= 0) {
          if (color_a_113 < 20)
              RETIRE();
          color_a_113 -= 20;
      }
      if (related_39c->frame_index_140 > 0)
          RETIRE();
  }
  STEP();FRAME_EXIT();
 case SakuyaObjectEternalMeek:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  if(sequence_index_13e==0){if(frame_index_140==0)MOVE();else velocity_y_f8-=0.5;params_35c[SpawnParamSpeed]+=0.5;
      if (frame_index_140 < 2 &&
          (field_190 == th123::CollisionGrazed ||
           field_190 == th123::CollisionGuardContact ||
           field_190 == th123::CollisionClashInterrupted ||
           field_190 == th123::CollisionHitBelowReactionThreshold)) {
          set_sequence_frame(2);
          velocity_x_f4 = -velocity_x_f4 * (0.5 - random_float(30) * AS_DOUBLE(0.01f));
          velocity_y_f8 = static_cast<float>(random_float(30) * AS_DOUBLE(0.1f)) + 5.0;
      }
   if(frame_index_140==2){rotation_12c-=30.0;velocity_y_f8-=0.5;if(color_a_113>10)color_a_113-=10; else RETIRE();}
  }
  if(sequence_index_13e==1){if(frame_index_140==0)MOVE();else velocity_y_f8-=0.5;params_35c[SpawnParamSpeed]+=0.5;
      if (frame_index_140 < 2) {
          advance_six(0);
          if (field_190 == th123::CollisionGuardContact ||
              field_190 == th123::CollisionClashInterrupted ||
              field_190 == th123::CollisionHitBelowReactionThreshold) {
              set_sequence_frame(2);
              velocity_x_f4 = -velocity_x_f4 * (0.5 - random_float(30) * AS_DOUBLE(0.01f));
              velocity_y_f8 = static_cast<float>(random_float(30) * AS_DOUBLE(0.1f)) + 5.0;
          }
      }
   if(frame_index_140==2){rotation_12c-=30.0;velocity_y_f8-=0.5;if(color_a_113>10)color_a_113-=10; else RETIRE();}
  }
  if (sequence_index_13e == 2 || sequence_index_13e == 3) {
      if (!related_39c)
          RETIRE();
      facing_104 = related_39c->facing_104;
      if (related_39c->frame_index_140 != 0)
          RETIRE();
      x_ec = facing_104 * related_39c->velocity_x_f4 + related_39c->x_ec;
      y_f0 = related_39c->velocity_y_f8 + related_39c->y_f0;
      facing_104 = related_39c->facing_104;
  }
  STEP();if(OUTSIDE(1380.0f,-100.0,1000.0,-160.0f))RETIRE();FRAME_EXIT();
 case SakuyaObjectLuminesRicochet:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  if(sequence_index_13e==0){if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0)replace_secondary(994,4.0f,10,2,2);
   if(frame_index_140==0){
       if (facing_104 * velocity_x_f4 > 0 && x_ec >= g_battle_camera.viewport_right &&
           time_counter_144 <= 150) {
           float child[4] = {0, 0, 2, 0};
           spawn_unparented(SakuyaObjectLuminesRicochet, x_ec, y_f0,
                                           static_cast<unsigned char>(facing_104), 1,
                                           child, 4);
           owner_398->dispatch_character_wave_handle(56);
           velocity_x_f4 = -velocity_x_f4;
           field_190 = 0;
           byte_194 = 1;
           rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
       }
       if (facing_104 * velocity_x_f4 < 0 && x_ec <= g_battle_camera.viewport_left &&
           time_counter_144 <= 150) {
           float child[4] = {0, 0, 2, 0};
           spawn_unparented(SakuyaObjectLuminesRicochet, x_ec, y_f0, static_cast<unsigned char>(facing_104),
                                           1, child, 4);
           owner_398->dispatch_character_wave_handle(56);
           velocity_x_f4 = -velocity_x_f4;
           field_190 = 0;
           byte_194 = 1;
           rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
       }
       if (velocity_y_f8 > 0 && y_f0 >= g_battle_camera.viewport_top && time_counter_144 <= 150) {
           float child[4] = {0, 0, 2, 0};
           spawn_unparented(SakuyaObjectLuminesRicochet, x_ec, y_f0,
                                           static_cast<unsigned char>(facing_104), 1,
                                           child, 4);
           owner_398->dispatch_character_wave_handle(56);
           velocity_y_f8 = -velocity_y_f8;
           field_190 = 0;
           byte_194 = 1;
           rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
       }
       if (velocity_y_f8 < 0 && y_f0 <= 0 && time_counter_144 <= 150) {
           float child[4] = {0, 0, 2, 0};
           spawn_unparented(SakuyaObjectLuminesRicochet, x_ec, y_f0,
                                           static_cast<unsigned char>(facing_104), 1,
                                           child, 4);
           owner_398->dispatch_character_wave_handle(56);
           velocity_y_f8 = -velocity_y_f8;
           field_190 = 0;
           byte_194 = 1;
           ++word_36c;
           rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
       }
    if(OUTSIDE(1380.0f,-100.0,1000.0,-160.0f))RETIRE();
   }
   if (frame_index_140 == 1) {
       rotation_12c += 30.0;
       velocity_y_f8 -= 0.5;
       if (y_f0 + velocity_y_f8 <= 0 && velocity_y_f8 < 0)
           velocity_y_f8 = -velocity_y_f8 * 0.5;
       if (time_counter_144 >= 30) {
           if(color_a_113>20)color_a_113-=20; else RETIRE();
       }
   }
  }
  if (sequence_index_13e == 1) {
      if (!related_39c)
          RETIRE();
      facing_104 = related_39c->facing_104;
      x_ec = facing_104 * related_39c->velocity_x_f4 + related_39c->x_ec;
      y_f0 = related_39c->velocity_y_f8 + related_39c->y_f0;
      rotation_12c = related_39c->rotation_12c;
      if (related_39c->frame_index_140 > 0)
          RETIRE();
  }
  if(sequence_index_13e==2){scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c-AS_DOUBLE(0.01f));if(color_a_113>20)color_a_113-=20; else RETIRE();}
  if(sequence_index_13e==3){scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c+AS_DOUBLE(0.1f));if(color_a_113>30)color_a_113-=30; else RETIRE();}
  STEP();FRAME_EXIT();
 case SakuyaObjectStopwatch:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  switch(sequence_index_13e){
  case 0:{
   rotation_12c+=1.0;
   if(word_36c<=1 && owner_398->action_id_13c>=600 && owner_398->action_id_13c<=699
      && (owner_398->action_id_13c!=609 || owner_398->sequence_index_13e==0))word_36c=2;
   if(word_36c==0){
    scale_x_11c+=AS_DOUBLE(0.05f);
    if(scale_x_11c>=1.0f){
     scale_y_120=scale_x_11c=1.0f;
     word_36c=1;
    }
    scale_y_120=scale_x_11c;
   }
   if (word_36c == 1) {
       ++word_36e;
       if (word_36e >= 360)
           word_36c = 2;
       float radius = static_cast<float>(scale_x_11c * 90.0);
       double y_square = square_float_value(
           static_cast<float>(target_170->y_f0 + 100.0 - y_f0));
       if (sqrt_float_value(static_cast<float>(
               square_float_value(target_170->x_ec - x_ec) + y_square)) <
           radius)
           owner_398->word_894 = 2;
   }
   if(word_36c==2){scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c-AS_DOUBLE(0.025f));if(color_a_113>10)color_a_113-=10; else RETIRE();}
   MOVE();params_35c[SpawnParamSpeed]*=AS_DOUBLE(0.9f);if(params_35c[SpawnParamSpeed]<1)params_35c[SpawnParamSpeed]=1;STEP();if(OUTSIDE(1480.0f,-200.0,1000.0,-260.0f))RETIRE();break;
  }
  case 1:
   rotation_12c -= 2.0;
   if (related_39c) {
    x_ec = related_39c->x_ec;
    y_f0 = related_39c->y_f0;
    scale_x_11c = related_39c->scale_x_11c;
    scale_y_120 = related_39c->scale_y_120;
    color_a_113 = related_39c->color_a_113;
   } else RETIRE();
   break;
  case 2:
   rotation_12c += 6.0;
   if (related_39c) {
    x_ec = related_39c->x_ec;
    y_f0 = related_39c->y_f0;
    scale_x_11c = related_39c->scale_x_11c;
    scale_y_120 = related_39c->scale_y_120;
    color_a_113 = related_39c->color_a_113;
   } else RETIRE();
   break;
  case 3:
   rotation_12c += 1.0;
   if (related_39c) {
    x_ec = related_39c->x_ec;
    y_f0 = related_39c->y_f0;
    scale_x_11c = related_39c->scale_x_11c;
    scale_y_120 = related_39c->scale_y_120;
    color_a_113 = related_39c->color_a_113;
   } else RETIRE();
   break;
  case 4:
   {float scale=scale_x_11c;scale_x_11c=scale+field_378;}
   field_378-=AS_DOUBLE(0.1f);
   if(field_378<=0.02f)field_378=0.02f;
   if (time_counter_144 <= 3) scale_y_120 += 0.5; else scale_y_120 *= AS_DOUBLE(0.9f);
   if (time_counter_144 >= 5) {
    if (color_g_111 >= 10) {
     color_g_111 -= 10;
     color_b_110 -= 10;
    } else {
     color_g_111 = 0;
     color_b_110 = 0;
     if (color_a_113 >= 10) color_a_113 -= 10;
     else RETIRE();
    }
   }
   break;
  case 5:case 6:
   {float scale=scale_x_11c;scale_x_11c=scale+field_378;}
   field_378-=AS_DOUBLE(0.1f);
   if(field_378<=0.02f)field_378=0.02f;
   scale_y_120 = scale_x_11c;
   {float angle=rotation_12c;rotation_12c=angle+params_35c[SpawnParamSpeed];}
   params_35c[SpawnParamSpeed] *= AS_DOUBLE(0.95f);
   if (time_counter_144 >= 5) {
    if (color_g_111 >= 10) {
     color_g_111 -= 10;
     color_b_110 -= 10;
    } else {
     color_g_111 = 0;
     color_b_110 = 0;
     if (color_a_113 >= 10) color_a_113 -= 10;
     else RETIRE();
    }
   }
   break;
  }
  FRAME_EXIT();
 case 860:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  if(sequence_index_13e==0 && owner_398->health_184>0){
    if(facing_104*velocity_x_f4>0.0 && x_ec>=g_battle_camera.viewport_right){
     if(time_counter_144>=60 && params_35c[3]!=0.0f){
      owner_398->dispatch_character_wave_handle(57);
      float payload[3]={-atan2_degrees(target_170->y_f0+100.0-y_f0,(target_170->x_ec-x_ec)*facing_104),80.0f,8.0f};
      spawn_unparented(860,x_ec,y_f0,facing_104,1,payload,3);
      RETIRE();
     }
     if(time_counter_144>=240){
      owner_398->dispatch_character_wave_handle(57);
      float payload[3]={-atan2_degrees(target_170->y_f0+100.0-y_f0,(target_170->x_ec-x_ec)*facing_104),80.0f,4.0f};
      spawn_unparented(860,x_ec,y_f0,facing_104,1,payload,3);
      RETIRE();
     }
     float payload[3]={0.0f,0.0f,2.0f};
     spawn_unparented(860,x_ec,y_f0,facing_104,1,payload,3);
     owner_398->dispatch_character_wave_handle(56);
     params_35c[0]=random_float(120)-60.0-static_cast<float>((facing_104==1)*180);
     rotation_12c=params_35c[0];
     motion_004.set_components(params_35c[0],params_35c[1]);
    }
    if(facing_104*velocity_x_f4<0.0 && x_ec<=g_battle_camera.viewport_left){
     if(time_counter_144>=60 && params_35c[3]!=0.0f){
      owner_398->dispatch_character_wave_handle(57);
      float payload[3]={-atan2_degrees(target_170->y_f0+100.0-y_f0,(target_170->x_ec-x_ec)*facing_104),80.0f,8.0f};
      spawn_unparented(860,x_ec,y_f0,facing_104,1,payload,3);
      RETIRE();
     }
     if(time_counter_144>=240){
      owner_398->dispatch_character_wave_handle(57);
      float payload[3]={-atan2_degrees(target_170->y_f0+100.0-y_f0,(target_170->x_ec-x_ec)*facing_104),80.0f,4.0f};
      spawn_unparented(860,x_ec,y_f0,facing_104,1,payload,3);
      RETIRE();
     }
     float payload[3]={0.0f,0.0f,2.0f};
     spawn_unparented(860,x_ec,y_f0,facing_104,1,payload,3);
     owner_398->dispatch_character_wave_handle(56);
     params_35c[0]=random_float(120)-60.0-static_cast<float>((facing_104==-1)*180);
     rotation_12c=params_35c[0];
     motion_004.set_components(params_35c[0],params_35c[1]);
    }
    if(velocity_y_f8>0.0f && y_f0>=g_battle_camera.viewport_top){
     if(time_counter_144>=60 && params_35c[3]!=0.0f){
      owner_398->dispatch_character_wave_handle(57);
      float payload[3]={-atan2_degrees(target_170->y_f0+100.0-y_f0,(target_170->x_ec-x_ec)*facing_104),80.0f,8.0f};
      spawn_unparented(860,x_ec,y_f0,facing_104,1,payload,3);
      RETIRE();
     }
     if(time_counter_144>=240){
      owner_398->dispatch_character_wave_handle(57);
      float payload[3]={-atan2_degrees(target_170->y_f0+100.0-y_f0,(target_170->x_ec-x_ec)*facing_104),80.0f,4.0f};
      spawn_unparented(860,x_ec,y_f0,facing_104,1,payload,3);
      RETIRE();
     }
     float payload[3]={0.0f,0.0f,2.0f};
     spawn_unparented(860,x_ec,y_f0,facing_104,1,payload,3);
     owner_398->dispatch_character_wave_handle(56);
     params_35c[0]=random_float(120)-60.0+90.0;
     rotation_12c=params_35c[0];
     motion_004.set_components(params_35c[0],params_35c[1]);
    }
    if(velocity_y_f8<0.0f && y_f0<=0.0f){
     if(time_counter_144>=60 && params_35c[3]!=0.0f){
      owner_398->dispatch_character_wave_handle(57);
      float payload[3]={-atan2_degrees(target_170->y_f0+100.0-y_f0,(target_170->x_ec-x_ec)*facing_104),80.0f,8.0f};
      spawn_unparented(860,x_ec,y_f0,facing_104,1,payload,3);
      RETIRE();
     }
     if(time_counter_144>=240){
      owner_398->dispatch_character_wave_handle(57);
      float payload[3]={-atan2_degrees(target_170->y_f0+100.0-y_f0,(target_170->x_ec-x_ec)*facing_104),80.0f,4.0f};
      spawn_unparented(860,x_ec,y_f0,facing_104,1,payload,3);
      RETIRE();
     }
     float payload[3]={0.0f,0.0f,2.0f};
     spawn_unparented(860,x_ec,y_f0,facing_104,1,payload,3);
     owner_398->dispatch_character_wave_handle(56);
     params_35c[0]=random_float(120)-60.0-90.0;
     rotation_12c=params_35c[0];
     motion_004.set_components(params_35c[0],params_35c[1]);
    }
    if(x_ec>1580.0f||x_ec<-300.0f||y_f0>1260.0f||y_f0<-300.0f)RETIRE();
  }
  if(sequence_index_13e==1){
   if(!related_39c)RETIRE();
   facing_104=related_39c->facing_104;
   x_ec=facing_104*related_39c->velocity_x_f4+related_39c->x_ec;
   y_f0=related_39c->velocity_y_f8+related_39c->y_f0;
   rotation_12c=related_39c->rotation_12c;
   if(related_39c->frame_index_140>0)RETIRE();
  }
  if(sequence_index_13e==2){
   scale_y_120=scale_x_11c=scale_x_11c-AS_DOUBLE(0.01f);
   if(color_a_113>20)color_a_113-=20; else RETIRE();
  }
  if(sequence_index_13e==3){
   {float scale=scale_x_11c;scale_y_120=scale_x_11c=scale+field_378;}
   field_378-=AS_DOUBLE(0.1f);
   if(field_378<=0.005f)field_378=0.005f;
   if(color_a_113>5)color_a_113-=5; else RETIRE();
  }
  if(sequence_index_13e==4||sequence_index_13e==8){
   advance_six(0);
   if(field_190!=0){
    word_36c=5;
    if(++word_36e>=3){
     word_36e=0;
     field_190=0;
    }
   }
   if(word_36c==0)motion_004.set_components(params_35c[0],params_35c[1]);
   else{
    --word_36c;
    motion_004.set_components(params_35c[0],params_35c[1]*AS_DOUBLE(0.02f));
   }
   float payload[3]={rotation_12c,0.0f,7.0f};
   spawn_unparented(860,x_ec,y_f0,facing_104,1,payload,3);
   if(x_ec>1680.0||x_ec<-300.0f||y_f0>1200.0f||y_f0<-300.0f)RETIRE();
  }
  if(sequence_index_13e==5){
   scale_y_120=scale_x_11c=scale_x_11c*AS_DOUBLE(0.99f);
   if(color_a_113>6)color_a_113-=6; else RETIRE();
  }
  if(sequence_index_13e==6){
   {float scale=scale_x_11c;scale_y_120=scale_x_11c=scale+field_378;}
   field_378-=AS_DOUBLE(0.1f);
   if(field_378<=0.005f)field_378=0.005f;
   if(color_a_113>5)color_a_113-=5; else RETIRE();
  }
  if(sequence_index_13e==7){
   {float scale=scale_x_11c;scale_y_120=scale_x_11c=scale+field_378;}
   field_378-=AS_DOUBLE(0.1f);
   if(field_378<=0.005f)field_378=0.005f;
   if(color_a_113>10)color_a_113-=10; else RETIRE();
  }
  STEP();
  FRAME_EXIT();
 case 861:
  switch(sequence_index_13e){
  case 0:
   if(owner_398->continuous_time_stop_ticks_890>0 && word_36c==0){
    if(color_a_113<220)color_a_113+=25;
    else color_a_113=255;
   }else word_36c=1;
   if(word_36c==1){
    if(color_a_113>10)color_a_113-=10; else RETIRE();
   }
   break;
  case 1:
   if(owner_398->word_4a8==0)word_360=0;
   if(frame_index_140>1)velocity_y_f8-=0.5;
   if(frame_index_140==0){
    if(word_36c==0){
     if(color_a_113<=250)color_a_113+=5;
     else{
      color_a_113=255;
      word_36c=1;
      field_114=0;
      byte_194=1;
     }
    }else{
     params_35c[1]+=0.25;
     motion_004.set_components(params_35c[0],params_35c[1]);
    }
    if(field_190==6||field_190==2||field_190==4||field_190==8){
     release_secondary();
     owner_398->dispatch_character_wave_handle(3);
     set_sequence_frame(2);
     velocity_x_f4=-velocity_x_f4*(0.5-random_float(30)*AS_DOUBLE(0.01f));
     velocity_y_f8=static_cast<float>(random_float(30)*AS_DOUBLE(0.1f))+5.0;
     return;
    }
    if(field_190!=0){
     release_secondary();
     next_sequence_frame();
     return;
    }
   }
   if(frame_index_140==1){
    if(color_a_113>15)color_a_113-=15; else RETIRE();
   }
   if(frame_index_140==2){
    rotation_12c-=30.0;
    velocity_y_f8-=0.5;
    if(color_a_113>10)color_a_113-=10; else RETIRE();
   }
   break;
  case 2:
   if(owner_398->word_4a8==0)word_360=0;
   if(!related_39c)RETIRE();
   facing_104=related_39c->facing_104;
   x_ec=facing_104*related_39c->velocity_x_f4+related_39c->x_ec;
   y_f0=related_39c->velocity_y_f8+related_39c->y_f0;
   rotation_12c=related_39c->rotation_12c;
   if(related_39c->color_a_113>=255){
    if(color_a_113<=235)color_a_113+=20;
    else color_a_113=255;
   }
   if(related_39c->frame_index_140>0)RETIRE();
   break;
  case 3:
   if(owner_398->word_4a8==0)word_360=0;
   if(frame_index_140==0){
    if(owner_398->health_184<=0)RETIRE();
    rotation_12c=params_35c[0]+=params_35c[3];
    params_35c[1]+=0.25;
    motion_004.set_components(params_35c[0],params_35c[1]);
    if(time_counter_144%5==0){
     float payload[4]={params_35c[0],0.0f,1.0f,time_counter_144*0.04f};
     spawn_unparented(861,x_ec,y_f0,facing_104,1,payload,4);
    }
   }
   if(frame_index_140==1){
    if(color_a_113>=10)color_a_113-=10; else RETIRE();
   }
   if(frame_index_140==2){
    velocity_y_f8-=0.35f;
    rotation_12c-=30.0;
    if(color_a_113>10)color_a_113-=10; else RETIRE();
   }
   break;
  }
  if(is_outside_wide())RETIRE();
  STEP();
  FRAME_EXIT();
 case 862:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  switch(sequence_index_13e){
  case 1:
   x_ec=target_170->x_ec;
   y_f0=target_170->y_f0+100.0;
   if(word_36e==0){
    if(target_170->health_184<=0)RETIRE();
    if(owner_398->check_469ef0())RETIRE();
    if(owner_398->action_id_13c>=600 && owner_398->action_id_13c<=699 && owner_398->action_id_13c!=612)RETIRE();
    if(owner_398->action_id_13c==612 && owner_398->frame_index_140==0)RETIRE();
    if(field_378<90.0f){
     field_378+=3.0;
     rotation_12c=lookup_orientation_cosine_quantized_abs(field_378)*params_35c[0];
     scale_y_120=scale_x_11c=lookup_orientation_sine_quantized_abs(-field_378);
    }else{
     rotation_12c=0.0f;
     scale_y_120=scale_x_11c=1.0f;
     field_378=90.0f;
     if(++word_36c>=3){
      word_36e=1;
      owner_398->dispatch_character_wave_handle(53);
      owner_398->continuous_time_stop_ticks_890=210;
      owner_398->word_898=210;
      float payload[3]={0.0f,0.0f,10.0f};
      spawn_unparented(862,x_ec,y_f0,facing_104,1,payload,3);
      payload[1]=0.5f;
      payload[2]=8.0f;
      spawn_unparented(862,x_ec,y_f0,facing_104,1,payload,3);
      payload[0]=0.0f;
      payload[1]=0.0f;
      payload[2]=0.0f;
      spawn_unparented(854,640.0f,480.0f,1,-2,payload,3);
     }
    }
   }else{
    scale_y_120=scale_x_11c=scale_x_11c+AS_DOUBLE(0.15f);
    if(color_a_113>=20)color_a_113-=20; else RETIRE();
   }
   break;
  case 2:
   if(!related_39c)RETIRE();
   x_ec=related_39c->x_ec;
   y_f0=related_39c->y_f0;
   if(related_39c->word_36e==0){
    float limit=(related_39c->word_36c/30)*30.0;
    rotation_12c+=10.0;
    scale_x_11c=owner_398->scale_x_11c;
    scale_y_120=owner_398->scale_y_120;
    if(rotation_12c>limit)rotation_12c=limit;
   }else{
    scale_x_11c=owner_398->scale_x_11c;
    scale_y_120=owner_398->scale_y_120;
    rotation_12c+=33.0;
    if(color_a_113>=20)color_a_113-=20; else RETIRE();
   }
   break;
  case 3:
   if(!related_39c)RETIRE();
   x_ec=related_39c->x_ec;
   y_f0=related_39c->y_f0;
   if(related_39c->word_36e==0){
    rotation_12c=0.0f;
    scale_x_11c=owner_398->scale_x_11c;
    scale_y_120=owner_398->scale_y_120;
   }else{
    scale_x_11c=owner_398->scale_x_11c;
    scale_y_120=owner_398->scale_y_120;
    rotation_12c-=23.0;
    if(color_a_113>=20)color_a_113-=20; else RETIRE();
   }
   break;
  case 4:
   {float scale=scale_x_11c;scale_x_11c=scale+field_378;}
   field_378-=AS_DOUBLE(0.1f);
   if(field_378<=0.02f)field_378=0.02f;
   if(time_counter_144<=3)scale_y_120+=0.5;
   else scale_y_120*=AS_DOUBLE(0.9f);
   if(time_counter_144>=5){
    if(color_g_111>=10){
     color_g_111-=10;
     color_b_110-=10;
    }else{
     color_g_111=0;
     color_b_110=0;
     if(color_a_113>=10)color_a_113-=10; else RETIRE();
    }
   }
   break;
  case 5:case 6:
   {float scale=scale_x_11c;scale_x_11c=scale+field_378;}
   field_378-=AS_DOUBLE(0.1f);
   if(field_378<=0.02f)field_378=0.02f;
   scale_y_120=scale_x_11c;
   {float angle=rotation_12c;rotation_12c=angle+params_35c[1];}
   params_35c[1]*=AS_DOUBLE(0.95f);
   if(time_counter_144>=5){
    if(color_g_111>=10){
     color_g_111-=10;
     color_b_110-=10;
    }else{
     color_g_111=0;
     color_b_110=0;
     if(color_a_113>=10)color_a_113-=10; else RETIRE();
    }
   }
   break;
  case 7:
   if(field_190==1||field_190==7){
    if(word_36c==0){
     word_36c=1;
     float payload[3]={720.0f,0.0f,1.0f};
     spawn_unparented(862,target_170->x_ec,target_170->y_f0+100.0,1,-1,payload,3);
    }
   }
   break;
  case 8:
   scale_y_120=scale_x_11c=params_35c[1]+scale_x_11c;
   params_35c[1]*=AS_DOUBLE(0.95f);
   if(color_a_113>=8)color_a_113-=8; else RETIRE();
   break;
  case 9:
   rotation_12c=field_378+rotation_12c;
   rotation_y_128+=field_37c;
   rotation_x_124+=field_380;
   scale_y_120=scale_x_11c=params_35c[1]+scale_x_11c;
   x_ec=target_170->x_ec;
   y_f0=target_170->y_f0+100.0;
   field_37c*=AS_DOUBLE(0.9f);
   field_380*=AS_DOUBLE(0.9f);
   params_35c[1]*=AS_DOUBLE(0.97f);
   if(time_counter_144>=40){
    if(color_a_113>=12)color_a_113-=12; else RETIRE();
   }
   break;
  case 10:
   if(owner_398->word_894==0)RETIRE();
   x_ec=target_170->x_ec;
   y_f0=target_170->y_f0+100.0;
   if(time_counter_144%60==0){
    float payload[3]={0.0f,0.5f,8.0f};
    spawn_unparented(862,x_ec,y_f0,1,1,payload,3);
   }
   if(time_counter_144%20==0){
    float payload[3]={0.0f,static_cast<float>(random_float(10)*AS_DOUBLE(0.01f)+AS_DOUBLE(0.1f)),9.0f};
    spawn_unparented(862,x_ec,y_f0,1,1,payload,3);
   }
   break;
  }
  STEP();
  if(OUTSIDE(1380.0f,-100.0,1000.0,-160.0f))RETIRE();
  if(advance_frame())--lifetime_34c;
  if(frame_timer_142==0 && frame_index_140==3)--lifetime_34c;
  if(sequence_index_13e<=2 && frame_timer_142==0 && frame_index_140==2){
   replace_secondary(994,4.0f,10,2,2);
   float payload[3]={params_35c[0],0.0f,3.0f};
   PARENTED(802,-1,3);
  }
  return;
 case SakuyaStoryObjectSilverBound:
  if(field_190==th123::CollisionClashOverpowered || is_outside_wide())RETIRE();
  if(sequence_index_13e<=2){
   if(frame_index_140==0){advance_six(3);
    if (owner_398->health_184 <= 0 || CONTACT24768) {
     next_sequence_frame();
     owner_398->dispatch_character_wave_handle(3);
     time_counter_144 = 0;
     velocity_x_f4 = -velocity_x_f4 * 0.5;
     velocity_y_f8 = static_cast<float>(random_float(40) * AS_DOUBLE(0.1f) + 6.0);
     return;
    }
    if(byte_194<=0){field_37c-=20.0;color_a_113=static_cast<unsigned char>(field_37c);if(field_37c<0)RETIRE();}
    else if(sequence_index_13e==0 || (sequence_index_13e==1 && (g_battle_difficulty==DifficultyLunatic || g_battle_difficulty==DifficultyHard))){
        if (facing_104 * velocity_x_f4 > 0 && x_ec >= g_battle_camera.viewport_right) {
            velocity_x_f4 = -velocity_x_f4;
            if (sequence_index_13e == 0) {
                velocity_x_f4 *= 0.5;
                velocity_y_f8 *= 0.5;
            }
            owner_398->dispatch_character_wave_handle(3);
            field_190 = 0;
            next_sequence_block();
            rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
        }
        if (facing_104 * velocity_x_f4 < 0 && x_ec <= g_battle_camera.viewport_left) {
            velocity_x_f4 = -velocity_x_f4;
            if (sequence_index_13e == 0) {
                velocity_x_f4 *= 0.5;
                velocity_y_f8 *= 0.5;
            }
            owner_398->dispatch_character_wave_handle(3);
            field_190 = 0;
            next_sequence_block();
            rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
        }
        if (velocity_y_f8 > 0 && y_f0 >= g_battle_camera.viewport_top) {
            velocity_y_f8 = -velocity_y_f8;
            if (sequence_index_13e == 0) {
                velocity_x_f4 *= 0.5;
                velocity_y_f8 *= 0.5;
            }
            owner_398->dispatch_character_wave_handle(3);
            field_190 = 0;
            next_sequence_block();
            rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
        }
        if (velocity_y_f8 < 0 && y_f0 <= 0) {
            velocity_y_f8 = -velocity_y_f8;
            if (sequence_index_13e == 0) {
                velocity_x_f4 *= 0.5;
                velocity_y_f8 *= 0.5;
            }
            owner_398->dispatch_character_wave_handle(3);
            field_190 = 0;
            next_sequence_block();
            rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
        }
    }
   }
   if (frame_index_140 == 1) {
       rotation_12c += 30.0;
       velocity_y_f8 -= 0.5;
       if (y_f0 + velocity_y_f8 <= 0 && velocity_y_f8 < 0)
           velocity_y_f8 = -velocity_y_f8 * 0.5;
       if (time_counter_144 >= 30) {
           if(color_a_113>20)color_a_113-=20; else RETIRE();
       }
   }
  }
  if (sequence_index_13e == 3) {
      if (!related_39c)
          RETIRE();
      facing_104 = related_39c->facing_104;
      x_ec = related_39c->x_ec;
      y_f0 = related_39c->y_f0;
      rotation_12c = related_39c->rotation_12c;
      if (related_39c->byte_194 <= 0) {
          if (color_a_113 < 20)
              RETIRE();
          color_a_113 -= 20;
      }
      if (related_39c->frame_index_140 > 0)
          RETIRE();
  }
  STEP();FRAME_EXIT();
 case SakuyaStoryObjectStopwatch:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  switch(sequence_index_13e){
  case 0:{
   rotation_12c+=1.0;
   if(word_36c==0){scale_x_11c+=AS_DOUBLE(0.05f);if(scale_x_11c>=1){scale_x_11c=1;scale_y_120=1;word_36c=1;}scale_y_120=scale_x_11c;}
   if (word_36c == 1) {
       ++word_36e;
       if (word_36e >= 600 || word_370 > 180)
           word_36c = 2;
       float radius = static_cast<float>(scale_x_11c * 90.0);
       double y_square = square_float_value(
           static_cast<float>(target_170->y_f0 + 100.0 - y_f0));
       if (sqrt_float_value(static_cast<float>(
               square_float_value(target_170->x_ec - x_ec) + y_square)) <
           radius) {
           ++word_370;
           target_170->hit_stop_196 = 2;
       }
   }
   if(word_36c==2){scale_y_120=scale_x_11c=static_cast<float>(scale_x_11c-AS_DOUBLE(0.025f));if(color_a_113>10)color_a_113-=10; else RETIRE();}
   MOVE();
   params_35c[SpawnParamSpeed] *= AS_DOUBLE(0.9f);
   if (params_35c[SpawnParamSpeed] < 1.5f)
       params_35c[SpawnParamSpeed] = 1.5f;
   STEP();
   if (OUTSIDE(1480.0f, -200.0, 1000.0, -260.0f))
       RETIRE();
   break;
  }
  case 1:
   rotation_12c -= 2.0;
   if (related_39c) {
    x_ec = related_39c->x_ec;
    y_f0 = related_39c->y_f0;
    scale_x_11c = related_39c->scale_x_11c;
    scale_y_120 = related_39c->scale_y_120;
    color_a_113 = related_39c->color_a_113;
   } else RETIRE();
   break;
  case 2:
   rotation_12c += 6.0;
   if (related_39c) {
    x_ec = related_39c->x_ec;
    y_f0 = related_39c->y_f0;
    scale_x_11c = related_39c->scale_x_11c;
    scale_y_120 = related_39c->scale_y_120;
    color_a_113 = related_39c->color_a_113;
   } else RETIRE();
   break;
  case 3:
   rotation_12c += 1.0;
   if (related_39c) {
    x_ec = related_39c->x_ec;
    y_f0 = related_39c->y_f0;
    scale_x_11c = related_39c->scale_x_11c;
    scale_y_120 = related_39c->scale_y_120;
    color_a_113 = related_39c->color_a_113;
   } else RETIRE();
   break;
  case 4:
   {float scale=scale_x_11c;scale_x_11c=scale+field_378;}
   field_378-=AS_DOUBLE(0.1f);
   if(field_378<=0.02f)field_378=0.02f;
   scale_y_120 = time_counter_144 <= 3 ? scale_y_120 + 0.5 : scale_y_120 * AS_DOUBLE(0.9f);
   if (time_counter_144 >= 5) {
    if (color_g_111 >= 10) {
     color_g_111 -= 10;
     color_b_110 -= 10;
    } else {
     color_g_111 = 0;
     color_b_110 = 0;
     if (color_a_113 >= 10) color_a_113 -= 10;
     else RETIRE();
    }
   }
   break;
  case 5:case 6:
   {float scale=scale_x_11c;scale_x_11c=scale+field_378;}
   field_378-=AS_DOUBLE(0.1f);
   if(field_378<=0.02f)field_378=0.02f;
   scale_y_120 = scale_x_11c;
   {float angle=rotation_12c;rotation_12c=angle+params_35c[SpawnParamSpeed];}
   params_35c[SpawnParamSpeed] *= AS_DOUBLE(0.95f);
   if (time_counter_144 >= 5) {
    if (color_g_111 >= 10) {
     color_g_111 -= 10;
     color_b_110 -= 10;
    } else {
     color_g_111 = 0;
     color_b_110 = 0;
     if (color_a_113 >= 10) color_a_113 -= 10;
     else RETIRE();
    }
   }
   break;
  case 7:
   if (frame_index_140 < 2) {
    advance_six(10);
    if (owner_398->health_184 <= 0 || CONTACT2468) {
     byte_194 = 0;
     set_sequence_frame(2);
     owner_398->dispatch_character_wave_handle(3);
     time_counter_144 = 0;
     velocity_x_f4 = -velocity_x_f4 * (0.5 - random_float(30) * AS_DOUBLE(0.01f));
     velocity_y_f8 = static_cast<float>(random_float(30) * AS_DOUBLE(0.1f)) + 5.0;
     return;
    }
   }
   if (frame_index_140 == 2) {
    rotation_12c -= 30.0;
    velocity_y_f8 -= 0.5;
    if(color_a_113>10)color_a_113-=10; else RETIRE();
   }
   STEP();
   if (OUTSIDE(1480.0f, -200.0, 1000.0, -260.0f)) RETIRE();
   break;
  case 8:
      if (!related_39c)
          RETIRE();
      facing_104 = related_39c->facing_104;
      if (related_39c->frame_index_140 != 0)
          RETIRE();
      x_ec = related_39c->x_ec;
      y_f0 = related_39c->y_f0;
      facing_104 = related_39c->facing_104;
      break;
  }
  break;
 case TIME_STOP_KNIFE_VOLLEY:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  switch(sequence_index_13e){case 0:case 1:case 2:{
   if (frame_index_140 < 2) {
    switch (g_battle_difficulty) {
    case DifficultyHard:
    case DifficultyLunatic:
     advance_six(0);
     break;
    case DifficultyNormal:
     advance_six(10);
     break;
    case DifficultyEasy:
     advance_six(1);
     break;
    }
    if (owner_398->health_184 <= 0 || CONTACT2468) {
     byte_194 = 0;
     owner_398->dispatch_character_wave_handle(3);
     set_sequence_frame(2);
     release_secondary();
     velocity_x_f4 = -velocity_x_f4 * (0.5 - random_float(30) * AS_DOUBLE(0.01f));
     velocity_y_f8 = static_cast<float>(random_float(30) * AS_DOUBLE(0.05f)) + 5.0;
    }
    if (sequence_index_13e == 0 || sequence_index_13e == 1) {
     if (frame_index_140 == 0) {
      if (owner_398->continuous_time_stop_ticks_890 > 0) {
       velocity_x_f4 = 0;
       velocity_y_f8 = 0;
       if (owner_398->continuous_time_stop_ticks_890 > 30) {
        rotation_12c += field_378;
        byte_194 = 0;
       }
       if (owner_398->continuous_time_stop_ticks_890 == 30) {
        byte_194 = 1;
        field_190 = 0;
        next_sequence_block();
        turn_heading(0, 360.0f, 100.0f);
        params_35c[SpawnParamHeading] = (random_float(30) - 15.0) + params_35c[SpawnParamHeading];
        rotation_12c = params_35c[SpawnParamHeading];
        params_35c[SpawnParamSpeed] = static_cast<float>(random_float(30) * AS_DOUBLE(0.1f) + 3.0);
        return;
       }
      } else {
       motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed] + field_37c);
       field_37c *= AS_DOUBLE(0.85f);
       rotation_12c = params_35c[SpawnParamHeading];
      }
     } else {
      word_360 = 0;
     }
    }
    if(sequence_index_13e==2){word_360=0;MOVE();rotation_12c=params_35c[SpawnParamHeading];}
   }
   if (frame_index_140 == 2) {
    word_360 = 0;
    rotation_12c -= 30.0;
    velocity_y_f8 -= 0.5;
    if(color_a_113>10)color_a_113-=10; else RETIRE();
   }
  } break;
  case 3: {
      if (!related_39c)
          RETIRE();
      facing_104 = related_39c->facing_104;
      rotation_12c = related_39c->rotation_12c;
      if (related_39c->frame_index_140 > 1)
          RETIRE();
      x_ec = facing_104 * related_39c->velocity_x_f4 + related_39c->x_ec;
      y_f0 = related_39c->velocity_y_f8 + related_39c->y_f0;
      facing_104 = related_39c->facing_104;
  } break;
  }
  STEP();if(x_ec>1780.0 || x_ec<-500.0 || y_f0>1400.0f || y_f0<-560.0f)RETIRE();
  if(advance_frame())--lifetime_34c;if(frame_timer_142==0 && frame_index_140==3)--lifetime_34c;return;
 case TIME_STOP_KNIFE_RING:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  switch(sequence_index_13e){case 0:case 1:case 2:{
   if (frame_index_140 < 2) {
    switch (sequence_index_13e) {
    case 0:
     advance_six(0);
     break;
    case 1:
     advance_six(0);
     break;
    case 2:
     advance_six(1);
     break;
    }
    if (owner_398->health_184 <= 0 || CONTACT2468) {
     byte_194 = 0;
     owner_398->dispatch_character_wave_handle(3);
     set_sequence_frame(2);
     release_secondary();
     velocity_x_f4 = -velocity_x_f4 * (0.5 - random_float(30) * AS_DOUBLE(0.01f));
     velocity_y_f8 = static_cast<float>(random_float(30) * AS_DOUBLE(0.05f)) + 5.0;
    }
    if (sequence_index_13e == 0 || sequence_index_13e == 1) {
     if (frame_index_140 == 0) {
      if (owner_398->continuous_time_stop_ticks_890 > 0) {
       byte_194 = 0;
       // The ring enters its held sequence at the start of the stop.
       if (owner_398->continuous_time_stop_ticks_890 == 60) {
        next_sequence_block();
        return;
       }
       if (owner_398->continuous_time_stop_ticks_890 == 1) {
        byte_194 = 1;
        field_190 = 0;
       }
      }
     } else {
      word_360 = 0;
     }
    }
    if (sequence_index_13e == 2) {
     word_360 = 0;
     MOVE();
     rotation_12c = params_35c[SpawnParamHeading];
    }
   }
   if (frame_index_140 == 2) {
    word_360 = 0;
    rotation_12c -= 30.0;
    velocity_y_f8 -= 0.5;
    if(color_a_113>10)color_a_113-=10; else RETIRE();
   }
  } break;
  case 3: {
      if (!related_39c)
          RETIRE();
      facing_104 = related_39c->facing_104;
      rotation_12c = related_39c->rotation_12c;
      if (related_39c->frame_index_140 > 1)
          RETIRE();
      x_ec = facing_104 * related_39c->velocity_x_f4 + related_39c->x_ec;
      y_f0 = related_39c->velocity_y_f8 + related_39c->y_f0;
      facing_104 = related_39c->facing_104;
  } break;
  }
  if(owner_398->continuous_time_stop_ticks_890==0)STEP();
  if((x_ec>1780.0 || x_ec<-500.0 || y_f0>1400.0f || y_f0<-560.0f))RETIRE();
  if(advance_frame())--lifetime_34c;if(frame_timer_142==0 && frame_index_140==3)--lifetime_34c;return;
 case FighterObjectParticle:update_ping_pong_motion();FRAME_EXIT();
 case FighterObjectGuardBarrier:
     if (sequence_index_13e == 0) {
         if (owner_398->action_id_13c > FighterCrouchingGuardFirst - 1 && owner_398->action_id_13c < FighterAirGuard) {
             x_ec = facing_104 * 57 + owner_398->x_ec;
             y_f0 = owner_398->y_f0 + 60.0;
         }
         if (owner_398->action_id_13c > FighterHitReactionLast && owner_398->action_id_13c < FighterCrouchingGuardFirst) {
             x_ec = facing_104 * 57 + owner_398->x_ec;
             y_f0 = owner_398->y_f0 + 94.0;
         }
         if (owner_398->action_id_13c == FighterAirGuard) {
             x_ec = facing_104 * 57 + owner_398->x_ec;
             y_f0 = owner_398->y_f0 + 100.0;
         }
         if (owner_398->action_id_13c < FighterStandingGuardFirst || owner_398->action_id_13c > FighterAirGuard) {
             next_sequence_block();
             owner_398->byte_7f5 = 0;
         }
     }
  if (sequence_index_13e == 1) {
   if (color_a_113 >= 10) {
    color_a_113 -= 10;
    FRAME_EXIT();
   }
   RETIRE();
  }
  break;
 case FighterObjectStoryCarrier:
  switch (sequence_index_13e) {
  case 0:
  case 1:
  case 2:
   owner_398->x_ec = x_ec;
   if (x_ec > 1480.0f || x_ec < -200.0) RETIRE();
   if (sequence_index_13e >= 1) velocity_y_f8 -= gravity_100;
   break;
  case 4: {
   velocity_y_f8 -= AS_DOUBLE(0.35f);
   const double next_y = static_cast<double>(velocity_y_f8) + y_f0;
   if (next_y <= stage_surface_height()) {
    owner_398->story_effect_phase_done_86c = 1;
    y_f0 = stage_surface_height();
    velocity_x_f4 = 0;
    velocity_y_f8 = 0;
    gravity_100 = 0;
    select_sequence(5);
    return;
   }
   break;
  }
  case 6:
   if (owner_398->story_effect_resume_requested_86e == 1) {
    next_sequence_block();
    facing_104 = 1;
    return;
   }
   break;
  case 7:
  case 8:
   if (sequence_index_13e >= 8) velocity_y_f8 -= gravity_100;
   break;
  }
  x_ec += facing_104 * velocity_x_f4;
  y_f0 += velocity_y_f8;
  if (advance_frame()) --lifetime_34c;
  if (time_counter_144 == 0 && frame_timer_142 == 0 &&
      frame_index_140 == 0 && sequence_index_13e == 1) {
   velocity_x_f4 = 15.0f;
   velocity_y_f8 = 15.0f;
   gravity_100 = 0.2f;
  }
  if (time_counter_144 == 0 && frame_timer_142 == 0 &&
      frame_index_140 == 0 && sequence_index_13e == 8) {
   velocity_x_f4 = 15.0f;
   velocity_y_f8 = 15.0f;
   gravity_100 = 0.2f;
  }
  return;
 default:update_default_action();return;
 }
 FRAME_EXIT();
}

namespace th105 {
#undef random_float
#undef AS_DOUBLE
#undef MOVE
#undef STEP
#undef RETIRE
#undef FRAME_EXIT
#undef OUTSIDE
#undef CONTACT2468
#undef CONTACT24768
#undef PARENTED
}

} // namespace th123
