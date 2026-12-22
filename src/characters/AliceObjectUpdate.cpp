// TH123 JP 1.10a Alice object update at 0x00527280.
#include "AliceObjectUpdate.hpp"

namespace th123 {

enum AliceUpdateConstants {
    AliceObjectAction812 = 812,
    AliceObjectAction822 = 822,
    AliceObjectAction860 = 860,
    AliceObjectAction861 = 861,
    AliceObjectAction910 = 910,
    AliceObjectAction920 = 920,
    AliceObjectAction930 = 930,
    AliceObjectAction931 = 931,
    AliceObjectAction932 = 932,
    AliceObjectAction933 = 933,
    AliceObjectAction940 = 940,
    AliceObjectAction941 = 941,
    AliceObjectAction942 = 942,
    AliceObjectAction970 = 970,
    AliceObjectArtfulSacrifice = 850,
    AliceObjectDeployableDollChild = 806,
    AliceObjectDollsWar = 854,
    AliceObjectFutureBunraku = 858,
    AliceObjectHollandDoll = 857,
    AliceObjectHouraiDoll = 855,
    AliceObjectLittleLegion = 851,
    AliceObjectMelee = 849,
    AliceObjectNingyouKasou = 816,
    AliceObjectNingyouKisou = 811,
    AliceObjectNingyouMusou = 815,
    AliceObjectNingyouOkisou = 820,
    AliceObjectNingyouSensou = 821,
    AliceObjectNingyouSousou = 810,
    AliceObjectOoedoKarakuriDoll = 817,
    AliceObjectOrbitDollActivation = 831,
    AliceObjectOrbitDollAllActivation = 834,
    AliceObjectReturnInanimateness = 853,
    AliceObjectSeekerDolls = 856,
    AliceObjectShanghaiDoll = 852,
    AliceObjectShot6B = 803,
    AliceObjectShot6BChild = 804,
    AliceObjectShot6BChildB = 807,
    AliceObjectShotBA = 801,
    AliceObjectShotBB = 802,
    AliceObjectShotBChild = 800,
    AliceObjectSummonOrbitDoll = 830,
    AliceSkillNingyouSensou = 545,
    AliceSkillOoedoKarakuriDoll = 530,
    AliceSpellFutureBunraku = 608,
    AliceSpellHouraiDoll = 605,
    AliceSpellShanghaiDoll = 602,
    AliceStoryObjectSoldierOfCross = 901,
    AliceStoryObjectSoullessFolkDance = 902,
    AliceStoryObjectSoullessFolkDanceChild = 903,
    AliceStoryObjectSuicideSquad = 900,
    COMMANDED_DOLL = 825,
    COMMAND_ALL_ORBIT_DOLLS = 566,
    COMMAND_ONE_ORBIT_DOLL = 565,
    COMMAND_PLACED_DOLLS = 560,
    CommonEffectHitA = 1,
    CommonEffectSmallOrb = 201,
    DEPLOYABLE_DOLL = 805,
    DOLL_CHAIN_PROJECTILE = 827,
    DifficultyEasy = 0,
    DifficultyHard = 2,
    DifficultyLunatic = 3,
    DifficultyNormal = 1,
    FighterAirAttack2A = 308,
    FighterAirAttack6A = 307,
    FighterAirAttack8A = 309,
    FighterAirGuard = 158,
    FighterAirShot2B = 406,
    FighterAirShot2C = 416,
    FighterAirShot6B = 405,
    FighterAirShot6C = 415,
    FighterAirShotB = 404,
    FighterAirShotC = 414,
    FighterAttack3A = 304,
    FighterAttack6A = 302,
    FighterAttackFarA = 301,
    FighterCrouchingGuardFirst = 154,
    FighterDashShotB = 408,
    FighterDashShotC = 418,
    FighterHitReactionFirst = 50,
    FighterHitReactionLast = 149,
    FighterLastBeforeHitReaction = 49,
    FighterObjectGuardBarrier = 998,
    FighterObjectParticle = 980,
    FighterObjectStoryCarrier = 999,
    FighterShot2B = 402,
    FighterShot2C = 412,
    FighterShot6C = 411,
    FighterShotB = 400,
    FighterShotC = 410,
    FighterStandingGuardFirst = 150,
    ORBIT_DOLL_COUNT = 0,
    PLACED_DOLL_COUNT = 1,
    SPELL_COMMANDED_DOLL = 859,
    SPELL_COMMAND_PLACED_DOLLS = 609,
    SkillStrong = 1,
    SystemSoundSwingLight = 27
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

#define R(n) static_cast<unsigned>(selector_random_roll(n))
#define RF(n) static_cast<float>(R(n))
#define TURN_TO_OWNER()                                      \
    do {                                                     \
        byte_358 = -1;                                     \
        if (x_ec - owner_398->x_ec > 0.0f) \
            facing_104 = -1;                                     \
        if (x_ec - owner_398->x_ec < 0.0f) \
            facing_104 = 1;                                      \
        field_378 = 0.0f;                                 \
    } while (0)
#define FACE_OWNER()                                         \
    do {                                                     \
        byte_358 = -1;                                     \
        if (x_ec - owner_398->x_ec > 0.0f) \
            facing_104 = -1;                                     \
        if (x_ec - owner_398->x_ec < 0.0f) \
            facing_104 = 1;                                      \
    } while (0)
static __forceinline void accumulate(float &total, float amount) { total += amount; }
#define RETIRE() do { --lifetime_34c; return; } while (0)
#define MOVE() do { x_ec = facing_104 * velocity_x_f4 + x_ec; y_f0 = velocity_y_f8 + y_f0; } while (0)
#define BUNRAKU_MOVE() \
    x_ec = facing_104 * velocity_x_f4 + x_ec; \
    y_f0 = velocity_y_f8 + y_f0; \
    if (y_f0 <= 0.0f) \
        y_f0 = 0.0f; \
    if (x_ec > 1260.0f) \
        x_ec = 1260.0f; \
    if (x_ec < 20.0f) \
        x_ec = 20.0f
#define OFFSTAGE() \
    (x_ec > 1380.0f || x_ec < -100.0f || y_f0 > 1000.0f || y_f0 < -160.0f)
#define NEAR_TARGET(limit_x, limit_y) \
    (square_float_value(x_ec - target_170->x_ec) <= limit_x && \
     square_float_value(y_f0 - target_170->y_f0) <= limit_y)
#define BOMB_BLAST() \
    stage_projection_enabled_135 = 0; \
    float packet[3] = {0.0f, 0.0f, 2.0f}; \
    spawn_unparented(AliceObjectAction861, x_ec, y_f0, facing_104, 1, packet, 3); \
    owner_398->dispatch_character_wave_handle(6)
#define BOMB_REBOUND(ground) \
    y_f0 = ground; \
    velocity_y_f8 = 12.0f; \
    velocity_x_f4 = -10.0f; \
    return
#define BOMB_FALL() \
    select_sequence(6); \
    velocity_x_f4 = 0.0f; \
    velocity_y_f8 = 7.5f; \
    return
#define SPEED_LIMIT5() \
    if (velocity_x_f4 > 5.0f) \
        velocity_x_f4 = 5.0f; \
    if (velocity_x_f4 < -5.0f) \
        velocity_x_f4 = -5.0f; \
    if (velocity_y_f8 > 5.0f) \
        velocity_y_f8 = 5.0f; \
    if (velocity_y_f8 < -5.0f) \
        velocity_y_f8 = -5.0f
#define FACE_TARGET() \
    if (target_170->x_ec > x_ec) \
        facing_104 = 1; \
    else \
        facing_104 = -1
#define FOLLOW_ORBIT() \
    facing_104 = related_39c->facing_104; \
    x_ec = static_cast<float>( \
        lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] + \
        related_39c->x_ec); \
    y_f0 = static_cast<float>( \
        lookup_orientation_sine_quantized_abs(-params_35c[0]) * params_35c[1] + \
        related_39c->y_f0)
#define SPIRAL_STEP() \
    params_35c[0] += 0.25; \
    params_35c[1] += params_35c[3]; \
    params_35c[3] *= static_cast<double>(0.97f); \
    x_ec = static_cast<float>( \
        lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] * facing_104 + \
        field_37c); \
    y_f0 = static_cast<float>( \
        lookup_orientation_sine_quantized_abs(-params_35c[0]) * params_35c[1] + field_380)
#define RING_BURST() \
    float packet[3]; \
    for (float angle = 0.0f; angle < 8.0f; angle += 1.0) { \
        packet[0] = static_cast<float>(angle * 45.0); \
        packet[1] = 8.0f; \
        packet[2] = 16.0f; \
        spawn_unparented( \
            AliceObjectAction930, \
            static_cast<float>( \
                lookup_orientation_cosine_quantized_abs(-packet[0]) * 100.0 * facing_104 + x_ec), \
            static_cast<float>( \
                lookup_orientation_sine_quantized_abs(-packet[0]) * 100.0 + y_f0), \
            facing_104, 1, packet, 3); \
    } \
    for (float angle2 = 0.0f; angle2 < 4.0f; angle2 += 1.0) { \
        packet[0] = static_cast<float>(angle2 * 90.0); \
        packet[1] = 4.0f; \
        packet[2] = 16.0f; \
        spawn_unparented(AliceObjectAction930, x_ec, y_f0, facing_104, 1, packet, 3); \
    }
#define ROAM_CENTER() \
    field_378 += (640.0 - field_378) * static_cast<double>(0.02f); \
    field_37c += (640.0 - field_378) * static_cast<double>(0.02f); \
    params_35c[0] += 0.5; \
    if (params_35c[0] > 360.0f) \
        params_35c[0] -= 360.0; \
    float orbit_x = static_cast<float>( \
        lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] + field_378); \
    float orbit_y = static_cast<float>( \
        lookup_orientation_sine_quantized_abs(-params_35c[0]) * \
            (params_35c[1] * static_cast<double>(0.3f)) + field_37c)
#define ROAM_STEER() \
    velocity_x_f4 = static_cast<float>((orbit_x - x_ec) * static_cast<double>(0.01f)); \
    velocity_y_f8 = static_cast<float>((orbit_y - y_f0) * static_cast<double>(0.01f)); \
    if (lookup_orientation_sine_quantized_abs(-params_35c[0]) > 0.0f) \
        byte_358 = -1; \
    else \
        byte_358 = 1
#define SPARK_TRAIL() \
    if (time_counter_144 % 2 == 0 && time_counter_144 <= 45) { \
        float packet[3] = {static_cast<float>(RF(360)), \
                           static_cast<float>(RF(400) + 200.0), static_cast<float>(RF(7))}; \
        spawn_parented(933, x_ec, y_f0, facing_104, 1, packet, 3); \
    }
#define SNAP_TO_MUZZLE() \
    facing_104 = related_39c->facing_104; \
    x_ec = static_cast<float>( \
        facing_104 * related_39c->frame_data_158->offset_x_98 + related_39c->x_ec); \
    y_f0 = static_cast<float>(related_39c->y_f0 - related_39c->frame_data_158->offset_y_9c)
#define ORBIT_XY() \
    x_ec = static_cast<float>( \
        lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] * facing_104 + \
        field_37c); \
    y_f0 = static_cast<float>( \
        lookup_orientation_sine_quantized_abs(-params_35c[0]) * params_35c[1] + field_380)
#define BOSS_RING(count, scale_step, base) \
    for (float angle = 0.0f; angle < count; angle += 1.0) { \
        float packet[3] = { \
            static_cast<float>(angle * scale_step + RF(10)), \
            static_cast<float>(RF(25) * static_cast<double>(0.1f) + base), 0.0f}; \
        spawn_unparented( \
            AliceObjectAction941, \
            static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) * \
                                   (packet[1] * 10.0) * facing_104 + x_ec), \
            static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0]) * \
                                   (packet[1] * 3.0) + y_f0), \
            facing_104, \
            1 - 2 * (lookup_orientation_sine_quantized_abs(-packet[0]) > 0.0f), packet, 3); \
    }
#define BOSS_SHOWER() \
    if (word_36e > 0) for (int i = 0; i < word_36e; ++i) { \
        float packet[3] = { \
            static_cast<float>(RF(360)), \
            static_cast<float>(RF(20) * static_cast<double>(0.1f) + 3.0), 5.0f}; \
        spawn_unparented(AliceObjectAction941, x_ec, static_cast<float>(y_f0 + 255.0), \
                         facing_104, 1, packet, 3); \
    }
#define FINISH() do { if (advance_frame()) --lifetime_34c; return; } while (0)

__forceinline bool AliceObjectUpdateView::retire_on_collision5()
{
        if (field_190 == th123::CollisionClashOverpowered) { --lifetime_34c; return true; }
        return false;
    }

__forceinline bool AliceObjectUpdateView::emit_or_retire(int mode, int c1, int c2)
{
        if (emit_repeated(mode, c1, c2)) { --lifetime_34c; return true; }
        return false;
    }

__forceinline bool AliceObjectUpdateView::is_oob() const
{
        return x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -160.0;
    }

__forceinline bool AliceObjectUpdateView::is_vx_over5() const
{
        return velocity_x_f4 > 5.0f;
    }

void AliceObjectUpdateView::update_action_state() {
float nextY;
switch(action_id_13c) {
case AliceObjectShotBChild: {
    if(retire_on_collision5()) return;
    if(sequence_index_13e<=6) {
        if(frame_index_140==0) {
            set_hue_color(static_cast<int>(params_35c[3]) + time_counter_144 * 4);
            if(emit_or_retire(0,0,4)) return;
            if (field_190 != 0) {
                if (field_190 == th123::CollisionClashInterrupted) byte_194 = 0;
                next_sequence_frame();
                float packet[4] = {0.0f, 0.0f, 7.0f, static_cast<float>(static_cast<float>(time_counter_144) * 4.0 + params_35c[3])};
                spawn_unparented(AliceObjectShotBChild, x_ec, y_f0, facing_104, 1,
                                                packet, 4);
                return;
            }
            if(is_oob()) RETIRE();motion_004.set_components(params_35c[0],params_35c[1]);MOVE();
        }
        if(frame_index_140==1) {scale_x_11c*=static_cast<double>(0.85f);scale_y_120=scale_x_11c;if(color_a_113<=20) RETIRE();color_a_113-=20;}
    }
    else {set_hue_color(static_cast<int>(params_35c[3]) + time_counter_144 * 4);scale_x_11c+=static_cast<double>(0.02f);scale_y_120=scale_x_11c;if(color_a_113<=10) RETIRE();color_a_113-=10;}
    FINISH();
}
case AliceObjectShotBA: {
 {
    if(sequence_index_13e<=6) {
        if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
            owner_398->action_id_13c < FighterStandingGuardFirst && sequence_index_13e <= 5)
            select_sequence(6);

        if (owner_398->action_id_13c > 399 && owner_398->action_id_13c < 410) {
            if (((owner_398->action_id_13c == FighterAirShotB && owner_398->sequence_index_13e == 8) ||
                 (owner_398->action_id_13c == FighterAirShot6B && owner_398->sequence_index_13e == 8) ||
                 (owner_398->action_id_13c == FighterAirShot2B && owner_398->sequence_index_13e == 8)) &&
                sequence_index_13e <= 4) {
                select_sequence(5);
                TURN_TO_OWNER();
            }
        } else if (sequence_index_13e <= 4 &&
                   ((owner_398->action_id_13c >= 400 && owner_398->action_id_13c <= 407 &&
                     owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0) ||
                    owner_398->action_id_13c <= 399 || owner_398->action_id_13c >= 408)) {
            select_sequence(5);
            TURN_TO_OWNER();
        }
        switch(sequence_index_13e) {
        case 0:
            field_378 += velocity_x_f4;
            field_37c += velocity_y_f8;
            velocity_x_f4 *= 0.75;
            velocity_y_f8 = static_cast<float>(0.75 * velocity_y_f8);
            if (time_counter_144 >= 10)
                select_sequence(2);
            x_ec =
                static_cast<float>((static_cast<double>(field_378) + params_35c[0]) * facing_104 +
                                   owner_398->x_ec);
            y_f0 = static_cast<float>(static_cast<double>(params_35c[1]) + field_37c +
                                            owner_398->y_f0);
            break;
        case 2:
            x_ec =
                static_cast<float>((static_cast<double>(field_378) + params_35c[0]) * facing_104 +
                                   owner_398->x_ec);
            y_f0 = static_cast<float>(static_cast<double>(params_35c[1]) + field_37c +
                                            owner_398->y_f0);
            break;
        case 3:
            if(time_counter_144%3==0 && word_36c<=6) {
                owner_398->dispatch_character_wave_handle(0);
                ++word_36c;
                AliceUpdateFighterView *target = target_170;
                field_380 = -atan2_degrees(
                    static_cast<float>(target->y_f0 + 100.0 - y_f0),
                    static_cast<float>((target->x_ec - static_cast<double>(x_ec)) *
                                       facing_104));
                if (params_35c[2] == 1.0f) {
                    if (field_380 < 20.0f)
                        field_380 = 20.0f;
                    if (field_380 > 60.0)
                        field_380 = 60.0f;
                } else {
                    if (field_380 < -20.0f)
                        field_380 = -20.0f;
                    if (field_380 > 20.0f)
                        field_380 = 20.0f;
                }
                float packet[4];
                packet[0] = static_cast<float>(static_cast<double>(RF(20)) + field_380 - 10.0);
                packet[1] = 12.5f;
                packet[2] = 0.0f;
                packet[3] = static_cast<float>(word_36c * 35.0);
                spawn_unparented(
                    AliceObjectShotBChild, static_cast<float>(static_cast<double>(20 * facing_104) + x_ec),
                    static_cast<float>(y_f0 + 5.0), facing_104, 1,
                    packet, 4);
                packet[2] = 7.0f;
                spawn_unparented(
                    AliceObjectShotBChild, static_cast<float>(static_cast<double>(20 * facing_104) + x_ec),
                    static_cast<float>(y_f0 + 5.0), facing_104, 1,
                    packet, 4);
                owner_398->dispatch_character_wave_handle(0);
            }
            if(time_counter_144>=30) next_sequence_block();
            x_ec =
                static_cast<float>((static_cast<double>(field_378) + params_35c[0]) * facing_104 +
                                   owner_398->x_ec);
            y_f0 = static_cast<float>(static_cast<double>(params_35c[1]) + field_37c +
                                            owner_398->y_f0);
            break;
        case 5:if(update_owner_tracking_and_proximity()) return;x_ec=velocity_x_f4+x_ec;y_f0=velocity_y_f8+y_f0;break;
        case 6:
            if (is_vx_over5())
                velocity_x_f4 = 5.0f;
            if (velocity_x_f4 < -5.0f)
                velocity_x_f4 = -5.0f;
            if (velocity_y_f8 > 5.0f)
                velocity_y_f8 = 5.0f;
            if (velocity_y_f8 < -5.0f)
                velocity_y_f8 = -5.0f;
            velocity_y_f8 -= 0.5;
            x_ec = velocity_x_f4 + x_ec;
            y_f0 = velocity_y_f8 + y_f0;
            rotation_12c += 15.0;
            if (color_a_113 < 20)
                RETIRE();
            color_a_113 -= 20;
            break;
        }
    }
    if(sequence_index_13e>=7 && sequence_index_13e<=12) {
        if (((owner_398->action_id_13c > FighterLastBeforeHitReaction &&
              owner_398->action_id_13c < FighterStandingGuardFirst) ||
             health_184 <= -500) &&
            sequence_index_13e <= 9) {
            select_sequence(6);
            return;
        }
        if(owner_398->action_id_13c!=FighterShot2B && sequence_index_13e<=9) {select_sequence(5);TURN_TO_OWNER();}
        switch(sequence_index_13e) {
        case 7:
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 7) {
                velocity_x_f4 = 27.5f;
                velocity_y_f8 = 0.0f;
            }
            if (time_counter_144 >= 4) {
                next_sequence_block();
                return;
            }
            x_ec = static_cast<float>(static_cast<double>(facing_104) * velocity_x_f4 + x_ec);
            break;
        case 8:case 9:
            velocity_x_f4-=4.0;if(velocity_x_f4<4.0f) velocity_x_f4=4.0f;
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 9) {
                float packet[3] = {0.0f, 0.0f, 10.0f};
                spawn_parented(
                    AliceObjectShotBA, static_cast<float>(static_cast<double>(45 * facing_104) + x_ec),
                    static_cast<float>(y_f0 + 5.0), facing_104, 1,
                    packet, 3);
            }
            if (sequence_index_13e == 9 && time_counter_144 >= 40) {
                select_sequence(5);
                TURN_TO_OWNER();
            }
            x_ec = static_cast<float>(static_cast<double>(facing_104) * velocity_x_f4 + x_ec);
            break;
        case 10:
            if (!related_39c)
                RETIRE();
            if (related_39c->sequence_index_13e == 9) {
                if (field_190 != 0) {
                    if (word_36c >= 7) {
                        word_36c = 0;
                        field_190 = 0;
                    } else
                        ++word_36c;
                }
                x_ec = static_cast<float>(static_cast<double>(45 * facing_104) +
                                                related_39c->x_ec);
                y_f0 = static_cast<float>(related_39c->y_f0 + 5.0);
            } else {
                byte_194 = 0;
                scale_x_11c *= static_cast<double>(0.85f);
                scale_y_120 = scale_x_11c;
                if (scale_x_11c <= 0.01f)
                    RETIRE();
            }
            break;
        case 11: {
            rotation_12c+=15.0;if(!related_39c) RETIRE();x_ec=related_39c->x_ec;y_f0=related_39c->y_f0;
            if (related_39c->byte_194 <= 0) {
                scale_y_120 *= static_cast<double>(0.65f);
                if (scale_y_120 <= 0.01f)
                    RETIRE();
            } else {
                scale_y_120 += static_cast<double>(0.3f);
                if (scale_y_120 > 3.0f)
                    scale_y_120 = 3.0f;
            }
            break;
        }
        case 12: {
            if (!related_39c)
                RETIRE();
            x_ec = related_39c->x_ec;
            y_f0 = related_39c->y_f0;
            scale_y_120 = static_cast<float>(lookup_orientation_sine(3 * time_counter_144) * 6.0);
            scale_x_11c = scale_y_120;
            if (color_a_113 < 9)
                RETIRE();
            color_a_113 -= 9;
            break;
        }
        }
    }
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 5) {
        TURN_TO_OWNER();
    }
    return;
}

}
case AliceObjectShotBB: {
 {
     if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
         owner_398->action_id_13c < FighterStandingGuardFirst && sequence_index_13e <= 5)
         select_sequence(6);
     if ((owner_398->action_id_13c <= FighterShotB - 1 ||
          owner_398->action_id_13c >= FighterShotC) &&
         sequence_index_13e <= 4) {
         select_sequence(5);
         TURN_TO_OWNER();
     }
    if (((owner_398->action_id_13c == FighterAirShotB && owner_398->sequence_index_13e == 8) ||
         (owner_398->action_id_13c == FighterAirShot2B && owner_398->sequence_index_13e == 8)) &&
        sequence_index_13e <= 4) {
        select_sequence(5);
        TURN_TO_OWNER();
    }
    switch(sequence_index_13e) {
    case 0:
        field_378 += velocity_x_f4;
        field_37c += velocity_y_f8;
        velocity_x_f4 *= 0.75;
        velocity_y_f8 = static_cast<float>(0.75 * velocity_y_f8);
        if (time_counter_144 >= 10)
            select_sequence(1);
        x_ec =
            static_cast<float>((static_cast<double>(field_378) + params_35c[0]) * facing_104 +
                               owner_398->x_ec);
        y_f0 = static_cast<float>(static_cast<double>(params_35c[1]) + field_37c +
                                        owner_398->y_f0);
        break;
    case 1:
        if(owner_398->sequence_index_13e>=5) next_sequence_block();
        x_ec =
            static_cast<float>((static_cast<double>(field_378) + params_35c[0]) * facing_104 +
                               owner_398->x_ec);
        y_f0 = static_cast<float>(static_cast<double>(params_35c[1]) + field_37c +
                                        owner_398->y_f0);
        break;
    case 2:
        x_ec =
            static_cast<float>((static_cast<double>(field_378) + params_35c[0]) * facing_104 +
                               owner_398->x_ec);
        y_f0 = static_cast<float>(static_cast<double>(params_35c[1]) + field_37c +
                                        owner_398->y_f0);
        break;
    case 3:
        if(time_counter_144%3==0 && word_36c<=12) {
            owner_398->dispatch_character_wave_handle(time_counter_144 % 3);
            ++word_36c;
            AliceUpdateFighterView *target = owner_398->target_170;
            field_380 = -atan2_degrees(
                static_cast<float>(target->y_f0 + 100.0 - y_f0),
                static_cast<float>((target->x_ec - static_cast<double>(x_ec)) *
                                   facing_104));
            if (field_380 < -20.0f)
                field_380 = -20.0f;
            if (field_380 > 20.0f)
                field_380 = 20.0f;
            float packet[4];
            packet[0] = static_cast<float>(static_cast<double>(RF(20)) + field_380 - 10.0);
            packet[1] = 17.5f;
            packet[2] = 0.0f;
            packet[3] = static_cast<float>(word_36c * 35.0);
            spawn_unparented(
                AliceObjectShotBChild, static_cast<float>(static_cast<double>(20 * facing_104) + x_ec),
                static_cast<float>(y_f0 + 5.0), facing_104, 1,
                packet, 4);
            packet[2] = 7.0f;
            spawn_unparented(
                AliceObjectShotBChild, static_cast<float>(static_cast<double>(20 * facing_104) + x_ec),
                static_cast<float>(y_f0 + 5.0), facing_104, 1,
                packet, 4);
            owner_398->dispatch_character_wave_handle(0);
        }
        if(time_counter_144>=40) next_sequence_block();
        x_ec =
            static_cast<float>((static_cast<double>(field_378) + params_35c[0]) * facing_104 +
                               owner_398->x_ec);
        y_f0 = static_cast<float>(static_cast<double>(params_35c[1]) + field_37c +
                                        owner_398->y_f0);
        break;
    case 5:if(update_owner_tracking_and_proximity()) return;x_ec=velocity_x_f4+x_ec;y_f0=velocity_y_f8+y_f0;break;
    case 6:
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
        break;
    }
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 5) {
        TURN_TO_OWNER();
    }
    return;
}

}
case AliceObjectShot6B: {
 {
     if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
         owner_398->action_id_13c < FighterStandingGuardFirst && sequence_index_13e <= 4)
         select_sequence(5);
     if ((owner_398->action_id_13c <= FighterShotB - 1 ||
          owner_398->action_id_13c >= FighterShotC) &&
         sequence_index_13e <= 3) {
         select_sequence(4);
         TURN_TO_OWNER();
     } else if (owner_398->sequence_index_13e >= 8) {
         select_sequence(4);
         TURN_TO_OWNER();
     }
    switch(sequence_index_13e) {
    case 0:
        if(time_counter_144>60 || absolute_scalar_float(target_170->x_ec-x_ec)<300.0f) ++word_36e;
        if(word_36e>0) {velocity_x_f4-=4.0;if(velocity_x_f4<0.0f) {velocity_x_f4=0.0f;next_sequence_block();return;}}MOVE();break;
    case 2:
        if(time_counter_144%3==0 && word_36c<=7) {
            owner_398->dispatch_character_wave_handle(time_counter_144 % 3);
            ++word_36c;
            if (field_380 < -20.0f)
                field_380 = -20.0f;
            if (field_380 > 20.0f)
                field_380 = 20.0f;
            float packet[4];
            packet[0] = static_cast<float>(static_cast<double>(RF(60)) - 30.0);
            packet[1] = 30.0f;
            packet[2] = 0.0f;
            packet[3] = static_cast<float>(word_36c * 35.0);
            spawn_unparented(
                AliceObjectShot6BChild, static_cast<float>(static_cast<double>(20 * facing_104) + x_ec),
                static_cast<float>(y_f0 + 5.0), facing_104, 1,
                packet, 4);
            packet[2] += 7.0;
            spawn_unparented(
                AliceObjectShotBChild, static_cast<float>(static_cast<double>(20 * facing_104) + x_ec),
                static_cast<float>(y_f0 + 5.0), facing_104, 1,
                packet, 4);
            owner_398->dispatch_character_wave_handle(0);
        }if(time_counter_144>=30) next_sequence_block();break;
    case 4:if(update_owner_tracking_and_proximity()) return;x_ec=velocity_x_f4+x_ec;y_f0=velocity_y_f8+y_f0;break;
    case 5:
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
        break;
    case 6:if(update_from_owner_and_target(5)) return;break;
    case 7:
        if(time_counter_144>=6 || absolute_scalar_float(target_170->x_ec-x_ec)<300.0f) ++word_36e;
        if(word_36e>0) {velocity_x_f4-=4.0;if(velocity_x_f4<0.0f) {velocity_x_f4=0.0f;next_sequence_block();return;}}MOVE();break;
    }
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 4) {
        TURN_TO_OWNER();
    }
    return;
}

}
case AliceObjectShot6BChild: {

    if(field_190==th123::CollisionClashOverpowered) RETIRE();
    if(sequence_index_13e<=6) {
        if(frame_index_140==0) {
            set_hue_color(static_cast<int>(params_35c[3]) + time_counter_144 * 8);
            params_35c[1] -= 2.0;
            if (params_35c[1] < 0.5f)
                params_35c[1] = 0.5f;
            if (emit_repeated(0, 0, 3))
                RETIRE();
            if (time_counter_144 >= 30) {
                next_sequence_frame();
                return;
            }
            if (field_190 != 0) {
                next_sequence_frame();
                params_35c[1] = 0.5f;
                for (int count = 4; count != 0; --count) {
                    float packet[4];
                    packet[0] = RF(360);
                    packet[1] = static_cast<float>(static_cast<double>(RF(30)) + 10.0);
                    packet[2] = static_cast<float>(sequence_index_13e + 7);
                    packet[3] = static_cast<float>(static_cast<float>(time_counter_144) * 8.0 + params_35c[3]);
                    spawn_unparented(AliceObjectShot6BChild, x_ec, y_f0, facing_104, 1,
                                                    packet, 4);
                }
                return;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 ||
                y_f0 < -160.0)
                RETIRE();
            motion_004.set_components(params_35c[0], params_35c[1]);
            MOVE();
        }
        if (frame_index_140 == 1) {
            params_35c[1] -= 2.0;
            if (params_35c[1] < 0.5f)
                params_35c[1] = 0.5f;
            motion_004.set_components(params_35c[0], params_35c[1]);
            MOVE();
            scale_x_11c *= static_cast<double>(0.85f);
            scale_y_120 = scale_x_11c;
            if (color_a_113 <= 20)
                RETIRE();
            color_a_113 -= 20;
        }
    } else {
        set_hue_color(static_cast<int>(params_35c[3]) + time_counter_144 * 8);
        params_35c[1] -= 2.0;
        if (params_35c[1] < 0.5f)
            params_35c[1] = 0.5f;
        motion_004.set_components(params_35c[0], params_35c[1]);
        MOVE();
        scale_x_11c *= static_cast<double>(0.85f);
        scale_y_120 = scale_x_11c;
        if (color_a_113 <= word_36c)
            RETIRE();
        color_a_113 -= static_cast<unsigned char>(word_36c);
    }
    FINISH();

}
case DEPLOYABLE_DOLL: {
 {
     if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
         owner_398->action_id_13c < FighterStandingGuardFirst && sequence_index_13e <= 5)
         select_sequence(6);
     short phase = sequence_index_13e;
     if (phase != 6 && phase != 7 &&
         (health_184 < -600 || owner_398->health_184 <= 0))
         select_sequence(6);
     switch (sequence_index_13e) {
     case 0: {
         motion_004.set_components(params_35c[0], params_35c[1]);
         params_35c[1] -= 2.0;
         if (params_35c[1] < 0.0f) {
             params_35c[1] = 0.0f;
             next_sequence_block();
             return;
         }
         MOVE();
         if (y_f0 < stage_surface_height())
             y_f0 = stage_surface_height();
         break;
     }
    case 1: {
        if (time_counter_144 >= 60) {
            next_sequence_block();
            return;
        }
        if ((owner_398->action_id_13c == FighterShotC || owner_398->action_id_13c == FighterShot6C ||
             owner_398->action_id_13c == FighterShot2C || owner_398->action_id_13c == FighterAirShotC ||
             owner_398->action_id_13c == FighterAirShot6C || owner_398->action_id_13c == FighterAirShot2C) &&
            owner_398->sequence_index_13e == 1) {
            next_sequence_block();
            word_36e = 1;
            return;
        }
        break;
    }
    case 3:
        if(word_36e==1) {
            if (time_counter_144 == 0) {
                owner_398->dispatch_character_wave_handle(1);
                ++word_36c;
                AliceUpdateFighterView *target = target_170;
                field_380 = -atan2_degrees(
                    static_cast<float>(target->y_f0 + 100.0 - y_f0),
                    static_cast<float>((target->x_ec - x_ec) * facing_104));
                if (field_380 < -80.0f)
                    field_380 = -80.0f;
                if (field_380 > 80.0f)
                    field_380 = 80.0f;
                float packet[3] = {field_380, 0.0f, 0.0f};
                spawn_parented(
                    AliceObjectShot6BChildB, static_cast<float>(static_cast<double>(20 * facing_104) + x_ec),
                    static_cast<float>(y_f0 + 5.0), facing_104, 1,
                    packet, 3);
            }
            if(time_counter_144>=90) next_sequence_block();
        }else {
            if (time_counter_144 % 3 == 0 && word_36c <= 7 && x_ec > -40.0f && x_ec < 1320.0f) {
                owner_398->dispatch_character_wave_handle(0);
                ++word_36c;
                AliceUpdateFighterView *target = target_170;
                field_380 = -atan2_degrees(
                    static_cast<float>(target->y_f0 + 100.0 - y_f0),
                    static_cast<float>((target->x_ec - x_ec) * facing_104));
                if (field_380 < -80.0f)
                    field_380 = -80.0f;
                if (field_380 > 80.0f)
                    field_380 = 80.0f;
                float packet[4];
                packet[0] = static_cast<float>(field_380 + 18.0 - word_36c * 4.0);
                packet[1] = 12.5f;
                packet[2] = 0.0f;
                packet[3] = 0.0f;
                spawn_unparented(
                    AliceObjectDeployableDollChild, static_cast<float>(static_cast<double>(20 * facing_104) + x_ec),
                    static_cast<float>(y_f0 + 5.0), facing_104, 1,
                    packet, 4);
                packet[2] = 7.0f;
                spawn_unparented(
                    AliceObjectDeployableDollChild, static_cast<float>(static_cast<double>(20 * facing_104) + x_ec),
                    static_cast<float>(y_f0 + 5.0), facing_104, 1,
                    packet, 4);
            }
            if (time_counter_144 >= 30)
                next_sequence_block();
        }break;
    case 5:if(update_owner_tracking_and_proximity()) return;x_ec=velocity_x_f4+x_ec;y_f0=velocity_y_f8+y_f0;break;
    case 6:
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
        rotation_12c += 15.0;
        if (color_a_113 < 10)
            RETIRE();
        color_a_113 -= 10;
        break;
    case 7: {
        if ((owner_398->action_id_13c == SPELL_COMMAND_PLACED_DOLLS ||
             owner_398->action_id_13c == 659) &&
            owner_398->sequence_index_13e == 1 && related_39c) {
            if ((related_39c->action_id_13c == DEPLOYABLE_DOLL &&
                 related_39c->sequence_index_13e == 8) ||
                related_39c->action_id_13c == SPELL_COMMANDED_DOLL) {
                scale_y_120 = 5.0f;
                set_action(SPELL_COMMANDED_DOLL);
                select_sequence(4);
                byte_194 = 1;
                word_36c = 0;
                return;
            }
        }
        if(update_from_owner_and_target(6)) return;break;
    }
    case 8: {
        if (owner_398->health_184 > 0 && target_170->health_184 > 0) {
            if (owner_398->placed_doll_consumed_8bd[placed_doll_slot_3ac] != 0) {
                // The projectile already removed this slot from the count.
                next_sequence_block();
                owner_398->placed_doll_consumed_8bd[placed_doll_slot_3ac] = 0;
                return;
            }
            owner_398->placed_doll_x_89c[placed_doll_slot_3ac] = x_ec;
            owner_398->placed_doll_y_8ac[placed_doll_slot_3ac] = y_f0;
            if (owner_398->action_id_13c == COMMAND_PLACED_DOLLS &&
                owner_398->sequence_index_13e == 1) {
                --owner_398->doll_counters_890[PLACED_DOLL_COUNT];
                set_action(COMMANDED_DOLL);
                select_sequence(1);
                time_counter_144 = 0;
                return;
            }
            if ((owner_398->action_id_13c == SPELL_COMMAND_PLACED_DOLLS ||
                 owner_398->action_id_13c == 659) &&
                owner_398->sequence_index_13e == 1) {
                --owner_398->doll_counters_890[PLACED_DOLL_COUNT];
                set_action(SPELL_COMMANDED_DOLL);
                select_sequence(1);
                word_36c = 0;
                byte_194 = 1;
                time_counter_144 = 0;
                return;
            }
            if ((owner_398->action_id_13c == 566 || owner_398->action_id_13c == 569) &&
                owner_398->orbit_doll_command_pending_8bc == 1) {
                --owner_398->doll_counters_890[PLACED_DOLL_COUNT];
                set_action(AliceObjectOrbitDollAllActivation);
                select_sequence(7);
                if (x_ec > target_170->x_ec)
                    facing_104 = -1;
                if (x_ec < target_170->x_ec)
                    facing_104 = 1;
                time_counter_144 = 0;
                return;
            }
        } else {
            --owner_398->doll_counters_890[PLACED_DOLL_COUNT];
            owner_398->placed_doll_consumed_8bd[placed_doll_slot_3ac] = 0;
            select_sequence(6);
            return;
        }
        break;
    }
    case 10:if(time_counter_144>=60) {select_sequence(5);return;}break;
    }
    if (advance_frame()) --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 5) {
        unsigned char level = static_cast<unsigned char>(owner_398->skill_levels_6a4[3]);
        short maximum = 1;
        if (level == 2 || owner_398->skill_levels_6a4[11] == 2) maximum = 2;
        if (level == 3 || owner_398->skill_levels_6a4[11] == 3) maximum = 2;
        if (level == 4 || owner_398->skill_levels_6a4[11] == 4) maximum = 3;
        short index = owner_398->doll_counters_890[PLACED_DOLL_COUNT];
        if (index <= maximum) {
            placed_doll_slot_3ac = index;
            ++owner_398->doll_counters_890[PLACED_DOLL_COUNT];
            owner_398->placed_doll_x_89c[placed_doll_slot_3ac] = x_ec;
            owner_398->placed_doll_y_8ac[placed_doll_slot_3ac] = y_f0;
            select_sequence(8);
        }
    }
    return;
}

}
case AliceObjectDeployableDollChild: {

    if(field_190==th123::CollisionClashOverpowered) RETIRE();
    if(sequence_index_13e<=6) {
        if (frame_index_140 == 0) {
            set_hue_color(time_counter_144 * 4);
            if (emit_repeated(0, 0, 4))
                RETIRE();
            if (field_190 != 0 || time_counter_144 > 60) {
                next_sequence_frame();
                float packet[4] = {0.0f, 0.0f, static_cast<float>(sequence_index_13e + 7),
                                   static_cast<float>(time_counter_144 * 4.0)};
                spawn_unparented(AliceObjectDeployableDollChild, x_ec, y_f0, facing_104, 1,
                                                packet, 4);
                return;
            }
            if ((x_ec > 1380.0f || x_ec < -100.0f || y_f0 > 1000.0f ||
                 y_f0 < -160.0f))
                RETIRE();
            motion_004.set_components(params_35c[0], params_35c[1]);
            MOVE();
        }
        if(frame_index_140==1) {scale_x_11c*=static_cast<double>(0.85f);scale_y_120=scale_x_11c;if(color_a_113<=20) RETIRE();color_a_113-=20;}
    }else {set_hue_color(static_cast<int>(params_35c[3]) + time_counter_144 * 4);scale_x_11c+=static_cast<double>(0.02f);scale_y_120=scale_x_11c;if(color_a_113<=10) RETIRE();color_a_113-=10;}FINISH();

}
case AliceObjectShot6BChildB: {
 {
    if(field_190==th123::CollisionClashOverpowered) RETIRE();
    if (owner_398->action_id_13c > FighterLastBeforeHitReaction && owner_398->action_id_13c < FighterStandingGuardFirst &&
        frame_index_140 <= 1) {
        for (float index = 0.0f; index < 12.0f; index += 1.0)
            emit_effect(CommonEffectSmallOrb,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(rotation_12c) *
                                               (index * 130.0) * static_cast<double>(facing_104) +
                                           x_ec),
                        static_cast<float>(
                            lookup_orientation_sine_quantized_abs(rotation_12c) * 130.0 + y_f0),
                        facing_104, 1);
        RETIRE();
    }
    short frame=frame_index_140;
    if (frame <= 1) {
        if (related_39c) {
            if (related_39c->sequence_index_13e == 6) {
                set_sequence_frame(2);
                return;
            }
        } else {
            set_sequence_frame(2);
            return;
        }
    }
    if (frame == 0 && time_counter_144 >= 20) {
        scale_y_120 += static_cast<double>(0.15f);
        if (scale_y_120 >= 2.0f) {
            byte_194 = 4;
            scale_y_120 = 2.0f;
            next_sequence_frame();
        }
    }
    if (frame_index_140 == 1) {
        advance_six(0);
        if (field_190 != 0 && ++word_36c >= 7) {
            word_36c = 0;
            field_190 = 0;
        }
    }
    if(frame_index_140==2) {byte_194=0;scale_y_120*=static_cast<double>(0.9f);if(frame_timer_142>=60) RETIRE();}FINISH();
}

}
case AliceObjectNingyouSousou: {

    if(sequence_index_13e<=2 && (emit_repeated(0,1,3) || health_184<=-750)) select_sequence(3);
    if (sequence_index_13e == 0) {
        if ((owner_398->action_id_13c == 500 || owner_398->action_id_13c == 501) &&
            owner_398->frame_index_140 == 0) {
            next_sequence_block();
            byte_358 = -1;
            FACE_OWNER();
            return;
        }
        motion_004.set_components(params_35c[0], params_35c[1]);
        params_35c[0] -= 2.0;
        params_35c[1] -= 1.0;
        if (params_35c[1] < 0.0f) {
            params_35c[1] = 0.0f;
            next_sequence_block();
            return;
        }
        MOVE();
        if (y_f0 < 0.0f)
            y_f0 = 0.0f;
    }
    if(sequence_index_13e==1) {
        if (time_counter_144 == 0) {
            float packet[3] = {0.0f, 0.0f, 5.0f};
            spawn_parented(AliceObjectNingyouSousou, x_ec, y_f0, facing_104, 1,
                                          packet, 3);
        }
        if (time_counter_144 % 15 == 0)
            owner_398->dispatch_character_wave_handle(4);
        advance_six(0);
        if (round_damage_188 > 0) {
            select_sequence(3);
            return;
        }
        if(field_190!=0 && ++word_36c>=4) {word_36c=0;field_190=0;}
        float limit = 80.0f;
        if (owner_398->skill_levels_6a4[0] >= 1)
            limit = 120.0f;
        if (owner_398->skill_levels_6a4[0] >= 3)
            limit = 180.0f;
        if (time_counter_144 >= limit || byte_194 <= 0 ||
            ((owner_398->action_id_13c == 500 || owner_398->action_id_13c == 501) &&
             owner_398->frame_index_140 == 0)) {
            next_sequence_block();
            byte_358 = -1;
            FACE_OWNER();
            return;
        }
    }
    if (sequence_index_13e == 2) {
        if (update_owner_tracking_and_proximity())
            return;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
    }
    if (sequence_index_13e == 3) {
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if(sequence_index_13e==4 && update_from_owner_and_target(3)) return;
    if(sequence_index_13e==5) {
        rotation_12c+=25.0;if(!related_39c) RETIRE();
        if (related_39c->sequence_index_13e != 1) {
            if (color_a_113 < 20)
                RETIRE();
            scale_x_11c += static_cast<double>(0.1f);
            color_a_113 -= 20;
            color_r_112 -= 20;
            color_g_111 -= 20;
        } else {
            scale_x_11c += static_cast<double>(0.1f);
            if (scale_x_11c > 3.0f)
                scale_x_11c = 2.5f;
            scale_y_120 = scale_x_11c;
            if (color_a_113 <= 225)
                color_a_113 += 30;
            else
                color_a_113 = 255;
        }
    }
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) {
        TURN_TO_OWNER();
    }
    return;
}
case AliceObjectNingyouKisou: {

    if(sequence_index_13e==0) {
        if(emit_repeated(0,1,3) || health_184<=-500) select_sequence(1);
        if (time_counter_144 == 0) {
            float packet[3] = {0.0f, 0.0f, 3.0f};
            spawn_parented(AliceObjectNingyouKisou, x_ec, y_f0, facing_104, 1,
                                          packet, 3);
        }
        advance_six(0);
        if (word_36c == 0) {
            params_35c[1] -= 0.5;
            if (params_35c[1] < 0.0f) {
                params_35c[1] = 0.0f;
                word_36c = 1;
            }
            motion_004.set_components(params_35c[0], params_35c[1]);
            MOVE();
        }
        if (word_36c == 1 && ++word_36e >= 30) {
            if (owner_398->skill_levels_6a4[4] >= 3) {
                byte_194 = 1;
                field_190 = 0;
            }
            word_36c = 2;
        }
        if(word_36c==2) {
            params_35c[0] =
                -atan2_degrees(static_cast<float>(owner_398->y_f0 + 100.0 - y_f0),
                               owner_398->x_ec - x_ec);
            params_35c[1] += 0.5;
            if (field_378 > 20.0f)
                field_378 = 20.0f;
            motion_004.set_components(params_35c[0], params_35c[1]);
            AliceUpdateFighterView *owner = owner_398;
            x_ec = velocity_x_f4 + x_ec;
            nextY = velocity_y_f8 + y_f0;
            y_f0 = nextY;
            if (absolute_scalar_float(owner->x_ec - x_ec) < 20.0f &&
                absolute_scalar_float(static_cast<float>(owner->y_f0 + 100.0 - nextY)) <
                    20.0f)
                RETIRE();
        }
    }
    if (sequence_index_13e == 1) {
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 += velocity_y_f8;
        rotation_12c += 15.0;
        if (color_a_113 < 10)
            RETIRE();
        color_a_113 -= 10;
    }
    if(sequence_index_13e==2 && update_from_owner_and_target(1)) return;
    if (sequence_index_13e == 3) {
        if (!related_39c)
            RETIRE();
        if (related_39c->sequence_index_13e != 0) {
            if (color_a_113 < 20)
                RETIRE();
            scale_x_11c += static_cast<double>(0.1f);
            color_a_113 -= 20;
            color_r_112 -= 20;
            color_g_111 -= 20;
        } else {
            x_ec = related_39c->x_ec;
            y_f0 = related_39c->y_f0;
            nextY = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
            scale_x_11c = nextY;
            if (nextY > 2.5f)
                scale_x_11c = 2.0f;
            scale_y_120 = scale_x_11c;
            if (color_a_113 <= 225)
                color_a_113 += 30;
            else
                color_a_113 = 255;
        }
        rotation_12c += 25.0;
    }
    FINISH();
}
case AliceObjectAction812: {
    skill_index_18c = 8;
    if (sequence_index_13e <= 2 || sequence_index_13e == 11 || sequence_index_13e == 12) {
        if (emit_repeated(0, 1, 3) || health_184 < 0) {
            select_sequence(3);
            return;
        }
        if (owner_398->action_id_13c >= 510 && owner_398->action_id_13c <= 513 &&
            owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0) {
            select_sequence(6);
            return;
        }
    }
    if ((sequence_index_13e == 0 || sequence_index_13e == 1) && word_36c == 0) {
        if (sequence_index_13e == 0) {
            rotation_12c -= 20.0;
            if (field_380 >= 90.0f && ++word_370 >= 20) {
                rotation_12c = 0.0f;
                next_sequence_block();
            }
            params_35c[0] -= 3.0;
        }
        field_380 += 4.0;
        if (field_380 >= 90.0f)
            field_380 = 90.0f;
        params_35c[1] = static_cast<float>(
            lookup_orientation_sine_quantized_abs(field_380) * field_388);
        x_ec = static_cast<float>(
            lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] *
                facing_104 +
            field_378);
        y_f0 = static_cast<float>(
            lookup_orientation_sine_quantized_abs(-params_35c[0]) * params_35c[1] + field_37c);
    }
    if (sequence_index_13e == 2) {
        if ((params_35c[3] == 0.0f && owner_398->input_b_760 == 0) ||
            (params_35c[3] == 1.0f && owner_398->input_c_764 == 0)) {
            select_sequence(11);
            word_36e = 0;
            return;
        }
    }
    if (sequence_index_13e == 3) {
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if (sequence_index_13e == 4) {
        if (!related_39c)
            RETIRE();
        x_ec = related_39c->x_ec;
        y_f0 = related_39c->y_f0;
        if (!related_39c->byte_194 || related_39c->sequence_index_13e != 2)
            RETIRE();
    }
    if (sequence_index_13e == 5) {
        scale_x_11c = params_35c[1] + scale_x_11c;
        params_35c[1] *= static_cast<double>(0.92f);
        scale_y_120 = scale_x_11c;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if (sequence_index_13e == 6) {
        if (update_owner_tracking_and_proximity())
            return;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
    }
    if (sequence_index_13e == 7 && update_from_owner_and_target(3))
        return;
    if (sequence_index_13e == 9) {
        if (!related_39c || related_39c->word_36c == 0) {
            next_sequence_block();
            return;
        }
        x_ec = related_39c->x_ec;
        y_f0 = related_39c->y_f0;
    }
    if (sequence_index_13e == 11) {
        rotation_12c += 40.0;
        if (++word_36e > 10) {
            params_35c[0] += 170.0;
            params_35c[1] = 20.0f;
            rotation_12c = params_35c[0];
            owner_398->dispatch_character_wave_handle(5);
            select_sequence(12);
            motion_004.set_components(params_35c[0], params_35c[1]);
            byte_358 = 1;
            float packet[3];
            packet[0] = rotation_12c;
            packet[1] = 0.3f;
            packet[2] = 9.0f;
            spawn_parented(AliceObjectAction812, x_ec, y_f0, facing_104, 1, packet, 3);
            packet[2] = 5.0f;
            spawn_unparented(AliceObjectAction812, x_ec, y_f0, facing_104, 1, packet, 3);
            return;
        }
    }
    if (sequence_index_13e == 12) {
        advance_six(10);
        field_380 += 2.0;
        params_35c[1] *= static_cast<double>(0.92f);
        if (params_35c[1] < 1.0f)
            params_35c[1] = 1.0f;
        motion_004.set_components(params_35c[0], params_35c[1]);
        if (time_counter_144 >= 10) {
            word_36c = 0;
            byte_194 = 0;
        }
        if (time_counter_144 >= 60) {
            select_sequence(6);
            return;
        }
        MOVE();
    }
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 11)
        --lifetime_34c;
    return;
}
case AliceObjectNingyouMusou: {

    if(field_190==th123::CollisionClashOverpowered) RETIRE();
    switch(sequence_index_13e) {
    case 0: {
        if (emit_repeated(0, 1, 4))
            RETIRE();
        if (static_cast<double>(y_f0) + velocity_y_f8 <= stage_surface_height()) {
            publish_battle_layout_scalar(5.0f);
            next_sequence_block();
            float packet[3] = {0.0f, 0.0f, 2.0f};
            spawn_unparented(AliceObjectNingyouMusou, x_ec, y_f0, facing_104, 1,
                                            packet, 3);
            owner_398->dispatch_character_wave_handle(6);
            y_f0 = stage_surface_height();
            velocity_y_f8 = -velocity_y_f8;
            velocity_x_f4 *= static_cast<double>(0.2f);
            field_114 = 1;
            return;
        }
        if (health_184 < 0) {
            next_sequence_block();
            float packet[3] = {0.0f, 0.0f, 2.0f};
            spawn_unparented(AliceObjectNingyouMusou, x_ec, y_f0, facing_104, 1,
                                            packet, 3);
            velocity_y_f8 = -velocity_y_f8;
            velocity_x_f4 = static_cast<float>(-velocity_x_f4 * static_cast<double>(0.2f));
            field_114 = 1;
            return;
        }
        if (field_190 == 1 || field_190 == 7) {
            field_378 = target_170->x_ec - x_ec;
            field_37c = target_170->y_f0 - y_f0;
            select_sequence(6);
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 0.0f;
            return;
        }
        if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -160.0f)
            RETIRE();
        velocity_y_f8 -= 0.5;
        MOVE();
        break;
    }
    case 1:
        field_114 = 1;
        rotation_12c += 15.0;
        if (color_a_113 <= 5)
            RETIRE();
        color_a_113 -= 5;
        velocity_y_f8 -= 0.5;
        MOVE();
        break;
    case 2:
    case 5:
        advance_six(0);
        scale_x_11c -= static_cast<double>(0.01f);
        scale_y_120 = scale_x_11c;
        if (color_a_113 > 10)
            color_a_113 -= 10;
        else
            RETIRE();
        color_g_111 -= 10;
        color_b_110 -= 10;
        FINISH();
    case 3:
        scale_x_11c += static_cast<double>(0.02f);
        scale_y_120 = scale_x_11c;
        if (time_counter_144 > 0) {
            if (color_b_110 <= 20) {
                color_g_111 -= 20;
                color_b_110 -= 20;
            } else {
                if (color_a_113 <= 20)
                    RETIRE();
                color_g_111 = 0;
                color_b_110 = 0;
                color_a_113 -= 20;
            }
        }
        break;
    case 4:
        scale_x_11c += static_cast<double>(0.1f);
        scale_y_120 = scale_x_11c;
        if (time_counter_144 >= 0) {
            if (color_b_110 >= 30) {
                color_g_111 -= 30;
                color_b_110 -= 30;
            } else {
                color_g_111 = 0;
                color_b_110 = 0;
            }
            if (color_a_113 < 25)
                RETIRE();
            color_a_113 -= 25;
        }
        break;
    case 6:
        if (emit_repeated(0, 1, 4))
            RETIRE();
        x_ec = target_170->x_ec - field_378;
        y_f0 = target_170->y_f0 - field_37c;
        if (time_counter_144 >= 120) {
            publish_battle_layout_scalar(5.0f);
            select_sequence(1);
            float packet[3] = {0.0f, 0.0f, 5.0f};
            spawn_unparented(AliceObjectNingyouMusou, x_ec, y_f0, facing_104, 1,
                                            packet, 3);
            owner_398->dispatch_character_wave_handle(6);
            velocity_y_f8 = static_cast<float>(RF(30) * static_cast<double>(0.1f) + 5.0);
            velocity_x_f4 = static_cast<float>(5.0 - RF(10));
            return;
        }
        break;
    }FINISH();

}
case AliceObjectNingyouKasou: {

    if(field_190==th123::CollisionClashOverpowered) RETIRE();
    switch(sequence_index_13e) {
    case 0: {
        rotation_12c+=15.0;if(rotation_12c>=360.0f) rotation_12c=360.0f;if(emit_repeated(0,1,4)) RETIRE();
        if(velocity_y_f8<0.0f) {
            double dySquared=square_float_value(static_cast<float>(target_170->y_f0+100.0-y_f0));
            if (square_float_value(target_170->x_ec - x_ec) + dySquared <=
                2500.0) {
                publish_battle_layout_scalar(5.0f);
                next_sequence_block();
                float packet[3] = {0.0f, 0.0f, 2.0f};
                spawn_unparented(AliceObjectNingyouKasou, x_ec, y_f0, facing_104, 1,
                                                packet, 3);
                owner_398->dispatch_character_wave_handle(6);
                field_114 = 1;
                velocity_y_f8 = static_cast<float>(RF(10) - velocity_y_f8 * 0.25);
                velocity_x_f4 *= static_cast<double>(0.2f);
                return;
            }
        }
        if (!(static_cast<double>(y_f0) + velocity_y_f8 <= stage_surface_height()) && health_184 >= 0) {
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 ||
                y_f0 < -160.0f)
                RETIRE();
            velocity_y_f8 -= 1.0;
            MOVE();
        } else {
                publish_battle_layout_scalar(5.0f);
                next_sequence_block();
                float packet[3] = {0.0f, 0.0f, 2.0f};
                spawn_unparented(AliceObjectNingyouKasou, x_ec, y_f0, facing_104, 1,
                                                packet, 3);
                owner_398->dispatch_character_wave_handle(6);
                field_114 = 1;
                velocity_y_f8 = static_cast<float>(RF(10) - velocity_y_f8 * 0.25);
                velocity_x_f4 *= static_cast<double>(0.2f);
            return;
        }
        break;
    }
    case 1:
        rotation_12c += 15.0;
        if (color_a_113 <= 5)
            RETIRE();
        color_a_113 -= 5;
        velocity_y_f8 -= 0.5;
        MOVE();
        break;
    case 2:
        advance_six(0);
        scale_x_11c -= static_cast<double>(0.01f);
        scale_y_120 = scale_x_11c;
        if (color_a_113 <= 10)
            RETIRE();
        color_a_113 -= 10;
        color_g_111 -= 10;
        color_b_110 -= 10;
        FINISH();
    case 3:
        scale_x_11c += static_cast<double>(0.04f);
        scale_y_120 = scale_x_11c;
        if (time_counter_144 > 0) {
            if (color_b_110 <= 20) {
                color_g_111 -= 20;
                color_b_110 -= 20;
            } else {
                if (color_a_113 <= 20)
                    RETIRE();
                color_g_111 = 0;
                color_b_110 = 0;
                color_a_113 -= 20;
            }
        }
        break;
    case 4:
        scale_x_11c += static_cast<double>(0.1f);
        scale_y_120 = scale_x_11c;
        if (time_counter_144 >= 0) {
            if (color_b_110 >= 30) {
                color_g_111 -= 30;
                color_b_110 -= 30;
            } else {
                color_g_111 = 0;
                color_b_110 = 0;
            }
            if (color_a_113 < 25)
                RETIRE();
            color_a_113 -= 25;
        }
        break;
    case 5:
        if (time_counter_144 % 2 == 0) {
            float packet[3] = {0.0f, 0.0f, 2.0f};
            spawn_unparented(
                AliceObjectNingyouKasou, x_ec, static_cast<float>(50 * time_counter_144 + y_f0), facing_104, 1,
                packet, 3);
        }
        if (time_counter_144 == 4)
            RETIRE();
        break;
    }FINISH();

}
case AliceObjectOoedoKarakuriDoll: {
    if(field_190==th123::CollisionClashOverpowered) RETIRE();
    switch(sequence_index_13e) {
    case 0: {
        if ((owner_398->action_id_13c == AliceSkillOoedoKarakuriDoll ||
             owner_398->action_id_13c == AliceSkillOoedoKarakuriDoll + SkillStrong) &&
            owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0) {
            select_sequence(6);
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 7.5f;
            return;
        }
        if (emit_repeated(0, 3, 5))
            RETIRE();
        if (static_cast<double>(y_f0) + velocity_y_f8 <= stage_surface_height()) {
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 0.0f;
            next_sequence_block();
            y_f0 = stage_surface_height();
            return;
        }
        if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 ||
            y_f0 < -160.0)
            RETIRE();
        velocity_y_f8 -= 0.5;
        x_ec = static_cast<float>(static_cast<double>(facing_104) * velocity_x_f4 + x_ec);
        y_f0 += velocity_y_f8;
        break;
    }
    case 1: {
        if ((owner_398->action_id_13c == AliceSkillOoedoKarakuriDoll ||
             owner_398->action_id_13c == AliceSkillOoedoKarakuriDoll + SkillStrong) &&
            owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0) {
            select_sequence(6);
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 7.5f;
            return;
        }
        if (emit_repeated(0, 3, 5))
            RETIRE();
        velocity_x_f4 = 2.0f;
        velocity_y_f8 = 0.0f;
        if (y_f0 > stage_surface_height()) {
            select_sequence(0);
            return;
        }
        if (owner_398->skill_levels_6a4[9] >= 2 && word_36c == 0) {
            AliceUpdateFighterView *target = target_170;
            double dx = (target->x_ec - static_cast<double>(x_ec)) * facing_104;
            if (dx <= 200.0 && dx >= 0.0 && target->y_f0 > y_f0) {
                word_36c = 1;
                select_sequence(7);
                velocity_x_f4 = 4.0f;
                velocity_y_f8 = static_cast<float>(
                    (static_cast<double>(owner_398->skill_levels_6a4[9]) - 2.0) * 4.0 + 7.0);
                return;
            }
        }
        if ((square_float_value(x_ec - target_170->x_ec) <= 2500.0 &&
             square_float_value(y_f0 - target_170->y_f0) <= 10000.0) ||
            y_f0 < stage_surface_height() || health_184 < 0) {
            publish_battle_layout_scalar(10.0f);
            select_sequence(6);
            field_114 = 1;
            stage_projection_enabled_135 = 0;
            float packet[3] = {0.0f, 0.0f, 2.0f};
            spawn_unparented(AliceObjectOoedoKarakuriDoll, x_ec, y_f0, facing_104, 1,
                                            packet, 3);
            owner_398->dispatch_character_wave_handle(6);
            y_f0 = stage_surface_height();
            velocity_y_f8 = 12.0f;
            velocity_x_f4 = -10.0f;
            return;
        }
        if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 ||
            y_f0 < -160.0)
            RETIRE();
        x_ec = static_cast<float>(static_cast<double>(facing_104) * velocity_x_f4 + x_ec);
        y_f0 += velocity_y_f8;
        break;
    }
    case 2:
        advance_six(0);
        scale_x_11c -= static_cast<double>(0.01f);
        scale_y_120 = scale_x_11c;
        if (color_a_113 <= 10)
            RETIRE();
        color_a_113 -= 10;
        color_g_111 -= 10;
        color_b_110 -= 10;
        FINISH();
    case 3:
        scale_x_11c += static_cast<double>(0.02f);
        scale_y_120 = scale_x_11c;
        if (time_counter_144 > 0) {
            if (color_b_110 <= 20) {
                color_g_111 -= 20;
                color_b_110 -= 20;
            } else {
                if (color_a_113 <= 20)
                    RETIRE();
                color_g_111 = 0;
                color_b_110 = 0;
                color_a_113 -= 20;
            }
        }
        break;
    case 4:
        scale_x_11c += static_cast<double>(0.1f);
        scale_y_120 = scale_x_11c;
        if (time_counter_144 >= 0) {
            if (color_b_110 >= 30) {
                color_g_111 -= 30;
                color_b_110 -= 30;
            } else {
                color_g_111 = 0;
                color_b_110 = 0;
            }
            if (color_a_113 < 25)
                RETIRE();
            color_a_113 -= 25;
        }
        break;
    case 5:
        if (time_counter_144 % 2 == 0) {
            float packet[3] = {0.0f, 0.0f, 2.0f};
            spawn_unparented(
                AliceObjectOoedoKarakuriDoll, x_ec, static_cast<float>(50 * time_counter_144 + y_f0), facing_104, 1,
                packet, 3);
        }
        if (time_counter_144 == 4)
            RETIRE();
        break;
    case 6:
        rotation_12c += 15.0;
        if (color_a_113 <= 5)
            RETIRE();
        color_a_113 -= 5;
        velocity_y_f8 -= 0.5;
        x_ec = static_cast<float>(static_cast<double>(facing_104) * velocity_x_f4 + x_ec);
        y_f0 += velocity_y_f8;
        break;
    case 7: {
        if ((owner_398->action_id_13c == AliceSkillOoedoKarakuriDoll ||
             owner_398->action_id_13c == AliceSkillOoedoKarakuriDoll + SkillStrong) &&
            owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0) {
            select_sequence(6);
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 7.5f;
            return;
        }
        if (emit_repeated(0, 3, 5))
            RETIRE();
        velocity_y_f8 -= 0.5;
        if (static_cast<double>(velocity_y_f8) + y_f0 <= stage_surface_height()) {
            select_sequence(1);
            y_f0 = stage_surface_height();
            velocity_y_f8 = 0.0f;
            return;
        }
        if ((square_float_value(x_ec - target_170->x_ec) <= 10000.0 &&
             square_float_value(y_f0 - target_170->y_f0) <= 10000.0) ||
            health_184 < 0) {
            publish_battle_layout_scalar(10.0f);
            select_sequence(6);
            field_114 = 1;
            stage_projection_enabled_135 = 0;
            float packet[3] = {0.0f, 0.0f, 2.0f};
            spawn_unparented(AliceObjectOoedoKarakuriDoll, x_ec, y_f0, facing_104, 1,
                                            packet, 3);
            owner_398->dispatch_character_wave_handle(6);
            velocity_y_f8 = 12.0f;
            velocity_x_f4 = -10.0f;
            return;
        }
        if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 ||
            y_f0 < -160.0)
            RETIRE();
        x_ec = static_cast<float>(static_cast<double>(facing_104) * velocity_x_f4 + x_ec);
        y_f0 += velocity_y_f8;
        break;
    }
    case 8: {
        if (emit_repeated(0, 3, 5))
            RETIRE();
        velocity_y_f8 -= 0.5;
        if (static_cast<double>(velocity_y_f8) + y_f0 <= stage_surface_height() ||
            (square_float_value(x_ec - target_170->x_ec) <= 2500.0 &&
             square_float_value(y_f0 - target_170->y_f0) <= 10000.0) ||
            y_f0 < stage_surface_height() || health_184 < 0) {
            publish_battle_layout_scalar(10.0f);
            select_sequence(6);
            field_114 = 1;
            stage_projection_enabled_135 = 0;
            float packet[3] = {0.0f, 0.0f, 2.0f};
            spawn_unparented(AliceObjectOoedoKarakuriDoll, x_ec, y_f0, facing_104, 1,
                                            packet, 3);
            owner_398->dispatch_character_wave_handle(6);
            velocity_y_f8 = 12.0f;
            velocity_x_f4 = -10.0f;
            return;
        }
        if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 ||
            y_f0 < -160.0)
            RETIRE();
        x_ec = static_cast<float>(static_cast<double>(facing_104) * velocity_x_f4 + x_ec);
        y_f0 += velocity_y_f8;
        break;
    }
    case 9: {
        if ((owner_398->action_id_13c == AliceSkillOoedoKarakuriDoll ||
             owner_398->action_id_13c == AliceSkillOoedoKarakuriDoll + SkillStrong) &&
            owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0) {
            select_sequence(6);
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 7.5f;
            return;
        }
        if (emit_repeated(0, 3, 5))
            RETIRE();
        if (static_cast<double>(y_f0) + velocity_y_f8 <= stage_surface_height()) {
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 0.0f;
            next_sequence_block();
            y_f0 = stage_surface_height();
            return;
        }
        if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 ||
            y_f0 < -160.0)
            RETIRE();
        velocity_y_f8 -= 0.5;
        x_ec = static_cast<float>(static_cast<double>(facing_104) * velocity_x_f4 + x_ec);
        y_f0 += velocity_y_f8;
        break;
    }
    case 10: {
        if ((owner_398->action_id_13c == AliceSkillOoedoKarakuriDoll ||
             owner_398->action_id_13c == AliceSkillOoedoKarakuriDoll + SkillStrong) &&
            owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0) {
            select_sequence(6);
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 7.5f;
            return;
        }
        if (emit_repeated(0, 3, 5))
            RETIRE();
        velocity_x_f4 = static_cast<float>(owner_398->skill_levels_6a4[9] + 3.0);
        velocity_y_f8 = 0.0f;
        if (y_f0 > stage_surface_height()) {
            select_sequence(0);
            return;
        }
        if (owner_398->skill_levels_6a4[9] >= 2) {
            AliceUpdateFighterView *target = target_170;
            double dx = (target->x_ec - static_cast<double>(x_ec)) * facing_104;
            if (dx <= 200.0 && dx >= 0.0 && target->y_f0 <= y_f0) {
                select_sequence(8);
                emit_effect(CommonEffectHitA, x_ec, y_f0, facing_104, 1);
                owner_398->dispatch_indexed_event_member(1);
                velocity_x_f4 += 3.0;
                velocity_y_f8 = 4.0f;
                return;
            }
        }
        if ((square_float_value(x_ec - target_170->x_ec) <= 2500.0 &&
             square_float_value(y_f0 - target_170->y_f0) <= 10000.0) ||
            y_f0 < stage_surface_height() || health_184 < 0) {
            publish_battle_layout_scalar(10.0f);
            select_sequence(6);
            field_114 = 1;
            stage_projection_enabled_135 = 0;
            float packet[3] = {0.0f, 0.0f, 2.0f};
            spawn_unparented(AliceObjectOoedoKarakuriDoll, x_ec, y_f0, facing_104, 1,
                                            packet, 3);
            owner_398->dispatch_character_wave_handle(6);
            y_f0 = stage_surface_height();
            velocity_y_f8 = 12.0f;
            velocity_x_f4 = -10.0f;
            return;
        }
        if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 ||
            y_f0 < -160.0)
            RETIRE();
        x_ec = static_cast<float>(static_cast<double>(facing_104) * velocity_x_f4 + x_ec);
        y_f0 += velocity_y_f8;
        break;
    }
    }FINISH();
}
case AliceObjectNingyouOkisou: {

    skill_index_18c = 2;
    if (sequence_index_13e <= 4) {
        int limit = 200;
        if (owner_398->skill_levels_6a4[2] >= 1)
            limit = 500;
        if (owner_398->skill_levels_6a4[2] >= 2)
            limit = 650;
        if (owner_398->skill_levels_6a4[2] >= 3)
            limit = 800;
        if (owner_398->skill_levels_6a4[2] >= 4)
            limit = 950;
        if (emit_repeated(0, 1, 3) || health_184 <= -limit)
            select_sequence(5);
    }
    if (sequence_index_13e == 0) {
        rotation_12c += 20.0;
        if (time_counter_144 == 18) {
            velocity_y_f8 = 0.0f;
            velocity_x_f4 = 0.0f;
            rotation_12c = 0.0f;
            next_sequence_block();
            byte_358 = 1;
            return;
        }
        velocity_y_f8 -= 0.5;
        MOVE();
        if (y_f0 < 0.0f)
            y_f0 = 0.0f;
    }
    if (sequence_index_13e == 1 &&
        time_counter_144 >= static_cast<short>(params_35c[3]) +
                                (owner_398->skill_levels_6a4[2] == 0) * 20) {
        next_sequence_block();
        return;
    }
    if(sequence_index_13e==2) {rotation_12c+=40.0;if(time_counter_144>=9) {rotation_12c=0.0f;next_sequence_block();return;}}
    if (sequence_index_13e == 3) {
        if (time_counter_144 == 0) {
            owner_398->dispatch_character_wave_handle(7);
            params_35c[0] = 45.0f;
            params_35c[1] = 55.0f;
        }
        params_35c[1] -= 5.0;
        if (params_35c[1] < -0.5f) {
            params_35c[1] = -0.5f;
            byte_194 = 0;
        }
        motion_004.set_components(params_35c[0], params_35c[1]);
        advance_six(0);
        if (round_damage_188 > 0) {
            select_sequence(4);
            return;
        }
        if (word_36c >= 90) {
            next_sequence_block();
            byte_358 = -1;
            FACE_OWNER();
            return;
        }
        if (field_190 != 0 && owner_398->skill_levels_6a4[2] >= 3) {
            byte_194 = 2;
            select_sequence(7);
            return;
        }
        ++word_36c;
        MOVE();
    }
    if (sequence_index_13e == 4) {
        if (update_owner_tracking_and_proximity())
            return;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
    }
    if (sequence_index_13e == 5) {
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if(sequence_index_13e==6 && update_from_owner_and_target(5)) return;
    if (sequence_index_13e == 7) {
        params_35c[1] -= 5.0;
        if (params_35c[1] < -0.5f) {
            params_35c[1] = -0.5f;
            byte_194 = 0;
        }
        motion_004.set_components(params_35c[0], params_35c[1]);
        advance_six(0);
        if (field_190 != 0 && ++word_36e >= 5) {
            word_36e = 0;
            field_190 = 0;
        }
        if (round_damage_188 > 0) {
            select_sequence(4);
            return;
        }
        if (word_36c >= 90) {
            select_sequence(4);
            byte_358 = -1;
            FACE_OWNER();
            return;
        }
        ++word_36c;
        MOVE();
    }
    FINISH();

}
case AliceObjectNingyouSensou: {
 {
     skill_index_18c = 6;
     if (owner_398->action_id_13c > FighterLastBeforeHitReaction && owner_398->action_id_13c < FighterStandingGuardFirst &&
         sequence_index_13e <= 1)
         select_sequence(3);
     if (sequence_index_13e == 0) {
         MOVE();
     }
     if (sequence_index_13e >= 1 && sequence_index_13e <= 2) {
         velocity_x_f4 -= 2.0;
         int collision = field_190;
         if (collision != 0) {
             if (owner_398->action_id_13c >= AliceSkillNingyouSensou &&
                 owner_398->action_id_13c <= AliceSkillNingyouSensou + 4)
                 owner_398->field_190 = collision;
         }
         if (velocity_x_f4 < -0.5f)
             velocity_x_f4 = -0.5f;
         if (velocity_x_f4 <= 0.0f && sequence_index_13e == 1) {
             byte_194 = 0;
             select_sequence(2);
         }
         MOVE();
     }
    if(sequence_index_13e==2) {if(color_a_113<10) RETIRE();color_a_113-=10;}
    if (sequence_index_13e == 3) {
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 += velocity_y_f8;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if (sequence_index_13e == 4) {
        scale_x_11c += static_cast<double>(0.05f);
        scale_y_120 *= static_cast<double>(0.8f);
        if (scale_y_120 <= 0.01f)
            RETIRE();
        velocity_x_f4 = 10.0f;
        x_ec = static_cast<float>(static_cast<double>(facing_104) * 10.0 + x_ec);
    }
    if(sequence_index_13e==5) {scale_x_11c+=static_cast<double>(0.05f);scale_y_120=scale_x_11c;if(color_a_113<30) RETIRE();color_a_113-=30;}
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) {
        velocity_x_f4 = 25.0f;
        owner_398->dispatch_character_wave_handle(12);
        float packet[3] = {0.0f, 0.0f, 4.0f};
        spawn_unparented(
            AliceObjectNingyouSensou, static_cast<float>(static_cast<double>(130 * facing_104) + x_ec),
            static_cast<float>(y_f0 + 4.0), facing_104, byte_358,
            packet, 3);
    }
    return;
}

}
case AliceObjectAction822: {
    skill_index_18c = 10;
    if (sequence_index_13e <= 4) {
        if (sequence_index_13e <= 2) {
            if (emit_repeated(0, 1, 3)) {
                select_sequence(5);
                return;
            }
        } else {
            if (emit_repeated(0, 0, 0)) {
                select_sequence(5);
                return;
            }
        }
    }
    if (sequence_index_13e == 0) {
        rotation_12c += 20.0;
        motion_004.set_components(params_35c[0], params_35c[1]);
        params_35c[1] *= static_cast<double>(0.98f);
        if (time_counter_144 == 10) {
            velocity_y_f8 = 0.0f;
            velocity_x_f4 = 0.0f;
            rotation_12c = -RF(15);
            next_sequence_block();
            byte_358 = 1;
            return;
        }
        MOVE();
    }
    if (sequence_index_13e == 1 || sequence_index_13e == 2) {
        if (owner_398->action_id_13c == 550 || owner_398->action_id_13c == 551) {
            if (owner_398->sequence_index_13e == 1)
                word_36c = 1;
            if (word_36c == 1) {
                if (++word_36e >= static_cast<int>(params_35c[3])) {
                    owner_398->dispatch_character_wave_handle(14);
                    float packet[3];
                    packet[0] = static_cast<float>(rotation_12c - static_cast<double>(RF(10)));
                    packet[1] = static_cast<float>(RF(10) + 15.0 + params_35c[4]);
                    packet[2] = 6.0f;
                    spawn_unparented(AliceObjectAction822,
                                     static_cast<float>(static_cast<double>(30 * facing_104) + x_ec),
                                     static_cast<float>(y_f0 + 15.0), facing_104, 1, packet, 3);
                    select_sequence(3);
                    return;
                }
            }
        } else {
            select_sequence(4);
            return;
        }
    }
    if (sequence_index_13e == 3 && time_counter_144 >= 30) {
        rotation_12c = 0.0f;
        next_sequence_block();
        return;
    }
    if (sequence_index_13e == 4) {
        if (update_owner_tracking_and_proximity())
            return;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
    }
    if (sequence_index_13e == 5) {
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if (sequence_index_13e == 6) {
        if (frame_index_140 == 0) {
            if (word_36c == 0) {
                if (emit_repeated(0, 0, 4))
                    RETIRE();
                advance_phase(10);
                if (field_190 == 6 || field_190 == 2 || field_190 == 4 || field_190 == 8) {
                    word_36c = 1;
                    velocity_x_f4 = static_cast<float>(-4.0 - RF(20) * static_cast<double>(0.1f));
                    velocity_y_f8 = static_cast<float>(RF(30) * static_cast<double>(0.1f) + 12.0);
                    release_secondary();
                    return;
                }
                if (field_190 == 1 || field_190 == 7) {
                    field_37c = target_170->x_ec - x_ec;
                    field_380 = target_170->y_f0 - y_f0;
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    set_sequence_frame(1);
                    release_secondary();
                    return;
                }
                velocity_y_f8 -= static_cast<double>(0.35f);
                velocity_x_f4 -= static_cast<double>(0.1f);
                if (velocity_x_f4 < 2.0f)
                    velocity_x_f4 = 2.0f;
                rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
            } else {
                rotation_12c -= 30.0;
                if (color_a_113 < 10)
                    RETIRE();
                color_a_113 -= 10;
                velocity_y_f8 -= 0.25;
            }
        }
        if (frame_index_140 == 1) {
            x_ec = target_170->x_ec - field_37c;
            y_f0 = target_170->y_f0 - field_380;
            if (time_counter_144 >= 10) {
                if (color_a_113 < 15)
                    RETIRE();
                color_a_113 -= 15;
            }
        }
        if (x_ec > 1780.0 || x_ec < -500.0 || y_f0 > 1280.0f || y_f0 < -200.0)
            RETIRE();
        MOVE();
    }
    if (sequence_index_13e == 7 && update_from_owner_and_target(5))
        return;
    FINISH();
}
case COMMANDED_DOLL: {

    skill_index_18c=3;
    if(sequence_index_13e<=2 && (emit_repeated(0,1,3) || health_184<=-750)) select_sequence(3);
    if (sequence_index_13e == 0) {
        motion_004.set_components(params_35c[0], params_35c[1]);
        params_35c[0] -= 2.0;
        params_35c[1] -= 1.0;
        if (params_35c[1] < 0.0f) {
            params_35c[1] = 0.0f;
            next_sequence_block();
            return;
        }
        MOVE();
        if (y_f0 < 0.0f)
            y_f0 = 0.0f;
    }
    if(sequence_index_13e==1) {
        AliceUpdateFighterView *target = target_170;
        field_380 = -atan2_degrees(
            static_cast<float>(target->y_f0 + 100.0 - y_f0),
            static_cast<float>((target->x_ec - static_cast<double>(x_ec)) * facing_104));
        motion_004.set_components(field_380, 2.0f);
        if (time_counter_144 == 0) {
            float packet[3] = {0.0f, 0.0f, 5.0f};
            spawn_parented(COMMANDED_DOLL, x_ec, y_f0, facing_104, 1,
                                          packet, 3);
        }
        if (time_counter_144 % 15 == 0)
            owner_398->dispatch_character_wave_handle(4);
        advance_six(0);
        if (round_damage_188 > 0) {
            select_sequence(3);
            return;
        }
        if(field_190!=0 && ++word_36c>=4) {word_36c=0;field_190=0;}
        if (time_counter_144 >= 5 * (owner_398->skill_levels_6a4[3] + 18) ||
            byte_194 <= 0) {
            next_sequence_block();
            byte_358 = -1;
            if (x_ec - owner_398->x_ec > 0.0f)
                facing_104 = -1;
            if (x_ec - owner_398->x_ec < 0.0f)
                facing_104 = 1;
            return;
        }
        x_ec=static_cast<float>(velocity_x_f4*static_cast<double>(facing_104)+x_ec);y_f0=velocity_y_f8+y_f0;
    }
    if (sequence_index_13e == 2) {
        if (update_owner_tracking_and_proximity())
            return;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
    }
    if (sequence_index_13e == 3) {
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 += velocity_y_f8;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if(sequence_index_13e==4 && update_from_owner_and_target(3)) return;
    if(sequence_index_13e==5) {
        rotation_12c+=25.0;if(!related_39c) RETIRE();
        if (related_39c->sequence_index_13e != 1) {
            if (color_a_113 < 20)
                RETIRE();
            scale_x_11c += static_cast<double>(0.1f);
            color_a_113 -= 20;
            color_r_112 -= 20;
            color_g_111 -= 20;
        } else {
            x_ec = related_39c->x_ec;
            y_f0 = related_39c->y_f0;
            scale_x_11c += static_cast<double>(0.1f);
            if (scale_x_11c > 3.0f)
                scale_x_11c = 2.5f;
            scale_y_120 = scale_x_11c;
            if (color_a_113 <= 225)
                color_a_113 += 30;
            else
                color_a_113 = 255;
        }
    }
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) {
        TURN_TO_OWNER();
    }
    return;
}
case DOLL_CHAIN_PROJECTILE: {

    switch(sequence_index_13e) {
    case 0:case 3: {
        advance_six(2 * owner_398->skill_levels_6a4[11] + 1);
        if (word_36c == 0) {
            float trail[3] = {0.0f, 0.0f, 1.0f};
            spawn_unparented(DOLL_CHAIN_PROJECTILE, x_ec, y_f0,
                                            facing_104, 1, trail, 3);
            if (field_190 == 6 || field_190 == 4 || field_190 == 8) {
                word_36c = 1;
                byte_194 = 0;
                return;
            }
            if (emit_repeated(0, 3, 5))
                RETIRE();
            short count = owner_398->doll_counters_890[PLACED_DOLL_COUNT];
            if(count>0) {
                double dySquared =
                    square_float_value(y_f0 - owner_398->placed_doll_y_8ac[count - 1]);
                double distance =
                    square_float_value(
                        x_ec -
                        owner_398
                            ->placed_doll_x_89c[owner_398->doll_counters_890[PLACED_DOLL_COUNT] -
                                            1]) +
                    dySquared;
                if(static_cast<double>(square_int_value(35))>=distance) {
                    x_ec =
                        owner_398
                            ->placed_doll_x_89c[owner_398->doll_counters_890[PLACED_DOLL_COUNT] -
                                            1];
                    y_f0 =
                        owner_398
                            ->placed_doll_y_8ac[owner_398->doll_counters_890[PLACED_DOLL_COUNT] -
                                            1];
                    owner_398->placed_doll_consumed_8bd
                        [owner_398->doll_counters_890[PLACED_DOLL_COUNT] - 1] = 1;
                    if (owner_398->doll_counters_890[PLACED_DOLL_COUNT] == 1) {
                        params_35c[0] =
                            -atan2_degrees(static_cast<float>(target_170->y_f0 -
                                                              static_cast<double>(y_f0) + 100.0),
                                           static_cast<float>((target_170->x_ec -
                                                               static_cast<double>(x_ec)) *
                                                              facing_104));
                    } else {
                        params_35c[0] = -atan2_degrees(
                            owner_398->placed_doll_y_8ac
                                    [owner_398->doll_counters_890[PLACED_DOLL_COUNT] - 2] -
                                y_f0,
                            static_cast<float>(
                                (owner_398->placed_doll_x_89c
                                     [owner_398->doll_counters_890[PLACED_DOLL_COUNT] - 2] -
                                 static_cast<double>(x_ec)) *
                                facing_104));
                    }
                    --owner_398->doll_counters_890[PLACED_DOLL_COUNT];
                    field_190 = 0;
                    byte_194 = 1;
                    float packet[3] = {0.0f, 0.0f, 2.0f};
                    spawn_unparented(DOLL_CHAIN_PROJECTILE, x_ec,
                                                    y_f0, facing_104, 1,
                                                    packet, 3);
                    owner_398->dispatch_character_wave_handle(13);
                }
            }
            motion_004.set_components(params_35c[0], params_35c[1]);
        } else {
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 0.0f;
            scale_x_11c *= static_cast<double>(0.95f);
            scale_y_120 = scale_x_11c;
            if (color_a_113 < 15)
                RETIRE();
            color_a_113 -= 15;
        }
        MOVE();
        if (owner_398->doll_counters_890[PLACED_DOLL_COUNT] <= 0 &&
            (x_ec < -100.0f || x_ec > 1380.0f || y_f0 > 1060.0f ||
             y_f0 < -260.0f))
            RETIRE();
        break;
    }
    case 1:
    case 4:
        scale_x_11c *= static_cast<double>(0.98f);
        scale_y_120 = scale_x_11c;
        if (color_a_113 <= 5)
            RETIRE();
        color_a_113 -= 5;
        color_g_111 -= 5;
        color_b_110 -= 5;
        break;
    case 2:
        scale_x_11c += field_378;
        scale_y_120 = scale_x_11c;
        field_378 -= static_cast<double>(0.2f);
        if (field_378 < 0.05f)
            field_378 = 0.05f;
        if (color_a_113 <= 10)
            RETIRE();
        color_a_113 -= 10;
        color_g_111 -= 10;
        color_b_110 -= 10;
        break;
    case 5:case 6: {
        if (emit_repeated(0, 3, 5))
            RETIRE();
        float trail[3] = {0.0f, 0.0f, 1.0f};
        spawn_unparented(DOLL_CHAIN_PROJECTILE, x_ec, y_f0,
                                        facing_104, 1, trail, 3);
        advance_six(0);
        short count = owner_398->doll_counters_890[PLACED_DOLL_COUNT];
        if(count>0) {
            double dySquared =
                square_float_value(y_f0 - owner_398->placed_doll_y_8ac[count - 1]);
            double distance =
                square_float_value(
                    x_ec -
                    owner_398
                        ->placed_doll_x_89c[owner_398->doll_counters_890[PLACED_DOLL_COUNT] -
                                        1]) +
                dySquared;
            if(static_cast<double>(square_int_value(15))>=distance) {
                x_ec =
                    owner_398
                        ->placed_doll_x_89c[owner_398->doll_counters_890[PLACED_DOLL_COUNT] -
                                        1];
                y_f0 =
                    owner_398
                        ->placed_doll_y_8ac[owner_398->doll_counters_890[PLACED_DOLL_COUNT] -
                                        1];
                owner_398->placed_doll_consumed_8bd
                    [owner_398->doll_counters_890[PLACED_DOLL_COUNT] - 1] = 1;
                if (owner_398->doll_counters_890[PLACED_DOLL_COUNT] == 1) {
                    params_35c[0] =
                        -atan2_degrees(static_cast<float>(target_170->y_f0 -
                                                          static_cast<double>(y_f0) + 100.0),
                                       static_cast<float>((target_170->x_ec -
                                                           static_cast<double>(x_ec)) *
                                                          facing_104));
                } else {
                    params_35c[0] = -atan2_degrees(
                        owner_398->placed_doll_y_8ac
                                [owner_398->doll_counters_890[PLACED_DOLL_COUNT] - 2] -
                            y_f0,
                        static_cast<float>(
                            (owner_398->placed_doll_x_89c
                                 [owner_398->doll_counters_890[PLACED_DOLL_COUNT] - 2] -
                             static_cast<double>(x_ec)) *
                            facing_104));
                }
                --owner_398->doll_counters_890[PLACED_DOLL_COUNT];
                field_190 = 0;
                byte_194 = 1;
                float packet[3] = {0.0f, 0.0f, 2.0f};
                spawn_unparented(DOLL_CHAIN_PROJECTILE, x_ec,
                                                y_f0, facing_104, 1,
                                                packet, 3);
                owner_398->dispatch_character_wave_handle(13);
            }
        }
        motion_004.set_components(params_35c[0], params_35c[1]);
        x_ec = static_cast<float>(velocity_x_f4 * static_cast<double>(facing_104) + x_ec);
        y_f0 = velocity_y_f8 + y_f0;
        if (owner_398->doll_counters_890[PLACED_DOLL_COUNT] <= 0 &&
            (x_ec < -100.0f || x_ec > 1380.0f || y_f0 > 1060.0f ||
             y_f0 < -260.0f))
            RETIRE();
        break;
    }
    }FINISH();

}
case AliceObjectSummonOrbitDoll: {

    if(sequence_index_13e==0) {
        field_378+=field_37c;field_37c-=1.5;if(field_37c<0.0f) field_37c=0.0f;facing_104=owner_398->facing_104;
        x_ec =
            static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(
                                   static_cast<double>(4 * owner_398->doll_orbit_phase_898) +
                                   params_35c[2] * 120.0)) *
                                   field_378 +
                               owner_398->x_ec);
        y_f0 =
            static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(
                                   static_cast<double>(4 * owner_398->doll_orbit_phase_898) +
                                   params_35c[2] * 120.0)) *
                                   field_378 * 0.25 +
                               (owner_398->y_f0 + 100.0));
        byte_358 = static_cast<int>(static_cast<double>(4 * owner_398->doll_orbit_phase_898) +
                                      params_35c[2] * 120.0) %
                                 360 >
                             180
                         ? 1
                         : -1;
        if(owner_398->health_184<=0) {next_sequence_block();velocity_x_f4=0.0f;velocity_y_f8=0.0f;return;}
        if ((owner_398->action_id_13c == COMMAND_ONE_ORBIT_DOLL ||
             owner_398->action_id_13c == 567) &&
            owner_398->orbit_doll_command_pending_8bc == 1) {
            short count = owner_398->doll_counters_890[ORBIT_DOLL_COUNT];
            if (static_cast<double>(count) == params_35c[2]) {
                owner_398->doll_counters_890[ORBIT_DOLL_COUNT] = count - 1;
                owner_398->orbit_doll_command_pending_8bc = 0;
                set_action(AliceObjectOrbitDollActivation);
                select_sequence(0);
                time_counter_144 = 0;
                return;
            }
        }
        if ((owner_398->action_id_13c == COMMAND_ALL_ORBIT_DOLLS ||
             owner_398->action_id_13c == 569) &&
            owner_398->orbit_doll_command_pending_8bc == 1) {
            --owner_398->doll_counters_890[ORBIT_DOLL_COUNT];
            set_action(AliceObjectOrbitDollAllActivation);
            select_sequence(0);
            time_counter_144 = 0;
            return;
        }
    }
    if (sequence_index_13e == 1) {
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 += velocity_y_f8;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    FINISH();
}
case AliceObjectOrbitDollActivation: {
 {
    AliceUpdateFighterView *owner = owner_398;
    if (owner->action_id_13c > FighterLastBeforeHitReaction && owner->action_id_13c < FighterStandingGuardFirst && sequence_index_13e <= 3) {
        select_sequence(4);
        velocity_x_f4 = 0.0f;
        velocity_y_f8 = 0.0f;
        return;
    }
    if(sequence_index_13e==0) {
        field_378 = static_cast<float>(
            (static_cast<double>(50 * owner->facing_104) + owner->x_ec - x_ec) *
            (static_cast<double>(50 * owner->facing_104) + owner->x_ec - x_ec));
        field_37c = static_cast<float>((owner->y_f0 + 115.0 - y_f0) *
                                          (owner->y_f0 + 115.0 - y_f0));
        field_380 = sqrt_float_value(field_37c + field_378);
        params_35c[0] =
            -atan2_degrees(static_cast<float>(owner->y_f0 + 115.0 - y_f0),
                           static_cast<float>(static_cast<double>(50 * owner->facing_104) +
                                              owner->x_ec - x_ec));
        params_35c[1] = static_cast<float>(field_380 * static_cast<double>(0.2f));
        if (params_35c[1] > 50.0f)
            params_35c[1] = 50.0f;
        motion_004.set_components(params_35c[0], params_35c[1]);
        if (velocity_x_f4 < 0.0f)
            facing_104 = -1;
        else
            facing_104 = 1;
        if (time_counter_144 >= 16) {
            next_sequence_block();
            facing_104 = owner_398->facing_104;
            x_ec =
                static_cast<float>(static_cast<double>(50 * facing_104) + owner_398->x_ec);
            y_f0 = static_cast<float>(owner_398->y_f0 + 115.0);
            return;
        }
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
    }
    if (sequence_index_13e == 1) {
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0) {
            float packet[3] = {0.0f, 0.0f, 5.0f};
            spawn_parented(
                AliceObjectOrbitDollActivation, static_cast<float>(static_cast<double>(60 * facing_104) + x_ec),
                static_cast<float>(y_f0 + 5.0), facing_104, 1,
                packet, 3);
            owner_398->dispatch_character_wave_handle(9);
        }
        x_ec =
            static_cast<float>(static_cast<double>(50 * facing_104) + owner_398->x_ec);
        y_f0 = static_cast<float>(owner_398->y_f0 + 115.0);
    }
    if (sequence_index_13e == 1) {
        int limit = 15;
        if (owner_398->skill_levels_6a4[7] >= 2)
            limit = 20;
        if (owner_398->skill_levels_6a4[7] >= 3)
            limit = 25;
        if (owner_398->skill_levels_6a4[7] >= 4)
            limit = 30;
        if (time_counter_144 >= limit ||
            (owner_398->action_id_13c != 565 && owner_398->action_id_13c != 567) ||
            ((owner_398->action_id_13c == 565 || owner_398->action_id_13c == 567) &&
             owner_398->sequence_index_13e >= 3)) {
            field_378 = 0.0f;
            field_37c = 0.0f;
            field_380 = 0.0f;
            next_sequence_block();
            return;
        }
    }
    if (sequence_index_13e == 3) {
        if (update_owner_tracking_and_proximity())
            return;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
    }
    if (sequence_index_13e == 4) {
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 += velocity_y_f8;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if(sequence_index_13e==5) {
        if (word_36c == 0) {
            if (time_counter_144 < 40) {
                if (related_39c) {
                    x_ec = static_cast<float>(static_cast<double>(60 * facing_104) +
                                                    related_39c->x_ec);
                    y_f0 = static_cast<float>(related_39c->y_f0 + 5.0);
                }
                scale_x_11c = static_cast<float>(
                    static_cast<double>(time_counter_144 & 2) * static_cast<double>(0.2f) + 1.0);
                scale_y_120 = scale_x_11c;
            } else
                word_36c = 1;
            if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
                owner_398->action_id_13c < FighterStandingGuardFirst)
                RETIRE();
            int limit = 15;
            if (owner_398->skill_levels_6a4[7] >= 2)
                limit = 20;
            if (owner_398->skill_levels_6a4[7] >= 3)
                limit = 25;
            if (owner_398->skill_levels_6a4[7] >= 4)
                limit = 30;
            if (time_counter_144 >= limit ||
                (owner_398->action_id_13c != 565 && owner_398->action_id_13c != 567) ||
                ((owner_398->action_id_13c == 565 || owner_398->action_id_13c == 567) &&
                 owner_398->sequence_index_13e >= 3)) {
                word_36c = 1;
            }
        }
        if(word_36c==1) {scale_x_11c*=static_cast<double>(0.85f);scale_y_120=scale_x_11c;if(scale_x_11c<0.02f) RETIRE();}
    }
    if(sequence_index_13e==6) {
        if (owner_398->action_id_13c <= FighterLastBeforeHitReaction ||
            owner_398->action_id_13c >= FighterStandingGuardFirst) {
            if (word_36c <= 1) {
                int limit = 15;
                if (owner_398->skill_levels_6a4[7] >= 2)
                    limit = 20;
                if (owner_398->skill_levels_6a4[7] >= 3)
                    limit = 25;
                if (owner_398->skill_levels_6a4[7] >= 4)
                    limit = 30;
                if (time_counter_144 >= limit ||
                    (owner_398->action_id_13c != 565 && owner_398->action_id_13c != 567) ||
                    ((owner_398->action_id_13c == 565 || owner_398->action_id_13c == 567) &&
                     owner_398->sequence_index_13e >= 3)) {
                    word_36c = 2;
                }
            }
        } else if (word_36c <= 1) {
            for (int index = 0; index < 30; ++index) {
                double centerY = y_f0 + 10.0;
                emit_effect(
                    CommonEffectSmallOrb,
                    static_cast<float>(static_cast<double>(RF(20)) +
                                       (static_cast<double>(40 * index * facing_104) + x_ec)),
                    static_cast<float>(centerY - static_cast<double>(RF(20))), facing_104, 1);
            }
            RETIRE();
        }
        if (word_36c == 0) {
            if (related_39c) {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
            }
            scale_y_120 += static_cast<double>(0.1f);
            if (scale_y_120 > 0.7f) {
                scale_y_120 = 0.7f;
                word_36c = 1;
                byte_194 = 10;
                return;
            }
        }
        if (word_36c == 1) {
            if (related_39c) {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
                if (related_39c->word_36c == 1)
                    word_36c = 2;
            }
            advance_six(0);
            if (field_190 != 0 && ++word_36e >= 3) {
                word_36e = 0;
                field_190 = 0;
            }
        }
        if(word_36c==2) {byte_194=0;scale_y_120*=static_cast<double>(0.85f);if(scale_y_120<=0.01f) RETIRE();}
    }FINISH();
}

}
case AliceObjectOrbitDollAllActivation: {
 {
     if (owner_398->action_id_13c > FighterLastBeforeHitReaction && owner_398->action_id_13c < FighterStandingGuardFirst &&
         (sequence_index_13e <= 3 || sequence_index_13e >= 7)) {
         select_sequence(4);
         velocity_x_f4 = 0.0f;
         velocity_y_f8 = 0.0f;
         return;
     }
    if(sequence_index_13e==0) {
        float desiredX = static_cast<float>(
            lookup_orientation_cosine_quantized_abs(
                static_cast<float>(static_cast<double>(3 * owner_398->doll_orbit_phase_898) +
                                   params_35c[2] * 120.0)) *
                20.0 +
            (static_cast<double>(75 * owner_398->facing_104) + owner_398->x_ec));
        float desiredY =
            static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(
                                   static_cast<double>(3 * owner_398->doll_orbit_phase_898) +
                                   params_35c[2] * 120.0)) *
                                   80.0 +
                               (owner_398->y_f0 + 100.0));
        double dx = static_cast<double>(desiredX) - x_ec;
        field_378 = static_cast<float>(dx * dx);
        double dy = static_cast<double>(desiredY) - y_f0;
        field_37c = static_cast<float>(dy * dy);
        field_380 = sqrt_float_value(field_37c + field_378);
        params_35c[0] =
            -atan2_degrees(desiredY - y_f0, static_cast<float>(desiredX - x_ec));
        params_35c[1] = static_cast<float>(field_380 * static_cast<double>(0.2f));
        if (params_35c[1] > 50.0f)
            params_35c[1] = 50.0f;
        motion_004.set_components(params_35c[0], params_35c[1]);
        if (velocity_x_f4 < 0.0f)
            facing_104 = -1;
        else
            facing_104 = 1;
        if (time_counter_144 >= 16) {
            next_sequence_block();
            facing_104 = owner_398->facing_104;
            x_ec = static_cast<float>(desiredX);
            y_f0 = desiredY;
            return;
        }
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
    }
    if(sequence_index_13e==1) {
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0) {
            float packet[3] = {0.0f, 0.0f, 5.0f};
            spawn_parented(
                AliceObjectOrbitDollAllActivation, static_cast<float>(static_cast<double>(60 * facing_104) + x_ec),
                static_cast<float>(y_f0 + 5.0), facing_104, 1,
                packet, 3);
            owner_398->dispatch_character_wave_handle(9);
        }
        float desiredX = static_cast<float>(
            lookup_orientation_cosine_quantized_abs(
                static_cast<float>(static_cast<double>(3 * owner_398->doll_orbit_phase_898) +
                                   params_35c[2] * 120.0)) *
                20.0 +
            (static_cast<double>(75 * owner_398->facing_104) + owner_398->x_ec));
        float desiredY =
            static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(
                                   static_cast<double>(3 * owner_398->doll_orbit_phase_898) +
                                   params_35c[2] * 120.0)) *
                                   80.0 +
                               (owner_398->y_f0 + 100.0));
        x_ec = static_cast<float>(desiredX);
        y_f0 = desiredY;
    }
    if (sequence_index_13e == 1) {
        if ((owner_398->action_id_13c != 566 && owner_398->action_id_13c != 569) ||
            ((owner_398->action_id_13c == 566 || owner_398->action_id_13c == 569) &&
             owner_398->sequence_index_13e >= 3)) {
            field_378 = 0.0f;
            field_37c = 0.0f;
            field_380 = 0.0f;
            next_sequence_block();
            return;
        }
    }
    if (sequence_index_13e == 3) {
        if (update_owner_tracking_and_proximity())
            return;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
    }
    if (sequence_index_13e == 4) {
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 += velocity_y_f8;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if(sequence_index_13e==5) {
        if (word_36c == 0) {
            if (time_counter_144 < 40) {
                if (related_39c) {
                    x_ec = static_cast<float>(static_cast<double>(60 * facing_104) +
                                                    related_39c->x_ec);
                    y_f0 = static_cast<float>(related_39c->y_f0 + 5.0);
                }
                scale_x_11c = static_cast<float>(
                    static_cast<double>(time_counter_144 & 2) * static_cast<double>(0.2f) + 1.0);
                scale_y_120 = scale_x_11c;
            } else
                word_36c = 1;
            if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
                owner_398->action_id_13c < FighterStandingGuardFirst)
                RETIRE();
            if ((owner_398->action_id_13c != 566 && owner_398->action_id_13c != 569) ||
                ((owner_398->action_id_13c == 566 || owner_398->action_id_13c == 569) &&
                 owner_398->sequence_index_13e >= 3)) {
                word_36c = 1;
            }
        }
        if(word_36c==1) {scale_x_11c*=static_cast<double>(0.85f);scale_y_120=scale_x_11c;if(scale_x_11c<0.02f) RETIRE();}
    }
    if(sequence_index_13e==6) {
        if (owner_398->action_id_13c <= FighterLastBeforeHitReaction ||
            owner_398->action_id_13c >= FighterStandingGuardFirst) {
            if (word_36c <= 1) {
                if ((owner_398->action_id_13c != 566 && owner_398->action_id_13c != 569) ||
                    ((owner_398->action_id_13c == 566 || owner_398->action_id_13c == 569) &&
                     owner_398->sequence_index_13e >= 3)) {
                    word_36c = 2;
                }
            }
        } else if (word_36c <= 1) {
            for (int index = 0; index < 20; ++index) {
                double centerY = y_f0 + 10.0;
                emit_effect(
                    CommonEffectSmallOrb,
                    static_cast<float>(static_cast<double>(RF(30)) +
                                       (static_cast<double>(60 * index * facing_104) + x_ec)),
                    static_cast<float>(centerY - static_cast<double>(RF(20))), facing_104, 1);
            }
            RETIRE();
        }
        if (word_36c == 0) {
            if (related_39c) {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
            }
            scale_y_120 += static_cast<double>(0.1f);
            if (scale_y_120 > 0.7f) {
                scale_y_120 = 0.7f;
                word_36c = 1;
                byte_194 = 10;
                return;
            }
        }
        if (word_36c == 1) {
            if (related_39c) {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
                if (related_39c->word_36c == 1)
                    word_36c = 2;
            }
            advance_six(0);
            if (field_190 != 0 && ++word_36e >= 3) {
                word_36e = 0;
                field_190 = 0;
            }
        }
        if(word_36c==2) {byte_194=0;scale_y_120*=static_cast<double>(0.85f);if(scale_y_120<=0.01f) RETIRE();}
    }
    if (sequence_index_13e == 7 && time_counter_144 >= 16) {
        next_sequence_block();
        return;
    }
    if (sequence_index_13e == 8) {
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0) {
            float packet[3] = {0.0f, 0.0f, 5.0f};
            spawn_parented(
                AliceObjectOrbitDollAllActivation, static_cast<float>(static_cast<double>(60 * facing_104) + x_ec),
                static_cast<float>(y_f0 + 5.0), facing_104, 1,
                packet, 3);
            owner_398->dispatch_character_wave_handle(9);
        }
        if ((owner_398->action_id_13c != 566 && owner_398->action_id_13c != 569) ||
            ((owner_398->action_id_13c == 566 || owner_398->action_id_13c == 569) &&
             owner_398->sequence_index_13e >= 3)) {
            select_sequence(2);
            return;
        }
    }
    FINISH();
}

}
case AliceObjectMelee: {
 {
    switch(sequence_index_13e) {
    case 1:case 2:case 3: {
        if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
            owner_398->action_id_13c < FighterStandingGuardFirst && sequence_index_13e <= 3) {
            select_sequence(4);
            return;
        }
        if(owner_398->action_id_13c!=FighterAttackFarA && sequence_index_13e<=2) {select_sequence(3);field_378=0.0f;return;}
        if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1) {velocity_x_f4=30.0f;velocity_y_f8=5.0f;}
        if(sequence_index_13e<=2) {
            velocity_x_f4 -= 3.0;
            if (velocity_x_f4 <= 1.0f)
                velocity_x_f4 = 1.0f;
            velocity_y_f8 -= 0.5;
            if (velocity_y_f8 < 0.5f)
                velocity_y_f8 = 0.5f;
            field_378 = facing_104 * velocity_x_f4 + field_378;
            field_37c += velocity_y_f8;
            x_ec = static_cast<float>(static_cast<double>(30 * facing_104) +
                                            owner_398->x_ec + field_378);
            y_f0 = static_cast<float>(owner_398->y_f0 + 100.0 + field_37c);
            owner_398->field_190 = field_190;
            if (sequence_index_13e == 2 && time_counter_144 % 2 == 0 && frame_index_140 >= 1) {
                field_380 = static_cast<float>(static_cast<double>(RF(90)) - 45.0);
                float packet[3] = {field_380, 0.0f, 5.0f};
                spawn_unparented(
                    AliceObjectMelee,
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-field_380) *
                                           100.0 * static_cast<double>(facing_104) +
                                       x_ec),
                    static_cast<float>(
                        lookup_orientation_sine_quantized_abs(-field_380) * 100.0 + y_f0),
                    facing_104, 1, packet, 3);
            }
        }
        if (sequence_index_13e == 3) {
            if (update_owner_tracking_and_proximity())
                return;
            x_ec = velocity_x_f4 + x_ec;
            y_f0 = velocity_y_f8 + y_f0;
        }
        break;
    }
    case 4:
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 += velocity_y_f8;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
        break;
    case 5:
        scale_x_11c += static_cast<double>(0.01f);
        scale_y_120 *= static_cast<double>(0.8f);
        if (scale_y_120 <= 0.05f)
            RETIRE();
        motion_004.set_components(params_35c[0], 15.0f);
        MOVE();
        break;
    case 6:case 7:case 8:case 26: {
        if (owner_398->action_id_13c > FighterLastBeforeHitReaction && owner_398->action_id_13c < FighterStandingGuardFirst &&
            sequence_index_13e <= 7) {
            select_sequence(4);
            field_378 = 0.0f;
            return;
        }
        if (owner_398->action_id_13c != FighterAttack6A && sequence_index_13e <= 7) {
            select_sequence(3);
            field_378 = 0.0f;
            field_37c = 0.0f;
            return;
        }
        if(sequence_index_13e==6) {
            if (related_39c) {
                x_ec = static_cast<float>(static_cast<double>(facing_104) * field_378 +
                                                related_39c->x_ec);
                y_f0 = related_39c->y_f0 + field_37c;
                field_378 = static_cast<float>(
                    lookup_orientation_cosine_quantized_abs(params_35c[0]) *
                        (params_35c[3] * 5.0) +
                    field_378);
                field_37c = static_cast<float>(
                    lookup_orientation_sine_quantized_abs(params_35c[0]) *
                        (params_35c[3] * 15.0) +
                    field_37c);
            } else {
                select_sequence(3);
                if (x_ec - owner_398->x_ec > 0.0f)
                    facing_104 = -1;
                if (x_ec - owner_398->x_ec < 0.0f)
                    facing_104 = 1;
                field_378 = 0.0f;
                field_37c = 0.0f;
                return;
            }
        }
        if(sequence_index_13e==7) {
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0) {
                float packet[3] = {0.0f, 0.0f, 9.0f};
                spawn_unparented(
                    AliceObjectMelee,
                    static_cast<float>(
                        (lookup_orientation_cosine_quantized_abs(params_35c[0]) * 5.0 + 135.0) *
                            static_cast<double>(facing_104) +
                        x_ec),
                    static_cast<float>(lookup_orientation_sine_quantized_abs(params_35c[0]) *
                                           15.0 +
                                       y_f0 + 3.0),
                    facing_104, 1, packet, 3);
            }
            if (related_39c) {
                x_ec = static_cast<float>(field_378 * static_cast<double>(facing_104) +
                                                related_39c->x_ec);
                y_f0 = related_39c->y_f0 + field_37c;
            } else {
                select_sequence(3);
                if (x_ec - owner_398->x_ec > 0.0f)
                    facing_104 = -1;
                if (x_ec - owner_398->x_ec < 0.0f)
                    facing_104 = 1;
                field_378 = 0.0f;
                field_37c = 0.0f;
                return;
            }
        }
        if (sequence_index_13e == 8 || sequence_index_13e == 26) {
            if (((owner_398->action_id_13c > FighterLastBeforeHitReaction &&
                  owner_398->action_id_13c < FighterStandingGuardFirst) ||
                 owner_398->action_id_13c != FighterAttack6A) &&
                frame_index_140 <= 1) {
                set_sequence_frame(2);
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
                sequence_index_13e == 8) {
                byte_194 = 1;
                field_190 = 0;
                velocity_x_f4 = 30.0f;
                velocity_y_f8 = 0.0f;
            }
            velocity_x_f4 -= 3.0;
            if (velocity_x_f4 <= 0.5f)
                velocity_x_f4 = 0.5f;
            field_378 = facing_104 * velocity_x_f4 + field_378;
            field_37c = velocity_y_f8 + field_37c;
            x_ec = static_cast<float>(static_cast<double>(110 * facing_104) +
                                            owner_398->x_ec + field_378);
            y_f0 = static_cast<float>(owner_398->y_f0 + 105.0 + field_37c);
            if (frame_index_140 == 1)
                owner_398->field_190 = field_190;
            if (frame_index_140 == 2 && frame_timer_142 == 10)
                RETIRE();
        }break;
    }
    case 9:
        scale_x_11c += static_cast<double>(0.05f);
        scale_y_120 *= static_cast<double>(0.85f);
        if (color_a_113 < 15)
            RETIRE();
        color_a_113 -= 15;
        velocity_x_f4 = 10.0f;
        x_ec = static_cast<float>(static_cast<double>(facing_104) * 10.0 + x_ec);
        break;
    case 10:if(update_from_owner_and_target(4)) return;break;
    case 11:case 12: {
        if (owner_398->action_id_13c > FighterLastBeforeHitReaction && owner_398->action_id_13c < FighterStandingGuardFirst) {
            select_sequence(4);
            rotation_12c = 0.0f;
            field_378 = 0.0f;
            return;
        }
        if (owner_398->action_id_13c != FighterAttack3A) {
            select_sequence(3);
            rotation_12c = 0.0f;
            field_378 = 0.0f;
            field_37c = 0.0f;
            return;
        }
        motion_004.set_components(params_35c[0], params_35c[1]);
        params_35c[1] -= 4.0;
        if (params_35c[1] <= 1.0f)
            params_35c[1] = 1.0f;
        field_378 = static_cast<float>(velocity_x_f4 * static_cast<double>(facing_104) + field_378);
        field_37c = velocity_y_f8 + field_37c;
        x_ec = static_cast<float>(static_cast<double>(30 * facing_104) +
                                        owner_398->x_ec + field_378);
        y_f0 = static_cast<float>(owner_398->y_f0 + 100.0 + field_37c);
        int collision = field_190;
        if (collision != 0)
            owner_398->field_190 = collision;
        if (sequence_index_13e == 12) {
            if (time_counter_144 >= 3)
                byte_194 = 0;
            if (time_counter_144 >= 10) {
                select_sequence(3);
                rotation_12c = 0.0f;
                field_378 = 0.0f;
                field_37c = 0.0f;
                return;
            }
        }
        break;
    }
    case 13:
        scale_x_11c += static_cast<double>(0.05f);
        scale_y_120 *= static_cast<double>(0.85f);
        if (color_a_113 < 15)
            RETIRE();
        color_a_113 -= 15;
        motion_004.set_components(params_35c[0], params_35c[1]);
        MOVE();
        break;
    case 14:case 15:case 16: {
        if (owner_398->action_id_13c > FighterLastBeforeHitReaction && owner_398->action_id_13c < FighterStandingGuardFirst &&
            sequence_index_13e <= 15) {
            select_sequence(4);
            field_378 = 0.0f;
            return;
        }
        if ((owner_398->action_id_13c != FighterAirAttack6A || owner_398->sequence_index_13e == 1) &&
            sequence_index_13e <= 15) {
            select_sequence(3);
            field_378 = 0.0f;
            field_37c = 0.0f;
            return;
        }
        if(sequence_index_13e==14) {
            if (related_39c) {
                x_ec = static_cast<float>(static_cast<double>(facing_104) * field_378 +
                                                related_39c->x_ec);
                y_f0 = related_39c->y_f0 + field_37c;
                field_378 = static_cast<float>(
                    lookup_orientation_cosine_quantized_abs(params_35c[0]) * 5.0 + field_378);
                field_37c = static_cast<float>(
                    lookup_orientation_sine_quantized_abs(params_35c[0]) * 10.0 + field_37c);
            } else {
                select_sequence(3);
                if (x_ec - owner_398->x_ec > 0.0f)
                    facing_104 = -1;
                if (x_ec - owner_398->x_ec < 0.0f)
                    facing_104 = 1;
                field_378 = 0.0f;
                field_37c = 0.0f;
                return;
            }
        }
        if(sequence_index_13e==15) {
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0) {
                float packet[3] = {0.0f, 0.0f, 9.0f};
                spawn_unparented(
                    AliceObjectMelee,
                    static_cast<float>(
                        (lookup_orientation_cosine_quantized_abs(params_35c[0]) * 5.0 + 135.0) *
                            static_cast<double>(facing_104) +
                        x_ec),
                    static_cast<float>(lookup_orientation_sine_quantized_abs(params_35c[0]) *
                                           15.0 +
                                       y_f0 + 3.0),
                    facing_104, 1, packet, 3);
            }
            if (related_39c) {
                x_ec = static_cast<float>(field_378 * static_cast<double>(facing_104) +
                                                related_39c->x_ec);
                y_f0 = related_39c->y_f0 + field_37c;
            } else {
                select_sequence(3);
                if (x_ec - owner_398->x_ec > 0.0f)
                    facing_104 = -1;
                if (x_ec - owner_398->x_ec < 0.0f)
                    facing_104 = 1;
                field_378 = 0.0f;
                field_37c = 0.0f;
                return;
            }
        }
        if(sequence_index_13e==16) {
            if (((owner_398->action_id_13c > FighterLastBeforeHitReaction &&
                  owner_398->action_id_13c < FighterStandingGuardFirst) ||
                 owner_398->action_id_13c != FighterAirAttack6A ||
                 owner_398->sequence_index_13e == 1) &&
                frame_index_140 <= 1) {
                set_sequence_frame(2);
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0) {
                byte_194 = 1;
                field_190 = 0;
                velocity_x_f4 = 30.0f;
                velocity_y_f8 = 0.0f;
            }
            velocity_x_f4 -= 3.0;
            if (velocity_x_f4 <= 0.5f)
                velocity_x_f4 = 0.5f;
            field_378 = facing_104 * velocity_x_f4 + field_378;
            field_37c = velocity_y_f8 + field_37c;
            x_ec = static_cast<float>(static_cast<double>(50 * facing_104) +
                                            owner_398->x_ec + field_378);
            y_f0 = static_cast<float>(owner_398->y_f0 + 140.0 + field_37c);
            if (owner_398->action_id_13c == FighterAirAttack6A && owner_398->sequence_index_13e == 0)
                owner_398->field_190 = field_190;
            if (frame_index_140 == 2 && frame_timer_142 == 10)
                RETIRE();
        }break;
    }
    case 17:case 18: {
        if (owner_398->action_id_13c > FighterLastBeforeHitReaction && owner_398->action_id_13c < FighterStandingGuardFirst &&
            sequence_index_13e <= 18) {
            select_sequence(4);
            field_378 = 0.0f;
            return;
        }
        if (owner_398->action_id_13c != FighterAirAttack2A && sequence_index_13e <= 18) {
            select_sequence(3);
            field_378 = 0.0f;
            field_37c = 0.0f;
            return;
        }
        if (sequence_index_13e == 17) {
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0) {
                byte_194 = 0;
                field_190 = 0;
            }
            x_ec = static_cast<float>((field_378 + 25.0) * static_cast<double>(facing_104) +
                                            owner_398->x_ec);
            y_f0 = static_cast<float>(owner_398->y_f0 + 95.0 + field_37c);
            motion_004.set_components(params_35c[0], params_35c[1]);
            field_378 = velocity_x_f4 + field_378;
            field_37c = velocity_y_f8 + field_37c;
        }
        if (sequence_index_13e == 18) {
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0) {
                float packet[3] = {45.0f, 2.0f, 13.0f};
                spawn_unparented(AliceObjectMelee, x_ec, y_f0, facing_104, 1,
                                                packet, 3);
                params_35c[0] = 45.0f;
                params_35c[1] = 30.0f;
            }
            x_ec = static_cast<float>((field_378 + 25.0) * static_cast<double>(facing_104) +
                                            owner_398->x_ec);
            y_f0 = static_cast<float>(owner_398->y_f0 + 95.0 + field_37c);
            motion_004.set_components(params_35c[0], params_35c[1]);
            params_35c[1] -= 3.0;
            if (params_35c[1] < 0.5f)
                params_35c[1] = 0.5f;
            if (time_counter_144 >= 8)
                byte_194 = 0;
            field_378 = velocity_x_f4 + field_378;
            field_37c = velocity_y_f8 + field_37c;
            if (time_counter_144 >= 26) {
                select_sequence(3);
                field_378 = 0.0f;
                field_37c = 0.0f;
                return;
            }
        }
        break;
    }
    case 19:case 20: {
        if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
            owner_398->action_id_13c < FighterStandingGuardFirst) {
            select_sequence(4);
            return;
        }
        if (owner_398->action_id_13c != FighterDashShotB && sequence_index_13e <= 20) {
            select_sequence(3);
            field_378 = 0.0f;
            if (x_ec - owner_398->x_ec > 0.0f)
                facing_104 = -1;
            if (x_ec - owner_398->x_ec < 0.0f)
                facing_104 = 1;
            return;
        }
        if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==19) {velocity_x_f4=30.0f;velocity_y_f8=5.0f;}
        if (sequence_index_13e <= 20) {
            velocity_x_f4 -= 3.0;
            if (velocity_x_f4 <= 1.0f)
                velocity_x_f4 = 1.0f;
            velocity_y_f8 -= 0.5;
            if (velocity_y_f8 < 0.5f)
                velocity_y_f8 = 0.5f;
            field_378 = facing_104 * velocity_x_f4 + field_378;
            field_37c += velocity_y_f8;
            x_ec = static_cast<float>(static_cast<double>(30 * facing_104) +
                                            owner_398->x_ec + field_378);
            y_f0 = static_cast<float>(owner_398->y_f0 + 100.0 + field_37c);
            owner_398->field_190 = field_190;
            if (sequence_index_13e == 20 && time_counter_144 % 2 == 0 && frame_index_140 >= 1) {
                field_380 = static_cast<float>(static_cast<double>(RF(90)) - 45.0);
                float packet[3] = {field_380, 0.0f, 5.0f};
                spawn_unparented(
                    AliceObjectMelee,
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-field_380) *
                                           100.0 * static_cast<double>(facing_104) +
                                       x_ec),
                    static_cast<float>(
                        lookup_orientation_sine_quantized_abs(-field_380) * 100.0 + y_f0),
                    facing_104, 1, packet, 3);
            }
        }
        break;
    }
    case 21:
        if (time_counter_144 == 0) {
            float packet[3] = {0.0f, 0.0f, 22.0f};
            spawn_parented(AliceObjectMelee, x_ec, y_f0, facing_104, 1,
                                          packet, 3);
        }
        {
            if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
                owner_398->action_id_13c < FighterStandingGuardFirst) {
                select_sequence(4);
                return;
            }
            if (owner_398->action_id_13c != FighterDashShotC) {
                select_sequence(3);
                if (x_ec - owner_398->x_ec > 0.0f)
                    facing_104 = -1;
                if (x_ec - owner_398->x_ec < 0.0f)
                    facing_104 = 1;
                field_378 = 0.0f;
                return;
            }
        }
        x_ec = static_cast<float>(
            (lookup_orientation_cosine(10 * (18 - time_counter_144)) * 150.0 + 150.0) *
                static_cast<double>(facing_104) +
            owner_398->x_ec);
        y_f0 = static_cast<float>(lookup_orientation_sine(10 * (18 - time_counter_144)) * 50.0 +
                                        (owner_398->y_f0 + 50.0));
        scale_x_11c = static_cast<float>(
            lookup_orientation_sine(10 * (time_counter_144 - 18)) * static_cast<double>(0.15f) + 1.0);
        scale_y_120 = scale_x_11c;
        if (10 * time_counter_144 >= 180)
            byte_358 = 1;
        if (10 * time_counter_144 == 170) {
            byte_194 = 1;
            field_190 = 0;
        }
        if (10 * time_counter_144 == 190)
            byte_194 = 0;
        if (field_190 != 0)
            owner_398->field_190 = field_190;
        if (10 * time_counter_144 >= 350)
            RETIRE();
        break;
    case 22:
        if (related_39c) {
            byte_358 = related_39c->byte_358;
            short phase = related_39c->sequence_index_13e;
            if (phase != 21 && phase != 23)
                RETIRE();
            x_ec = related_39c->x_ec;
            y_f0 = related_39c->y_f0;
            scale_x_11c = static_cast<float>(related_39c->scale_x_11c * 2.0);
            scale_y_120 = scale_x_11c;
            if (color_a_113 <= 225)
                color_a_113 += 30;
            else
                color_a_113 = 255;
        } else {
            if (color_a_113 < 30)
                RETIRE();
            scale_x_11c += static_cast<double>(0.1f);
            color_a_113 -= 30;
            color_r_112 -= 30;
            color_g_111 -= 30;
        }
        rotation_12c += 25.0;
        break;
    case 23:
        if (time_counter_144 == 0) {
            float packet[3] = {0.0f, 0.0f, 22.0f};
            spawn_parented(AliceObjectMelee, x_ec, y_f0, facing_104, 1,
                                          packet, 3);
        }
        {
            if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
                owner_398->action_id_13c < FighterStandingGuardFirst) {
                select_sequence(4);
                return;
            }
            if (owner_398->action_id_13c != FighterDashShotC) {
                select_sequence(3);
                if (x_ec - owner_398->x_ec > 0.0f)
                    facing_104 = -1;
                if (x_ec - owner_398->x_ec < 0.0f)
                    facing_104 = 1;
                field_378 = 0.0f;
                return;
            }
        }
        x_ec = static_cast<float>(
            (lookup_orientation_cosine(10 * (time_counter_144 + 18)) * 150.0 + 150.0) *
                static_cast<double>(facing_104) +
            owner_398->x_ec);
        y_f0 = static_cast<float>(lookup_orientation_sine(10 * (time_counter_144 + 18)) * 50.0 +
                                        (owner_398->y_f0 + 50.0));
        scale_x_11c = static_cast<float>(
            lookup_orientation_sine(10 * (-18 - time_counter_144)) * static_cast<double>(0.15f) + 1.0);
        scale_y_120 = scale_x_11c;
        if (10 * time_counter_144 >= 180)
            byte_358 = -1;
        if (10 * time_counter_144 == 170) {
            byte_194 = 1;
            field_190 = 0;
        }
        if (10 * time_counter_144 == 190)
            byte_194 = 0;
        if (field_190 != 0)
            owner_398->field_190 = field_190;
        if (10 * time_counter_144 >= 350)
            RETIRE();
        break;
    case 24:case 25: {
        if (owner_398->action_id_13c > FighterLastBeforeHitReaction && owner_398->action_id_13c < FighterStandingGuardFirst &&
            sequence_index_13e <= 24) {
            select_sequence(4);
            field_378 = 0.0f;
            return;
        }
        if ((owner_398->action_id_13c != FighterAirAttack8A || owner_398->sequence_index_13e == 4) &&
            sequence_index_13e <= 24) {
            select_sequence(3);
            field_378 = 0.0f;
            field_37c = 0.0f;
            return;
        }
        if (sequence_index_13e == 24) {
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0) {
                byte_194 = 0;
                field_190 = 0;
            }
            x_ec = static_cast<float>((field_378 + 25.0) * static_cast<double>(facing_104) +
                                            owner_398->x_ec);
            y_f0 = static_cast<float>(owner_398->y_f0 + 95.0 + field_37c);
            motion_004.set_components(params_35c[0], params_35c[1]);
            field_378 = velocity_x_f4 + field_378;
            field_37c = velocity_y_f8 + field_37c;
        }
        if (sequence_index_13e == 25) {
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0) {
                float packet[3] = {-45.0f, 2.0f, 13.0f};
                spawn_unparented(AliceObjectMelee, x_ec, y_f0, facing_104, 1,
                                                packet, 3);
                params_35c[0] = -45.0f;
                params_35c[1] = 30.0f;
            }
            x_ec = static_cast<float>((field_378 + 30.0) * static_cast<double>(facing_104) +
                                            owner_398->x_ec);
            y_f0 = static_cast<float>(owner_398->y_f0 + 120.0 + field_37c);
            motion_004.set_components(params_35c[0], params_35c[1]);
            params_35c[1] -= 3.0;
            if (params_35c[1] < 0.5f)
                params_35c[1] = 0.5f;
            if (time_counter_144 >= 8)
                byte_194 = 0;
            field_378 = velocity_x_f4 + field_378;
            field_37c = velocity_y_f8 + field_37c;
            if (time_counter_144 >= 18) {
                select_sequence(3);
                field_378 = 0.0f;
                field_37c = 0.0f;
                return;
            }
        }
        break;
    }
    }
    if (advance_frame())
        RETIRE();
    if (sequence_index_13e == 2 && frame_index_140 >= 1 && frame_timer_142 == 0) {
        owner_398->dispatch_indexed_event_member(SystemSoundSwingLight);
        byte_194 = 1;
        field_190 = 0;
    }
    if (sequence_index_13e == 20 && frame_index_140 >= 1 && frame_timer_142 == 0) {
        owner_398->dispatch_indexed_event_member(SystemSoundSwingLight);
        byte_194 = 1;
        field_190 = 0;
    }
    if(time_counter_144==0) {
        if(frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==21) select_sequence(3);
        if(time_counter_144==0) {
            if (frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) {
                if (x_ec - owner_398->x_ec > 0.0f)
                    facing_104 = -1;
                if (x_ec - owner_398->x_ec < 0.0f)
                    facing_104 = 1;
                field_378 = 0.0f;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
                sequence_index_13e == 12) {
                owner_398->dispatch_indexed_event_member(SystemSoundSwingLight);
                float packet[3] = {params_35c[0], 3.0f, 13.0f};
                spawn_unparented(AliceObjectMelee, x_ec, y_f0, facing_104, 1,
                                                packet, 3);
            }
        }
    }return;
}

}
case AliceObjectArtfulSacrifice: {

    if(field_190==th123::CollisionClashOverpowered) RETIRE();
    if (sequence_index_13e == 0) {
        if (owner_398->word_4a8 == 0)
            word_360 = 0;
        rotation_12c += 30.0;
        if (static_cast<double>(y_f0) + velocity_y_f8 <= stage_surface_height()) {
            field_114 = 1;
            publish_battle_layout_scalar(10.0f);
            next_sequence_block();
            float packet[3] = {0.0f, 0.0f, 2.0f};
            y_f0 = stage_surface_height();
            spawn_unparented(AliceObjectArtfulSacrifice, x_ec, y_f0, facing_104, 1,
                                            packet, 3);
            owner_398->dispatch_character_wave_handle(21);
            velocity_y_f8 = static_cast<float>(-velocity_y_f8 * 0.5);
            velocity_x_f4 *= static_cast<double>(0.2f);
            return;
        }
        velocity_y_f8 -= 1.0;
        x_ec = static_cast<float>(static_cast<double>(facing_104) * velocity_x_f4 + x_ec);
        y_f0 += velocity_y_f8;
    }
    if (sequence_index_13e == 1) {
        rotation_12c += 15.0;
        if (color_a_113 <= 10)
            RETIRE();
        color_a_113 -= 10;
        velocity_y_f8 -= 0.5;
        x_ec = static_cast<float>(static_cast<double>(facing_104) * velocity_x_f4 + x_ec);
        y_f0 += velocity_y_f8;
    }
    if (sequence_index_13e == 2) {
        advance_six(0);
        scale_x_11c -= static_cast<double>(0.005f);
        scale_y_120 = scale_x_11c;
        if (color_a_113 <= 5)
            RETIRE();
        color_a_113 -= 5;
        color_g_111 -= 5;
        color_b_110 -= 5;
    }
    if (sequence_index_13e == 3) {
        scale_x_11c += static_cast<double>(0.2f);
        scale_y_120 = scale_x_11c;
        if (time_counter_144 > 0) {
            if (color_b_110 <= 25) {
                color_g_111 -= 25;
                color_b_110 -= 25;
            } else {
                if (color_a_113 <= 25)
                    RETIRE();
                color_g_111 = 0;
                color_b_110 = 0;
                color_a_113 -= 25;
            }
        }
    }
    if (sequence_index_13e == 4) {
        scale_x_11c += static_cast<double>(0.01f);
        scale_y_120 = scale_x_11c;
        if (time_counter_144 >= 0) {
            if (color_b_110 >= 25) {
                color_g_111 -= 25;
                color_b_110 -= 25;
            } else {
                color_g_111 = 0;
                color_b_110 = 0;
            }
            if (color_a_113 < 25)
                RETIRE();
            color_a_113 -= 25;
        }
    }
    if (sequence_index_13e == 5) {
        scale_x_11c += static_cast<double>(0.01f);
        scale_y_120 = scale_x_11c;
        motion_004.set_components(params_35c[0], params_35c[1]);
        params_35c[1] -= 1.5;
        if (params_35c[1] < 0.5f)
            params_35c[1] = 0.5f;
        x_ec = static_cast<float>(static_cast<double>(facing_104) * velocity_x_f4 + x_ec);
        y_f0 = static_cast<float>(velocity_y_f8 * static_cast<double>(0.2f) + y_f0);
        if (color_a_113 >= 5)
            color_a_113 -= 5;
        else
            RETIRE();
    }
    FINISH();
}
case AliceObjectLittleLegion: {

    if(sequence_index_13e<=1) {
        field_378 = facing_104 * field_380 + field_378;
        field_380 -= 1.5;
        if (field_380 < 1.0f)
            field_380 = 1.0f;
        word_374 += 3;
        word_372 += 4 * facing_104;
        if (word_374 >= 90)
            word_374 = 90;
        if (sequence_index_13e == 1)
            field_384 += 3.0;
        double orbitX = lookup_orientation_cosine_quantized_abs(
            static_cast<float>(params_35c[3] + static_cast<double>(word_372)));
        double elevationX = lookup_orientation_sine_quantized_abs(static_cast<float>(word_374));
        x_ec = static_cast<float>(elevationX * field_384 * orbitX + field_378);
        double orbitY = lookup_orientation_sine_quantized_abs(
            static_cast<float>(params_35c[3] + static_cast<double>(word_372)));
        y_f0 = static_cast<float>(
            lookup_orientation_sine_quantized_abs(static_cast<float>(word_374)) * field_384 *
                orbitY +
            field_37c);
    }
    if (sequence_index_13e == 0) {
        if (field_380 == 1.0f) {
            owner_398->dispatch_character_wave_handle(39);
            next_sequence_block();
            byte_358 = 1;
            byte_194 = 1;
            return;
        }
    }
    if(sequence_index_13e==1) {
        if (time_counter_144 == 0) {
            float packet[4] = {0.0f, 0.0f, 5.0f, 0.0f};
            spawn_parented(AliceObjectLittleLegion, x_ec, y_f0, facing_104, 1,
                                          packet, 4);
        }
        advance_six(0);
        if (field_190 != 0 && ++word_370 >= 30) {
            word_370 = 0;
            field_190 = 0;
            byte_194 = 1;
        }
        if (time_counter_144 >= 120) {
            byte_194 = 0;
            next_sequence_block();
            byte_358 = -1;
            field_378 = 0.0f;
            if (x_ec - owner_398->x_ec > 0.0f)
                facing_104 = -1;
            if (x_ec - owner_398->x_ec < 0.0f)
                facing_104 = 1;
            return;
        }
    }
    if (sequence_index_13e == 2) {
        if (update_owner_tracking_and_proximity())
            return;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
    }
    if (sequence_index_13e == 3) {
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 += velocity_y_f8;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if(sequence_index_13e==4 && update_from_owner_and_target(3)) return;
    if (sequence_index_13e == 5) {
        if (!related_39c)
            RETIRE();
        if (related_39c->sequence_index_13e == 1) {
            if (color_a_113 <= 225)
                color_a_113 += 30;
            else
                color_a_113 = 255;
            x_ec = related_39c->x_ec;
            y_f0 = related_39c->y_f0;
        } else {
            if (color_a_113 < 30)
                RETIRE();
            scale_x_11c += static_cast<double>(0.15f);
            scale_y_120 = scale_x_11c;
            color_a_113 -= 30;
        }
        rotation_12c += 25.0;
    }
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) {
        TURN_TO_OWNER();
    }
    return;
}
case AliceObjectShanghaiDoll: {
 {
    AliceUpdateFighterView *owner = owner_398;
    if (owner->action_id_13c > FighterLastBeforeHitReaction && owner->action_id_13c < FighterStandingGuardFirst && sequence_index_13e <= 3) {
        select_sequence(4);
        velocity_x_f4 = 0.0f;
        velocity_y_f8 = 0.0f;
        return;
    }
    if(sequence_index_13e==0) {
        field_378 = static_cast<float>(
            (static_cast<double>(50 * owner->facing_104) + owner->x_ec - x_ec) *
            (static_cast<double>(50 * owner->facing_104) + owner->x_ec - x_ec));
        field_37c = static_cast<float>((owner->y_f0 + 115.0 - y_f0) *
                                          (owner->y_f0 + 115.0 - y_f0));
        field_380 = sqrt_float_value(field_37c + field_378);
        params_35c[0] =
            -atan2_degrees(static_cast<float>(owner->y_f0 + 115.0 - y_f0),
                           static_cast<float>(static_cast<double>(50 * owner->facing_104) +
                                              owner->x_ec - x_ec));
        params_35c[1] = static_cast<float>(field_380 * static_cast<double>(0.2f));
        if (params_35c[1] > 50.0f)
            params_35c[1] = 50.0f;
        motion_004.set_components(params_35c[0], params_35c[1]);
        if (velocity_x_f4 < 0.0f)
            facing_104 = -1;
        else
            facing_104 = 1;
        if (time_counter_144 >= 16) {
            next_sequence_block();
            facing_104 = owner_398->facing_104;
            x_ec =
                static_cast<float>(static_cast<double>(50 * facing_104) + owner_398->x_ec);
            y_f0 = static_cast<float>(owner_398->y_f0 + 115.0);
            return;
        }
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
    }
    if (sequence_index_13e == 1) {
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0) {
            float packet[3] = {0.0f, 0.0f, 5.0f};
            spawn_parented(
                AliceObjectShanghaiDoll, static_cast<float>(static_cast<double>(60 * facing_104) + x_ec),
                static_cast<float>(y_f0 + 5.0), facing_104, 1,
                packet, 3);
            owner_398->dispatch_character_wave_handle(23);
        }
        x_ec =
            static_cast<float>(static_cast<double>(50 * facing_104) + owner_398->x_ec);
        y_f0 = static_cast<float>(owner_398->y_f0 + 115.0);
    }
    if (sequence_index_13e == 1) {
        if ((owner_398->action_id_13c != 602 && owner_398->action_id_13c != 652) ||
                ((owner_398->action_id_13c == 602 || owner_398->action_id_13c == 652) && owner_398->sequence_index_13e >= 3)) {
            field_378 = 0.0f;
            field_37c = 0.0f;
            field_380 = 0.0f;
            next_sequence_block();
            return;
        }
    }
    if (sequence_index_13e == 3) {
        if (update_owner_tracking_and_proximity())
            return;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
    }
    if (sequence_index_13e == 4) {
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 += velocity_y_f8;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if(sequence_index_13e==5) {
        if (word_36c == 0) {
            if (time_counter_144 < 60) {
                if (related_39c) {
                    x_ec = static_cast<float>(static_cast<double>(60 * facing_104) +
                                                    related_39c->x_ec);
                    y_f0 = static_cast<float>(related_39c->y_f0 + 5.0);
                }
                scale_x_11c = static_cast<float>(
                    static_cast<double>(time_counter_144 & 2) * static_cast<double>(0.2f) + 1.0);
                scale_y_120 = scale_x_11c;
            } else
                word_36c = 1;
            if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
                owner_398->action_id_13c < FighterStandingGuardFirst)
                RETIRE();
            if ((owner_398->action_id_13c != 602 && owner_398->action_id_13c != 652) ||
                ((owner_398->action_id_13c == 602 || owner_398->action_id_13c == 652) && owner_398->sequence_index_13e == 3))
                word_36c = 1;
        }
        if(word_36c==1) {scale_x_11c*=static_cast<double>(0.85f);scale_y_120=scale_x_11c;if(scale_x_11c<0.02f) RETIRE();}
    }
    if(sequence_index_13e==6) {
        if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
            owner_398->action_id_13c < FighterStandingGuardFirst) {
            if (word_36c <= 1)
                RETIRE();
        } else if (word_36c <= 1) {
            if ((owner_398->action_id_13c != 602 && owner_398->action_id_13c != 652) ||
                ((owner_398->action_id_13c == 602 || owner_398->action_id_13c == 652) && owner_398->sequence_index_13e == 3))
                word_36c = 2;
        }
        if (word_36c == 0) {
            if (related_39c) {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
            }
            scale_y_120 += static_cast<double>(0.15f);
            if (scale_y_120 > 1.0f) {
                scale_y_120 = 1.0f;
                word_36c = 1;
                byte_194 = 20;
                return;
            }
        }
        if (word_36c == 1) {
            if (time_counter_144 % 2 == 0) {
                float packet[3] = {0.0f, 0.0f, 7.0f};
                spawn_parented(
                    AliceObjectShanghaiDoll, static_cast<float>(static_cast<double>(RF(960)) * facing_104 + x_ec),
                    y_f0, facing_104, 1, packet, 3);
            }
            if (related_39c) {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
                if (related_39c->word_36c == 1)
                    word_36c = 2;
            }
            advance_six(0);
            if (field_190 != 0 && ++word_36e >= 3) {
                word_36e = 0;
                field_190 = 0;
            }
        }
        if(word_36c==2) {byte_194=0;scale_y_120*=static_cast<double>(0.85f);if(scale_y_120<=0.01f) RETIRE();}
    }
    if (sequence_index_13e == 7) {
        scale_x_11c += static_cast<double>(0.05f);
        scale_y_120 = scale_x_11c;
        rotation_12c += 30.0;
        if (related_39c)
            y_f0 = related_39c->y_f0;
        if (owner_398->action_id_13c > FighterLastBeforeHitReaction && owner_398->action_id_13c < FighterStandingGuardFirst)
            RETIRE();
        if (color_a_113 < 10)
            RETIRE();
        color_a_113 -= 10;
        color_g_111 -= 10;
        color_b_110 -= 10;
        x_ec = static_cast<float>(static_cast<double>(25 * facing_104) + x_ec);
        if (x_ec > 1380.0f || x_ec < -100.0f)
            RETIRE();
    }
    FINISH();
}

}
case AliceObjectReturnInanimateness: {

    if(field_190==th123::CollisionClashOverpowered) RETIRE();
    if (sequence_index_13e == 0) {
        rotation_12c += 30.0;
        if (static_cast<double>(y_f0) + velocity_y_f8 <= stage_surface_height()) {
            field_114 = 1;
            publish_battle_layout_scalar(10.0f);
            next_sequence_block();
            float packet[3] = {0.0f, 0.0f, 2.0f};
            y_f0 = stage_surface_height();
            spawn_unparented(AliceObjectReturnInanimateness, x_ec, y_f0, facing_104, 1,
                                            packet, 3);
            owner_398->dispatch_character_wave_handle(25);
            velocity_y_f8 = 17.5f;
            velocity_x_f4 *= static_cast<double>(0.2f);
            return;
        }
        velocity_y_f8 -= 2.0;
        x_ec = static_cast<float>(static_cast<double>(facing_104) * velocity_x_f4 + x_ec);
        y_f0 += velocity_y_f8;
    }
    if (sequence_index_13e == 1) {
        rotation_12c += 15.0;
        if (color_a_113 <= 10)
            RETIRE();
        color_a_113 -= 10;
        velocity_y_f8 -= 0.5;
        x_ec = static_cast<float>(static_cast<double>(facing_104) * velocity_x_f4 + x_ec);
        y_f0 += velocity_y_f8;
    }
    if(sequence_index_13e==2) {advance_six(0);scale_x_11c-=static_cast<double>(0.005f);scale_y_120=scale_x_11c;}
    if (sequence_index_13e == 3) {
        scale_x_11c += static_cast<double>(0.3f);
        scale_y_120 = scale_x_11c;
        if (time_counter_144 > 0) {
            if (color_b_110 <= 25) {
                color_g_111 -= 25;
                color_b_110 -= 25;
            } else {
                if (color_a_113 <= 25)
                    RETIRE();
                color_g_111 = 0;
                color_b_110 = 0;
                color_a_113 -= 25;
            }
        }
    }
    if (sequence_index_13e == 4) {
        scale_x_11c += static_cast<double>(0.05f);
        scale_y_120 = scale_x_11c;
        if (time_counter_144 >= 0) {
            if (color_b_110 >= 25) {
                color_g_111 -= 25;
                color_b_110 -= 25;
            } else {
                color_g_111 = 0;
                color_b_110 = 0;
            }
            if (color_a_113 < 25)
                RETIRE();
            color_a_113 -= 25;
        }
    }
    if (sequence_index_13e == 5) {
        scale_x_11c += static_cast<double>(0.01f);
        scale_y_120 = scale_x_11c;
        motion_004.set_components(params_35c[0], params_35c[1]);
        params_35c[1] -= 1.5;
        if (params_35c[1] < 0.5f) {
            params_35c[1] = 0.5f;
            if (color_a_113 < 5)
                RETIRE();
            color_a_113 -= 5;
        }
        x_ec = static_cast<float>(static_cast<double>(facing_104) * velocity_x_f4 + x_ec);
        y_f0 = static_cast<float>(velocity_y_f8 * static_cast<double>(0.2f) + y_f0);
    }
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3)
        --lifetime_34c;
    return;
}
case AliceObjectDollsWar: {

    if(sequence_index_13e<=1) {
        if(params_35c[3]<=359.0f) {
            field_380 -= 2.0;
            if (field_380 < 2.0f)
                field_380 = 2.0f;
            word_374 += 3;
            word_372 += 4 * facing_104;
            if (word_374 >= 90)
                word_374 = 90;
            double orbitX = lookup_orientation_cosine_quantized_abs(
                static_cast<float>(params_35c[3] + static_cast<double>(word_372)));
            double elevationX =
                lookup_orientation_sine_quantized_abs(static_cast<float>(word_374));
            x_ec = static_cast<float>(elevationX * 150.0 * orbitX + field_378);
            y_f0 = static_cast<float>(
                lookup_orientation_sine_quantized_abs(
                    static_cast<float>(params_35c[3] + static_cast<double>(word_372))) *
                    (lookup_orientation_sine_quantized_abs(static_cast<float>(word_374)) *
                     150.0) +
                field_37c);
        }
        else {
            field_380 -= 2.0;
            if (field_380 < 2.0f)
                field_380 = 2.0f;
            word_374 += 3;
            word_372 += -4 * facing_104;
            if (word_374 >= 90)
                word_374 = 90;
            double orbitX = lookup_orientation_cosine_quantized_abs(
                static_cast<float>(params_35c[3] + static_cast<double>(word_372)));
            double elevationX =
                lookup_orientation_sine_quantized_abs(static_cast<float>(word_374));
            x_ec = static_cast<float>(elevationX * 250.0 * orbitX + field_378);
            y_f0 = static_cast<float>(
                lookup_orientation_sine_quantized_abs(
                    static_cast<float>(params_35c[3] + static_cast<double>(word_372))) *
                    (lookup_orientation_sine_quantized_abs(static_cast<float>(word_374)) *
                     250.0) +
                field_37c);
        }
    }
    if (sequence_index_13e == 0) {
        byte_194 = 0;
        if (field_380 <= 2.0f) {
            next_sequence_block();
            byte_358 = 1;
            byte_194 = 1;
            return;
        }
    }
    if(sequence_index_13e==1) {
        if (time_counter_144 == 0) {
            float packet[4] = {0.0f, 0.0f, params_35c[3] < 360.0f ? 5.0f : 6.0f, 0.0f};
            spawn_parented(AliceObjectDollsWar, x_ec, y_f0, facing_104, 1,
                                          packet, 4);
        }
        advance_six(0);
        if (field_190 != 0 && ++word_370 >= 30) {
            word_370 = 0;
            field_190 = 0;
            byte_194 = 1;
        }
        if (time_counter_144 >= 120) {
            byte_194 = 0;
            next_sequence_block();
            byte_358 = -1;
            field_378 = 0.0f;
            if (x_ec - owner_398->x_ec > 0.0f)
                facing_104 = -1;
            if (x_ec - owner_398->x_ec < 0.0f)
                facing_104 = 1;
            return;
        }
    }
    if (sequence_index_13e == 2) {
        if (update_owner_tracking_and_proximity())
            return;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
    }
    if (sequence_index_13e == 3) {
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 += velocity_y_f8;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if(sequence_index_13e==4 && update_from_owner_and_target(3)) return;
    if (sequence_index_13e == 5 || sequence_index_13e == 6) {
        if (!related_39c)
            RETIRE();
        if (related_39c->sequence_index_13e == 1) {
            if (color_a_113 <= 225)
                color_a_113 += 30;
            else
                color_a_113 = 255;
            x_ec = related_39c->x_ec;
            y_f0 = related_39c->y_f0;
        } else {
            if (color_a_113 < 30)
                RETIRE();
            scale_x_11c += static_cast<double>(0.15f);
            scale_y_120 = scale_x_11c;
            color_a_113 -= 30;
        }
        rotation_12c += 25.0;
    }
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) {
        TURN_TO_OWNER();
    }
    return;
}
case AliceObjectHouraiDoll: {
 {
     if (owner_398->action_id_13c > FighterLastBeforeHitReaction && owner_398->action_id_13c < FighterStandingGuardFirst &&
         sequence_index_13e <= 3) {
         select_sequence(4);
         velocity_x_f4 = 0.0f;
         velocity_y_f8 = 0.0f;
         return;
     }
    if(sequence_index_13e==0) {
        float desiredX = static_cast<float>(
            lookup_orientation_cosine_quantized_abs(
                static_cast<float>(static_cast<double>(4 * owner_398->doll_orbit_phase_898) +
                                   params_35c[3] * 60.0)) *
                (field_388 * 0.25 + 20.0) +
            (static_cast<double>(75 * owner_398->facing_104) + owner_398->x_ec));
        float desiredY =
            static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(
                                   static_cast<double>(4 * owner_398->doll_orbit_phase_898) +
                                   params_35c[3] * 60.0)) *
                                   (field_388 + 80.0) +
                               (owner_398->y_f0 + 100.0));
        double dx = static_cast<double>(desiredX) - x_ec;
        field_378 = static_cast<float>(dx * dx);
        double dy = static_cast<double>(desiredY) - y_f0;
        field_37c = static_cast<float>(dy * dy);
        field_380 = sqrt_float_value(field_37c + field_378);
        params_35c[0] = -atan2_degrees(static_cast<float>(desiredY - y_f0),
                                         static_cast<float>(desiredX - x_ec));
        params_35c[1] = static_cast<float>(field_380 * static_cast<double>(0.2f));
        if (params_35c[1] > 50.0f)
            params_35c[1] = 50.0f;
        motion_004.set_components(params_35c[0], params_35c[1]);
        if (velocity_x_f4 < 0.0f)
            facing_104 = -1;
        else
            facing_104 = 1;
        if (time_counter_144 >= 16) {
            next_sequence_block();
            facing_104 = owner_398->facing_104;
            x_ec = static_cast<float>(desiredX);
            y_f0 = static_cast<float>(desiredY);
            return;
        }
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
    }
    if(sequence_index_13e==1) {
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0) {
            float packet[3] = {0.0f, 0.0f, 5.0f};
            spawn_parented(
                AliceObjectHouraiDoll, static_cast<float>(static_cast<double>(60 * facing_104) + x_ec),
                static_cast<float>(y_f0 + 5.0), facing_104, 1,
                packet, 3);
            owner_398->dispatch_character_wave_handle(27);
        }
        float desiredX = static_cast<float>(
            lookup_orientation_cosine_quantized_abs(
                static_cast<float>(static_cast<double>(4 * owner_398->doll_orbit_phase_898) +
                                   params_35c[3] * 60.0)) *
                (field_388 * 0.25 + 20.0) +
            (static_cast<double>(75 * owner_398->facing_104) + owner_398->x_ec));
        float desiredY =
            static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(
                                   static_cast<double>(4 * owner_398->doll_orbit_phase_898) +
                                   params_35c[3] * 60.0)) *
                                   (field_388 + 80.0) +
                               (owner_398->y_f0 + 100.0));
        field_388 += 2.0;
        x_ec = static_cast<float>(desiredX);
        y_f0 = desiredY;
    }
    if (sequence_index_13e == 1) {
        if (owner_398->action_id_13c != AliceSpellHouraiDoll || owner_398->sequence_index_13e >= 3) {
            field_378 = 0.0f;
            field_37c = 0.0f;
            field_380 = 0.0f;
            next_sequence_block();
            return;
        }
    }
    if (sequence_index_13e == 3) {
        if (update_owner_tracking_and_proximity())
            return;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
    }
    if (sequence_index_13e == 4) {
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 += velocity_y_f8;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if(sequence_index_13e==5) {
        if (word_36c == 0) {
            if (time_counter_144 < 90) {
                if (related_39c) {
                    x_ec = static_cast<float>(static_cast<double>(60 * facing_104) +
                                                    related_39c->x_ec);
                    y_f0 = static_cast<float>(related_39c->y_f0 + 5.0);
                }
                scale_x_11c = static_cast<float>(
                    static_cast<double>(time_counter_144 & 2) * static_cast<double>(0.2f) + 1.0);
                scale_y_120 = scale_x_11c;
            } else
                word_36c = 1;
            if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
                owner_398->action_id_13c < FighterStandingGuardFirst)
                RETIRE();
            if (owner_398->action_id_13c != AliceSpellHouraiDoll || sequence_index_13e == 3)
                word_36c = 1;
        }
        if(word_36c==1) {scale_x_11c*=static_cast<double>(0.85f);scale_y_120=scale_x_11c;if(scale_x_11c<0.02f) RETIRE();}
    }
    if(sequence_index_13e==6) {
        if (owner_398->action_id_13c <= FighterLastBeforeHitReaction ||
            owner_398->action_id_13c >= FighterStandingGuardFirst) {
            if (word_36c <= 1 && owner_398->action_id_13c != AliceSpellHouraiDoll)
                word_36c = 2;
        } else if (word_36c <= 1)
            RETIRE();
        if (word_36c == 0) {
            if (related_39c) {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
            }
            scale_y_120 += static_cast<double>(0.1f);
            if (scale_y_120 > 0.5f) {
                scale_y_120 = 0.5f;
                word_36c = 1;
                byte_194 = 10;
                return;
            }
        }
        if (word_36c == 1) {
            if (related_39c) {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
                if (related_39c->word_36c == 1)
                    word_36c = 2;
            }
            advance_six(0);
            if (field_190 != 0 && ++word_36e >= 3) {
                word_36e = 0;
                field_190 = 0;
            }
        }
        if(word_36c==2) {byte_194=0;scale_y_120*=static_cast<double>(0.85f);if(scale_y_120<=0.01f) RETIRE();}
    }FINISH();
}

}
case AliceObjectSeekerDolls: {
 {
     if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
         owner_398->action_id_13c < FighterStandingGuardFirst && sequence_index_13e <= 5)
         select_sequence(6);
     if (sequence_index_13e == 0) {
         motion_004.set_components(params_35c[0], params_35c[1]);
         params_35c[1] -= 1.0;
         if (params_35c[1] <= 0.0f) {
             params_35c[1] = 0.0f;
             facing_104 = -facing_104;
             next_sequence_block();
             return;
         }
         MOVE();
     }
    if(sequence_index_13e==1 && time_counter_144>=10) {next_sequence_block();return;}
    if (sequence_index_13e == 3) {
        if (time_counter_144 == 0) {
            owner_398->dispatch_character_wave_handle(29);
            float packet[4] = {
                static_cast<float>(
                    static_cast<double>(-8 * (static_cast<int>(params_35c[3]) % 4)) + 60.0),
                0.0f, 8.0f, params_35c[3]};
            spawn_parented(
                AliceObjectSeekerDolls, static_cast<float>(static_cast<double>(20 * facing_104) + x_ec),
                static_cast<float>(y_f0 + 5.0), facing_104, 1,
                packet, 4);
        }
        if (time_counter_144 >= 120)
            next_sequence_block();
    }
    if (sequence_index_13e == 5) {
        if (update_owner_tracking_and_proximity())
            return;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
    }
    if (sequence_index_13e == 6) {
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 += velocity_y_f8;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if(sequence_index_13e==7 && update_from_owner_and_target(6)) return;
    if(sequence_index_13e==8) {
        rotation_12c = field_378 + rotation_12c;
        field_378 *= static_cast<double>(0.9f);
        if (field_190 == th123::CollisionClashOverpowered || !related_39c)
            RETIRE();
        short phase = related_39c->sequence_index_13e;
        if (phase == 6 || phase == 5)
            RETIRE();
        if (phase == 4) {
            set_sequence_frame(2);
            return;
        }
        if (frame_index_140 == 0 && time_counter_144 >= 10) {
            scale_y_120 += static_cast<double>(0.15f);
            if (scale_y_120 >= 2.0f) {
                byte_194 = 4;
                scale_y_120 = 2.0f;
                next_sequence_frame();
            }
        }
        if (frame_index_140 == 1) {
            scale_y_120 = static_cast<float>(
                static_cast<double>(time_counter_144 & 2) * static_cast<double>(0.2f) + 2.0);
            advance_six(0);
            if (field_190 != 0 && ++word_36c >= 7) {
                word_36c = 0;
                field_190 = 0;
            }
        }
        if(frame_index_140==2) {scale_y_120*=static_cast<double>(0.8f);if(frame_timer_142>=20) RETIRE();}
    }
    if (sequence_index_13e == 9) {
        if (!related_39c)
            RETIRE();
        if (word_36c == 0) {
            scale_x_11c = static_cast<float>(
                static_cast<double>(time_counter_144 % 2) * static_cast<double>(0.2f) + 1.0);
            scale_y_120 = scale_x_11c;
            if (related_39c->frame_index_140 == 2)
                word_36c = 1;
        }
        if (word_36c == 1) {
            scale_y_120 *= static_cast<double>(0.9f);
            if (frame_timer_142 >= 60)
                RETIRE();
        }
    }
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 5) {
        TURN_TO_OWNER();
    }
    return;
}

}
case AliceObjectHollandDoll: {

    if(sequence_index_13e==0 || sequence_index_13e==1) {
        if(owner_398->health_184<=0) {select_sequence(5);return;}
        if(sequence_index_13e==0) {params_35c[1]-=2.0;if(params_35c[1]<0.0f) {params_35c[1]=0.0f;next_sequence_block();return;}}
        if(sequence_index_13e==1) {
            if (time_counter_144 == 10) {
                owner_398->dispatch_character_wave_handle(30);
                AliceUpdateFighterView *target = target_170;
                field_378 = -atan2_degrees(
                    static_cast<float>(target->y_f0 + 100.0 - y_f0),
                    static_cast<float>((target->x_ec - static_cast<double>(x_ec)) *
                                       facing_104));
                field_378 = params_35c[3];
                float packet[3] = {0.0f, 0.0f, 3.0f};
                spawn_parented(
                    AliceObjectHollandDoll, static_cast<float>(static_cast<double>(40 * facing_104) + x_ec),
                    static_cast<float>(y_f0 + 5.0), facing_104, 1,
                    packet, 3);
                packet[0] = field_378;
                packet[1] = 0.0f;
                packet[2] = 2.0f;
                spawn_parented(
                    AliceObjectHollandDoll, static_cast<float>(static_cast<double>(40 * facing_104) + x_ec),
                    static_cast<float>(y_f0 + 5.0), facing_104, -1,
                    packet, 3);
            }
            if (time_counter_144 == 20) {
                owner_398->dispatch_character_wave_handle(30);
                float packet[3] = {static_cast<float>(field_378 - 90.0), 0.0f, 2.0f};
                spawn_parented(
                    AliceObjectHollandDoll, static_cast<float>(static_cast<double>(40 * facing_104) + x_ec),
                    static_cast<float>(y_f0 + 5.0), facing_104, -1,
                    packet, 3);
            }
            if (time_counter_144 == 30) {
                owner_398->dispatch_character_wave_handle(30);
                float packet[3] = {static_cast<float>(field_378 - 180.0), 0.0f, 2.0f};
                spawn_parented(
                    AliceObjectHollandDoll, static_cast<float>(static_cast<double>(40 * facing_104) + x_ec),
                    static_cast<float>(y_f0 + 5.0), facing_104, -1,
                    packet, 3);
            }
            if (time_counter_144 == 40) {
                owner_398->dispatch_character_wave_handle(30);
                float packet[3] = {static_cast<float>(field_378 - 270.0), 0.0f, 2.0f};
                spawn_parented(
                    AliceObjectHollandDoll, static_cast<float>(static_cast<double>(40 * facing_104) + x_ec),
                    static_cast<float>(y_f0 + 5.0), facing_104, -1,
                    packet, 3);
            }
            if (time_counter_144 <= 300) {
                accumulate(field_37c, field_380);
                field_380 += static_cast<double>(0.01f);
            }
            if (time_counter_144 >= 300 || word_36c >= 95) {
                select_sequence(8);
                field_378 = 0.0f;
                return;
            }
        }motion_004.set_components(params_35c[0],params_35c[1]);MOVE();
    }
    if(sequence_index_13e==2) {
        if(!related_39c) RETIRE();
        rotation_12c = params_35c[0] + related_39c->field_37c;
        if (word_36c == 0) {
            x_ec =
                static_cast<float>(static_cast<double>(40 * facing_104) + related_39c->x_ec);
            y_f0 = static_cast<float>(related_39c->y_f0 + 5.0);
            if (related_39c->sequence_index_13e != 1)
                word_36c = 2;
            if (word_36c == 0) {
                scale_y_120 += static_cast<double>(0.05f);
                if (scale_y_120 >= 1.0f) {
                    scale_y_120 = 1.0f;
                    byte_194 = 1;
                    word_36c = 1;
                }
                if (!related_39c || related_39c->sequence_index_13e != 1)
                    word_36c = 2;
            }
        }
        if (word_36c == 1) {
            if (field_190 == 6 && related_39c)
                ++related_39c->word_36c;
            advance_six(0);
            if (field_190 != 0 && ++word_36e >= 5) {
                field_190 = 0;
                byte_194 = 1;
                word_36e = 0;
                if (related_39c)
                    related_39c->word_36c += 5;
            }
            if (!related_39c || related_39c->sequence_index_13e != 1)
                word_36c = 2;
        }
        if (word_36c == 2) {
            byte_194 = 0;
            scale_y_120 *= static_cast<double>(0.85f);
            if (color_a_113 < 8)
                RETIRE();
            color_a_113 -= 8;
            color_b_110 -= 8;
            color_g_111 -= 8;
        }
    }
    if(sequence_index_13e==3) {
        if(word_36c==0) {
            scale_x_11c=static_cast<float>((1.0-field_378)*0.75+0.25);scale_y_120=scale_x_11c;field_378*=static_cast<double>(0.95f);
            if (field_378 <= 0.75f) {
                if (field_190 == 0)
                    byte_194 = 1;
                if (field_190 == 6 && related_39c)
                    ++related_39c->word_36c;
                advance_six(0);
                advance_phase(0);
                if (field_190 != 0 && ++word_36e >= 5) {
                    field_190 = 0;
                    byte_194 = 1;
                    word_36e = 0;
                    if (related_39c)
                        related_39c->word_36c += 5;
                }
            }
            if (time_counter_144 % 15 == 0) {
                float packet[3] = {0.0f, 0.0f, 4.0f};
                spawn_parented(AliceObjectHollandDoll, x_ec, y_f0, facing_104, 1,
                                              packet, 3);
            }
            if (!related_39c)
                word_36c = 1;
            else {
                x_ec = static_cast<float>(static_cast<double>(40 * facing_104) +
                                                related_39c->x_ec);
                y_f0 = static_cast<float>(related_39c->y_f0 + 5.0);
                scale_x_11c = static_cast<float>(
                    static_cast<double>(time_counter_144 % 2) * static_cast<double>(0.1f) + 1.0);
                scale_y_120 = scale_x_11c;
                short phase = related_39c->sequence_index_13e;
                if (phase == 5 || phase == 6 || phase == 8)
                    word_36c = 1;
            }
        }
        if (word_36c == 1) {
            scale_x_11c *= static_cast<double>(0.97f);
            scale_y_120 = scale_x_11c;
            if (color_a_113 < 8)
                RETIRE();
            color_a_113 -= 8;
            color_b_110 -= 8;
            color_g_111 -= 8;
        }
    }
    if (sequence_index_13e == 4) {
        if (!related_39c)
            RETIRE();
        x_ec = related_39c->x_ec;
        y_f0 = related_39c->y_f0;
        scale_x_11c += static_cast<double>(0.2f);
        scale_y_120 = scale_x_11c;
        if (color_a_113 < 8)
            RETIRE();
        color_a_113 -= 8;
    }
    if (sequence_index_13e == 5) {
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 += velocity_y_f8;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if (sequence_index_13e == 6) {
        if (update_owner_tracking_and_proximity())
            return;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
    }
    if(sequence_index_13e==7 && update_from_owner_and_target(5)) return;
    if (sequence_index_13e == 8) {
        if (owner_398->health_184 <= 0) {
            select_sequence(5);
            return;
        }
        if (time_counter_144 >= 30) {
            select_sequence(6);
            return;
        }
    }
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 5) {
        TURN_TO_OWNER();
    }
    return;
}
case AliceObjectFutureBunraku: {
    if (sequence_index_13e != 15 && sequence_index_13e <= 19) {
        if (owner_398->action_id_13c >= FighterHitReactionFirst &&
            owner_398->action_id_13c <= FighterHitReactionLast) {
            select_sequence(15);
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 0.0f;
            return;
        }
    }
    if (sequence_index_13e != 15 && sequence_index_13e != 16 && sequence_index_13e <= 19) {
        if (owner_398->action_id_13c != AliceSpellFutureBunraku ||
            owner_398->sequence_index_13e > 1) {
            select_sequence(15);
            velocity_x_f4 = -10.0f;
            velocity_y_f8 = 12.0f;
            field_114 = 1;
            float packet[3] = {0.0f, 0.0f, 37.0f};
            spawn_unparented(AliceObjectFutureBunraku, x_ec, y_f0, facing_104, 1, packet, 3);
            owner_398->dispatch_character_wave_handle(6);
            owner_398->publish_battle_layout_scalar(8.0f);
            return;
        }
    }
    switch (sequence_index_13e) {
    case 0:
    case 1: {
        word_372 = 0;
        if (owner_398->input_horizontal_754 > 0 && facing_104 == -1) {
            facing_104 = 1;
            velocity_x_f4 = -velocity_x_f4;
        }
        if (owner_398->input_horizontal_754 < 0 && facing_104 == 1) {
            facing_104 = -1;
            velocity_x_f4 = -velocity_x_f4;
        }
        if (owner_398->input_horizontal_754 * facing_104 > 0) {
            velocity_x_f4 += 2.0;
            if (velocity_x_f4 > 10.0f)
                velocity_x_f4 = 10.0f;
        } else {
            velocity_x_f4 -= 2.0;
            if (velocity_x_f4 < 0.0f)
                velocity_x_f4 = 0.0f;
        }
        if (owner_398->input_vertical_758 < 0) {
            velocity_y_f8 += 2.0;
            if (velocity_y_f8 > 10.0f)
                velocity_y_f8 = 10.0f;
        }
        if (owner_398->input_vertical_758 > 0) {
            velocity_y_f8 -= 2.0;
            if (velocity_y_f8 < -10.0f)
                velocity_y_f8 = -10.0f;
        }
        if (owner_398->input_vertical_758 == 0) {
            if (velocity_y_f8 > 0.0f) {
                velocity_y_f8 -= 2.0;
                if (velocity_y_f8 < 0.0f)
                    velocity_y_f8 = 0.0f;
            } else {
                velocity_y_f8 += 2.0;
                if (velocity_y_f8 > 0.0f)
                    velocity_y_f8 = 0.0f;
            }
        }
        if (sequence_index_13e == 0 && velocity_x_f4 > 5.0f)
            select_sequence(1);
        if (sequence_index_13e == 1 && velocity_x_f4 < 5.0f)
            select_sequence(0);
        if (owner_398->input_a_75c > 0 && owner_398->input_a_75c < 4) {
            if (owner_398->input_horizontal_754 == 0 && owner_398->input_vertical_758 == 0) {
                word_36c = 0;
                byte_194 = 1;
                select_sequence(2);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 > 0 && owner_398->input_vertical_758 == 0) {
                word_36c = 0;
                byte_194 = 1;
                select_sequence(3);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 > 0 && owner_398->input_vertical_758 > 0) {
                word_36c = 0;
                byte_194 = 1;
                select_sequence(6);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 == 0 && owner_398->input_vertical_758 > 0) {
                word_36c = 0;
                byte_194 = 1;
                select_sequence(6);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 == 0 && owner_398->input_vertical_758 < 0) {
                word_36c = 0;
                field_388 = 0.0f;
                byte_194 = 4;
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                select_sequence(9);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 > 0 && owner_398->input_vertical_758 < 0) {
                word_36c = 0;
                field_388 = 1.0f;
                byte_194 = 4;
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                select_sequence(9);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 < 0 && owner_398->input_vertical_758 < 0) {
                facing_104 = -facing_104;
                word_36c = 0;
                field_388 = 1.0f;
                byte_194 = 4;
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                select_sequence(9);
                return;
            }
        }
        if (owner_398->input_b_760 > 0 && owner_398->input_b_760 < 4) {
            word_36c = 0;
            byte_194 = 0;
            select_sequence(11);
            return;
        }
        if (owner_398->input_c_764 > 0 && owner_398->input_c_764 < 4) {
            word_36c = 0;
            byte_194 = 0;
            select_sequence(13);
            return;
        }
        BUNRAKU_MOVE();
        break;
    }
    case 2: {
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
            sequence_index_13e == 2) {
            field_190 = 0;
            word_36e = 0;
            velocity_x_f4 = 30.0f;
            velocity_y_f8 = 2.0f;
        }
        velocity_x_f4 -= 3.0;
        if (velocity_x_f4 <= 1.0f)
            velocity_x_f4 = 1.0f;
        velocity_y_f8 -= 0.5;
        if (velocity_y_f8 < 0.5f)
            velocity_y_f8 = 0.5f;
        if (frame_index_140 >= 2) {
            if (field_190 != 0)
                word_36e = 1;
            if (time_counter_144 % 2 == 0 && frame_index_140 >= 1 && frame_index_140 <= 7) {
                field_380 = static_cast<float>(static_cast<double>(RF(90)) - 45.0);
                float packet[3] = {field_380, 0.0f, 21.0f};
                spawn_unparented(
                    AliceObjectFutureBunraku,
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-field_380) * 100.0 *
                                           static_cast<double>(facing_104) +
                                       x_ec),
                    static_cast<float>(lookup_orientation_sine_quantized_abs(-field_380) * 100.0 +
                                       y_f0),
                    facing_104, 1, packet, 3);
            }
        }
        if (owner_398->input_a_75c > 0 && owner_398->input_a_75c < 4 && word_36e == 1) {
            if (owner_398->input_horizontal_754 * facing_104 > 0 && owner_398->input_vertical_758 == 0) {
                word_36c = 0;
                byte_194 = 1;
                select_sequence(3);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 < 0 && owner_398->input_vertical_758 == 0) {
                word_36c = 0;
                byte_194 = 1;
                facing_104 = -facing_104;
                select_sequence(3);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 > 0 && owner_398->input_vertical_758 > 0) {
                word_36c = 0;
                byte_194 = 1;
                select_sequence(6);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 == 0 && owner_398->input_vertical_758 > 0) {
                word_36c = 0;
                byte_194 = 1;
                select_sequence(6);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 < 0 && owner_398->input_vertical_758 > 0) {
                word_36c = 0;
                byte_194 = 1;
                facing_104 = -facing_104;
                select_sequence(6);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 == 0 && owner_398->input_vertical_758 < 0) {
                word_36c = 0;
                byte_194 = 4;
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                select_sequence(9);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 > 0 && owner_398->input_vertical_758 < 0) {
                word_36c = 0;
                field_388 = 1.0f;
                byte_194 = 4;
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                select_sequence(9);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 < 0 && owner_398->input_vertical_758 < 0) {
                facing_104 = -facing_104;
                word_36c = 0;
                field_388 = 1.0f;
                byte_194 = 4;
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                select_sequence(9);
                return;
            }
        }
        if (owner_398->input_b_760 > 0 && owner_398->input_b_760 < 4 &&
            word_36e == 1) {
            word_36c = 0;
            byte_194 = 0;
            select_sequence(11);
            return;
        }
        if (owner_398->input_c_764 > 0 && owner_398->input_c_764 < 4 &&
            word_36e == 1) {
            word_36c = 0;
            byte_194 = 0;
            select_sequence(13);
            return;
        }
        BUNRAKU_MOVE();
        break;
    }
    case 3:
    case 4:
    case 5: {
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
            sequence_index_13e == 3) {
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 0.0f;
            field_190 = 0;
        }
        if (sequence_index_13e == 4 && time_counter_144 >= 16) {
            next_sequence_block();
            return;
        }
        if (sequence_index_13e >= 4) {
            velocity_x_f4 -= 3.0;
            if (velocity_x_f4 <= 0.5f)
                velocity_x_f4 = 0.5f;
        }
        if (owner_398->input_a_75c > 0 && owner_398->input_a_75c < 4 && field_190 != 0 && word_372 <= 1) {
            if (owner_398->input_horizontal_754 * facing_104 > 0 && owner_398->input_vertical_758 > 0) {
                word_36c = 0;
                ++word_372;
                byte_194 = 1;
                select_sequence(6);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 < 0 && owner_398->input_vertical_758 > 0) {
                word_36c = 0;
                ++word_372;
                byte_194 = 1;
                facing_104 = -facing_104;
                select_sequence(6);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 == 0 && owner_398->input_vertical_758 > 0) {
                word_36c = 0;
                ++word_372;
                byte_194 = 1;
                select_sequence(6);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 == 0 && owner_398->input_vertical_758 < 0) {
                word_36c = 0;
                ++word_372;
                byte_194 = 4;
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                select_sequence(9);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 > 0 && owner_398->input_vertical_758 < 0) {
                word_36c = 0;
                ++word_372;
                field_388 = 1.0f;
                byte_194 = 4;
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                select_sequence(9);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 < 0 && owner_398->input_vertical_758 < 0) {
                facing_104 = -facing_104;
                word_36c = 0;
                ++word_372;
                field_388 = 1.0f;
                byte_194 = 4;
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                select_sequence(9);
                return;
            }
        }
        if (owner_398->input_b_760 > 0 && owner_398->input_b_760 < 4 &&
            field_190 != 0) {
            word_36c = 0;
            byte_194 = 0;
            select_sequence(11);
            return;
        }
        if (owner_398->input_c_764 > 0 && owner_398->input_c_764 < 4 &&
            field_190 != 0) {
            word_36c = 0;
            byte_194 = 0;
            select_sequence(13);
            return;
        }
        BUNRAKU_MOVE();
        break;
    }
    case 6:
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
            sequence_index_13e == 6) {
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 0.0f;
            field_190 = 0;
        }
        rotation_12c += 40.0;
        velocity_x_f4 -= 1.0;
        if (velocity_x_f4 < 0.0f)
            velocity_x_f4 = 0.0f;
        if (velocity_y_f8 > 0.0f) {
            velocity_y_f8 -= 1.0;
            if (velocity_y_f8 < 0.0f)
                velocity_y_f8 = 0.0f;
        } else {
            velocity_y_f8 += 1.0;
            if (velocity_y_f8 > 0.0f)
                velocity_y_f8 = 0.0f;
        }
        if (time_counter_144 >= 9) {
            rotation_12c = 0.0f;
            next_sequence_block();
            owner_398->dispatch_character_wave_handle(7);
            float packet[3] = {45.0f, 25.0f, 22.0f};
            spawn_parented(
                AliceObjectFutureBunraku,
                static_cast<float>(static_cast<double>(105 * facing_104) + x_ec),
                static_cast<float>(y_f0 - 105.0), facing_104, 1, packet, 3);
            params_35c[0] = 45.0f;
            params_35c[1] = 35.0f;
            byte_194 = 1;
            field_190 = 0;
            return;
        }
        BUNRAKU_MOVE();
        break;
    case 7: {
        params_35c[1] -= 2.0;
        if (params_35c[1] < -0.5f) {
            params_35c[1] = -0.5f;
            byte_194 = 0;
        }
        motion_004.set_components(params_35c[0], params_35c[1]);
        if (time_counter_144 >= 20) {
            next_sequence_block();
            return;
        }
        if (owner_398->input_a_75c > 0 && owner_398->input_a_75c < 4 && field_190 != 0 && word_372 <= 1) {
            if (owner_398->input_horizontal_754 * facing_104 > 0 && owner_398->input_vertical_758 == 0) {
                word_36c = 0;
                ++word_372;
                byte_194 = 1;
                select_sequence(3);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 < 0 && owner_398->input_vertical_758 == 0) {
                word_36c = 0;
                ++word_372;
                facing_104 = -facing_104;
                byte_194 = 1;
                select_sequence(3);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 == 0 && owner_398->input_vertical_758 < 0) {
                word_36c = 0;
                ++word_372;
                byte_194 = 4;
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                select_sequence(9);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 > 0 && owner_398->input_vertical_758 < 0) {
                word_36c = 0;
                ++word_372;
                field_388 = 1.0f;
                byte_194 = 4;
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                select_sequence(9);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 < 0 && owner_398->input_vertical_758 < 0) {
                facing_104 = -facing_104;
                word_36c = 0;
                ++word_372;
                field_388 = 1.0f;
                byte_194 = 4;
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                select_sequence(9);
                return;
            }
        }
        if (owner_398->input_b_760 > 0 && owner_398->input_b_760 < 4 &&
            field_190 != 0) {
            word_36c = 0;
            byte_194 = 0;
            select_sequence(11);
            return;
        }
        if (owner_398->input_c_764 > 0 && owner_398->input_c_764 < 4 &&
            field_190 != 0) {
            word_36c = 0;
            byte_194 = 0;
            select_sequence(13);
            return;
        }
        BUNRAKU_MOVE();
        break;
    }
    case 8: {
        params_35c[1] -= 5.0;
        if (params_35c[1] < -0.5f) {
            params_35c[1] = -0.5f;
            byte_194 = 0;
        }
        motion_004.set_components(params_35c[0], params_35c[1]);
        if (time_counter_144 >= 30) {
            select_sequence(0);
            return;
        }
        if (owner_398->input_b_760 > 0 && owner_398->input_b_760 < 4 &&
            field_190 != 0) {
            word_36c = 0;
            byte_194 = 0;
            select_sequence(11);
            return;
        }
        if (owner_398->input_c_764 > 0 && owner_398->input_c_764 < 4 &&
            field_190 != 0) {
            word_36c = 0;
            byte_194 = 0;
            select_sequence(13);
            return;
        }
        BUNRAKU_MOVE();
        break;
    }
    case 9:
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
            sequence_index_13e == 9) {
            word_36e = 0;
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 0.0f;
            field_190 = 0;
        }
        velocity_x_f4 -= 1.0;
        if (velocity_x_f4 < 0.0f)
            velocity_x_f4 = 0.0f;
        if (velocity_y_f8 > 0.0f) {
            velocity_y_f8 -= 1.0;
            if (velocity_y_f8 < 0.0f)
                velocity_y_f8 = 0.0f;
        } else {
            velocity_y_f8 += 1.0;
            if (velocity_y_f8 > 0.0f)
                velocity_y_f8 = 0.0f;
        }
        BUNRAKU_MOVE();
        break;
    case 10: {
        if (time_counter_144 == 0) {
            float packet[3] = {0.0f, 0.0f, 23.0f};
            spawn_parented(AliceObjectFutureBunraku, x_ec, y_f0, facing_104, 1, packet, 3);
        }
        if (time_counter_144 % 15 == 0)
            owner_398->dispatch_character_wave_handle(4);
        if (field_190 != 0) {
            word_36e = 1;
            if (++word_36c >= 4) {
                word_36c = 0;
                field_190 = 0;
            }
        }
        if (time_counter_144 >= 45) {
            select_sequence(0);
            if (x_ec - owner_398->x_ec > 0.0f)
                facing_104 = 1;
            if (x_ec - owner_398->x_ec < 0.0f)
                facing_104 = -1;
            return;
        }
        velocity_y_f8 *= static_cast<double>(0.95f);
        velocity_x_f4 *= static_cast<double>(0.95f);
        if (owner_398->input_a_75c > 0 && owner_398->input_a_75c < 4 && word_36e == 1 && word_372 <= 1) {
            if (owner_398->input_horizontal_754 * facing_104 > 0 && owner_398->input_vertical_758 == 0) {
                ++word_372;
                word_36c = 0;
                byte_194 = 1;
                select_sequence(3);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 < 0 && owner_398->input_vertical_758 == 0) {
                ++word_372;
                word_36c = 0;
                byte_194 = 1;
                facing_104 = -facing_104;
                select_sequence(3);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 > 0 && owner_398->input_vertical_758 > 0) {
                ++word_372;
                word_36c = 0;
                byte_194 = 1;
                select_sequence(6);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 == 0 && owner_398->input_vertical_758 > 0) {
                ++word_372;
                word_36c = 0;
                byte_194 = 1;
                select_sequence(6);
                return;
            }
            if (owner_398->input_horizontal_754 * facing_104 < 0 && owner_398->input_vertical_758 > 0) {
                ++word_372;
                word_36c = 0;
                byte_194 = 1;
                facing_104 = -facing_104;
                select_sequence(6);
                return;
            }
        }
        if (owner_398->input_b_760 > 0 && owner_398->input_b_760 < 4 &&
            word_36e == 1) {
            word_36c = 0;
            byte_194 = 0;
            select_sequence(11);
            return;
        }
        if (owner_398->input_c_764 > 0 && owner_398->input_c_764 < 4 &&
            word_36e == 1) {
            word_36c = 0;
            byte_194 = 0;
            select_sequence(13);
            return;
        }
        BUNRAKU_MOVE();
        break;
    }
    case 11:
        word_36c = 0;
        if (owner_398->input_horizontal_754 * facing_104 > 0) {
            velocity_x_f4 += 1.0;
            if (velocity_x_f4 > 4.0f)
                velocity_x_f4 = 4.0f;
        } else if (owner_398->input_horizontal_754 * facing_104 < 0) {
            velocity_x_f4 -= 1.0;
            if (velocity_x_f4 < -4.0f)
                velocity_x_f4 = -4.0f;
        } else
            velocity_x_f4 = 0.0f;
        if (owner_398->input_vertical_758 < 0) {
            velocity_y_f8 += 1.0;
            if (velocity_y_f8 > 4.0f)
                velocity_y_f8 = 4.0f;
        }
        if (owner_398->input_vertical_758 > 0) {
            velocity_y_f8 -= 1.0;
            if (velocity_y_f8 < -4.0f)
                velocity_y_f8 = -4.0f;
        }
        if (owner_398->input_vertical_758 == 0)
            velocity_y_f8 = 0.0f;
        BUNRAKU_MOVE();
        break;
    case 12: {
        if (time_counter_144 % 2 == 0 && word_36c <= 9) {
            owner_398->dispatch_character_wave_handle(0);
            ++word_36c;
            AliceUpdateFighterView *target = target_170;
            field_380 = -atan2_degrees(
                static_cast<float>(target->y_f0 + 100.0 - y_f0),
                static_cast<float>((target->x_ec - static_cast<double>(x_ec)) * facing_104));
            if (field_380 < -30.0)
                field_380 = -30.0f;
            if (field_380 > 30.0)
                field_380 = 30.0f;
            float packet[4] = {
                static_cast<float>(static_cast<double>(RF(20)) + field_380 - 10.0), 20.0f, 26.0f,
                0.0f};
            spawn_unparented(
                AliceObjectFutureBunraku,
                static_cast<float>(static_cast<double>(20 * facing_104) + x_ec),
                static_cast<float>(y_f0 + 5.0), facing_104, 1, packet, 4);
            packet[2] = 7.0f;
            spawn_unparented(
                AliceObjectShotBChild,
                static_cast<float>(static_cast<double>(20 * facing_104) + x_ec),
                static_cast<float>(y_f0 + 5.0), facing_104, 1, packet, 4);
            owner_398->dispatch_character_wave_handle(0);
        }
        if (time_counter_144 >= 18 && owner_398->input_c_764 > 0 && owner_398->input_c_764 < 4) {
            word_36c = 0;
            byte_194 = 0;
            select_sequence(13);
            return;
        }
        if (time_counter_144 >= 40)
            select_sequence(0);
        if (owner_398->input_horizontal_754 * facing_104 > 0) {
            velocity_x_f4 += 1.0;
            if (velocity_x_f4 > 4.0f)
                velocity_x_f4 = 4.0f;
        } else if (owner_398->input_horizontal_754 * facing_104 < 0) {
            velocity_x_f4 -= 1.0;
            if (velocity_x_f4 < -4.0f)
                velocity_x_f4 = -4.0f;
        } else
            velocity_x_f4 = 0.0f;
        if (owner_398->input_vertical_758 < 0) {
            velocity_y_f8 += 1.0;
            if (velocity_y_f8 > 4.0f)
                velocity_y_f8 = 4.0f;
        }
        if (owner_398->input_vertical_758 > 0) {
            velocity_y_f8 -= 1.0;
            if (velocity_y_f8 < -4.0f)
                velocity_y_f8 = -4.0f;
        }
        if (owner_398->input_vertical_758 == 0)
            velocity_y_f8 = 0.0f;
        BUNRAKU_MOVE();
        break;
    }
    case 13:
        word_36c = 0;
        if (owner_398->input_horizontal_754 * facing_104 > 0) {
            velocity_x_f4 += 1.0;
            if (velocity_x_f4 > 2.0f)
                velocity_x_f4 = 2.0f;
        } else if (owner_398->input_horizontal_754 * facing_104 < 0) {
            velocity_x_f4 -= 1.0;
            if (velocity_x_f4 < -2.0f)
                velocity_x_f4 = -2.0f;
        } else
            velocity_x_f4 = 0.0f;
        if (owner_398->input_vertical_758 < 0) {
            velocity_y_f8 += 1.0;
            if (velocity_y_f8 > 2.0f)
                velocity_y_f8 = 2.0f;
        }
        if (owner_398->input_vertical_758 > 0) {
            velocity_y_f8 -= 1.0;
            if (velocity_y_f8 < -2.0f)
                velocity_y_f8 = -2.0f;
        }
        if (owner_398->input_vertical_758 == 0)
            velocity_y_f8 = 0.0f;
        BUNRAKU_MOVE();
        break;
    case 14: {
        if (owner_398->input_horizontal_754 * facing_104 > 0) {
            velocity_x_f4 += 1.0;
            if (velocity_x_f4 > 2.0f)
                velocity_x_f4 = 2.0f;
        } else if (owner_398->input_horizontal_754 * facing_104 < 0) {
            velocity_x_f4 -= 1.0;
            if (velocity_x_f4 < -2.0f)
                velocity_x_f4 = -2.0f;
        } else
            velocity_x_f4 = 0.0f;
        if (owner_398->input_vertical_758 < 0) {
            velocity_y_f8 += 1.0;
            if (velocity_y_f8 > 2.0f)
                velocity_y_f8 = 2.0f;
        }
        if (owner_398->input_vertical_758 > 0) {
            velocity_y_f8 -= 1.0;
            if (velocity_y_f8 < -2.0f)
                velocity_y_f8 = -2.0f;
        }
        if (owner_398->input_vertical_758 == 0)
            velocity_y_f8 = 0.0f;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
            sequence_index_13e == 14) {
            owner_398->dispatch_character_wave_handle(9);
            float packet[3] = {0.0f, 0.0f, 33.0f};
            spawn_parented(
                AliceObjectFutureBunraku,
                static_cast<float>(static_cast<double>(20 * facing_104) + x_ec),
                static_cast<float>(y_f0 + 5.0), facing_104, 1, packet, 3);
        }
        if (time_counter_144 >= 75)
            select_sequence(0);
        BUNRAKU_MOVE();
        break;
    }
    case 15:
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
        x_ec = facing_104 * velocity_x_f4 + x_ec;
        y_f0 += velocity_y_f8;
        break;
    case 16:if(update_owner_tracking_and_proximity()) return;x_ec=velocity_x_f4+x_ec;y_f0=velocity_y_f8+y_f0;break;
    case 20:if(update_from_owner_and_target(15)) return;break;
    case 21:
        scale_x_11c += static_cast<double>(0.01f);
        scale_y_120 *= static_cast<double>(0.8f);
        if (scale_y_120 <= 0.05f)
            RETIRE();
        motion_004.set_components(params_35c[0], 15.0f);
        x_ec = facing_104 * velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
        break;
    case 22:
        if (word_36c == 0) {
            if (related_39c) {
                short phase = related_39c->sequence_index_13e;
                if (phase != 4 && phase != 7)
                    word_36c = 1;
                else {
                facing_104 = related_39c->facing_104;
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
                }
            } else
                word_36c = 1;
        } else {
            scale_y_120 *= static_cast<double>(0.95f);
            if (color_a_113 < 20)
                RETIRE();
            color_a_113 -= 20;
        }
        break;
    case 23: {
        rotation_12c+=25.0;if(!related_39c) RETIRE();x_ec=related_39c->x_ec;y_f0=related_39c->y_f0;
        if (related_39c->sequence_index_13e != 10) {
            if (color_a_113 < 20)
                RETIRE();
            scale_x_11c += static_cast<double>(0.1f);
            color_a_113 -= 20;
            color_r_112 -= 20;
            color_g_111 -= 20;
        } else {
            scale_x_11c += static_cast<double>(0.1f);
            if (scale_x_11c > 3.0f)
                scale_x_11c = 2.5f;
            scale_y_120 = scale_x_11c;
            if (color_a_113 <= 225)
                color_a_113 += 30;
            else
                color_a_113 = 255;
        }
        x_ec = facing_104 * velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
        break;
    }
    case 24:
        if (!related_39c)
            RETIRE();
        {
            x_ec = related_39c->x_ec;
            y_f0 = related_39c->y_f0;
            short phase = related_39c->sequence_index_13e;
            if (phase == 15 || phase == 16)
                RETIRE();
        }
        break;
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
        if (frame_index_140 == 0) {
            set_hue_color(static_cast<int>(params_35c[3]) + time_counter_144 * 4);
            if (emit_repeated(0, 0, 4))
                RETIRE();
            if (field_190 != 0) {
                if (field_190 == 4)
                    byte_194 = 0;
                next_sequence_frame();
                float packet[4] = {
                    0.0f, 0.0f, 7.0f,
                    static_cast<float>(static_cast<float>(time_counter_144) * 4.0 + params_35c[3])};
                spawn_unparented(AliceObjectShotBChild, x_ec, y_f0, facing_104, 1, packet, 4);
                return;
            }
            if (x_ec > 1380.0f || x_ec < -100.0f || y_f0 > 1000.0f || y_f0 < -160.0f)
                RETIRE();
            motion_004.set_components(params_35c[0], params_35c[1]);
            x_ec = facing_104 * velocity_x_f4 + x_ec;
            y_f0 = velocity_y_f8 + y_f0;
        }
        if (frame_index_140 == 1) {
            scale_x_11c *= static_cast<double>(0.85f);
            scale_y_120 = scale_x_11c;
            if (color_a_113 <= 20)
                RETIRE();
            color_a_113 -= 20;
        }
        break;
    case 33:
        if (related_39c) {
            if (word_36c == 0) {
                if (related_39c->sequence_index_13e != 14)
                    word_36c = 1;
                if (time_counter_144 < 45) {
                    x_ec = static_cast<float>(static_cast<double>(60 * facing_104) +
                                                    related_39c->x_ec);
                    y_f0 = static_cast<float>(related_39c->y_f0 + 5.0);
                    scale_x_11c = static_cast<float>(
                        static_cast<double>(time_counter_144 & 2) * static_cast<double>(0.2f) + 1.0);
                    scale_y_120 = scale_x_11c;
                } else
                    word_36c = 1;
                if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
                    owner_398->action_id_13c < FighterStandingGuardFirst)
                    RETIRE();
            }
        } else
            word_36c = 1;
        if(word_36c==1) {scale_x_11c*=static_cast<double>(0.85f);scale_y_120=scale_x_11c;if(scale_x_11c<0.02f) RETIRE();}break;
    case 34:
        if(related_39c) {
            if(word_36c<=1 && related_39c->word_36c==1) word_36c=2;
            if (word_36c == 0) {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
                scale_y_120 += static_cast<double>(0.1f);
                if (scale_y_120 > 0.75f) {
                    scale_y_120 = 0.75f;
                    word_36c = 1;
                    byte_194 = 10;
                    return;
                }
            }
            if (word_36c == 1) {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
                if (related_39c->word_36c == 1)
                    word_36c = 2;
                advance_six(0);
                if (field_190 != 0 && ++word_36e >= 3) {
                    word_36e = 0;
                    field_190 = 0;
                }
            }
        }else word_36c=2;
        if(word_36c==2) {byte_194=0;scale_y_120*=static_cast<double>(0.85f);if(scale_y_120<=0.01f) RETIRE();}break;
        case 35:
        scale_x_11c += static_cast<double>(0.02f);
        scale_y_120 = scale_x_11c;
        if (time_counter_144 > 0) {
            if (color_b_110 <= 20) {
                color_g_111 -= 20;
                color_b_110 -= 20;
            } else {
                if (color_a_113 <= 20)
                    RETIRE();
                color_g_111 = 0;
                color_b_110 = 0;
                color_a_113 -= 20;
            }
        }
        break;
    case 36:
        scale_x_11c += static_cast<double>(0.1f);
        scale_y_120 = scale_x_11c;
        if (time_counter_144 >= 0) {
            if (color_b_110 >= 30) {
                color_g_111 -= 30;
                color_b_110 -= 30;
            } else {
                color_g_111 = 0;
                color_b_110 = 0;
            }
            if (color_a_113 < 25)
                RETIRE();
            color_a_113 -= 25;
        }
        break;
    case 37:
        advance_six(0);
        scale_x_11c -= static_cast<double>(0.01f);
        scale_y_120 = scale_x_11c;
        if (color_a_113 <= 10)
            RETIRE();
        color_a_113 -= 10;
        color_g_111 -= 10;
        color_b_110 -= 10;
        break;
    }
    advance_frame();
    if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==3) {select_sequence(0);return;}
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 4) {
        float packet[3] = {0.0f, 0.0f, 22.0f};
        spawn_parented(
            AliceObjectFutureBunraku, static_cast<float>(static_cast<double>(40 * facing_104) + x_ec), y_f0,
            facing_104, 1, packet, 3);
        byte_194 = 1;
        field_190 = 0;
        owner_398->dispatch_character_wave_handle(7);
        velocity_x_f4 = 40.0f;
        velocity_y_f8 = 0.0f;
    }
    if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==6) {select_sequence(0);return;}
    if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==9) {select_sequence(0);return;}
    if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==10) {
        velocity_y_f8 = 15.0f;
        velocity_x_f4 = static_cast<float>(field_388 * 15.0);
        word_36c = 0;
    }
    if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==11) {select_sequence(0);return;}
    if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==13) {select_sequence(0);return;}
    if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==15) {select_sequence(0);return;}
    if (sequence_index_13e == 2) {
        if (frame_index_140 >= 2 && frame_index_140 <= 6) {
            if (frame_timer_142 != 0)
                return;
            owner_398->dispatch_indexed_event_member(0x1c);
            byte_194 = 1;
            if (field_190 != 0)
                word_36c = 1;
            field_190 = 0;
        }
        if (frame_timer_142 == 0 && frame_index_140 == 8 && word_36c > 0)
            field_190 = th123::CollisionHitConfirm;
    }
    return;
}
case SPELL_COMMANDED_DOLL: {
 {
    short entryPhase=sequence_index_13e;switch(entryPhase) {
    case 1:case 2: {
        if ((owner_398->action_id_13c != SPELL_COMMAND_PLACED_DOLLS &&
             owner_398->action_id_13c != 659) ||
            owner_398->sequence_index_13e != 1) {
            select_sequence(3);
            return;
        }
        if (entryPhase == 2) {
            advance_six(0);
            advance_phase(0);
            if (field_190 != 0 && ++word_36c > 4) {
                word_36c = 0;
                byte_194 = 1;
                field_190 = 0;
            }
            if (time_counter_144 % 3 == 0) {
                float packet[3];
                packet[0] = RF(360);
                packet[1] = static_cast<float>(static_cast<double>(RF(15)) + 5.0);
                packet[2] = 6.0f;
                spawn_unparented(SPELL_COMMANDED_DOLL, x_ec, y_f0,
                                                facing_104, -1,
                                                packet, 3);
            }
        }
        break;
    }
    case 3:
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 += velocity_y_f8;
        rotation_12c += 15.0;
        if (color_a_113 < 10)
            RETIRE();
        color_a_113 -= 10;
        break;
    case 4: {
        advance_six(0);
        advance_phase(0);
        if ((owner_398->action_id_13c != SPELL_COMMAND_PLACED_DOLLS &&
             owner_398->action_id_13c != 659) ||
            owner_398->sequence_index_13e != 1)
            RETIRE();
        publish_bounds(0, 40, static_cast<int>(scale_x_11c * 256.0), -40,
                                  static_cast<short>(static_cast<int>(rotation_12c)), 0, 0);
        if (update_from_owner_and_target(6))
            return;
        if (field_190 != 0 && ++word_36c > 4) {
            word_36c = 0;
            byte_194 = 1;
            field_190 = 0;
        }
        break;
    }
    case 5:
        if (word_36c == 0) {
            if (related_39c && related_39c->sequence_index_13e == 2) {
                x_ec = related_39c->x_ec;
                y_f0 = related_39c->y_f0;
            } else
                word_36c = 1;
        } else {
            scale_x_11c *= static_cast<double>(0.98f);
            scale_y_120 = scale_x_11c;
            if (color_a_113 < 6)
                RETIRE();
            color_a_113 -= 6;
            color_b_110 -= 6;
            color_g_111 -= 6;
        }
        break;
    case 6:
        motion_004.set_components(params_35c[0], params_35c[1]);
        params_35c[1] *= static_cast<double>(0.95f);
        scale_x_11c *= static_cast<double>(0.99f);
        scale_y_120 = scale_x_11c;
        if (color_a_113 < 6)
            RETIRE();
        color_a_113 -= 6;
        color_b_110 -= 6;
        color_g_111 -= 6;
        MOVE();
        break;
    }
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) {
        float packet[3] = {0.0f, 0.0f, 5.0f};
        spawn_parented(SPELL_COMMANDED_DOLL, x_ec, y_f0, facing_104,
                                      -1, packet, 3);
    }
    return;
}

}
case AliceObjectAction860: {
    if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
        owner_398->action_id_13c < FighterStandingGuardFirst && sequence_index_13e <= 1)
        select_sequence(3);
    if (sequence_index_13e == 0) {
        MOVE();
    }
    if (sequence_index_13e >= 1 && sequence_index_13e <= 2) {
        velocity_x_f4 -= 2.0;
        if (velocity_x_f4 < -0.5f)
            velocity_x_f4 = -0.5f;
        if (velocity_x_f4 <= 0.0f && sequence_index_13e == 1) {
            byte_194 = 0;
            select_sequence(2);
        }
        MOVE();
    }
    if (sequence_index_13e == 2) {
        if (color_a_113 < 10)
            RETIRE();
        color_a_113 -= 10;
    }
    if (sequence_index_13e == 3) {
        if (velocity_x_f4 > 5.0f)
            velocity_x_f4 = 5.0f;
        if (velocity_x_f4 < -5.0f)
            velocity_x_f4 = -5.0f;
        if (velocity_y_f8 > 5.0f)
            velocity_y_f8 = 5.0f;
        if (velocity_y_f8 < -5.0f)
            velocity_y_f8 = -5.0f;
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if (sequence_index_13e == 4) {
        scale_x_11c += static_cast<double>(0.05f);
        scale_y_120 *= static_cast<double>(0.8f);
        if (scale_y_120 <= 0.01f)
            RETIRE();
        velocity_x_f4 = 10.0f;
        x_ec = static_cast<float>(facing_104 * 10.0 + x_ec);
    }
    if (sequence_index_13e == 5) {
        scale_x_11c += static_cast<double>(0.05f);
        scale_y_120 = scale_x_11c;
        if (color_a_113 < 30)
            RETIRE();
        color_a_113 -= 30;
    }
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
        sequence_index_13e == 1) {
        velocity_x_f4 = 25.0f;
        owner_398->dispatch_character_wave_handle(12);
        float packet[3] = {0.0f, 0.0f, 4.0f};
        spawn_unparented(AliceObjectAction860,
                         static_cast<float>(static_cast<double>(130 * facing_104) + x_ec),
                         static_cast<float>(y_f0 + 4.0), facing_104, byte_358, packet, 3);
    }
    return;
}
case AliceObjectAction861: {
    if (field_190 == th123::CollisionClashOverpowered)
        RETIRE();
    switch (sequence_index_13e) {
    case 0:
        if (static_cast<double>(y_f0) + velocity_y_f8 <= stage_surface_height()) {
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 0.0f;
            next_sequence_block();
            y_f0 = stage_surface_height();
            return;
        }
        if (OFFSTAGE())
            RETIRE();
        velocity_y_f8 -= 0.5;
        MOVE();
        break;
    case 1:
        if (health_184 < 0) {
            BOMB_FALL();
        }
        velocity_x_f4 = 2.0f;
        velocity_y_f8 = 0.0f;
        if (y_f0 > stage_surface_height()) {
            select_sequence(0);
            return;
        }
        if (NEAR_TARGET(2500.0f, 10000.0f) || y_f0 < stage_surface_height() || health_184 < 0) {
            publish_battle_layout_scalar(10.0f);
            field_114 = 1;
            select_sequence(6);
            BOMB_BLAST();
            BOMB_REBOUND(stage_surface_height());
        }
        if (OFFSTAGE())
            RETIRE();
        MOVE();
        break;
    case 2:
        advance_six(0);
        scale_x_11c -= static_cast<double>(0.01f);
        scale_y_120 = scale_x_11c;
        if (color_a_113 <= 10)
            RETIRE();
        color_a_113 -= 10;
        color_g_111 -= 10;
        color_b_110 -= 10;
        FINISH();
    case 3:
        scale_x_11c += static_cast<double>(0.02f);
        scale_y_120 = scale_x_11c;
        if (time_counter_144 > 0) {
            if (color_b_110 <= 20) {
                color_g_111 -= 20;
                color_b_110 -= 20;
            } else {
                if (color_a_113 <= 20)
                    RETIRE();
                color_g_111 = 0;
                color_b_110 = 0;
                color_a_113 -= 20;
            }
        }
        break;
    case 4:
        scale_x_11c += static_cast<double>(0.1f);
        scale_y_120 = scale_x_11c;
        if (time_counter_144 >= 0) {
            if (color_b_110 >= 30) {
                color_g_111 -= 30;
                color_b_110 -= 30;
            } else {
                color_g_111 = 0;
                color_b_110 = 0;
            }
            if (color_a_113 < 25)
                RETIRE();
            color_a_113 -= 25;
        }
        break;
    case 5:
        if (time_counter_144 % 2 == 0) {
            float packet[3] = {0.0f, 0.0f, 2.0f};
            spawn_unparented(AliceObjectAction861, x_ec,
                             static_cast<float>(static_cast<double>(50 * time_counter_144) + y_f0),
                             facing_104, 1, packet, 3);
        }
        if (time_counter_144 == 4)
            RETIRE();
        break;
    case 6:
        rotation_12c += 15.0;
        if (color_a_113 <= 5)
            RETIRE();
        color_a_113 -= 5;
        velocity_y_f8 -= 0.5;
        MOVE();
        break;
    case 7:
        velocity_y_f8 -= 0.5;
        if (static_cast<double>(y_f0) + velocity_y_f8 <= stage_surface_height() + field_380 &&
            velocity_y_f8 < 0.0f) {
            select_sequence(10);
            y_f0 = stage_surface_height() + field_380;
            velocity_y_f8 = 0.0f;
            return;
        }
        if (NEAR_TARGET(10000.0f, 10000.0f) || health_184 < 0) {
            publish_battle_layout_scalar(10.0f);
            field_114 = 1;
            select_sequence(6);
            BOMB_BLAST();
            velocity_y_f8 = 12.0f;
            velocity_x_f4 = -10.0f;
            return;
        }
        if (OFFSTAGE())
            RETIRE();
        MOVE();
        break;
    case 8:
        velocity_y_f8 -= 0.5;
        if (static_cast<double>(y_f0) + velocity_y_f8 <= stage_surface_height() + field_380 ||
            NEAR_TARGET(2500.0f, 10000.0f) || y_f0 < stage_surface_height() + field_380 ||
            health_184 < 0) {
            publish_battle_layout_scalar(10.0f);
            field_114 = 1;
            select_sequence(6);
            BOMB_BLAST();
            velocity_y_f8 = 12.0f;
            velocity_x_f4 = -10.0f;
            return;
        }
        if (OFFSTAGE())
            RETIRE();
        MOVE();
        break;
    case 9:
        if (health_184 < 0) {
            BOMB_FALL();
        }
        if (static_cast<double>(y_f0) + velocity_y_f8 <= stage_surface_height() + field_380) {
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 0.0f;
            next_sequence_block();
            y_f0 = stage_surface_height() + field_380;
            return;
        }
        if (OFFSTAGE())
            RETIRE();
        velocity_y_f8 -= 0.5;
        MOVE();
        break;
    case 10:
        if (health_184 < 0) {
            BOMB_FALL();
        }
        velocity_x_f4 = field_378;
        velocity_y_f8 = 0.0f;
        if (y_f0 > stage_surface_height() + field_380) {
            select_sequence(9);
            return;
        }
        if (word_36e == 1) {
            double distance = (target_170->x_ec - x_ec) * facing_104;
            if (distance <= 200.0 && distance >= 0.0f && target_170->y_f0 <= y_f0) {
                select_sequence(8);
                emit_effect(1, x_ec, y_f0, facing_104, 1);
                owner_398->dispatch_indexed_event_member(1);
                velocity_x_f4 += 3.0;
                velocity_y_f8 = 8.0f;
                return;
            }
        }
        if (word_36e == 2) {
            double distance = (target_170->x_ec - x_ec) * facing_104;
            if (distance <= 200.0 && distance >= 0.0f && target_170->y_f0 > y_f0) {
                word_36c = 1;
                select_sequence(7);
                velocity_x_f4 = 4.0f;
                velocity_y_f8 = 15.0f;
                return;
            }
        }
        if (NEAR_TARGET(2500.0f, 10000.0f) || y_f0 < stage_surface_height() + field_380 ||
            health_184 < 0) {
            publish_battle_layout_scalar(10.0f);
            select_sequence(6);
            field_114 = 1;
            BOMB_BLAST();
            BOMB_REBOUND(stage_surface_height() + field_380);
        }
        if (OFFSTAGE())
            RETIRE();
        MOVE();
        break;
    }
    FINISH();
}
case AliceStoryObjectSuicideSquad: {
    if (sequence_index_13e <= 4 && (owner_398->check_469ef0() || health_184 < 0)) {
        select_sequence(5);
        velocity_x_f4 *= 0.25;
        velocity_y_f8 *= 0.25;
        return;
    }
    if (sequence_index_13e == 0) {
        rotation_12c += 20.0;
        params_35c[1] *= static_cast<double>(0.97f);
        motion_004.set_components(params_35c[0], params_35c[1]);
        if (params_35c[1] <= 1.0f) {
            velocity_y_f8 = 0.0f;
            velocity_x_f4 = 0.0f;
            rotation_12c = 0.0f;
            next_sequence_block();
            byte_358 = 1;
            return;
        }
        MOVE();
    }
    if (sequence_index_13e == 1 && time_counter_144 >= 0) {
        next_sequence_block();
        FACE_TARGET();
        return;
    }
    if (sequence_index_13e == 3) {
        int shots;
        int volleys;
        int wait;
        bool charged;
        switch (g_battle_difficulty) {
        case DifficultyLunatic:
            shots = 6;
            volleys = 2;
            wait = 80;
            charged = true;
            break;
        case DifficultyHard:
            shots = 5;
            volleys = 2;
            wait = 100;
            charged = true;
            break;
        case DifficultyNormal:
            shots = 4;
            volleys = 1;
            wait = 120;
            charged = false;
            break;
        case DifficultyEasy:
            shots = 4;
            volleys = 0;
            wait = 150;
            charged = false;
            break;
        }
        if (time_counter_144 % 4 == 0 && shots > word_372) {
            field_380 = -atan2_degrees(
                static_cast<float>(target_170->y_f0 + 100.0 - y_f0),
                static_cast<float>((target_170->x_ec - x_ec) * facing_104));
            if (field_380 > 90.0f)
                field_380 = 90.0f;
            if (field_380 < -90.0f)
                field_380 = -90.0f;
            float packet[3] = {
                static_cast<float>(static_cast<double>(RF(20)) + field_380 - 10.0), 15.0f,
                field_37c};
            spawn_unparented(901, static_cast<float>(static_cast<double>(20 * facing_104) + x_ec),
                             static_cast<float>(y_f0 + 5.0), facing_104, 1, packet, 3);
            packet[2] = static_cast<float>(static_cast<double>(word_36c % 7) + 7.0);
            spawn_unparented(901, static_cast<float>(static_cast<double>(20 * facing_104) + x_ec),
                             static_cast<float>(y_f0 + 5.0), facing_104, 1, packet, 3);
            owner_398->dispatch_character_wave_handle(0);
            word_372 += 1;
        }
        if (time_counter_144 >= wait) {
            if (volleys > word_374) {
                select_sequence(2);
                word_372 = 0;
                word_374 += 1;
                FACE_TARGET();
                return;
            }
            if (!charged) {
                select_sequence(5);
                return;
            }
            FACE_TARGET();
            select_sequence(4);
            turn_heading(0.0f, 180.0f, 100.0f);
            rotation_12c = params_35c[0];
            return;
        }
    }
    if (sequence_index_13e == 4) {
        turn_heading(0.0f, 2.0f, 100.0f);
        params_35c[1] += 0.75;
        motion_004.set_components(params_35c[0], params_35c[1]);
        rotation_12c = params_35c[0];
        if (x_ec > 1480.0f || x_ec < -100.0f || y_f0 > 1000.0f)
            RETIRE();
        if (time_counter_144 % 3 == 0) {
            float packet[3] = {0.0f, 0.0f, 6.0f};
            spawn_unparented(902, x_ec, y_f0, facing_104, -1, packet, 3);
        }
        if (y_f0 <= stage_surface_height() ||
            (target_170->y_f0 + 100.0 - y_f0) * (target_170->y_f0 + 100.0 - y_f0) +
                    (target_170->x_ec - x_ec) * (target_170->x_ec - x_ec) <=
                5625.0) {
            publish_battle_layout_scalar(5.0f);
            next_sequence_block();
            float packet[3] = {0.0f, 0.0f, 2.0f};
            spawn_unparented(902, x_ec, y_f0, facing_104, 1, packet, 3);
            owner_398->dispatch_character_wave_handle(6);
            return;
        }
        MOVE();
    }
    if (sequence_index_13e == 5) {
        SPEED_LIMIT5();
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if (sequence_index_13e == 6 && update_from_owner_and_target(5))
        return;
    if (sequence_index_13e == 7) {
        params_35c[1] -= 5.0;
        if (params_35c[1] < -0.5f) {
            params_35c[1] = -0.5f;
            byte_194 = 0;
        }
        motion_004.set_components(params_35c[0], params_35c[1]);
        advance_six(0);
        if (field_190 != 0 && ++word_36e >= 5) {
            word_36e = 0;
            field_190 = 0;
        }
        if (round_damage_188 > 0) {
            select_sequence(4);
            return;
        }
        if (word_36c >= 90) {
            select_sequence(4);
            FACE_OWNER();
            return;
        }
        ++word_36c;
        MOVE();
    }
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
        sequence_index_13e == 3)
        field_37c = static_cast<float>(RF(7));
    return;
}
case AliceStoryObjectSoldierOfCross: {
    if (field_190 == th123::CollisionClashOverpowered)
        RETIRE();
    if (sequence_index_13e <= 6) {
        if (frame_index_140 == 0) {
            if (field_190 != 0 || time_counter_144 >= 20 || owner_398->check_469ef0()) {
                next_sequence_frame();
                return;
            }
            if (OFFSTAGE())
                RETIRE();
            motion_004.set_components(params_35c[0], params_35c[1]);
            MOVE();
        }
        if (frame_index_140 == 1) {
            scale_x_11c *= static_cast<double>(0.85f);
            scale_y_120 = scale_x_11c;
            if (color_a_113 <= 20)
                RETIRE();
            color_a_113 -= 20;
        }
    } else {
        scale_x_11c *= static_cast<double>(0.9f);
        scale_y_120 = scale_x_11c;
        if (color_a_113 <= 10)
            RETIRE();
        color_a_113 -= 10;
    }
    FINISH();
}
case AliceStoryObjectSoullessFolkDance: {
    if (field_190 == th123::CollisionClashOverpowered)
        RETIRE();
    switch (sequence_index_13e) {
    case 0:
        if (emit_repeated(0, 1, 4))
            RETIRE();
        if (static_cast<double>(y_f0) + velocity_y_f8 <= stage_surface_height() ||
            health_184 < 0) {
            publish_battle_layout_scalar(5.0f);
            next_sequence_block();
            float packet[3] = {0.0f, 0.0f, 2.0f};
            spawn_unparented(AliceObjectNingyouMusou, x_ec, y_f0, facing_104, 1, packet, 3);
            owner_398->dispatch_character_wave_handle(6);
            y_f0 = stage_surface_height();
            velocity_y_f8 = -velocity_y_f8;
            velocity_x_f4 *= static_cast<double>(0.2f);
            return;
        }
        if (field_190 == 1 || field_190 == 7) {
            field_378 = target_170->x_ec - x_ec;
            field_37c = target_170->y_f0 - y_f0;
            select_sequence(6);
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 0.0f;
            return;
        }
        if (OFFSTAGE())
            RETIRE();
        velocity_y_f8 -= 0.5;
        MOVE();
        break;
    case 1:
        field_114 = 1;
        rotation_12c += 15.0;
        if (color_a_113 <= 5)
            RETIRE();
        color_a_113 -= 5;
        velocity_y_f8 -= 0.5;
        MOVE();
        break;
    case 2:
        advance_six(0);
        scale_x_11c -= static_cast<double>(0.01f);
        scale_y_120 = scale_x_11c;
        if (color_a_113 <= 10)
            RETIRE();
        color_a_113 -= 10;
        color_g_111 -= 10;
        color_b_110 -= 10;
        break;
    case 3:
        scale_x_11c += static_cast<double>(0.02f);
        scale_y_120 = scale_x_11c;
        if (time_counter_144 > 0) {
            if (color_b_110 <= 20) {
                color_g_111 -= 20;
                color_b_110 -= 20;
            } else {
                if (color_a_113 <= 20)
                    RETIRE();
                color_g_111 = 0;
                color_b_110 = 0;
                color_a_113 -= 20;
            }
        }
        break;
    case 4:
        scale_x_11c += static_cast<double>(0.1f);
        scale_y_120 = scale_x_11c;
        if (time_counter_144 >= 0) {
            if (color_b_110 >= 30) {
                color_g_111 -= 30;
                color_b_110 -= 30;
            } else {
                color_g_111 = 0;
                color_b_110 = 0;
            }
            if (color_a_113 < 25)
                RETIRE();
            color_a_113 -= 25;
        }
        break;
    case 6:
        scale_x_11c *= static_cast<double>(0.98f);
        scale_y_120 = scale_x_11c;
        if (color_a_113 < 8)
            RETIRE();
        color_a_113 -= 8;
        color_b_110 -= 8;
        color_g_111 -= 8;
        break;
    }
    FINISH();
}
case AliceObjectAction910: {
    if (sequence_index_13e <= 4 && (owner_398->check_469ef0() || health_184 < 0)) {
        owner_398->story_doll_count_89a -= 1;
        select_sequence(5);
        return;
    }
    if (sequence_index_13e == 0) {
        if (related_39c) {
            FOLLOW_ORBIT();
            rotation_12c += 20.0;
            params_35c[0] += field_37c;
            field_37c -= 0.5;
            if (field_37c <= 1.0f)
                field_37c = 1.0f;
            params_35c[1] += field_378;
            field_378 -= 1.0;
            if (field_378 < 0.0f)
                field_378 = 0.0f;
            if (time_counter_144 == 60) {
                rotation_12c = 0.0f;
                select_sequence(4);
                byte_358 = 1;
                return;
            }
        } else {
            select_sequence(5);
            owner_398->story_doll_count_89a -= 1;
            return;
        }

    }
    if (sequence_index_13e == 1) {
        if (related_39c) {
        FOLLOW_ORBIT();
        if (related_39c->word_36c == 2) {
            next_sequence_block();
            return;
        }
        params_35c[0] += 1.0;
    } else {
            select_sequence(5);
            owner_398->story_doll_count_89a -= 1;
            return;
        }
}
    if (sequence_index_13e == 2) {
        if (!related_39c) {
            select_sequence(5);
            owner_398->story_doll_count_89a -= 1;
            return;
        }

            FOLLOW_ORBIT();
            if (related_39c->word_36e == 2) {
                next_sequence_block();
                rotation_12c = related_39c->params_35c[0];
                byte_194 = 1;
                field_190 = 0;
                float packet[3] = {rotation_12c, 0.0f, 7.0f};
                spawn_parented(AliceObjectAction910, x_ec, y_f0, facing_104, 1, packet, 3);
                return;
            }
            params_35c[0] += 1.0;
            rotation_12c += 40.0;
        
    }
    if (sequence_index_13e == 3) {
        advance_six(0);
        if (related_39c) {
        facing_104 = related_39c->facing_104;
        rotation_12c = related_39c->params_35c[0];
        x_ec = static_cast<float>(
            lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] +
            related_39c->x_ec);
        y_f0 = static_cast<float>(
            lookup_orientation_sine_quantized_abs(-params_35c[0]) * params_35c[1] +
            related_39c->y_f0);
        if (related_39c->word_36c == 3) {
            next_sequence_block();
            return;
        }
    } else {
            select_sequence(5);
            owner_398->story_doll_count_89a -= 1;
            return;
        }
}
    if (sequence_index_13e == 4) {
        rotation_12c += 20.0;
        if (rotation_12c > 360.0f)
            rotation_12c = 360.0f;
        if (!related_39c) {
            select_sequence(5);
            owner_398->story_doll_count_89a -= 1;
            return;
        }

        FOLLOW_ORBIT();
        if (related_39c->word_36c == 1) {
            select_sequence(2);
            return;
        }
        params_35c[0] += 1.0;
    }
    if (sequence_index_13e == 5) {
        SPEED_LIMIT5();
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if (sequence_index_13e == 6 && update_from_owner_and_target(5))
        return;
    if (sequence_index_13e == 7) {
        if (!related_39c || related_39c->sequence_index_13e != 3) {
            next_sequence_block();
            return;
        }
        facing_104 = related_39c->facing_104;
        rotation_12c = related_39c->rotation_12c;
        x_ec = related_39c->x_ec;
        y_f0 = related_39c->y_f0;
    }
    if (sequence_index_13e == 9) {
        if (owner_398->check_469ef0())
            RETIRE();
        if (word_36c == 0) {
            if (++word_36e >= 90) {
                word_36c = 1;
                word_36e = 30;
            }
        }
        if (word_36c == 1) {
            if (--word_36e <= 0) {
                word_36c = 2;
                FACE_TARGET();
                turn_heading(0.0f, 180.0f, 100.0f);
                owner_398->dispatch_character_wave_handle(7);
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    params_35c[1] = 40.0f;
                    word_36e = 30;
                    break;
                case DifficultyHard:
                    params_35c[1] = 30.0f;
                    word_36e = 30;
                    break;
                case DifficultyNormal:
                    params_35c[1] = 20.0f;
                    word_36e = 30;
                    break;
                case DifficultyEasy:
                    params_35c[1] = 20.0f;
                    word_36e = 30;
                    break;
                }
            }
        }
        if (word_36c == 2) {
            if (--word_36e <= 0) {
                word_36c = 3;
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    word_36e = 120;
                    break;
                case DifficultyHard:
                    word_36e = 150;
                    break;
                case DifficultyNormal:
                    word_36e = 180;
                    break;
                case DifficultyEasy:
                    word_36e = 210;
                    break;
                }
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
            }
            if (params_35c[1] >= 10.0f)
                params_35c[1] -= 1.5;
            else {
                params_35c[1] -= 0.5;
                if (params_35c[1] < 0.0f)
                    params_35c[1] = 0.0f;
            }
            motion_004.set_components(params_35c[0], params_35c[1]);
        }
        if (word_36c == 3) {
            if (--word_36e <= 0) {
                word_36c = 1;
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    word_36e = 30;
                    break;
                case DifficultyHard:
                    word_36e = 45;
                    break;
                case DifficultyNormal:
                    word_36e = 60;
                    break;
                case DifficultyEasy:
                    word_36e = 60;
                    break;
                }
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
            }
        }
        MOVE();
    }
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
        sequence_index_13e == 9)
        --lifetime_34c;
    return;
}
case AliceObjectAction920: {
    if (sequence_index_13e <= 1 && (owner_398->check_469ef0() || health_184 < 0)) {
        owner_398->story_doll_count_89a -= 1;
        select_sequence(2);
        return;
    }
    if (sequence_index_13e == 0) {
        if (time_counter_144 >= 120) {
            rotation_12c = 0.0f;
            next_sequence_block();
            return;
        }
        rotation_12c += 20.0;
        SPIRAL_STEP();
    }
    if (sequence_index_13e == 1) {
        int limit;
        switch (g_battle_difficulty) {
        case DifficultyLunatic:
        case DifficultyHard:
            limit = 180;
            break;
        case DifficultyNormal:
            limit = 240;
            break;
        case DifficultyEasy:
            limit = 300;
            break;
        }
        if (time_counter_144 >= limit - 127) {
            field_114 = 3;
            unknown_118[2] = static_cast<unsigned char>((time_counter_144 - limit) * 2 - 2);
            unknown_118[0] = unknown_118[2];
            unknown_118[1] = unknown_118[2];
        }
        if (time_counter_144 >= limit) {
            float packet[3] = {0.0f, 0.1f, 4.0f};
            spawn_unparented(AliceObjectAction920, x_ec, y_f0, facing_104, 1, packet, 3);
            owner_398->dispatch_character_wave_handle(0x15);
            publish_battle_layout_scalar(6.0f);
            velocity_x_f4 = static_cast<float>(static_cast<double>(RF(10)) - 5.0);
            velocity_y_f8 =
                static_cast<float>(RF(50) * static_cast<double>(0.1f) + 12.5);
            field_114 = 1;
            select_sequence(3);
            return;
        }
        rotation_12c = 0.0f;
        SPIRAL_STEP();
    }
    if (sequence_index_13e == 2) {
        SPEED_LIMIT5();
        velocity_y_f8 -= 0.5;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
        MOVE();
    }
    if (sequence_index_13e == 3) {
        velocity_y_f8 -= 0.5;
        rotation_12c += 30.0;
        if (color_a_113 < 10)
            RETIRE();
        color_a_113 -= 20;
        MOVE();
    }
    if (sequence_index_13e == 4) {
        if (word_36c == 0) {
            advance_six(0);
            advance_phase(3);
            scale_x_11c = params_35c[1] + scale_x_11c;
            scale_y_120 = scale_x_11c;
            params_35c[1] *= static_cast<double>(0.92f);
            if (byte_194 == 0 || owner_398->check_469ef0() || time_counter_144 > word_36e) {
                byte_194 = 0;
                word_36c = 1;
            }
        } else {
            byte_194 = 0;
            scale_x_11c *= static_cast<double>(0.98f);
            scale_y_120 = scale_x_11c;
            if (color_a_113 < 7)
                RETIRE();
            color_a_113 -= 7;
            color_g_111 -= 7;
            color_b_110 -= 7;
        }
    }
    if (sequence_index_13e == 5) {
        scale_x_11c = params_35c[1] + scale_x_11c;
        scale_y_120 = scale_x_11c;
        params_35c[1] *= static_cast<double>(0.92f);
        if (params_35c[1] < 0.05f)
            params_35c[1] = 0.05f;
        if (color_a_113 < 7)
            RETIRE();
        color_a_113 -= 7;
        color_g_111 -= 7;
        color_b_110 -= 7;
    }
    if (sequence_index_13e == 6) {
        scale_x_11c += static_cast<double>(0.01f);
        scale_y_120 = scale_x_11c;
        params_35c[1] *= static_cast<double>(0.92f);
        if (params_35c[1] < 0.05f)
            params_35c[1] = 0.05f;
        motion_004.set_components(params_35c[0], params_35c[1]);
        rotation_12c = field_378 + rotation_12c;
        if (color_a_113 < 7)
            RETIRE();
        color_a_113 -= 7;
        color_g_111 -= 7;
        color_b_110 -= 7;
        MOVE();
    }
    FINISH();
}
case AliceObjectAction930: {
    switch (sequence_index_13e) {
    case 0:
        rotation_12c += 20.0;
        if (rotation_12c > 360.0f)
            rotation_12c -= 360.0;
        velocity_x_f4 -= static_cast<double>(0.4f);
        if (velocity_x_f4 < 0.0f)
            velocity_x_f4 = 0.0f;
        if (time_counter_144 >= 30) {
            next_sequence_block();
            return;
        }
        MOVE();
        break;
    case 1:
        rotation_12c += 20.0;
        if (rotation_12c > 360.0f)
            rotation_12c = 360.0f;
        if (time_counter_144 >= 20) {
            next_sequence_block();
            return;
        }
        velocity_x_f4 -= 0.5;
        if (velocity_x_f4 < 0.0f)
            velocity_x_f4 = 0.0f;
        break;
    case 2:
        if (time_counter_144 >= 30) {
            next_sequence_block();
            owner_398->dispatch_character_wave_handle(0x24);
            owner_398->publish_battle_layout_scalar(10.0f);
            return;
        }
        velocity_x_f4 -= 0.5;
        if (velocity_x_f4 < 0.0f)
            velocity_x_f4 = 0.0f;
        break;
    case 3:
        scale_x_11c += 0.5;
        if (scale_x_11c > 4.0f) {
            scale_x_11c = 1.0f;
            scale_y_120 = 1.0f;
            next_sequence_block();
            return;
        }
        scale_y_120 = scale_x_11c;
        break;
    case 4:
        if (time_counter_144 >= 90) {
            field_378 = x_ec;
            field_37c = y_f0;
            next_sequence_block();
            return;
        }
        break;
    case 5: {
        if (owner_398->check_469ef0()) {
            RING_BURST();
            RETIRE();
        }
        field_378 += (640.0 - field_378) * static_cast<double>(0.02f);
        field_37c += (300.0 - field_37c) * static_cast<double>(0.02f);
        params_35c[0] += 1.0;
        if (params_35c[0] > 360.0f)
            params_35c[0] -= 360.0;
        float orbit_x = static_cast<float>(
            lookup_orientation_cosine_quantized_abs(-params_35c[0]) * params_35c[1] + field_378);
        float orbit_y = static_cast<float>(
            lookup_orientation_sine_quantized_abs(-params_35c[0]) *
                (params_35c[1] * static_cast<double>(0.3f)) + field_37c);
        if (lookup_orientation_sine_quantized_abs(-params_35c[0]) > 0.0f)
            facing_104 = 1;
        else
            facing_104 = -1;
        ROAM_STEER();
        if (owner_398->word_7d0 == 1) {
            if (x_ec > target_170->x_ec)
                facing_104 = -1;
            else
                facing_104 = 1;
            select_sequence(6);
            return;
        }
        if (owner_398->word_7d0 != 2) {
            x_ec = velocity_x_f4 + x_ec;
            y_f0 = velocity_y_f8 + y_f0;
            break;
        }
        select_sequence(9);
        return;
    }
    case 6:
    case 7:
    case 8: {
        if (owner_398->check_469ef0()) {
            RING_BURST();
            RETIRE();
        }
        ROAM_CENTER();
        ROAM_STEER();
        if (sequence_index_13e == 6) {
            SPARK_TRAIL();
            if (time_counter_144 >= 60) {
                float packet[3] = {0.0f, 0.0f, 1.0f};
                if (g_battle_difficulty == DifficultyHard)
                    packet[2] = 2.0f;
                else if (g_battle_difficulty == DifficultyLunatic)
                    packet[2] = 3.0f;
                spawn_parented(
                    931,
                    static_cast<float>(facing_104 * frame_data_158->offset_x_98 + x_ec),
                    static_cast<float>(y_f0 - frame_data_158->offset_y_9c),
                    facing_104, 1, packet, 3);
                next_sequence_block();
                word_36c = 0;
                return;
            }
        }
        if (sequence_index_13e == 7) {
            int limit;
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                limit = 180;
                break;
            case DifficultyHard:
                limit = 120;
                break;
            case DifficultyNormal:
                limit = 80;
                break;
            case DifficultyEasy:
                limit = 40;
                break;
            }
            if (time_counter_144 >= limit)
                word_36c = 1;
            if (time_counter_144 >= 180) {
                next_sequence_block();
                return;
            }
        }
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
        break;
    }
    case 9:
    case 10:
    case 11: {
        if (owner_398->check_469ef0()) {
            RING_BURST();
            RETIRE();
        }
        ROAM_CENTER();
        ROAM_STEER();
        if (sequence_index_13e == 9) {
            SPARK_TRAIL();
            if (time_counter_144 >= 60) {
                next_sequence_block();
                word_36c = 0;
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    word_36e = 15;
                    word_370 = 6;
                    break;
                case DifficultyHard:
                    word_36e = 15;
                    word_370 = 5;
                    break;
                case DifficultyNormal:
                    word_36e = 20;
                    word_370 = 4;
                    break;
                case DifficultyEasy:
                    word_36e = 30;
                    word_370 = 3;
                    break;
                }
                return;
            }
        }
        if (sequence_index_13e == 10) {
            if (time_counter_144 % word_36e == 0 && word_370 > 0) {
                float packet[3] = {
                    static_cast<float>(RF(360)),
                    static_cast<float>(RF(70) * static_cast<double>(0.1f) + 8.0), 0.0f};
                spawn_unparented(932, x_ec, y_f0, facing_104, -1, packet, 3);
                owner_398->dispatch_character_wave_handle(3);
                word_370 -= 1;
            }
            if (time_counter_144 >= 150) {
                next_sequence_block();
                return;
            }
        }
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
        break;
    }
    case 16:
        if (color_a_113 < 3)
            RETIRE();
        color_a_113 -= 3;
        color_b_110 -= 3;
        color_g_111 -= 3;
        MOVE();
        break;
    }
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
        sequence_index_13e == 9) {
        select_sequence(5);
        return;
    }
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
        sequence_index_13e == 12) {
        select_sequence(5);
        return;
    }
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
        sequence_index_13e == 16)
        select_sequence(5);
    return;
}
case AliceObjectAction931: {
    if (sequence_index_13e >= 1 && sequence_index_13e <= 3) {
        if (owner_398->check_469ef0() && word_36c <= 1)
            RETIRE();
        if (word_36c <= 1 && related_39c && related_39c->sequence_index_13e != 7)
            word_36c = 2;
        if (word_36c == 0) {
            if (related_39c) {
                SNAP_TO_MUZZLE();
            } else {
                word_36c = 2;
            }
            scale_y_120 += static_cast<double>(0.15f);
            if (scale_y_120 > 1.0f) {
                scale_y_120 = 1.0f;
                word_36c = 1;
                byte_194 = 20;
                return;
            }
        }
        if (word_36c == 1) {
            if (time_counter_144 % 2 == 0) {
                float packet[3] = {0.0f, 0.0f, 7.0f};
                spawn_parented(AliceObjectAction931,
                               static_cast<float>(facing_104 * static_cast<double>(RF(960)) + x_ec),
                               y_f0, facing_104, 1, packet, 3);
            }
            if (related_39c) {
                SNAP_TO_MUZZLE();
                if (related_39c->word_36c == 1)
                    word_36c = 2;
            } else {
                word_36c = 2;
            }
            advance_six(0);
            if (field_190 != 0 && ++word_36e >= 3) {
                word_36e = 0;
                field_190 = 0;
            }
        }
        if (word_36c == 2) {
            byte_194 = 0;
            scale_y_120 *= static_cast<double>(0.85f);
            if (scale_y_120 <= 0.01f)
                RETIRE();
        }
    }
    if (sequence_index_13e == 5) {
        if (word_36c == 0) {
            if (!related_39c)
                RETIRE();
            x_ec = related_39c->x_ec;
            y_f0 = related_39c->y_f0;
            if (related_39c->word_36c == 2)
                word_36c = 1;
            scale_x_11c = static_cast<float>(
                (time_counter_144 & 2) * static_cast<double>(0.2f) + 1.0);
            scale_y_120 = scale_x_11c;
            if (owner_398->check_469ef0())
                RETIRE();
        }
        if (word_36c == 1) {
            scale_x_11c *= static_cast<double>(0.85f);
            scale_y_120 = scale_x_11c;
            if (scale_x_11c < 0.02f)
                RETIRE();
        }
    }
    if (sequence_index_13e == 7) {
        scale_x_11c += static_cast<double>(0.05f);
        scale_y_120 = scale_x_11c;
        rotation_12c += 30.0;
        if (related_39c)
            y_f0 = related_39c->y_f0;
        if (owner_398->check_469ef0())
            RETIRE();
        if (color_a_113 < 10)
            RETIRE();
        color_a_113 -= 10;
        color_g_111 -= 10;
        color_b_110 -= 10;
        x_ec = static_cast<float>(static_cast<double>(25 * facing_104) + x_ec);
        if (x_ec > 1380.0f || x_ec < -100.0)
            RETIRE();
    }
    FINISH();
}
case AliceObjectAction932: {
    if (sequence_index_13e <= 2 && (owner_398->check_469ef0() || health_184 < 0)) {
        select_sequence(3);
        return;
    }
    if (sequence_index_13e == 0) {
        rotation_12c += 30.0;
        if (time_counter_144 >= 120) {
            next_sequence_block();
            byte_358 = -1;
            if (x_ec - owner_398->x_ec > 0.0)
                facing_104 = -1;
            else
                facing_104 = 1;
            owner_398->dispatch_character_wave_handle(8);
            turn_heading(0.0f, 180.0f, 100.0f);
            rotation_12c = 0.0f;
            return;
        }
        motion_004.set_components(params_35c[0], params_35c[1]);
        params_35c[1] *= static_cast<double>(0.95f);
        MOVE();
    }
    if (sequence_index_13e == 1) {
        if (time_counter_144 == 0) {
            float packet[3] = {0.0f, 0.0f, 5.0f};
            spawn_parented(AliceObjectAction932, x_ec, y_f0, facing_104, 1, packet, 3);
        }
        advance_six(0);
        if (field_190 != 0 && ++word_36c >= 4) {
            word_36c = 0;
            field_190 = 0;
        }
        motion_004.set_components(params_35c[0], params_35c[1]);
        params_35c[1] += 0.2f;
        if (params_35c[1] >= 15.0)
            params_35c[1] = 15.0f;
        MOVE();
        if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -300.0f)
            RETIRE();
    }
    if (sequence_index_13e == 3) {
        SPEED_LIMIT5();
        velocity_y_f8 -= 0.5;
        x_ec = velocity_x_f4 + x_ec;
        y_f0 = velocity_y_f8 + y_f0;
        rotation_12c += 15.0;
        if (color_a_113 < 20)
            RETIRE();
        color_a_113 -= 20;
    }
    if (sequence_index_13e == 5) {
        rotation_12c += 25.0;
        if (!related_39c)
            RETIRE();
        if (related_39c->sequence_index_13e != 1) {
            if (color_a_113 < 20)
                RETIRE();
            scale_x_11c += static_cast<double>(0.1f);
            color_a_113 -= 20;
            color_r_112 -= 20;
            color_g_111 -= 20;
        } else {
            x_ec = related_39c->x_ec;
            y_f0 = related_39c->y_f0;
            scale_x_11c += static_cast<double>(0.1f);
            if (scale_x_11c > 3.0f)
                scale_x_11c = 2.5f;
            scale_y_120 = scale_x_11c;
            if (color_a_113 <= 225)
                color_a_113 += 30;
            else
                color_a_113 = 255;
        }
    }
    FINISH();
}
case AliceObjectAction933: {
    switch (sequence_index_13e) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        params_35c[1] *= static_cast<double>(0.95f);
        scale_x_11c *= static_cast<double>(0.98f);
        scale_y_120 = scale_x_11c;
        rotation_12c = field_378 + rotation_12c;
        if (owner_398->check_469ef0())
            word_36c = 2;
        if (word_36c == 0) {
            if (color_a_113 <= 240) {
                color_a_113 += 15;
            } else {
                color_a_113 = 255;
                word_36c = 1;
            }
            ORBIT_XY();
        }
        if (word_36c == 1) {
            ++word_36e;
            ORBIT_XY();
            word_36c = 2;
        }
        if (word_36c == 2) {
            ORBIT_XY();
            if (color_a_113 <= 5)
                RETIRE();
            color_a_113 -= 5;
        }
        break;
    }
    FINISH();
}
case AliceObjectAction940: {
    if (sequence_index_13e >= 6 && sequence_index_13e <= 11) {
        if (y_f0 > 30.0) {
            velocity_y_f8 -= static_cast<double>(0.01f);
            if (velocity_y_f8 <= -1.5f)
                velocity_y_f8 = -1.5f;
        } else {
            velocity_y_f8 += static_cast<double>(0.01f);
            if (velocity_y_f8 >= 1.5f)
                velocity_y_f8 = 1.5f;
        }
        if (target_170->health_184 > 0)
            owner_398->word_88a -= 1;
        if (owner_398->word_88a <= 0) {
            owner_398->word_888 -= 1;
            owner_398->word_88a = 60;
            if (owner_398->word_888 >= 0 && owner_398->word_888 <= 9) {
                owner_398->dispatch_indexed_event_member(0x4a);
                float packet[3] = {0.0f, 0.0f, 6.0f};
                spawn_unparented(1203, 320.0f, 130.0f, 1, 3, packet, 3);
            }
        }
        if (owner_398->word_888 <= 0) {
            owner_398->publish_battle_layout_scalar(3.0f);
            if (++word_372 >= word_374) {
                float packet[3] = {0.0f, 0.0f, 0.0f};
                spawn_unparented(AliceObjectAction942,
                                 static_cast<float>(x_ec + 150.0 - RF(300)),
                                 static_cast<float>(RF(500) + y_f0), facing_104, 1, packet, 3);
                word_374 -= 3;
                if (word_374 <= 10)
                    word_374 = 10;
                word_372 = 0;
            }
            if (owner_398->word_888 <= -8) {
                owner_398->dispatch_character_wave_handle(0x15);
                RETIRE();
            }
        }
    }
    switch (sequence_index_13e) {
    case 5:
        if (word_36c == 0) {
            scale_x_11c += static_cast<double>(0.005f);
            scale_y_120 = scale_x_11c;
            if (scale_x_11c >= 1.0f) {
                scale_x_11c = 1.0f;
                scale_y_120 = 1.0f;
                word_36c = 1;
                time_counter_144 = 0;
            } else if (time_counter_144 % 15 == 0) {
                BOSS_RING(12.0f, 30.0, 10.0);
            }
            if (unknown_118[2] > 1) {
                unknown_118[2] -= 2;
                unknown_118[1] = unknown_118[2];
                unknown_118[0] = unknown_118[2];
            } else {
                field_114 = 0;
            }
        }
        if (word_36c == 1 && time_counter_144 >= 30) {
            owner_398->word_888 = 60;
            owner_398->word_88a = 60;
            next_sequence_block();
            field_380 = target_170->x_ec;
            return;
        }
        break;
    case 6:
        velocity_x_f4 = static_cast<float>(
            (field_380 - x_ec) * static_cast<double>(0.05f) * facing_104);
        break;
    case 7:
        velocity_x_f4 = static_cast<float>(
            (field_380 - x_ec) * static_cast<double>(0.05f) * facing_104);
        switch (g_battle_difficulty) {
        case DifficultyLunatic:
            word_36c = 60;
            break;
        case DifficultyHard:
            word_36c = 90;
            break;
        case DifficultyNormal:
            word_36c = 120;
            break;
        case DifficultyEasy:
            word_36c = 150;
            break;
        }
        if (owner_398->word_888 <= 10)
            word_36c = static_cast<short>(word_36c * static_cast<double>(0.4f));
        else if (owner_398->word_888 <= 30)
            word_36c = static_cast<short>(word_36c * static_cast<double>(0.55f));
        else if (owner_398->word_888 <= 40)
            word_36c = static_cast<short>(word_36c * static_cast<double>(0.675f));
        else if (owner_398->word_888 <= 50)
            word_36c = static_cast<short>(word_36c * static_cast<double>(0.8f));
        if (time_counter_144 >= word_36c) {
            next_sequence_block();
            return;
        }
        break;
    case 8:
        velocity_x_f4 = 0.0f;
        break;
    case 9:
        switch (g_battle_difficulty) {
        case DifficultyLunatic:
            word_36c = 20;
            break;
        case DifficultyHard:
            word_36c = 25;
            break;
        case DifficultyNormal:
            word_36c = 30;
            break;
        case DifficultyEasy:
            word_36c = 35;
            break;
        }
        if (owner_398->word_888 <= 15)
            word_36c = static_cast<short>(word_36c * static_cast<double>(0.1f));
        else if (owner_398->word_888 <= 35)
            word_36c = static_cast<short>(word_36c * static_cast<double>(0.3f));
        else if (owner_398->word_888 <= 45)
            word_36c = static_cast<short>(word_36c * 0.5);
        else if (owner_398->word_888 <= 55)
            word_36c = static_cast<short>(word_36c * 0.75);
        if (time_counter_144 >= word_36c) {
            next_sequence_block();
            return;
        }
        break;
    case 11:
        if (owner_398->word_888 >= 1 && target_170->health_184 > 0) {
            field_380 = target_170->x_ec;
            select_sequence(6);
            return;
        }
        break;
    }
    MOVE();
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
        sequence_index_13e == 7) {
        float packet[3];
        if (word_374 == 0) {
            packet[0] = static_cast<float>(RF(45));
            word_374 = 1;
        } else {
            packet[0] = static_cast<float>(RF(45) + 40.0);
            word_374 = 0;
        }
        packet[1] = 1.0f;
        packet[2] = 1.0f;
        spawn_parented(AliceObjectAction941, target_170->x_ec,
                       static_cast<float>(target_170->y_f0 + 100.0), facing_104, 1, packet, 3);
        packet[2] = 1.0f;
        spawn_parented(AliceObjectAction941, target_170->x_ec,
                       static_cast<float>(target_170->y_f0 + 100.0),
                       static_cast<unsigned char>(-facing_104), 1, packet, 3);
    }
    if (sequence_index_13e == 8) {
        if (frame_timer_142 == 0 && frame_index_140 == 1) {
            owner_398->dispatch_character_wave_handle(0x26);
            BOSS_RING(20.0f, 18.0, 17.5);
        }
        if (frame_timer_142 == 0 && frame_index_140 == 2) {
            if (owner_398->word_888 <= 20) {
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    word_36e = 40;
                    break;
                case DifficultyHard:
                    word_36e = 20;
                    break;
                case DifficultyNormal:
                    word_36e = 10;
                    break;
                case DifficultyEasy:
                    word_36e = 0;
                    break;
                }
                BOSS_SHOWER();
                return;
            }
            if (owner_398->word_888 <= 40) {
                switch (g_battle_difficulty) {
                case DifficultyLunatic:
                    word_36e = 20;
                    break;
                case DifficultyHard:
                    word_36e = 10;
                    break;
                case DifficultyNormal:
                    word_36e = 5;
                    break;
                case DifficultyEasy:
                    word_36e = 0;
                    break;
                }
                BOSS_SHOWER();
            }
        }
    }
    return;
}
case AliceObjectAction941: {
    switch (sequence_index_13e) {
    case 0:
        rotation_12c = field_378 + rotation_12c;
        field_378 *= static_cast<double>(0.98f);
        scale_x_11c += static_cast<double>(0.03f);
        scale_y_120 = scale_x_11c;
        if (color_a_113 < 8)
            RETIRE();
        color_a_113 -= 6;
        motion_004.set_components(params_35c[0], params_35c[1]);
        velocity_y_f8 *= static_cast<double>(0.15f);
        break;
    case 1:
        scale_x_11c = params_35c[1] + scale_x_11c;
        params_35c[1] *= static_cast<double>(0.97f);
        scale_y_120 *= static_cast<double>(0.99f);
        if (!related_39c)
            RETIRE();
        if (related_39c->sequence_index_13e == 11)
            RETIRE();
        if (related_39c->sequence_index_13e == 8 && related_39c->frame_index_140 == 2) {
            float packet[3] = {rotation_12c, 0.0f, 2.0f};
            if (g_battle_difficulty == DifficultyHard)
                packet[2] = 3.0f;
            else if (g_battle_difficulty == DifficultyLunatic)
                packet[2] = 4.0f;
            spawn_unparented(AliceObjectAction941, x_ec, y_f0, facing_104, 1, packet, 3);
            RETIRE();
        }
        break;
    case 2:
    case 3:
    case 4:
        scale_x_11c += static_cast<double>(0.02f);
        if (time_counter_144 >= 10) {
            byte_194 = 0;
            scale_y_120 *= static_cast<double>(0.98f);
            if (color_a_113 < 5)
                RETIRE();
            color_a_113 -= 5;
        }
        break;
    case 5:
        if (owner_398->word_888 <= 0)
            word_36c = 1;
        if (word_36c == 0 &&
            (time_counter_144 >= 180 || byte_194 <= 0)) {
            word_36c = 1;
            byte_194 = 0;
        }
        if (word_36c == 1) {
            scale_x_11c *= static_cast<double>(0.95f);
            scale_y_120 = scale_x_11c;
            if (color_a_113 < 5)
                RETIRE();
            color_a_113 -= 5;
        }
        break;
    }
    MOVE();
    FINISH();
}
case AliceObjectAction942: {
    switch (sequence_index_13e) {
    case 2:
        rotation_12c = field_378 + rotation_12c;
        field_378 *= static_cast<double>(0.995f);
        scale_x_11c += static_cast<double>(0.01f);
        scale_y_120 = scale_x_11c;
        params_35c[1] *= static_cast<double>(0.97f);
        if (params_35c[1] <= 1.0f)
            params_35c[1] = 1.0f;
        if (color_a_113 < 7)
            RETIRE();
        color_a_113 -= 7;
        color_g_111 -= 7;
        color_b_110 -= 7;
        motion_004.set_components(params_35c[0], params_35c[1]);
        break;
    case 1:
        scale_x_11c = params_35c[1] + scale_x_11c;
        scale_y_120 = scale_x_11c;
        params_35c[1] = 0.1455f;
        if (color_a_113 < 6)
            RETIRE();
        color_a_113 -= 6;
        color_g_111 -= 6;
        color_b_110 -= 6;
        break;
    case 0:
        if (time_counter_144 >= 10) {
            scale_x_11c *= static_cast<double>(0.98f);
            scale_y_120 = scale_x_11c;
            if (color_a_113 < 6)
                RETIRE();
            color_a_113 -= 6;
            color_g_111 -= 6;
            color_b_110 -= 6;
        }
        break;
    }
    MOVE();
    FINISH();
}
case AliceObjectAction970: {
    switch (sequence_index_13e) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        params_35c[1] *= static_cast<double>(0.95f);
        scale_x_11c *= static_cast<double>(0.98f);
        scale_y_120 = scale_x_11c;
        rotation_12c = field_378 + rotation_12c;
        if (owner_398->check_469ef0())
            word_36c = 2;
        if (word_36c == 0) {
            if (color_a_113 <= 240) {
                color_a_113 += 15;
            } else {
                color_a_113 = 255;
                word_36c = 1;
            }
            ORBIT_XY();
        }
        if (word_36c == 1) {
            ++word_36e;
            ORBIT_XY();
            word_36c = 2;
        }
        if (word_36c == 2) {
            ORBIT_XY();
            if (color_a_113 <= 5)
                RETIRE();
            color_a_113 -= 5;
        }
        break;
    }
    FINISH();
}
case FighterObjectParticle: {
update_ping_pong_motion();FINISH();

}
case FighterObjectGuardBarrier: {

    if(sequence_index_13e==0) {

        if (owner_398->action_id_13c > FighterCrouchingGuardFirst - 1 && owner_398->action_id_13c < FighterAirGuard) {
            x_ec =
                static_cast<float>(static_cast<double>(60 * facing_104) + owner_398->x_ec);
            y_f0 = static_cast<float>(owner_398->y_f0 + 60.0);
        }
        if (owner_398->action_id_13c > FighterHitReactionLast && owner_398->action_id_13c < FighterCrouchingGuardFirst) {
            x_ec =
                static_cast<float>(static_cast<double>(60 * facing_104) + owner_398->x_ec);
            y_f0 = static_cast<float>(owner_398->y_f0 + 110.0);
        }
        if (owner_398->action_id_13c == FighterAirGuard) {
            x_ec =
                static_cast<float>(static_cast<double>(60 * facing_104) + owner_398->x_ec);
            y_f0 = static_cast<float>(owner_398->y_f0 + 100.0);
        }
        if (owner_398->action_id_13c < FighterStandingGuardFirst || owner_398->action_id_13c > FighterAirGuard) {
            next_sequence_block();
            owner_398->byte_7f5 = 0;
        }
    }
    if(sequence_index_13e==1) {if(color_a_113<10) RETIRE();color_g_111-=10;color_b_110-=10;color_a_113-=10;}FINISH();

}
case FighterObjectStoryCarrier: {
    short phase = sequence_index_13e;
    switch (phase) {
    case 0:
        velocity_y_f8 -= static_cast<double>(0.3f);
        if (static_cast<double>(y_f0) + velocity_y_f8 <= stage_surface_height()) {
            owner_398->story_effect_phase_done_86c = 1;
            y_f0 = stage_surface_height();
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 0.0f;
            gravity_100 = 0.0f;
            select_sequence(1);
            return;
        }
        break;
    case 2:
        if (owner_398->story_effect_resume_requested_86e == 1) {
            next_sequence_block();
            facing_104 = 1;
            return;
        }
        break;
    case 3:
    case 4:
        if (phase >= 4)
            velocity_y_f8 -= gravity_100;
        break;
    }
    MOVE();
    if (advance_frame())
        --lifetime_34c;
    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
        sequence_index_13e == 4) {
        velocity_x_f4 = 15.0f;
        velocity_y_f8 = 15.0f;
        gravity_100 = 0.2f;
    }
    return;
}
default:
    update_default_action();
    return;
}
}

namespace th105 {
}

} // namespace th123
