// TH123 JP 1.10a Reimu object update at 0x004B1070.
#include "ReimuObjectUpdate.hpp"

namespace th123 {
static __forceinline void grow(float& x,float& y,float k){x+=k;y+=k;}
static __forceinline void shrink(float& x,float& y,float k){x-=k;y-=k;}

enum ReimuUpdateConstants {
    CROSSING_SHOT = 2,
    DifficultyEasy = 0,
    DifficultyHard = 2,
    DifficultyLunatic = 3,
    DifficultyNormal = 1,
    EDGE_FLASH = 3,
    EFFECT_FOLLOW_GETUP = 3,
    EFFECT_FOLLOW_TUMBLE = 0,
    EFFECT_WAIT_ON_STAGE = 1,
    FighterAirAttack2A = 308,
    FighterAirAttackA = 306,
    FighterAirGuard = 158,
    FighterAirGuardCrush = 145,
    FighterAirHit = 70,
    FighterAirHitBlownBackGroundBounce = 88,
    FighterAirRecoverBackward = 181,
    FighterAirRecoverForward = 180,
    FighterAttack6A = 302,
    FighterCrouchingGuardFirst = 154,
    FighterGetUp = 199,
    FighterGetUpBack = 198,
    FighterGetUpForward = 197,
    FighterGroundImpact = 97,
    FighterHeldDazed = 100,
    FighterHeldRangeEnd = 112,
    FighterHitReactionLast = 149,
    FighterObjectGuardBarrier = 998,
    FighterObjectParticle = 980,
    FighterObjectStoryCarrier = 999,
    FighterSpellActionFirst = 600,
    FighterStandingGuardFirst = 150,
    FighterStoryReturnRight = 796,
    FighterStorySpellDeclare = 770,
    INNER_BOUNDARY = 0,
    KNOCKDOWN_EFFECT = 951,
    OUTER_BOUNDARY = 1,
    RELEASE_SEVEN_ORB_SPELL = 669,
    ReimuLevelJoochijin = 9,
    ReimuObjectFuumaAkuuketsu = 821,
    ReimuObjectHakureiAmulet = 810,
    ReimuObjectHappouKibakujin = 856,
    ReimuObjectJoochijin = 817,
    ReimuObjectKeibakujin = 816,
    ReimuObjectKeiseijin = 815,
    ReimuObjectMeijuAntou = 858,
    ReimuObjectMelee = 848,
    ReimuObjectMusouFuuinA = 853,
    ReimuObjectMusouFuuinB = 890,
    ReimuObjectMusouMyouju = 850,
    ReimuObjectMusouMyoujuChild = 891,
    ReimuObjectOnmyouHougyoku = 852,
    ReimuObjectOnmyouKishinGyoku = 859,
    ReimuObjectSetsunaAkuuketsu = 822,
    ReimuObjectShot2B = 807,
    ReimuObjectShot2C = 808,
    ReimuObjectShotB = 800,
    ReimuObjectShotC = 801,
    ReimuObjectShoutenkyaku = 825,
    ReimuObjectSpreadAmulet = 812,
    ReimuObjectUnlistedSpell202 = 854,
    ReimuObjectUnlistedSpell204 = 851,
    ReimuObjectUnlistedSpell205 = 855,
    ReimuObjectUnlistedSpell216 = 866,
    ReimuObjectYoukaiBuster = 811,
    ReimuShinreiHoujuPattern = 740,
    ReimuSkillJoochijin = 530,
    ReimuSkillKeibakujin = 525,
    ReimuSkillShouchiShoutenkyaku = 565,
    ReimuSkillShoutenkyaku = 560,
    ReimuSpellHappouKibakujin = 606,
    ReimuSpellOnmyouHougyoku = 609,
    ReimuSpellTenhaFuujinkyaku = 614,
    ReimuStoryObjectKyoukaiMikoA = 905,
    ReimuStoryObjectKyoukaiMikoB = 906,
    ReimuStoryObjectKyoukaiMikoC = 907,
    ReimuStoryObjectKyoukaiMikoD = 908,
    ReimuStoryObjectOdoruOnmyouDama = 901,
    ReimuStoryObjectShinreiHouju = 903,
    ReimuStoryObjectShinreiHoujuChild = 904,
    ReimuStoryObjectYakuyokeKigan = 900,
    SEVEN_ORB_OBJECT = 869,
    STORY_BOUNDARY_PATTERN = 902,
    ScatterOnOwnerAirHit = 1,
    ScatterOnOwnerHit = 0,
    SkillStrong = 1,
    SpawnParamDuration3 = 3,
    SpawnParamHeading = 0,
    SpawnParamHeading3 = 3,
    SpawnParamLimit3 = 3,
    SpawnParamOrdinal3 = 3,
    SpawnParamRadius1 = 1,
    SpawnParamSelector3 = 3,
    SpawnParamSpeed = 1,
    SpawnParamSpin1 = 1,
    SystemSoundBorderCrash = 38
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
#define random_float(limit) static_cast<float>(static_cast<unsigned>(selector_random_roll(limit)))

static __forceinline void retire_sequence_effect(ReimuObjectUpdateView &object)
{
    // TRANSITIONAL: keep the 801/811 retire pair distinct from action 800's tail.
    --object.lifetime_34c;
}

// Ordinary local exits preserve observed state330 write-before-x87-pop paths.

void ReimuObjectUpdateView::update_action_state()
{
    switch (action_id_13c) {
    case ReimuObjectShotB:
        if (field_190 == th123::CollisionClashOverpowered) {
            --lifetime_34c;
            return;
        }
        if (sequence_index_13e == 0 &&
                emit_repeated(ScatterOnOwnerHit, 0, 3)) {
            --lifetime_34c;
            return;
        }
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 0) {
            replace_secondary(993, 10.0f, 10, 1, 2);
            byte_194 = 1;
            word_36c = 0;
        }
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) {
            scale_x_11c = 2.0f;
            scale_y_120 = scale_x_11c;
        }
        if (sequence_index_13e == 0) {
            ++word_36c;
            rotation_12c = params_35c[SpawnParamHeading];
            motion_004.set_components(params_35c[SpawnParamHeading], static_cast<float>(
                    params_35c[SpawnParamSpeed] + word_36c * static_cast<double>(0.1f)));
        }
        if (sequence_index_13e < 2) {
            x_ec += static_cast<float>(facing_104) * velocity_x_f4;
            y_f0 += velocity_y_f8;
        }
        if (sequence_index_13e == 1) {
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
            scale_y_120 = static_cast<float>(scale_y_120 * static_cast<double>(0.65f));
            if (color_a_113 >= 5) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 5);
            } else {
                color_a_113 = 0;
                --lifetime_34c;
                return;
            }
        }
        if (sequence_index_13e == 2) {
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.4f));
            scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.4f));
            if (color_a_113 >= 25) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 25);
            } else {
                color_a_113 = 0;
                --lifetime_34c;
                return;
            }
        }
        if (field_190 != 0 && sequence_index_13e == 0) {
            release_secondary();
            next_sequence_block();
            float copied[3] = {-rotation_12c, 0.0f, 2.0f};
            owner_398->spawn_owned_object_via_manager(ReimuObjectShotB, x_ec, y_f0,
                    static_cast<unsigned char>(facing_104), 1,
                    (copied), 3);
            return;
        }
        if (x_ec > 1380.0 || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -120.0) {
            --lifetime_34c;
            return;
        }
        if (advance_frame())
            --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2)
            --lifetime_34c;
        return;


    case ReimuObjectShotC:
        if (x_ec > 1380.0 || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -240.0 ||
                field_190 == th123::CollisionClashOverpowered || (sequence_index_13e < 2 &&
                    emit_repeated(ScatterOnOwnerHit, 3, 8)))
            {
            --lifetime_34c;
            return;
        }
        rotation_12c = static_cast<float>(rotation_12c + 18.0);
        switch (sequence_index_13e) {
        case 0:
            motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
            if (scale_x_11c < 1.0) {
                scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
                scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.1f));
            } else {
                scale_x_11c = 1.0f;
                scale_y_120 = scale_x_11c;
                next_sequence_block();
            }
            break;
        case 1:
            params_35c[SpawnParamSpeed] = static_cast<float>(params_35c[SpawnParamSpeed] + static_cast<double>(0.35f));
            if (params_35c[SpawnParamSelector3] == 0.0f)
                word_374 = 1;
            if (word_374 == 0) {
                turn_heading(0.0f, 2.5f, 100.0f);
                if (time_counter_144 % 5 == 0) {
                    float copied[3] = {rotation_12c, 0.0f, 3.0f};
                    spawn_unparented(ReimuObjectShotC, x_ec, y_f0,
                            static_cast<unsigned char>(facing_104), 1,
                            copied, 3);
                }
            } else {
                turn_heading(0.0f, 0.5f, 100.0f);
            }
            motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
            if (field_190 != 0) {
                params_35c[SpawnParamSpeed] = 2.0f;
                ++word_370;
                if (advance_six(10)) {
                    select_sequence(2);
                    return;
                }
                if (field_190 == 0)
                    word_370 = 0;
                if (byte_194 == 0) {
                    select_sequence(2);
                    return;
                }
                if (word_370 > 5) {
                    word_370 = 0;
                    field_190 = 0;
                }
            }
            if (time_counter_144 > 60)
                next_sequence_block();
            break;
        case 2:
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = velocity_x_f4;
            if (color_a_113 >= 10) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 10);
                scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.15f));
                scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.15f));
            } else {
                color_a_113 = 0;
                --lifetime_34c;
            }
            break;
        case 3:
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = velocity_x_f4;
            if (color_a_113 >= 15) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 15);
                scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
                scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.1f));
            } else {
                color_a_113 = 0;
                --lifetime_34c;
            }
            break;
        }
        x_ec += static_cast<float>(facing_104) * velocity_x_f4;
        y_f0 += velocity_y_f8;
        if (advance_frame())
            --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) {
            retire_sequence_effect(*this);
            return;
        }
        return;


    case 804:
        if (field_190 == th123::CollisionClashOverpowered || (sequence_index_13e < 2 &&
                emit_repeated(ScatterOnOwnerHit, 0, 5)))
            {
            --lifetime_34c;
            return;
        }
        if (sequence_index_13e == 0) {
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0) {
                replace_secondary(993, 4.0f, 30, 1, 2);
                word_36c = 0;
            }
            rotation_12c = params_35c[SpawnParamHeading];
            motion_004.set_components(params_35c[SpawnParamHeading], 35.0f);
            advance_six(10);
            if (field_190 == th123::CollisionHitConfirm || field_190 == th123::CollisionHitObject) {
                motion_004.set_components(params_35c[SpawnParamHeading], 2.0f);
                ++word_36c;
                if (word_36c > 3) {
                    word_36c = 0;
                    field_190 = 0;
                }
            }
            if (field_190 == th123::CollisionGuardContact ||
                field_190 == th123::CollisionClashInterrupted) {
                select_sequence(2);
                byte_194 = 0;
                release_secondary();
                velocity_x_f4 = static_cast<float>(8.0 -
                    static_cast<float>(mt19937_next_u32() % 20u) * static_cast<double>(0.1f));
                velocity_y_f8 = static_cast<float>(
                    static_cast<float>(mt19937_next_u32() % 25u) * static_cast<double>(0.1f) + 5.0);
            }
        }
        if (sequence_index_13e == 1) {
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0) {
                replace_secondary(993, 4.0f, 30, 1, 2);
                word_36c = 0;
            }
            rotation_12c = params_35c[SpawnParamHeading];
            motion_004.set_components(params_35c[SpawnParamHeading], 35.0f);
            advance_six(10);
            if (field_190 == th123::CollisionGuardContact ||
                field_190 == th123::CollisionHitConfirm ||
                field_190 == th123::CollisionHitObject) {
                motion_004.set_components(params_35c[SpawnParamHeading], 2.0f);
                ++word_36c;
                if (word_36c > 3) {
                    word_36c = 0;
                    field_190 = 0;
                }
            }
            if ((field_190 == th123::CollisionGuardContact ||
                 field_190 == th123::CollisionClashInterrupted) &&
                static_cast<signed char>(byte_194) <= 0) {
                select_sequence(2);
                byte_194 = 0;
                release_secondary();
                velocity_x_f4 = static_cast<float>(8.0 -
                    static_cast<float>(mt19937_next_u32() % 20u) * static_cast<double>(0.1f));
                velocity_y_f8 = static_cast<float>(
                    static_cast<float>(mt19937_next_u32() % 25u) * static_cast<double>(0.1f) + 5.0);
            }
        }
        if (sequence_index_13e == 2) {
            velocity_y_f8 = static_cast<float>(velocity_y_f8 - 0.25);
            if (y_f0 + velocity_y_f8 < 0.0)
                velocity_y_f8 = -velocity_y_f8;
            rotation_12c = static_cast<float>(rotation_12c + 40.0);
            if (color_a_113 >= 5) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 5);
            } else {
                color_a_113 = 0;
                --lifetime_34c;
                return;
            }
        }
        if (sequence_index_13e < 2) {
            x_ec += static_cast<float>(facing_104) * velocity_x_f4;
            y_f0 += velocity_y_f8;
        }
        if (x_ec > 1380.0 || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -120.0)
            {
            --lifetime_34c;
            return;
        }
        if (advance_frame())
            --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2)
            --lifetime_34c;
        return;

    case ReimuObjectShot2B:
        if ((sequence_index_13e == 0 && emit_repeated(ScatterOnOwnerHit, 3, 10)) ||
                (sequence_index_13e == 1 && emit_repeated(ScatterOnOwnerHit, 0, 0)))
            {
            --lifetime_34c;
            return;
        }
        if (sequence_index_13e == 0 || sequence_index_13e == 1) {
            rotation_12c = static_cast<float>(rotation_12c + 10.0);
            if (advance_six(20))
                byte_194 = 0;
            if (time_counter_144 < 10 || static_cast<signed char>(byte_194) > 0) {
                velocity_x_f4 = 20.0f;
            } else {
                velocity_x_f4 = static_cast<float>(velocity_x_f4 - 1.5);
                if (velocity_x_f4 < 1.5f) {
                    velocity_x_f4 = 1.5f;
                    if (color_a_113 <= 15)
                        {
            --lifetime_34c;
            return;
        }
                    color_a_113 = static_cast<unsigned char>(color_a_113 - 15);
                    byte_194 = 0;
                }
            }
        }
        x_ec += static_cast<float>(facing_104) * velocity_x_f4;

advance_and_retire_on_completion:
        if (!advance_frame())
            return;
        {
            --lifetime_34c;
            return;
        }

    case ReimuObjectShot2C:
        if (sequence_index_13e == 0) {
            if (emit_repeated(ScatterOnOwnerAirHit, 2, 5))
                {
            --lifetime_34c;
            return;
        }
            velocity_y_f8 = 5.0f;
            rotation_12c = static_cast<float>(rotation_12c + 5.0);
            advance_six(0);
            if (time_counter_144 == 5 && y_f0 < 960.0) {
                float copied[3] = {0.0f, 0.0f, 0.0f};
                spawn_unparented(ReimuObjectShot2C, x_ec, static_cast<float>(y_f0 + 80.0),
                        static_cast<unsigned char>(facing_104), 1,
                        copied, 3);
                copied[2] = 1.0f;
                spawn_unparented(ReimuObjectShot2C, x_ec, static_cast<float>(y_f0 + 80.0),
                        static_cast<unsigned char>(facing_104), 1,
                        copied, 3);
            }
            if (time_counter_144 > 10) {
                if (color_a_113 > 15) {
                    color_a_113 = static_cast<unsigned char>(color_a_113 - 15);
                    byte_194 = 0;
                } else {
                    --lifetime_34c;
                    return;
                }
            }
        }
        if (sequence_index_13e == 1) {
            velocity_y_f8 = 3.0f;
            rotation_12c = static_cast<float>(rotation_12c + 5.0);
            if (time_counter_144 > 10) {
                if (color_a_113 > 15) {
                    color_a_113 = static_cast<unsigned char>(color_a_113 - 15);
                    byte_194 = 0;
                } else {
                    --lifetime_34c;
                    return;
                }
            }
        }
        y_f0 += velocity_y_f8;
        {
            if (advance_frame())
                --lifetime_34c;
            return;
        }

    case ReimuObjectHakureiAmulet:
        if (x_ec > 1380.0 || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -240.0 ||
                field_190 == th123::CollisionClashOverpowered || (sequence_index_13e < 3 &&
                    emit_repeated(ScatterOnOwnerHit, 2, 8)))
            {
            --lifetime_34c;
            return;
        }
        rotation_12c = static_cast<float>(rotation_12c + 18.0);
        if (sequence_index_13e == 0) {
            motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
            if (scale_x_11c < 1.0) {
                scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
                scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.1f));
            } else {
                scale_x_11c = 1.0f;
                scale_y_120 = scale_x_11c;
                next_sequence_block();
            }
        }
        if (sequence_index_13e == 1) {
            params_35c[SpawnParamSpeed] = static_cast<float>(params_35c[SpawnParamSpeed] - 1.5);
            if (params_35c[SpawnParamSpeed] <= 0.0) {
                params_35c[SpawnParamSpeed] = 0.0f;
                ++word_36c;
                if (word_36c > 15) {
                    next_sequence_block();
                    return;
                }
            }
            motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
            if (field_190 != 0) {
                params_35c[SpawnParamSpeed] = 2.0f;
                ++word_370;
                if (advance_six(20))
                    byte_194 = 0;
                if (byte_194 == 0 || field_190 == th123::CollisionClashInterrupted)
                    {
            select_sequence(3);
            return;
        }
                if (word_370 > 5) {
                    word_370 = 0;
                    field_190 = 0;
                }
            }
        }
        if (sequence_index_13e == 2) {
            params_35c[SpawnParamSpeed] = static_cast<float>(params_35c[SpawnParamSpeed] + 0.75);
            turn_heading(0.0f, 2.0f, 100.0f);
            if (time_counter_144 % 5 == 0) {
                float copied[3] = {rotation_12c, 0.0f, 4.0f};
                spawn_unparented(ReimuObjectHakureiAmulet, x_ec, y_f0,
                        static_cast<unsigned char>(facing_104), 1,
                        copied, 3);
            }
            motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
            if (field_190 != 0) {
                params_35c[SpawnParamSpeed] = 2.0f;
                ++word_370;
                if (advance_six(20))
                    byte_194 = 0;
                if (byte_194 == 0 || field_190 == th123::CollisionClashInterrupted)
                    {
            select_sequence(3);
            return;
        }
                if (word_370 > 5) {
                    word_370 = 0;
                    field_190 = 0;
                }
            }
            if (time_counter_144 > 60 || static_cast<signed char>(byte_194) <= 0)
                next_sequence_block();
        }
        if (sequence_index_13e == 3) {
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = velocity_x_f4;
            if (color_a_113 >= 10) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 10);
                scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.15f));
                scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.15f));
            } else {
                color_a_113 = 0;
                --lifetime_34c;
            }
        }
        if (sequence_index_13e == 4) {
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = velocity_x_f4;
            if (color_a_113 >= 15) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 15);
                scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
                scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.1f));
            } else {
                color_a_113 = 0;
                --lifetime_34c;
            }
        }
        x_ec += static_cast<float>(facing_104) * velocity_x_f4;
        y_f0 += velocity_y_f8;
        if (advance_frame())
            --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2)
            --lifetime_34c;
        return;

    case ReimuObjectYoukaiBuster:
        if (field_190 == th123::CollisionClashOverpowered)
            {
            --lifetime_34c;
            return;
        }
        if (sequence_index_13e == 0) {
            if (emit_repeated(ScatterOnOwnerHit, 1, 4))
                {
            --lifetime_34c;
            return;
        }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 0) {
                replace_secondary(990, 20.0f, 10, 1, 2);
                byte_194 = 1;
                word_36c = 0;
            }
            rotation_12c = params_35c[SpawnParamHeading];
            motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
            if (advance_six(15))
                byte_194 = 0;
            if (time_counter_144 % 4 == 0) {
                float copied[3] = {rotation_12c, 5.0f, 5.0f};
                // Prepare facing_104 and outgoing fields before the coordinate RNG calls.
                spawn_unparented(ReimuObjectYoukaiBuster,
                        static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(32))) + x_ec - 16.0),
                        static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(32))) + y_f0 - 16.0),
                        static_cast<unsigned char>(facing_104), 1,
                        copied, 3);
            }
            if (byte_194 == 0) {
                release_secondary();
                select_sequence(2);
                scale_y_120 = 2.0f;
                float copied[3] = {0.0f, 0.0f, 3.0f};
                spawn_unparented(ReimuObjectYoukaiBuster, x_ec, y_f0,
                        static_cast<unsigned char>(facing_104), 1,
                        copied, 3);
                copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                copied[2] = 4.0f;
                spawn_unparented(ReimuObjectYoukaiBuster, x_ec, y_f0,
                        static_cast<unsigned char>(facing_104), 1,
                        copied, 3);
                copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                copied[2] = 4.0f;
                spawn_unparented(ReimuObjectYoukaiBuster, x_ec, y_f0,
                        static_cast<unsigned char>(facing_104), 1,
                        copied, 3);
                return;
            }
            x_ec += static_cast<float>(facing_104) * velocity_x_f4;
            y_f0 += velocity_y_f8;
        }
        if (sequence_index_13e == 1) {
            if (!related_39c)
                {
            --lifetime_34c;
            return;
        }
            rotation_12c = related_39c->params_35c[SpawnParamHeading];
            x_ec = related_39c->x_ec;
            y_f0 = related_39c->y_f0;
            if (related_39c->sequence_index_13e == 2) {
                retire_sequence_effect(*this);
                return;
            }
        }
        if (sequence_index_13e == 2) {
            params_35c[SpawnParamSpeed] = static_cast<float>(params_35c[SpawnParamSpeed] - 1.5);
            if (params_35c[SpawnParamSpeed] < 2.0f)
                params_35c[SpawnParamSpeed] = 2.0f;
            motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
            x_ec += static_cast<float>(facing_104) * velocity_x_f4;
            y_f0 += velocity_y_f8;
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.01f));
            scale_y_120 = static_cast<float>(scale_y_120 * static_cast<double>(0.85f));
            if (scale_y_120 < 0.02f)
                {
            --lifetime_34c;
            return;
        }
        }
        if (sequence_index_13e == 3) {
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.02f));
            scale_y_120 = scale_x_11c;
            if (color_g_111 >= 40) {
                color_g_111 = static_cast<unsigned char>(color_g_111 - 40);
            } else {
                color_g_111 = 0;
                if (color_a_113 >= 40) {
                    color_a_113 = static_cast<unsigned char>(color_a_113 - 40);
                } else {
                    --lifetime_34c;
                    return;
                }
            }
        }
        if (sequence_index_13e == 4) {
            if (color_g_111 >= 40) {
                color_g_111 = static_cast<unsigned char>(color_g_111 - 40);
            } else {
                color_g_111 = 0;
                if (color_a_113 >= 40) {
                    color_a_113 = static_cast<unsigned char>(color_a_113 - 40);
                } else {
                    --lifetime_34c;
                    return;
                }
            }
        }
        if (sequence_index_13e == 5) {
            motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
            x_ec += static_cast<float>(facing_104) * velocity_x_f4;
            y_f0 += velocity_y_f8;
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.02f));
            scale_y_120 = static_cast<float>(scale_y_120 * static_cast<double>(0.95f));
            if (color_a_113 > 10) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 10);
            } else {
                --lifetime_34c;
                return;
            }
        }
        if (x_ec > 1380.0 || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -120.0)
            {
            --lifetime_34c;
            return;
        }
        if (advance_frame())
            --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2)
            --lifetime_34c;
        return;

    case ReimuObjectSpreadAmulet: {
        if (x_ec > 1380.0 || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -240.0 ||
                field_190 == th123::CollisionClashOverpowered || (sequence_index_13e <= 1 &&
                    emit_repeated(ScatterOnOwnerHit, 2, 8)) ||
                (sequence_index_13e == 2 && emit_repeated(ScatterOnOwnerHit, 0, 4)))
            {
            --lifetime_34c;
            return;
        }
        rotation_12c = static_cast<float>(rotation_12c + 18.0);
        switch (sequence_index_13e) {
        case 0:
            motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
            if (scale_x_11c < 1.0) {
                scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
                scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.1f));
            } else {
                scale_x_11c = 1.0f;
                scale_y_120 = scale_x_11c;
                next_sequence_block();
            }
            x_ec += static_cast<float>(facing_104) * velocity_x_f4;
            y_f0 += velocity_y_f8;
            break;
        case 1:
            params_35c[SpawnParamSpeed] = static_cast<float>(params_35c[SpawnParamSpeed] - 1.5);
            if (params_35c[SpawnParamSpeed] <= 0.0) {
                params_35c[SpawnParamSpeed] = 0.0f;
                word_36c = static_cast<short>(word_36c + 1);
                if (time_counter_144 % 3 == 0) {
                    float copied[3] = {rotation_12c, 0.0f, 3.0f};
                    spawn_unparented(ReimuObjectSpreadAmulet, x_ec, y_f0,
                            static_cast<unsigned char>(facing_104), 1,
                            copied, 3);
                }
                if (word_36c > 3) {
                    float copied[4];
                    copied[0] = params_35c[SpawnParamHeading];
                    copied[1] = 0.0f;
                    copied[2] = 3.0f;
                    spawn_unparented(ReimuObjectSpreadAmulet, x_ec, y_f0,
                            static_cast<unsigned char>(facing_104), 1,
                            copied, 3);
                    for (float sector = 0.0f; sector < 8.0f; sector = static_cast<float>(sector + 1.0)) {
                        copied[0] = params_35c[SpawnParamHeading];
                        copied[1] = 0.0f;
                        copied[2] = 2.0f;
                        copied[3] = static_cast<float>(sector * 45.0 + copied[0]);
                        spawn_unparented(ReimuObjectSpreadAmulet, x_ec, y_f0,
                                static_cast<unsigned char>(facing_104), 1,
                                copied, 4);
                    }
                    --lifetime_34c;
                    return;
                }
            }
            motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
            advance_six(30);
            if (field_190 != 0)
                {
            select_sequence(3);
            return;
        }
            x_ec += static_cast<float>(facing_104) * velocity_x_f4;
            y_f0 += velocity_y_f8;
            break;
        case 2:
            params_35c[SpawnParamSpeed] = static_cast<float>(params_35c[SpawnParamSpeed] + 0.5);
            if (time_counter_144 % 5 == 0) {
                float copied[3] = {rotation_12c, 0.0f, 4.0f};
                spawn_unparented(ReimuObjectSpreadAmulet, x_ec, y_f0,
                        static_cast<unsigned char>(facing_104), 1,
                        copied, 3);
            }
            motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
            velocity_x_f4 = static_cast<float>(lookup_orientation_cosine_quantized_abs(params_35c[SpawnParamHeading3]) *
                field_378 + velocity_x_f4);
            velocity_y_f8 = static_cast<float>(lookup_orientation_sine_quantized_abs(params_35c[SpawnParamHeading3]) *
                field_378 + velocity_y_f8);
            field_378 = static_cast<float>(field_378 - 0.25);
            if (field_378 < 0.0f)
                field_378 = 0.0f;
            advance_six(3);
            if (field_190 != 0) {
                select_sequence(3);
                return;
            }
            x_ec += static_cast<float>(facing_104) * velocity_x_f4;
            y_f0 += velocity_y_f8;
            break;
        case 3: case 4:
            if (color_a_113 >= 15) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 15);
                scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
                scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.1f));
            } else {
                color_a_113 = 0;
                --lifetime_34c;
            }
            break;
        }
        if (advance_frame())
            --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2)
            --lifetime_34c;
        return;
    }

    case ReimuObjectKeiseijin:
        if (field_190 == th123::CollisionClashOverpowered)
            {
            --lifetime_34c;
            return;
        }
        if (sequence_index_13e == 0 && time_counter_144 == 15) {
            float copied[3] = {0.0f, 0.0f, 4.0f};
            owner_398->spawn_owned_object_via_manager(ReimuObjectKeiseijin, x_ec, y_f0,
                    static_cast<unsigned char>(facing_104), 1, (copied), 3);
            owner_398->dispatch_character_wave_handle(5);
            {
            --lifetime_34c;
            return;
        }
        }
        if (sequence_index_13e == 1) {
            scale_x_11c = static_cast<float>(lookup_orientation_cosine_quantized_abs(
                static_cast<float>(time_counter_144 * 3.0)) * static_cast<double>(0.1f) + scale_x_11c);
            scale_y_120 = static_cast<float>(lookup_orientation_cosine_quantized_abs(
                static_cast<float>(time_counter_144 * 3.0)) * static_cast<double>(0.1f) + scale_y_120);
            if (color_a_113 < 15)
                {
            color_a_113 = 0;
            --lifetime_34c;
            return;
        }
            color_a_113 = static_cast<unsigned char>(color_a_113 - 15);
        }
        if (sequence_index_13e == 2 && time_counter_144 == 15) {
            select_sequence(1);
            return;
        }
        if (sequence_index_13e == 0 || sequence_index_13e == 2) {
            motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
            x_ec += static_cast<float>(facing_104) * velocity_x_f4;
            y_f0 -= velocity_y_f8;
        }
        if ((sequence_index_13e == 3 && (time_counter_144 > 120 || byte_194 == 0)) || sequence_index_13e == 4) {
            byte_194 = 0;
            if (color_a_113 >= 10) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 10);
            } else {
                color_a_113 = 0;
                --lifetime_34c;
                return;
            }
            color_g_111 = static_cast<unsigned char>(color_g_111 - 10);
            color_r_112 = static_cast<unsigned char>(color_r_112 - 10);
        }
        if (sequence_index_13e == 3) {
            if (emit_repeated(ScatterOnOwnerAirHit, 5, 10))
                {
            --lifetime_34c;
            return;
        }
            advance_six(0);
            if (static_cast<signed char>(byte_194) > 0) {
                if (field_190 == th123::CollisionClashInterrupted ||
                    field_190 == th123::CollisionClashResisted)
                    field_190 = 0;
                if (field_190 != 0) {
                    ++word_36c;
                    if (word_36c >= 6) {
                        word_36c = 0;
                        field_190 = 0;
                    }
                }
            }
        }
        if (sequence_index_13e == 4 && time_counter_144 == 5) {
            float copied[3] = {0.0f, 0.0f, 3.0f};
            owner_398->spawn_owned_object_via_manager(ReimuObjectKeiseijin, x_ec, y_f0,
                    static_cast<unsigned char>(facing_104), 1, (copied), 3);
        }
        if (x_ec > 1380.0 || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -120.0)
            {
            --lifetime_34c;
            return;
        }
        if (advance_frame())
            --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2)
            --lifetime_34c;
        return;

    case ReimuObjectKeibakujin:
        if (field_190 == th123::CollisionClashOverpowered)
            {
            --lifetime_34c;
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(ScatterOnOwnerHit, 1, 5))
                {
            --lifetime_34c;
            return;
        }
            if (word_36c == 0) {
                velocity_x_f4 = static_cast<float>(velocity_x_f4 + 2.5);
                if (time_counter_144 % 3 == 0) {
                    float copied[3] = {0.0f, 0.0f, 3.0f};
                    spawn_unparented(
                        ReimuObjectKeibakujin, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                        copied, 3);
                }
                if (velocity_x_f4 > -1.0f)
                    velocity_x_f4 = -1.0f;
                if (color_a_113 <= 235) color_a_113 = static_cast<unsigned char>(color_a_113 + 20); else color_a_113 = 255;
                if (color_a_113 == 255) {
                    byte_194 = 1;
                    word_36c = 1;
                }
            }
            if (word_36c == 1) {
                velocity_x_f4 = static_cast<float>(velocity_x_f4 + 2.5);
                if (velocity_x_f4 > -0.5f)
                    velocity_x_f4 = -0.5f;
                advance_six(0);
                if (field_190 == th123::CollisionHitConfirm ||
                        (owner_398->action_id_13c != ReimuSkillKeibakujin &&
                         owner_398->action_id_13c != ReimuSkillKeibakujin + SkillStrong) ||
                        ((owner_398->action_id_13c == ReimuSkillKeibakujin ||
                          owner_398->action_id_13c == ReimuSkillKeibakujin + SkillStrong) &&
                         owner_398->sequence_index_13e >= 3))
                    byte_194 = 0;
                advance_phase(0);
            }
            if (byte_194 == 0 && word_36c > 0) {
                if (word_36c == 1) {
                    velocity_x_f4 = 0.0f;
                    ++word_36c;
                    float copied[3] = {0.0f, 0.0f, 2.0f};
                    spawn_unparented(
                        ReimuObjectKeibakujin, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                        copied, 3);
                }
                if (color_a_113 < 40)
                    {
            --lifetime_34c;
            return;
        }
                color_a_113 = static_cast<unsigned char>(color_a_113 - 40);
            }
            x_ec += static_cast<float>(facing_104) * velocity_x_f4;
            break;
        case 4:
            if (emit_repeated(ScatterOnOwnerHit, 1, 5))
                {
            --lifetime_34c;
            return;
        }
            if (word_36c == 0) {
                if (velocity_y_f8 < 0.0f) {
                    velocity_y_f8 = static_cast<float>(velocity_y_f8 + 2.5);
                    if (velocity_y_f8 > -0.5f)
                        velocity_y_f8 = -0.5f;
                }
                if (velocity_y_f8 > 0.0f) {
                    velocity_y_f8 = static_cast<float>(velocity_y_f8 - 2.5);
                    if (velocity_y_f8 < 0.5f)
                        velocity_y_f8 = 0.5f;
                }
                if (time_counter_144 % 3 == 0) {
                    float copied[3] = {-rotation_12c, 0.0f, 7.0f};
                    spawn_unparented(
                        ReimuObjectKeibakujin, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                        copied, 3);
                }
                if (color_a_113 <= 235) color_a_113 = static_cast<unsigned char>(color_a_113 + 20); else color_a_113 = 255;
                if (color_a_113 == 255) {
                    byte_194 = 1;
                    word_36c = 1;
                }
            }
            if (word_36c == 1) {
                if (velocity_y_f8 < 0.0f) {
                    velocity_y_f8 = static_cast<float>(velocity_y_f8 + 2.5);
                    if (velocity_y_f8 > -1.0f)
                        velocity_y_f8 = -1.0f;
                }
                if (velocity_y_f8 > 0.0f) {
                    velocity_y_f8 = static_cast<float>(velocity_y_f8 - 2.5);
                    if (velocity_y_f8 < 1.0f)
                        velocity_y_f8 = 1.0f;
                }
                advance_six(0);
                if (field_190 == th123::CollisionHitConfirm ||
                        (owner_398->action_id_13c != ReimuSkillKeibakujin &&
                         owner_398->action_id_13c != ReimuSkillKeibakujin + SkillStrong) ||
                        ((owner_398->action_id_13c == ReimuSkillKeibakujin ||
                          owner_398->action_id_13c == ReimuSkillKeibakujin + SkillStrong) &&
                         owner_398->sequence_index_13e >= 3))
                    byte_194 = 0;
                advance_phase(0);
            }
            if (byte_194 == 0 && word_36c > 0) {
                if (word_36c == 1) {
                    velocity_x_f4 = 0.0f;
                    ++word_36c;
                    float copied[3] = {-rotation_12c, 0.0f, 6.0f};
                    spawn_unparented(
                        ReimuObjectKeibakujin, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                        copied, 3);
                }
                if (color_a_113 < 40)
                    {
            --lifetime_34c;
            return;
        }
                color_a_113 = static_cast<unsigned char>(color_a_113 - 40);
            }
            y_f0 += velocity_y_f8;
            break;
        case 2: case 6:
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.02f));
            scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.02f));
            if (color_a_113 >= 10) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 10);
            } else {
                color_a_113 = 0;
                --lifetime_34c;
                return;
            }
            break;
        case 3: case 7:
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.01f));
            scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.01f));
            if (color_a_113 >= 10) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 10);
            } else {
                color_a_113 = 0;
                --lifetime_34c;
                return;
            }
            color_g_111 = static_cast<unsigned char>(color_g_111 - 10);
            color_r_112 = static_cast<unsigned char>(color_r_112 - 10);
            break;
        }
        {
            if (advance_frame())
                --lifetime_34c;
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 4)
                --lifetime_34c;
            return;
        }

    case ReimuObjectJoochijin: {
        if (field_190 == th123::CollisionClashOverpowered)
            {
            --lifetime_34c;
            return;
        }
        bool color_fade = false;
        switch (sequence_index_13e) {
        case 0: {
            if (time_counter_144 >= 30) {
                const ReimuUpdateFighterView *target = target_170;
                const float dx = target->x_ec - x_ec;
                if (absolute_scalar_float(dx) <= 120.0 && absolute_scalar_float(static_cast<float>(target->y_f0 - y_f0)) <= 10.0) {
                    select_sequence(6);
                    float copied[3] = {0.0f, 0.0f, 4.0f};
                    spawn_parented(
                        ReimuObjectJoochijin, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                        copied, 3);
                    int remaining = 14;
                    do {
                        copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                        copied[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(25))) + 15.0);
                        copied[2] = 8.0f;
                        spawn_parented(
                            ReimuObjectJoochijin, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            copied, 3);
                    } while (--remaining != 0);
                    return;
                }
                const int remainder = time_counter_144 % 30;
                if (remainder == 0 || remainder == 2 || remainder == 4) {
                    float copied[3];
                    copied[0] = static_cast<float>(45.0 - static_cast<float>(static_cast<unsigned int>(selector_random_roll(270))));
                    copied[1] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(40)));
                    copied[2] = 3.0f;
                    const double origin_y = y_f0 + 50.0;
                    const double origin_x = x_ec + 100.0;
                    owner_398->spawn_owned_object_via_manager(
                        ReimuObjectJoochijin,
                        static_cast<float>(origin_x - static_cast<float>(static_cast<unsigned int>(selector_random_roll(200)))),
                        static_cast<float>(origin_y - static_cast<float>(static_cast<unsigned int>(selector_random_roll(100)))),
                        static_cast<unsigned char>(facing_104), 1, (copied), 3);
                }
            }

            if (time_counter_144 >= (static_cast<int>(owner_398->skill_levels_6a4[ReimuLevelJoochijin]) + 3) * 60)
                goto reimu_joochijin_case0_retire; // TRANSITIONAL (docs/REIMU_OBJECT_ACTION_SWITCH_2026_11_23.md): shared retire block gives case 0 the target tail-merge host
            {
                const short owner_action =
                    owner_398
                        ->action_id_13c; // TRANSITIONAL (docs/REIMU_OBJECT_ACTION_SWITCH_2026_11_23.md): keeps optimizer-local numbering for 869/901/908
                if ((owner_action == ReimuSkillJoochijin || owner_action == ReimuSkillJoochijin + SkillStrong) &&
                    owner_398->sequence_index_13e == 0) {
                reimu_joochijin_case0_retire:
                    --lifetime_34c;
                    return;
                }
            }
            break;
        }
        case 1:
            scale_x_11c = static_cast<float>(scale_x_11c + 0.5);
            scale_y_120 = static_cast<float>(scale_y_120 + 0.5);
            if (color_r_112 < 20) {
                if (color_a_113 < 20) {
                    --lifetime_34c;
                    return;
                }
                color_a_113 = static_cast<unsigned char>(color_a_113 - 20);
                color_g_111 = color_r_112 = static_cast<unsigned char>(0);
                break;
            } else {
                color_fade = true;
            }
            break;
        case 2: {
            const float jitter = static_cast<float>(
                static_cast<float>(static_cast<unsigned int>(selector_random_roll(100))) * static_cast<double>(0.01f));
            scale_x_11c = static_cast<float>(jitter + 1.0);
            scale_y_120 = scale_x_11c;
            if (!related_39c)
                {
            --lifetime_34c;
            return;
        }
            x_ec = related_39c->x_ec;
            y_f0 = related_39c->y_f0;
            if (related_39c->sequence_index_13e != 0 && related_39c->sequence_index_13e != 9)
                {
            --lifetime_34c;
            return;
        }
            break;
        }
        case 3: {
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3)
                replace_secondary(992, 4.0f, 60, 1, 2);
            params_35c[SpawnParamHeading] += static_cast<float>(
                static_cast<unsigned int>(selector_random_roll(360)) - 180u);
            params_35c[SpawnParamSpeed] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(60)) + 40u);
            motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
            set_secondary_alpha(static_cast<unsigned char>(field_378));
            if (!(field_378 >= 5.0f))
                {
            --lifetime_34c;
            return;
        }
            field_378 = static_cast<float>(field_378 - 5.0);
            x_ec += static_cast<float>(facing_104) * velocity_x_f4;
            y_f0 += velocity_y_f8;
            break;
        }
        case 4:
            if (!related_39c)
                {
            --lifetime_34c;
            return;
        }
            advance_six(0);
            if (field_190 != 0) {
                ++word_36c;
                if (word_36c >= 6) {
                    word_36c = static_cast<short>(0);
                    field_190 = 0;
                }
            }
            if (static_cast<signed char>(byte_194) > 0 && related_39c->word_36c != 1) {
                const float jitter = static_cast<float>(
                    static_cast<float>(static_cast<unsigned int>(selector_random_roll(10))) * static_cast<double>(0.01f));
                scale_x_11c = static_cast<float>(jitter + 1.0);
                scale_y_120 = scale_x_11c;
            } else {
                byte_194 = static_cast<unsigned char>(0);
                scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.9f));
                scale_y_120 += field_378;
                field_378 = static_cast<float>(field_378 - static_cast<double>(0.1f));
                if (field_378 < 0.0f)
                    field_378 = 0.0f;
                if (color_a_113 >= 10) color_a_113 = static_cast<unsigned char>(color_a_113 - 10); else color_a_113 = 0;
            }
            break;
        case 6: case 7: {
            const float jitter = static_cast<float>(
                static_cast<float>(static_cast<unsigned int>(selector_random_roll(10))) * static_cast<double>(0.01f));
            scale_x_11c = static_cast<float>(jitter + 1.0);
            scale_y_120 = scale_x_11c;
            if (time_counter_144 >= 40) {
                word_36c = 1;
                if (time_counter_144 >= 55) {
                    if (color_a_113 < 20) {
                        --lifetime_34c;
                        return;
                    }
                    color_a_113 = static_cast<unsigned char>(color_a_113 - 20);
                    color_fade = true;
                }
            } else {
                if (time_counter_144 % 10 == 0) {
                    owner_398->dispatch_character_wave_handle(16);
                    float copied[3] = {0.0f, 0.0f, 1.0f};
                    owner_398->spawn_owned_object_via_manager(ReimuObjectJoochijin, x_ec,
                                                         y_f0,
                                                         static_cast<unsigned char>(facing_104), -1,
                                                         (copied), 3);
                }
            }
            break;
        }
        case 8: {
            params_35c[SpawnParamSpeed] = static_cast<float>(params_35c[SpawnParamSpeed] * static_cast<double>(0.9f));
            rotation_12c = field_37c + rotation_12c;
            field_37c = static_cast<float>(field_37c * static_cast<double>(0.98f));
            motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
            const signed char decrement = static_cast<signed char>(field_378);
            if (color_r_112 >= decrement) {
                color_g_111 = static_cast<unsigned char>(color_g_111 - decrement);
                color_r_112 = static_cast<unsigned char>(color_r_112 - static_cast<unsigned char>(field_378));
            } else {
                if (color_a_113 < decrement)
                    {
            --lifetime_34c;
            return;
        }
                color_a_113 = static_cast<unsigned char>(color_a_113 - decrement);
                color_g_111 = color_r_112 = static_cast<unsigned char>(0);
            }
            x_ec += static_cast<float>(facing_104) * velocity_x_f4;
            y_f0 += velocity_y_f8;
            break;
        }
        case 9: {
            if (velocity_x_f4 > 0.0f) {
                velocity_x_f4 = static_cast<float>(velocity_x_f4 - 0.5);
                if (velocity_x_f4 < 0.0f)
                    velocity_x_f4 = 0.0f;
            } else {
                const ReimuUpdateFighterView *target = target_170;
                const float dx = target->x_ec - x_ec;
                if (absolute_scalar_float(dx) <= 120.0 && absolute_scalar_float(static_cast<float>(target->y_f0 - y_f0)) <= 10.0) {
                    select_sequence(6);
                    float copied[3] = {0.0f, 0.0f, 4.0f};
                    spawn_parented(
                        ReimuObjectJoochijin, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                        copied, 3);
                    int remaining = 14;
                    do {
                        copied[0] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(360)));
                        copied[1] = static_cast<float>(static_cast<float>(static_cast<unsigned int>(selector_random_roll(25))) + 15.0);
                        copied[2] = 8.0f;
                        spawn_parented(
                            ReimuObjectJoochijin, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            copied, 3);
                    } while (--remaining != 0);
                    return;
                }
                const int remainder = time_counter_144 % 30;
                if (remainder == 0 || remainder == 2 || remainder == 4) {
                    float copied[3];
                    copied[0] = static_cast<float>(45.0 - static_cast<float>(static_cast<unsigned int>(selector_random_roll(270))));
                    copied[1] = static_cast<float>(static_cast<unsigned int>(selector_random_roll(40)));
                    copied[2] = 3.0f;
                    const double origin_y = y_f0 + 50.0;
                    const double origin_x = x_ec + 100.0;
                    owner_398->spawn_owned_object_via_manager(
                        ReimuObjectJoochijin,
                        static_cast<float>(origin_x - static_cast<float>(static_cast<unsigned int>(selector_random_roll(200)))),
                        static_cast<float>(origin_y - static_cast<float>(static_cast<unsigned int>(selector_random_roll(100)))),
                        static_cast<unsigned char>(facing_104), 1, (copied), 3);
                }
            }

            if (time_counter_144 >= (static_cast<int>(owner_398->skill_levels_6a4[ReimuLevelJoochijin]) + 3) * 60)
                {
            --lifetime_34c;
            return;
        }
            if ((owner_398->action_id_13c == ReimuSkillJoochijin ||
                    owner_398->action_id_13c == ReimuSkillJoochijin + SkillStrong) &&
                    owner_398->sequence_index_13e == 0)
                {
            --lifetime_34c;
            return;
        }
            x_ec += static_cast<float>(facing_104) * velocity_x_f4;
            break;
        }
        default:
            color_fade = false;
            break;
        }
        if (color_fade) {
            color_g_111 = static_cast<unsigned char>(color_g_111 - 20);
            color_r_112 = static_cast<unsigned char>(color_r_112 - 20);
        }
        if (advance_frame())
            --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1)
            --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2)
            --lifetime_34c;
        return;

    }

    case ReimuObjectFuumaAkuuketsu:
        if (field_190 == th123::CollisionClashOverpowered || (sequence_index_13e == 0 &&
                emit_repeated(ScatterOnOwnerHit, 0, 3)))
            {
            --lifetime_34c;
            return;
        }
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 0) {
            replace_secondary(993, 4.0f, 5, 1, 2);
            byte_194 = 1;
            word_36c = 0;
        }
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) {
            scale_x_11c = 2.0f;
            scale_y_120 = scale_x_11c;
        }
        if (sequence_index_13e == 0) {
            rotation_12c = params_35c[SpawnParamHeading];
            motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
            advance_six(3);
            if (static_cast<signed char>(byte_194) <= 0 && field_190 != th123::CollisionHitConfirm) {
                float copied[3] = {-rotation_12c, 0.0f, 2.0f};
                spawn_unparented(
                    ReimuObjectFuumaAkuuketsu, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                    copied, 3);
                release_secondary();
                next_sequence_block();
                velocity_x_f4 = static_cast<float>(-velocity_x_f4 * 0.5);
                const float launch = static_cast<float>(
                    static_cast<float>(static_cast<unsigned int>(selector_random_roll(60))) *
                    static_cast<double>(0.1f));
                velocity_y_f8 = static_cast<float>(launch + 7.0);
                return;
            }
            if (y_f0 <= 0.0f) {
                float copied[3] = {-rotation_12c, 0.0f, 2.0f};
                spawn_unparented(
                    ReimuObjectFuumaAkuuketsu, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                    copied, 3);
                release_secondary();
                next_sequence_block();
                velocity_x_f4 = static_cast<float>(velocity_x_f4 * 0.25);
                const float launch = static_cast<float>(
                    static_cast<float>(static_cast<unsigned int>(selector_random_roll(60))) *
                    static_cast<double>(0.1f));
                velocity_y_f8 = static_cast<float>(launch + 7.0);
                return;
            }
        }
        if (sequence_index_13e <= 1) {
            x_ec += static_cast<float>(facing_104) * velocity_x_f4;
            y_f0 += velocity_y_f8;
        }
        if (sequence_index_13e == 1) {
            velocity_y_f8 = static_cast<float>(velocity_y_f8 - 0.25);
            rotation_12c = static_cast<float>(rotation_12c + 35.0);
            if (color_a_113 >= 5) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 5);
            } else {
                color_a_113 = 0;
                --lifetime_34c;
                return;
            }
        }
        if (sequence_index_13e == 2) {
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.02f));
            scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.02f));
            if (color_a_113 >= 10) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 10);
            } else {
                color_a_113 = 0;
                --lifetime_34c;
                return;
            }
        }
        if (sequence_index_13e == 3) {
            rotation_12c = static_cast<float>(rotation_12c - 35.0);
            x_ec = owner_398->x_ec;
            y_f0 = static_cast<float>(owner_398->y_f0 + 100.0);
            // Target821 keeps these owner exits separate. The first two
            // retire through the shared812/821/822 tail; the last is private.
            if (owner_398->action_id_13c != ReimuSkillJoochijin &&
                    owner_398->action_id_13c != ReimuSkillJoochijin + SkillStrong) {
                --lifetime_34c;
                return;
            }
            if (owner_398->sequence_index_13e == 3 &&
                    owner_398->frame_index_140 >= 4) {
                --lifetime_34c;
                return;
            }
            if (owner_398->sequence_index_13e >= 4) {
                --lifetime_34c;
                return;
            }
        }
        if (sequence_index_13e == 4) {
            x_ec = owner_398->x_ec;
            y_f0 = static_cast<float>(owner_398->y_f0 + 100.0);
            rotation_12c = static_cast<float>(rotation_12c + 10.0);
        }
        if (x_ec > 1380.0 || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -120.0)
            {
            --lifetime_34c;
            return;
        }
        if (advance_frame())
            --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2)
            --lifetime_34c;
        return;

    case ReimuObjectSetsunaAkuuketsu: {
        float packet_setsuna_akuuketsu_health[4];
        float packet_setsuna_akuuketsu_phase[4];
        if (field_190 == th123::CollisionClashOverpowered)
            {
            --lifetime_34c;
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (owner_398->health_184 <= 0) {
                packet_setsuna_akuuketsu_health[0] = 0.0f;
                packet_setsuna_akuuketsu_health[1] = 0.0f;
                packet_setsuna_akuuketsu_health[2] = 2.0f;
                packet_setsuna_akuuketsu_health[3] = 0.0f;
                spawn_unparented(
                    ReimuObjectSetsunaAkuuketsu, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                    packet_setsuna_akuuketsu_health, 4);
                packet_setsuna_akuuketsu_health[2] = 3.0f;
                spawn_unparented(
                    ReimuObjectSetsunaAkuuketsu, x_ec, y_f0,
                    static_cast<unsigned char>(facing_104), 1,
                    packet_setsuna_akuuketsu_health, 4);
                --lifetime_34c;
                return;
            }
            if (frame_index_140 == 0) {
                params_35c[SpawnParamSpeed] = static_cast<float>(params_35c[SpawnParamSpeed] * static_cast<double>(0.85f));
                if (params_35c[SpawnParamSpeed] < 0.5f)
                    params_35c[SpawnParamSpeed] = 0.5f;
                if (time_counter_144 >= 15)
                    byte_194 = 0;
                if (time_counter_144 >= params_35c[SpawnParamDuration3]) {
                    owner_398->dispatch_character_wave_handle(19);
                    next_sequence_frame();
                    byte_194 = 1;
                    field_190 = 0;
                    params_35c[SpawnParamSpeed] = 5.0f;
                    turn_heading(0.0f, 360.0f, 100.0f);
                    const float heading = static_cast<float>(
                        static_cast<float>(static_cast<unsigned int>(selector_random_roll(30))) -
                        15.0 + params_35c[SpawnParamHeading]);
                    params_35c[SpawnParamHeading] = heading;
                    rotation_12c = heading;
                    float copied[4] = {heading, 0.0f, 1.0f, 0.0f};
                    spawn_parented(
                        ReimuObjectSetsunaAkuuketsu, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1,
                        copied, 4);
                    return;
                }
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
            }
            if (frame_index_140 == 1) {
                if (frame_timer_142 == 0)
                    replace_secondary(992, 10.0f, 10, 1, 2);
                if (field_190 != 0) {
                    packet_setsuna_akuuketsu_phase[0] = 0.0f;
                    packet_setsuna_akuuketsu_phase[1] = 0.0f;
                    packet_setsuna_akuuketsu_phase[2] = 2.0f;
                    packet_setsuna_akuuketsu_phase[3] = 0.0f;
                    spawn_unparented(
                        ReimuObjectSetsunaAkuuketsu, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                        packet_setsuna_akuuketsu_phase, 4);
                    packet_setsuna_akuuketsu_phase[2] = 3.0f;
                    spawn_unparented(
                        ReimuObjectSetsunaAkuuketsu, x_ec, y_f0,
                        static_cast<unsigned char>(facing_104), 1,
                        packet_setsuna_akuuketsu_phase, 4);
                    --lifetime_34c;
                    return;
                }
                turn_heading(0.0f, 0.1f, 100.0f);
                rotation_12c = params_35c[SpawnParamHeading];
                params_35c[SpawnParamSpeed] = static_cast<float>(params_35c[SpawnParamSpeed] + 1.5);
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                if (x_ec > 1380.0 || x_ec < -100.0 || y_f0 < -400.0 || y_f0 > 1080.0)
                    {
            --lifetime_34c;
            return;
        }
            }
            break;
        case 1:
            if (!related_39c)
                {
            --lifetime_34c;
            return;
        }
            x_ec = related_39c->x_ec;
            y_f0 = related_39c->y_f0;
            rotation_12c = related_39c->rotation_12c;
            scale_x_11c = static_cast<float>(lookup_orientation_sine_quantized_abs(
                static_cast<float>(time_counter_144 * 10.0)) * static_cast<double>(0.1f) + 1.0);
            scale_y_120 = scale_x_11c;
            if (color_a_113 <= 205)
                color_a_113 = static_cast<unsigned char>(color_a_113 + 50);
            else
                color_a_113 = 255;
            break;
        case 2:
            scale_x_11c = static_cast<float>(scale_x_11c - static_cast<double>(0.05f));
            scale_y_120 = scale_x_11c;
            if (color_a_113 >= 20) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 20);
                color_r_112 = static_cast<unsigned char>(color_r_112 - 20);
                color_g_111 = static_cast<unsigned char>(color_g_111 - 20);
            } else {
                --lifetime_34c;
                return;
            }
            break;
        case 3:
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.2f));
            scale_y_120 = scale_x_11c;
            if (color_a_113 >= 20) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 20);
                color_r_112 = static_cast<unsigned char>(color_r_112 - 20);
                color_g_111 = static_cast<unsigned char>(color_g_111 - 20);
            } else {
                --lifetime_34c;
                return;
            }
            break;
        case 4:
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
            scale_y_120 = scale_x_11c;
            rotation_12c = field_378 + rotation_12c;
            if (frame_timer_142 == 0) {
                // Target publishes the last packet word after the first RNG call.
                float copied[4];
                copied[0] = 0.0f;
                copied[1] = 0.0f;
                copied[2] = static_cast<unsigned int>(selector_random_roll(100)) < 50u ? 5.0f : 6.0f;
                copied[3] = 0.0f;
                const double origin_y = y_f0 + 100.0;
                const double origin_x = x_ec + 100.0;
                // Actual arguments retain VC8's metadata/direction/Y/X preparation order.
                spawn_unparented(
                    ReimuObjectSetsunaAkuuketsu,
                    static_cast<float>(origin_x - static_cast<float>(static_cast<unsigned int>(selector_random_roll(200)))),
                    static_cast<float>(origin_y - static_cast<float>(static_cast<unsigned int>(selector_random_roll(200)))),
                    static_cast<char>(1 - 2 * (static_cast<unsigned int>(selector_random_roll(100)) > 50u)),
                    1, copied, 4);
            }
            if (field_378 > 0.0f) {
                field_378 = static_cast<float>(field_378 - static_cast<double>(0.1f));
                if (field_378 < static_cast<double>(0.1f))
                    field_378 = 0.1f;
            }
            if (field_378 < 0.0f) {
                field_378 = static_cast<float>(field_378 + static_cast<double>(0.1f));
                if (field_378 > static_cast<double>(-0.1f))
                    field_378 = -0.1f;
            }
            if (color_r_112 < 15) {
                --lifetime_34c;
                return;
            }
            color_r_112 = static_cast<unsigned char>(color_r_112 - 15);
            color_g_111 = static_cast<unsigned char>(color_g_111 - 15);
            color_a_113 = static_cast<unsigned char>(color_a_113 - 15);
            velocity_y_f8 = static_cast<float>(velocity_y_f8 + static_cast<double>(0.1f));
            break;
        case 5: case 6:
            scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.99f));
            scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.005f));
            if (color_a_113 < 4)
                {
            --lifetime_34c;
            return;
        }
            color_r_112 = static_cast<unsigned char>(color_r_112 - 4);
            color_g_111 = static_cast<unsigned char>(color_g_111 - 4);
            color_a_113 = static_cast<unsigned char>(color_a_113 - 4);
            velocity_y_f8 = static_cast<float>(velocity_y_f8 - static_cast<double>(0.1f));
            if (velocity_x_f4 < 1.0f)
                velocity_y_f8 = 1.0f;
            break;
        }
        x_ec += static_cast<float>(facing_104) * velocity_x_f4;
        y_f0 += velocity_y_f8;
        if (advance_frame())
            --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2)
            --lifetime_34c;
        return;
    }

    case ReimuObjectShoutenkyaku: {
        if (sequence_index_13e == 0) {
            if (owner_398->action_id_13c != ReimuSkillShoutenkyaku &&
                    owner_398->action_id_13c != ReimuSkillShoutenkyaku + SkillStrong &&
                    owner_398->action_id_13c != ReimuSkillShouchiShoutenkyaku &&
                    owner_398->action_id_13c != ReimuSkillShouchiShoutenkyaku + SkillStrong &&
                    owner_398->action_id_13c != ReimuSpellTenhaFuujinkyaku) {
                --lifetime_34c;
                return;
            }
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0;
        }
        if (sequence_index_13e == 1 &&
                owner_398->action_id_13c != ReimuSpellTenhaFuujinkyaku &&
                owner_398->action_id_13c != ReimuSkillShouchiShoutenkyaku &&
                owner_398->action_id_13c != ReimuSkillShouchiShoutenkyaku + SkillStrong) {
            --lifetime_34c;
            return;
        }
        if (owner_398->action_id_13c != ReimuSkillShoutenkyaku &&
                owner_398->action_id_13c != ReimuSkillShoutenkyaku + SkillStrong &&
                owner_398->action_id_13c != ReimuSkillShouchiShoutenkyaku &&
                owner_398->action_id_13c != ReimuSkillShouchiShoutenkyaku + SkillStrong &&
                owner_398->action_id_13c != ReimuSpellTenhaFuujinkyaku)
            return;
        if (owner_398->hit_stop_196 != 0)
            return;
        if (sequence_index_13e == 1) {
            rotation_12c = params_35c[SpawnParamHeading];
            motion_004.set_components(params_35c[SpawnParamHeading], 35.0f);
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
            scale_y_120 = static_cast<float>(scale_y_120 * static_cast<double>(0.85f));
        }
        {
            if (advance_frame())
                --lifetime_34c;
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1)
                --lifetime_34c;
            return;
        }
    }

    case ReimuObjectMelee:
        switch (sequence_index_13e) {
        case 1:
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.025f));
            scale_y_120 = scale_x_11c;
            if (owner_398->action_id_13c !=
                FighterAttack6A) // TRANSITIONAL (docs/REIMU_OBJECT_ACTION_SWITCH_2026_11_23.md): separate test gives 848 the target tail-merge host
            {
                --lifetime_34c;
                return;
            }
            if (owner_398->frame_index_140 == 0)
                {
            --lifetime_34c;
            return;
        }
            break;
        case 3:
            rotation_12c = static_cast<float>(rotation_12c + 6.0);
            if (word_36c == 0) {
                position_relative(150, 65);
                if (time_counter_144 % 3 == 0) {
                    float copied[3] = {rotation_12c, 0.0f, 4.0f};
                    spawn_unparented(
                        ReimuObjectMelee, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                        copied, 3);
                }
                if (owner_398->action_id_13c != FighterAirAttackA) {
                    word_36c = 1;
                    return;
                }
                if (owner_398->sequence_index_13e == 0 &&
                        owner_398->frame_index_140 == 0) {
                    word_36c = 1;
                    return;
                }
                if (owner_398->sequence_index_13e == 2) {
                    word_36c = 1;
                    return;
                }
            } else {
                if (color_a_113 >= 20) {
                    color_a_113 = static_cast<unsigned char>(color_a_113 - 20);
                } else {
                    --lifetime_34c;
                    return;
                }
            }
            break;
        case 4:
            rotation_12c = static_cast<float>(rotation_12c - 5.0);
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.05f));
            scale_y_120 = scale_x_11c;
            if (color_a_113 >= 20) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 20);
            } else {
                --lifetime_34c;
                return;
            }
            break;
        case 5:
            if (owner_398->action_id_13c != FighterAirAttack2A)
                {
            --lifetime_34c;
            return;
        }
            position_relative(0, 0);
            break;
        }
        if (owner_398->hit_stop_196 != 0)
            return;
        if (advance_frame())
            {
            --lifetime_34c;
            return;
        }
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) {
            --lifetime_34c;
            return;
        }
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 6) {
            --lifetime_34c;
            return;
        }
        return;

    case ReimuObjectMusouMyouju:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  if(sequence_index_13e<=2){
   advance_six(0);
   if(field_190!=0 && frame_index_140<2){
    publish_battle_layout_scalar(2.0f);
    frame_timer_142=0;
    frame_index_140=2;
    rotation_x_124=0.0f;
    rotation_y_128=0.0f;
    rotation_12c=0.0f;
    scale_y_120=scale_x_11c=4.0f;
    float payload[3]={0.0f,0.0f,static_cast<float>(sequence_index_13e)};
    spawn_unparented(ReimuObjectMusouFuuinB,x_ec,y_f0,facing_104,1,payload,3);
    for(int remaining=4;remaining!=0;--remaining){
     payload[0]=static_cast<float>(mt19937_next_u32()%360u);
     spawn_unparented(ReimuObjectMusouMyoujuChild,x_ec,y_f0,facing_104,1,payload,3);
    }
    return;
   }
   if(frame_index_140==0){
    turn_heading(0.0f,static_cast<float>(field_378+1.0),100.0f);
    field_378+=AS_DOUBLE(0.05f);
    if(field_378>=2.5f)field_378=2.5f;
    word_36e+=15;
    grow(scale_x_11c,scale_y_120,0.1f);
    if(scale_x_11c>1.0f){
     scale_y_120=scale_x_11c=1.0f;
     replace_secondary(993-sequence_index_13e,40.0f,5,1,2);
    }
    motion_004.set_components(params_35c[0],static_cast<float>(word_36e*AS_DOUBLE(0.01f)));
   }
   if(frame_index_140==1){
    word_36e+=75;
    turn_heading(0.0f,2.0f,100.0f);
    motion_004.set_components(params_35c[0],static_cast<float>(word_36e*AS_DOUBLE(0.01f)));
   }
   if(frame_index_140==2){
    velocity_x_f4=0.0f;
    velocity_y_f8=0.0f;
    word_36e=0;
    shrink(scale_x_11c,scale_y_120,0.2f);
    color_a_113-=10;
    if(scale_x_11c<0.0f)RETIRE();
   }
   motion_004.set_components(params_35c[0],static_cast<float>(word_36e*AS_DOUBLE(0.01f)));
  }
  if(sequence_index_13e>=3 && sequence_index_13e<=5){
   advance_six(0);
   advance_phase(2);
   if(field_190!=0 && frame_index_140<2){
    publish_battle_layout_scalar(2.0f);
    frame_timer_142=0;
    frame_index_140=2;
    rotation_x_124=0.0f;
    rotation_y_128=0.0f;
    rotation_12c=0.0f;
    scale_y_120=scale_x_11c=4.0f;
    float payload[3]={0.0f,0.0f,static_cast<float>(sequence_index_13e-3.0)};
    spawn_unparented(ReimuObjectMusouFuuinB,x_ec,y_f0,facing_104,1,payload,3);
    for(int remaining=4;remaining!=0;--remaining){
     payload[0]=static_cast<float>(mt19937_next_u32()%360u);
     spawn_unparented(ReimuObjectMusouMyoujuChild,x_ec,y_f0,facing_104,1,payload,3);
    }
    return;
   }
   if(frame_index_140==0){
    params_35c[1]-=0.6f;
    if(params_35c[1]<=0.0f){
     params_35c[1]=0.0f;
     turn_heading(0.0f,180.0f,100.0f);
     scale_y_120=scale_x_11c=1.0f;
     next_sequence_frame();
     return;
    }
    grow(scale_x_11c,scale_y_120,0.1f);
    if(scale_x_11c>1.0f){
     scale_y_120=scale_x_11c=1.0f;
     replace_secondary(996-sequence_index_13e,40.0f,15,1,2);
    }
    motion_004.set_components(params_35c[0],params_35c[1]);
   }
   if(frame_index_140==1){
    field_378+=AS_DOUBLE(0.05f);
    if(field_378>=2.0f)field_378=2.0f;
    params_35c[1]+=1.5;
    word_36e+=75;
    turn_heading(0.0f,field_378,100.0f);
    motion_004.set_components(params_35c[0],params_35c[1]);
   }
   if(frame_index_140==2){
    velocity_x_f4=0.0f;
    velocity_y_f8=0.0f;
    word_36e=0;
    shrink(scale_x_11c,scale_y_120,0.2f);
    color_a_113-=10;
    if(scale_x_11c<0.0f)RETIRE();
   }
  }
  x_ec=facing_104*velocity_x_f4+x_ec;
  y_f0=velocity_y_f8+y_f0;
  rotation_12c+=10.0;
  if(x_ec>1480.0f || x_ec<-200.0 || y_f0>1580.0f || y_f0<-640.0f)RETIRE();
  FRAME_EXIT();

    case ReimuObjectUnlistedSpell204:
        if (owner_398->action_id_13c == FighterSpellActionFirst + 4) {
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0;
        }
        if (field_190 != 0) {
            word_36c = static_cast<short>(word_36c + 1);
            if (word_36c > 2) {
                word_36c = 0;
                field_190 = 0;
            }
        }
        if (sequence_index_13e == 1) {
            if (time_counter_144 == 60) {
                float copied = 2.0f;
                owner_398->spawn_owned_object_via_manager(
                    ReimuObjectUnlistedSpell204, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                    (&copied), 1);
            }
            if (time_counter_144 > 60) {
                byte_194 = 0;
                word_370 = static_cast<short>(word_370 + 4);
                if (word_370 > 90)
                    {
            --lifetime_34c;
            return;
        }
                scale_x_11c = static_cast<float>(scale_x_11c * 0.75);
            }
        }
        if (sequence_index_13e == 2) {
            scale_x_11c = static_cast<float>(lookup_orientation_cosine_quantized_abs(
                static_cast<float>(time_counter_144 * 3.0)) * static_cast<double>(0.05f) + scale_x_11c);
            scale_y_120 = static_cast<float>(lookup_orientation_cosine_quantized_abs(
                static_cast<float>(time_counter_144 * 3.0)) * static_cast<double>(0.05f) + scale_y_120);
            if (color_a_113 > 10) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 10);
            } else {
                --lifetime_34c;
                return;
            }
        }
        {
            if (advance_frame())
                --lifetime_34c;
            return;
        }

    case ReimuObjectOnmyouHougyoku:
        if (owner_398->action_id_13c == ReimuSpellOnmyouHougyoku) {
            x_ec = static_cast<float>(facing_104 * 228 + owner_398->x_ec);
            y_f0 = static_cast<float>(owner_398->y_f0 + 93.0);
        }
        if (sequence_index_13e < 2) {
            if ((owner_398->action_id_13c == ReimuSpellOnmyouHougyoku &&
                    owner_398->sequence_index_13e > 1) ||
                    owner_398->action_id_13c != ReimuSpellOnmyouHougyoku ||
                    byte_194 == 0) {
                owner_398->flag_4 = 1;
                scale_x_11c = 3.0f;
                scale_y_120 = 3.0f;
                select_sequence(2);
                return;
            }
            if (time_counter_144 % 10 == 0) {
                float copied[3] = {0.0f, 0.0f, 3.0f};
                spawn_unparented(
                    ReimuObjectOnmyouHougyoku, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                    copied, 3);
            }
        }
        rotation_12c = static_cast<float>(rotation_12c - 2.0);
        if (field_190 == th123::CollisionGrazed) {
            byte_194 = static_cast<unsigned char>(byte_194 + 1);
            field_190 = 0;
        }
        if (field_190 != 0) {
            word_36c = static_cast<short>(word_36c + 1);
            if (word_36c > 5) {
                word_36c = 0;
                field_190 = 0;
            }
        }
        if (sequence_index_13e == 2) {
            scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.8f));
            scale_y_120 = static_cast<float>(scale_y_120 * static_cast<double>(0.8f));
            if (color_a_113 < 15)
                {
            --lifetime_34c;
            return;
        }
            color_a_113 = static_cast<unsigned char>(color_a_113 - 15);
        }
        if (sequence_index_13e == 3) {
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
            scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.1f));
            if (color_a_113 >= 20) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 20);
            } else {
                --lifetime_34c;
                return;
            }
        }
        if (advance_frame())
            --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3)
            {
            --lifetime_34c;
            return;
        }
        return;

    case ReimuObjectMusouFuuinA:
        if (field_190 == th123::CollisionClashOverpowered)
            {
            --lifetime_34c;
            return;
        }
        advance_six(0);
        if (frame_timer_142 == 0 && frame_index_140 == 1) {
            field_190 = 0;
            replace_secondary(
                993 - sequence_index_13e, 40.0f, 15, 1, 2);
        }
        if (field_190 != 0 && frame_index_140 < 2) {
            publish_battle_layout_scalar(2.0f);
            frame_timer_142 = 0;
            frame_index_140 = 2;
            rotation_x_124 = 0.0f;
            rotation_y_128 = 0.0f;
            rotation_12c = 0.0f;
            scale_x_11c = 4.0f;
            scale_y_120 = 4.0f;
            float copied[3] = {0.0f, 0.0f, static_cast<float>(sequence_index_13e)};
            spawn_unparented(
                ReimuObjectMusouFuuinB, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                copied, 3);
            for (int remaining = 4; remaining != 0; --remaining) {
                copied[0] = static_cast<float>(mt19937_next_u32() % 360u);
                spawn_unparented(
                    ReimuObjectMusouMyoujuChild, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                    copied, 3);
            }
            return;
        }
        if (frame_index_140 == 0) {
            turn_heading(0.0f, 2.0f, 100.0f);
            word_36e = static_cast<short>(word_36e - 50);
            if (word_36e < 0) {
                word_36e = 0;
                frame_index_140 = 1;
                frame_timer_142 = 0;
                scale_x_11c = 1.5f;
                scale_y_120 = 1.5f;
                return;
            }
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
            scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.1f));
            if (scale_x_11c > 1.5f) {
                scale_x_11c = 1.5f;
                scale_y_120 = 1.5f;
            }
            motion_004.set_components(params_35c[SpawnParamHeading], static_cast<float>(word_36e * static_cast<double>(0.01f)));
        }
        if (frame_index_140 == 1) {
            turn_heading(0.0f, 4.5f, 100.0f);
            word_36e = static_cast<short>(word_36e + 75);
            motion_004.set_components(params_35c[SpawnParamHeading], static_cast<float>(word_36e * static_cast<double>(0.01f)));
        }
        if (frame_index_140 == 2) {
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 0.0f;
            word_36e = 0;
            scale_x_11c = static_cast<float>(scale_x_11c - static_cast<double>(0.2f));
            scale_y_120 = static_cast<float>(scale_y_120 - static_cast<double>(0.2f));
            color_a_113 = static_cast<unsigned char>(color_a_113 - 10);
            if (scale_x_11c < 0.0f) {
                --lifetime_34c;
                return;
            }
        }
        motion_004.set_components(params_35c[SpawnParamHeading], static_cast<float>(word_36e * static_cast<double>(0.01f)));
        x_ec += static_cast<float>(facing_104) * velocity_x_f4;
        y_f0 += velocity_y_f8;
        rotation_12c = static_cast<float>(rotation_12c + 10.0);
        if (x_ec > 1680.0 || x_ec < -400.0 || y_f0 > 1480.0 || y_f0 < -520.0)
            {
            --lifetime_34c;
            return;
        }
        {
            if (advance_frame())
                --lifetime_34c;
            return;
        }

    case ReimuObjectUnlistedSpell202:
        if (field_190 == th123::CollisionClashOverpowered)
            {
            --lifetime_34c;
            return;
        }
        if (field_190 == th123::CollisionGrazed) {
            field_190 = 0;
            byte_194 = 1;
        }
        if (field_190 != 0 && frame_index_140 < 2) {
            publish_battle_layout_scalar(2.0f);
            frame_timer_142 = 0;
            frame_index_140 = 2;
            rotation_x_124 = 0.0f;
            rotation_y_128 = 0.0f;
            rotation_12c = 0.0f;
            scale_x_11c = 4.0f;
            scale_y_120 = 4.0f;
            return;
        }
        if (frame_index_140 == 0) {
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
            scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.1f));
            if (scale_x_11c > 1.0f) {
                scale_x_11c = 1.0f;
                scale_y_120 = 1.0f;
                frame_timer_142 = 0;
                frame_index_140 = 1;
                replace_secondary(
                    993 - sequence_index_13e, 40.0f, 15, 1, 2);
            }
        }
        if (frame_index_140 < 2) {
            turn_heading(0.0f, 0.25f, 50.0f);
            word_36e = static_cast<short>(word_36e + 50);
            motion_004.set_components(params_35c[SpawnParamHeading], static_cast<float>(word_36e * static_cast<double>(0.01f) + 10.0));
        }
        if (frame_index_140 == 2) {
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 0.0f;
            word_36e = 0;
            scale_x_11c = static_cast<float>(scale_x_11c - static_cast<double>(0.2f));
            scale_y_120 = static_cast<float>(scale_y_120 - static_cast<double>(0.2f));
            color_a_113 = static_cast<unsigned char>(color_a_113 - 10);
            if (scale_x_11c < 0.0f) {
                --lifetime_34c;
                return;
            }
        }
        motion_004.set_components(params_35c[SpawnParamHeading], static_cast<float>(word_36e * static_cast<double>(0.01f)));
        x_ec += static_cast<float>(facing_104) * velocity_x_f4;
        y_f0 += velocity_y_f8;
        rotation_12c = static_cast<float>(rotation_12c + 10.0);
        if (x_ec > 1480.0 || x_ec < -200.0 || y_f0 > 1280.0 || y_f0 < -320.0)
            {
            --lifetime_34c;
            return;
        }
        {
            if (advance_frame())
                --lifetime_34c;
            return;
        }

    case ReimuObjectUnlistedSpell205:
        if (field_190 == th123::CollisionClashOverpowered)
            {
            --lifetime_34c;
            return;
        }
        if (field_190 == th123::CollisionGrazed)
            field_190 = 0;
        word_372 = static_cast<short>(word_372 + 5);
        if (word_372 > 90)
            word_372 = 90;
        scale_y_120 = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(word_372)));
        scale_x_11c = static_cast<float>(4.0 - lookup_orientation_sine_quantized_abs(static_cast<float>(word_372)) * 3.0);
        if (word_36c == 0) {
            velocity_x_f4 = 1.5f;
            velocity_y_f8 = 0.0f;
            if (time_counter_144 > 10) {
                scale_x_11c = 1.0f;
                scale_y_120 = scale_x_11c;
                word_370 = 0;
                word_36e = 0;
                word_36c = 1;
            }
        }
        if (word_36c == 1) {
            byte_194 = 1;
            if (field_190 == th123::CollisionGrazed)
                field_190 = 0;
            if (field_190 != 0) {
                word_370 = static_cast<short>(word_370 + 1);
                if (word_370 > 10) {
                    word_370 = 0;
                    field_190 = 0;
                }
            }
            word_36e = static_cast<short>(word_36e + 1);
            if (word_36e > 300)
                word_36c = 2;
        }
        if (word_36c == 2) {
            byte_194 = 0;
            if (color_a_113 < 8)
                {
            --lifetime_34c;
            return;
        }
            color_a_113 = static_cast<unsigned char>(color_a_113 - 8);
            color_r_112 = static_cast<unsigned char>(color_r_112 - 8);
            color_g_111 = static_cast<unsigned char>(color_g_111 - 8);
        }
        x_ec += static_cast<float>(facing_104) * velocity_x_f4;
        y_f0 += velocity_y_f8;
        if (x_ec > 1480.0 || x_ec < -200.0 || y_f0 > 1280.0 || y_f0 < -320.0) {
            --lifetime_34c;
            return;
        }
        {
            if (advance_frame())
                --lifetime_34c;
            return;
        }

    case ReimuObjectHappouKibakujin:
        if (owner_398->action_id_13c == ReimuSpellHappouKibakujin) {
            x_ec = owner_398->x_ec;
            y_f0 = owner_398->y_f0;
        }
        if (field_190 != 0) {
            word_36c = static_cast<short>(word_36c + 1);
            if (word_36c > 2) {
                word_36c = 0;
                field_190 = 0;
            }
        }
        if (sequence_index_13e == 1) {
            if (time_counter_144 == 120 || (owner_398->action_id_13c != ReimuSpellHappouKibakujin && time_counter_144 <= 119)) {
                time_counter_144 = 121;
                float copied = 2.0f;
                owner_398->spawn_owned_object_via_manager(
                    ReimuObjectHappouKibakujin, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                    (&copied), 1);
            }
            if (time_counter_144 > 120) {
                byte_194 = 0;
                word_370 = static_cast<short>(word_370 + 4);
                if (word_370 > 90)
                    {
            --lifetime_34c;
            return;
        }
                scale_x_11c = static_cast<float>(scale_x_11c * 0.75);
            }
        }
        if (sequence_index_13e == 2) {
            scale_x_11c = static_cast<float>(lookup_orientation_cosine_quantized_abs(
                static_cast<float>(time_counter_144 * 3.0)) * static_cast<double>(0.05f) + scale_x_11c);
            scale_y_120 = static_cast<float>(lookup_orientation_cosine_quantized_abs(
                static_cast<float>(time_counter_144 * 3.0)) * static_cast<double>(0.05f) + scale_y_120);
            if (color_a_113 > 10) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 10);
            } else {
                --lifetime_34c;
                return;
            }
        }
        {
            if (advance_frame())
                --lifetime_34c;
            return;
        }

    case ReimuObjectMeijuAntou:
        if (field_190 == th123::CollisionClashOverpowered)
            {
            --lifetime_34c;
            return;
        }
        if (field_190 == th123::CollisionGrazed) {
            field_190 = 0;
            byte_194 = static_cast<unsigned char>(byte_194 + 1);
        }
        if (field_190 == th123::CollisionClashInterrupted && static_cast<signed char>(byte_194) > 0)
            field_190 = 0;
        if (sequence_index_13e == 0) {
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0)
                motion_004.set_components(params_35c[SpawnParamHeading], 15.0f);
            velocity_y_f8 = static_cast<float>(velocity_y_f8 - 0.5);
            if (static_cast<unsigned char>(crossed_surface_descending())) {
                word_36c = static_cast<short>(word_36c + 1);
                release_secondary();
                velocity_y_f8 = -velocity_y_f8;
                if (velocity_y_f8 > 17.5f)
                    velocity_y_f8 = 17.5f;
                field_190 = 0;
                if (word_36c >= 2 && frame_index_140 == 0) {
                    set_sequence_frame(1);
                    byte_194 = 0;
                    time_counter_144 = 0;
                    return;
                }
                replace_secondary(992, 60.0f, 20, 1, 2);
            }
            if ((x_ec > 1260.0f && facing_104 == 1) || (x_ec < 20.0f && facing_104 == -1)) {
                facing_104 = static_cast<signed char>(-facing_104);
                field_190 = 0;
            }
            if (frame_index_140 == 0 && byte_194 == 0) {
                next_sequence_frame();
                time_counter_144 = 0;
                release_secondary();
            }
            if (frame_index_140 == 1 && time_counter_144 >= 30) {
                scale_x_11c = static_cast<float>(scale_x_11c - static_cast<double>(0.1f));
                scale_y_120 = static_cast<float>(scale_y_120 - static_cast<double>(0.1f));
                color_a_113 = static_cast<unsigned char>(color_a_113 - 10);
                if (scale_x_11c < 0.0f)
                    {
            --lifetime_34c;
            return;
        }
            }
            x_ec += static_cast<float>(facing_104) * velocity_x_f4;
            y_f0 += velocity_y_f8;
            rotation_12c = static_cast<float>(rotation_12c + 10.0);
        }
        if (sequence_index_13e == 1) {
            if (color_a_113 < 12)
                {
            --lifetime_34c;
            return;
        }
            color_a_113 = static_cast<unsigned char>(color_a_113 - 12);
            color_r_112 = static_cast<unsigned char>(color_r_112 - 12);
            color_g_111 = static_cast<unsigned char>(color_g_111 - 12);
        }
        if (sequence_index_13e == 2) {
            scale_x_11c = static_cast<float>(scale_x_11c + 0.25);
            scale_y_120 = static_cast<float>(scale_y_120 + 0.25);
            if (color_a_113 >= 20) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 20);
            } else {
                --lifetime_34c;
                return;
            }
            color_r_112 = static_cast<unsigned char>(color_r_112 - 20);
            color_g_111 = static_cast<unsigned char>(color_g_111 - 20);
        }
        if (x_ec > 1480.0 || x_ec < -200.0 || y_f0 > 1280.0 || y_f0 < -320.0)
            {
            --lifetime_34c;
            return;
        }
        if (advance_frame())
            --lifetime_34c;
        if (sequence_index_13e == 0 && frame_timer_142 == 0 && frame_index_140 == 1)
            release_secondary();
        return;

    case ReimuObjectOnmyouKishinGyoku:
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
                sequence_index_13e == 0) {
            byte_194 = 99;
            word_36c = 0;
        }
        if (sequence_index_13e == 0) {
            velocity_x_f4 = 0.0f;
            velocity_y_f8 = 0.0f;
        }
        if (sequence_index_13e == 1)
            velocity_x_f4 = static_cast<float>(velocity_x_f4 + static_cast<double>(0.05f));
        if (field_190 == th123::CollisionGrazed) {
            ++byte_194;
            field_190 = 0;
        }
        if (field_190 != 0) {
            ++word_36c;
            if (word_36c > 5) {
                word_36c = 0;
                field_190 = 0;
            }
        }
        rotation_12c = static_cast<float>(rotation_12c - 1.0);
        x_ec = static_cast<float>(static_cast<float>(facing_104) * velocity_x_f4 + x_ec);
        y_f0 += velocity_y_f8;
        if (x_ec > 1680.0 || x_ec < -400.0)
            {
            --lifetime_34c;
            return;
        }
        {
            if (advance_frame())
                --lifetime_34c;
            return;
        }

    case ReimuObjectMusouFuuinB: {
        const double pulse = lookup_orientation_sine_quantized_abs(
            static_cast<float>(time_counter_144 * 6));
        scale_x_11c = static_cast<float>(pulse * 2.0 + 1.0);
        scale_y_120 = scale_x_11c;
        if (color_a_113 < 25)
            {
            --lifetime_34c;
            return;
        }
        color_a_113 = static_cast<unsigned char>(color_a_113 - 25);
        {
            if (advance_frame())
                --lifetime_34c;
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1)
                --lifetime_34c;
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2)
                --lifetime_34c;
            return;
        }
    }
    case ReimuObjectMusouMyoujuChild: {
        const float *const parameters = params_35c;
        rotation_12c = parameters[0];
        motion_004.set_components(parameters[0], parameters[1]);
        scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
        scale_y_120 = static_cast<float>(scale_y_120 * static_cast<double>(0.8f));
        if (color_a_113 < 10)
            {
            --lifetime_34c;
            return;
        }
        color_a_113 = static_cast<unsigned char>(color_a_113 - 10);
        x_ec = static_cast<float>(static_cast<float>(facing_104) * velocity_x_f4 + x_ec);
        y_f0 += velocity_y_f8;
        {
            if (advance_frame())
                --lifetime_34c;
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1)
                --lifetime_34c;
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2)
                --lifetime_34c;
            return;
        }
    }
    case ReimuObjectUnlistedSpell216:
        if (field_190 != 0) {
            word_36e = static_cast<short>(word_36e + 1);
            if (word_36e > 15) {
                word_36e = 0;
                field_190 = 0;
            }
        }
        if (sequence_index_13e <= 1) {
            switch (word_36c) {
            case 0: {
                ReimuUpdateFighterView *const owner = owner_398;
                if (owner->action_id_13c == FighterSpellActionFirst + 16) {
                    if (owner->sequence_index_13e <= 2) {
                        x_ec = owner->x_ec;
                    } else if (owner->sequence_index_13e >= 3 && owner->sequence_index_13e <= 5) {
                        if (owner->sequence_index_13e == 3 && owner->frame_index_140 == 1 &&
                                owner->frame_timer_142 == 0) {
                            scale_x_11c = 1.05f;
                            scale_y_120 = 0.95f;
                        }
                        if (scale_x_11c > 1.0f)
                            scale_x_11c = static_cast<float>(scale_x_11c - static_cast<double>(0.005f));
                        if (scale_y_120 < 1.0f)
                            scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.005f));
                        if (owner->sequence_index_13e == 5) {
                            if (word_370 % 30 == 0) {
                                float copied[3];
                                copied[2] = 2.0f;
                                for (float beam = 0.0f; beam < 8.0f; beam += 1.0f) {
                                    copied[0] = static_cast<float>(beam * 45.0);
                                    copied[1] = 30.0f;
                                    spawn_unparented(
                                        ReimuObjectUnlistedSpell216, x_ec, stage_surface_height(),
                                        static_cast<unsigned char>(facing_104), 1,
                                        copied, 3);
                                }
                            }
                            byte_194 = 99;
                            rotation_12c = static_cast<float>(rotation_12c + 2.0);
                        }
                        x_ec = owner_398->x_ec;
                        y_f0 = static_cast<float>(owner_398->y_f0 - 150.0);
                        word_370 = static_cast<short>(word_370 + 1);
                    } else {
                        word_36c = 1;
                        byte_194 = 0;
                    }
                } else {
                    word_36c = 1;
                    byte_194 = 0;
                }
                break;
            }
            case 1:
                if (color_a_113 < 10)
                    {
            --lifetime_34c;
            return;
        }
                color_a_113 = static_cast<unsigned char>(color_a_113 - 10);
                color_r_112 = static_cast<unsigned char>(color_r_112 - 10);
                color_g_111 = static_cast<unsigned char>(color_g_111 - 10);
                break;
            }
        }
        if (sequence_index_13e == 2) {
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.01f));
            scale_y_120 = scale_x_11c;
            motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
            params_35c[SpawnParamSpeed] = static_cast<float>(params_35c[SpawnParamSpeed] - 1.5);
            if (params_35c[SpawnParamSpeed] < 0.5f)
                params_35c[SpawnParamSpeed] = 0.5f;
            x_ec += static_cast<float>(facing_104) * velocity_x_f4;
            y_f0 = static_cast<float>(velocity_y_f8 * static_cast<double>(0.2f) + y_f0);
            if (color_a_113 < 5)
                {
            --lifetime_34c;
            return;
        }
            color_a_113 = static_cast<unsigned char>(color_a_113 - 5);
        }
        {
            if (advance_frame())
                --lifetime_34c;
            return;
        }

    case SEVEN_ORB_OBJECT: {
        float seven_orb_sequence_packet[3];
        float seven_orb_owner_packet[3];
        if (field_190 == th123::CollisionClashOverpowered)
            {
            --lifetime_34c;
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (owner_398->action_id_13c == RELEASE_SEVEN_ORB_SPELL) {
                field_384 = static_cast<float>(field_384 - 0.5);
                if (field_384 <= -15.0)
                    field_384 = -15.0f;
                params_35c[SpawnParamHeading] =
                    params_35c[SpawnParamHeading] + field_384;
                field_378 = static_cast<float>(field_378 + static_cast<double>(0.05f));
                if (field_378 >= 1.0f)
                    field_378 = 1.0f;
                rotation_12c = static_cast<float>(lookup_orientation_sine_quantized_abs(
                    static_cast<float>(time_counter_144 * 4.0)) * field_37c);
                x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[SpawnParamHeading]) * params_35c[SpawnParamRadius1] +
                    owner_398->x_ec);
                y_f0 =
                    static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[SpawnParamHeading]) *
                                           params_35c[SpawnParamRadius1] * field_378 +
                                       (owner_398->y_f0 + 100.0));
                if (owner_398->sequence_index_13e >= 2) {
                    seven_orb_sequence_packet[0] = 0.0f;
                    seven_orb_sequence_packet[1] = 0.0f;
                    seven_orb_sequence_packet[2] = 2.0f;
                    spawn_unparented(
                        SEVEN_ORB_OBJECT, x_ec, y_f0,
                        static_cast<unsigned char>(facing_104), 1,
                        seven_orb_sequence_packet, 3);
                    --lifetime_34c;
                    return;
                }
            } else {
                field_384 = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144)) * 10.0);
                params_35c[SpawnParamHeading] =
                    params_35c[SpawnParamHeading] + field_384;
                rotation_12c = static_cast<float>(lookup_orientation_sine_quantized_abs(
                    static_cast<float>(time_counter_144 * 4.0)) * field_37c);
                x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[SpawnParamHeading]) * params_35c[SpawnParamRadius1] +
                    owner_398->x_ec);
                y_f0 =
                    static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[SpawnParamHeading]) *
                                           params_35c[SpawnParamRadius1] * field_378 +
                                       (owner_398->y_f0 + 100.0));
                if (lookup_orientation_sine_quantized_abs(params_35c[SpawnParamHeading]) < 0.0)
                    byte_358 = -1;
                else
                    byte_358 = 1;
                params_35c[SpawnParamRadius1] += field_380;
                field_380 = static_cast<float>(field_380 - static_cast<double>(0.4f));
                if (field_380 < 0.0f)
                    field_380 = 0.0f;
            }
            if (word_36c == 0 && owner_398->orb_charges > params_35c[SpawnParamOrdinal3]) {
                word_36c = 1;
                float copied[3] = {0.0f, 0.0f, 1.0f};
                spawn_parented(
                    SEVEN_ORB_OBJECT, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                    copied, 3);
                copied[2] = 2.0f;
                spawn_unparented(
                    SEVEN_ORB_OBJECT, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                    copied, 3);
                owner_398->dispatch_character_wave_handle(23);
            }
            if (owner_398->orb_charge_ticks <= 0 &&
                    owner_398->action_id_13c != RELEASE_SEVEN_ORB_SPELL) {
                seven_orb_owner_packet[0] = 0.0f;
                seven_orb_owner_packet[1] = 0.0f;
                seven_orb_owner_packet[2] = 2.0f;
                spawn_unparented(
                    SEVEN_ORB_OBJECT, x_ec, y_f0,
                    static_cast<unsigned char>(facing_104), 1,
                    seven_orb_owner_packet, 3);
                --lifetime_34c;
                return;
            }
            break;
        case 1:
            if (!related_39c)
                {
            --lifetime_34c;
            return;
        }
            x_ec = related_39c->x_ec;
            y_f0 = related_39c->y_f0;
            color_a_113 = static_cast<unsigned char>(lookup_orientation_sine_quantized_abs(
                static_cast<float>(related_39c->time_counter_144 * 3.0)) * 127.0 + 127.0);
            color_r_112 = static_cast<unsigned char>(lookup_orientation_sine_quantized_abs(
                static_cast<float>(related_39c->time_counter_144 * 3.0)) * 127.0 + 127.0);
            color_g_111 = static_cast<unsigned char>(lookup_orientation_sine_quantized_abs(
                static_cast<float>(related_39c->time_counter_144 * 3.0)) * 127.0 + 127.0);
            break;
        case 2:
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.15f));
            scale_y_120 = scale_x_11c;
            if (color_a_113 < 15)
                {
            --lifetime_34c;
            return;
        }
            color_a_113 = static_cast<unsigned char>(color_a_113 - 15);
            color_g_111 = static_cast<unsigned char>(color_g_111 - 15);
            color_r_112 = static_cast<unsigned char>(color_r_112 - 15);
            break;
        case 3:
            advance_six(0);
            x_ec += static_cast<float>(facing_104) * velocity_x_f4;
            y_f0 += velocity_y_f8;
            if (x_ec > 1380.0 || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -200.0) {
                --lifetime_34c;
                return;
            }
            break;
        case 4:
            scale_x_11c = static_cast<float>(scale_x_11c + 0.5);
            scale_y_120 = scale_x_11c;
            if (color_a_113 >= 10) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 10);
            } else {
                --lifetime_34c;
                return;
            }
            break;
        case 5:
            rotation_12c += field_378;
            field_378 = static_cast<float>(field_378 * static_cast<double>(0.95f));
            scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.15f));
            scale_y_120 = static_cast<float>(scale_y_120 * static_cast<double>(0.97f));
            if (time_counter_144 < 15 || color_a_113 < 15)
                {
            --lifetime_34c;
            return;
        }
            color_a_113 = static_cast<unsigned char>(color_a_113 - 15);
            break;
        }
        {
            if (advance_frame())
                --lifetime_34c;
            return;
        }

    }

    case 900:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  switch(sequence_index_13e){
  case 0:
   if(owner_398->check_469ef0())RETIRE();
   if(health_184<0)RETIRE();
   if(word_36c==0){
    params_35c[0]-=field_378*2.0f;
    if(time_counter_144>=static_cast<int>(params_35c[3]))word_36c=1;
   }
   if(word_36c==1){
    params_35c[1]*=0.99f;
    if(params_35c[1]<=1.0f){
     float payload[3]={random_float(360),0.2f,2.0f};
     if(g_battle_difficulty==2)payload[2]=5.0f;
     else if(g_battle_difficulty==3)payload[2]=6.0f;
     spawn_unparented(900,x_ec,y_f0,facing_104,1,payload,3);
     payload[2]=3.0f;
     spawn_unparented(900,x_ec,y_f0,facing_104,1,payload,3);
     RETIRE();
    }
    params_35c[0]=field_378+params_35c[0];
   }
   rotation_12c=params_35c[0];
   motion_004.set_components(params_35c[0],params_35c[1]);
   break;
  case 1: {
   if(related_39c==0)RETIRE();
   x_ec=related_39c->x_ec;
   y_f0=related_39c->y_f0;
   if(time_counter_144%5==0){
    float payload[3]={0.0f,0.0f,4.0f};
    spawn_unparented(900,x_ec,y_f0,facing_104,-1,payload,3);
   }
   break;
  }
  case 2:case 5:case 6:
   if(word_370==0){
    advance_six(10);
    if(field_190==4 || field_190==8 || field_190==6){word_370=1;byte_194=0;}
    if(field_190!=0){
     if(++word_36e>=3){word_36e=0;field_190=0;}
    }
    if(byte_194==0 || owner_398->check_469ef0() || time_counter_144>=word_36c){
     word_370=1;
     byte_194=0;
     return;
    }
   }else{
    scale_y_120=scale_x_11c=scale_x_11c+AS_DOUBLE(0.1f);
    if(color_a_113>=20){
     color_a_113-=20;
     color_g_111-=20;
     color_r_112-=20;
    }else RETIRE();
   }
   break;
  case 3:
   scale_y_120=scale_x_11c=params_35c[1]+scale_x_11c;
   params_35c[1]*=0.9f;
   break;
  case 4:
   scale_y_120=scale_x_11c=scale_x_11c*0.96f;
   if(color_a_113>=10)color_a_113-=10; else RETIRE();
   break;
  }
  x_ec=facing_104*velocity_x_f4+x_ec;
  y_f0=velocity_y_f8+y_f0;
  FRAME_EXIT();

    case 901:
  switch(sequence_index_13e){
  case 0: {
   if(owner_398->check_469ef0())RETIRE();
   motion_004.set_components(params_35c[0],params_35c[1]);
   rotation_12c+=5.0;
   advance_six(0);
   if(time_counter_144==4 && y_f0<960.0 && -200.0<y_f0 && x_ec<1480.0f && x_ec>-200.0){
    float payload[3]={params_35c[0],0.0f,0.0f};
    spawn_unparented(901,
                     static_cast<float>(lookup_orientation_cosine_quantized_abs(-payload[0])*80.0*facing_104+x_ec),
                     static_cast<float>(lookup_orientation_sine_quantized_abs(-payload[0])*80.0+y_f0),
                     facing_104,1,payload,3);
    payload[2]=1.0f;
    spawn_unparented(901,
                     static_cast<float>(lookup_orientation_cosine_quantized_abs(-payload[0])*80.0*facing_104+x_ec),
                     static_cast<float>(lookup_orientation_sine_quantized_abs(-payload[0])*80.0+y_f0),
                     facing_104,1,payload,3);
   }
   if(time_counter_144>10){
    if(color_a_113>15)color_a_113-=15; else RETIRE();
    byte_194=0;
   }
   break;
  }
  case 1:
   velocity_y_f8=3.0f;
   rotation_12c+=5.0;
   if(time_counter_144>10){
    if(color_a_113>15)color_a_113-=15; else RETIRE();
    byte_194=0;
   }
   break;
  }
  x_ec=facing_104*velocity_x_f4+x_ec;
  y_f0=velocity_y_f8+y_f0;
  FRAME_EXIT();

    case 910:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  switch(sequence_index_13e){
  case 0:case 1:case 2:
   advance_six(0);
   if(frame_timer_142==0 && frame_index_140==1){
    field_190=0;
    replace_secondary(993-sequence_index_13e,40.0f,15,1,2);
   }
   if(frame_index_140<2){
    if(owner_398->check_469ef0()){
      byte_194=0;
      frame_timer_142=0;
      frame_index_140=2;
      rotation_x_124=0.0f;
      rotation_y_128=0.0f;
      rotation_12c=0.0f;
      scale_x_11c=4.0f;
      scale_y_120=4.0f;
      float payload[3]={0.0f,0.0f,static_cast<float>(sequence_index_13e)};
      spawn_unparented(ReimuObjectMusouFuuinB,x_ec,y_f0,facing_104,1,payload,3);
      for(int remaining=4;remaining!=0;--remaining){
       payload[0]=static_cast<float>(mt19937_next_u32()%360u);
       spawn_unparented(ReimuObjectMusouMyoujuChild,x_ec,y_f0,facing_104,1,payload,3);
      }
    }
    if(field_190!=0){
     byte_194=0;
     publish_battle_layout_scalar(2.0f);
     frame_timer_142=0;
      frame_index_140=2;
      rotation_x_124=0.0f;
      rotation_y_128=0.0f;
      rotation_12c=0.0f;
      scale_x_11c=4.0f;
      scale_y_120=4.0f;
      float payload[3]={0.0f,0.0f,static_cast<float>(sequence_index_13e)};
      spawn_unparented(ReimuObjectMusouFuuinB,x_ec,y_f0,facing_104,1,payload,3);
      for(int remaining=4;remaining!=0;--remaining){
       payload[0]=static_cast<float>(mt19937_next_u32()%360u);
       spawn_unparented(ReimuObjectMusouMyoujuChild,x_ec,y_f0,facing_104,1,payload,3);
      }
     return;
    }
   }
   if(frame_index_140==0){
    turn_heading(0.0f,2.0f,100.0f);
    word_36e-=50;
    if(word_36e<0){
     word_36e=0;
     frame_index_140=1;
     frame_timer_142=0;
     scale_y_120=scale_x_11c=1.5f;
     return;
    }
    grow(scale_x_11c,scale_y_120,0.1f);
    if(scale_x_11c>1.5f)scale_y_120=scale_x_11c=1.5f;
    motion_004.set_components(params_35c[0],static_cast<float>(word_36e*AS_DOUBLE(0.01f)));
   }
   if(frame_index_140==1){
    turn_heading(0.0f,4.5f,100.0f);
    word_36e+=75;
    motion_004.set_components(params_35c[0],static_cast<float>(word_36e*AS_DOUBLE(0.01f)));
   }
   if(frame_index_140==2){
    velocity_x_f4=0.0f;
    velocity_y_f8=0.0f;
    word_36e=0;
    shrink(scale_x_11c,scale_y_120,0.2f);
    color_a_113-=10;
    if(scale_x_11c<0.0f)RETIRE();
   }
   motion_004.set_components(params_35c[0],static_cast<float>(word_36e*AS_DOUBLE(0.01f)));
   x_ec=facing_104*velocity_x_f4+x_ec;
   y_f0=velocity_y_f8+y_f0;
   rotation_12c+=10.0;
   if(x_ec>1680.0 || x_ec<-400.0 || y_f0>1480.0f || y_f0<-520.0f)RETIRE();
   break;
  case 3:case 4:case 5:
   if(time_counter_144%4==0)rotation_12c=random_float(360);
   if(word_36c==0){
    if(owner_398->check_469ef0()){word_36c=1;return;}
    facing_104=owner_398->facing_104;
   x_ec=lookup_orientation_cosine_quantized_abs(-params_35c[0])*params_35c[1]*facing_104+owner_398->x_ec;
   y_f0=lookup_orientation_sine_quantized_abs(-params_35c[0])*params_35c[1]+(owner_398->y_f0+100.0);
    params_35c[0]+=field_378;
    field_378+=AS_DOUBLE(0.01f);
    if(field_378>=1.0f)field_378=1.0f;
    params_35c[1]=static_cast<float>(200.0-lookup_orientation_cosine_quantized_abs(static_cast<float>(time_counter_144))*200.0);
    if(time_counter_144>=90){
     params_35c[1]=200.0f;
     select_sequence(sequence_index_13e+6);
     return;
    }
   }
   if(word_36c==1)RETIRE();
   break;
  case 6:case 7:case 8:
   if(time_counter_144%4==0)rotation_12c=random_float(360);
   if(word_36c==0){
    params_35c[0]+=field_378;
    field_378+=AS_DOUBLE(0.01f);
    if(field_378>=1.0f)field_378=1.0f;
    params_35c[3]+=1.0;
    if(params_35c[3]>=60.0){
     params_35c[3]=180.0f;
     select_sequence(sequence_index_13e+3);
     byte_194=0;
     field_190=0;
     return;
    }
    if(owner_398->check_469ef0()){word_36c=1;return;}
    facing_104=owner_398->facing_104;
   x_ec=lookup_orientation_cosine_quantized_abs(-params_35c[0])*params_35c[1]*facing_104+owner_398->x_ec;
   y_f0=lookup_orientation_sine_quantized_abs(-params_35c[0])*params_35c[1]+(owner_398->y_f0+100.0);
    advance_six(0);
    advance_phase(0);
    if(field_190!=0){
     if(++word_36e>=5){word_36e=0;field_190=0;byte_194=1;}
    }
    if(owner_398->action_id_13c==720 && owner_398->sequence_index_13e==2){
     float payload[3]={params_35c[0],0.0f,static_cast<float>(sequence_index_13e-6.0)};
     spawn_unparented(910,x_ec,y_f0,facing_104,1,payload,3);
     payload[1]=payload[0]=0.0f;
     spawn_unparented(890,x_ec,y_f0,facing_104,1,payload,3);
     RETIRE();
    }
   }
   if(word_36c==1)RETIRE();
   break;
  case 9:case 10:case 11:
   if(time_counter_144%4==0)rotation_12c=random_float(360);
   if(word_36c==0){
    params_35c[0]+=field_378;
    field_378+=AS_DOUBLE(0.01f);
    if(field_378>=1.0f)field_378=1.0f;
    params_35c[3]-=1.0;
    if(params_35c[3]<=0.0f){
     owner_398->dispatch_character_wave_handle(28);
     float payload[3]={0.0f,0.5f,static_cast<float>(sequence_index_13e+3.0)};
     spawn_unparented(910,x_ec,y_f0,facing_104,1,payload,3);
     for(int i=0;i<word_370;++i){
      payload[0]=static_cast<float>(params_35c[0]+5.0-random_float(10));
      payload[1]=static_cast<float>(random_float(50)*AS_DOUBLE(0.1f)+3.0);
      payload[2]=static_cast<float>(sequence_index_13e+6.0);
      spawn_unparented(910,x_ec,y_f0,facing_104,1,payload,3);
     }
     select_sequence(sequence_index_13e-3);
     byte_194=1;
     field_190=0;
     return;
    }
    if(owner_398->check_469ef0()){word_36c=1;return;}
    int bonus=0;
    if(g_battle_difficulty==2)bonus=250;
    else if(g_battle_difficulty==3)bonus=500;
    if(health_184<-bonus){
     owner_398->round_damage_188+=word_374;
     RETIRE();
    }
    facing_104=owner_398->facing_104;
   x_ec=lookup_orientation_cosine_quantized_abs(-params_35c[0])*params_35c[1]*facing_104+owner_398->x_ec;
   y_f0=lookup_orientation_sine_quantized_abs(-params_35c[0])*params_35c[1]+(owner_398->y_f0+100.0);
    if(owner_398->action_id_13c==720 && owner_398->sequence_index_13e==2){
     float payload[3]={params_35c[0],0.0f,static_cast<float>(sequence_index_13e-9.0)};
     spawn_unparented(910,x_ec,y_f0,facing_104,1,payload,3);
     payload[1]=payload[0]=0.0f;
     spawn_unparented(890,x_ec,y_f0,facing_104,1,payload,3);
     RETIRE();
    }
   }
   if(word_36c==1)RETIRE();
   break;
  case 12:case 13:case 14:
   scale_y_120=scale_x_11c=params_35c[1]+scale_x_11c;
   params_35c[1]-=AS_DOUBLE(0.05f);
   if(params_35c[1]<0.01f)params_35c[1]=0.01f;
   if(color_a_113>=10)color_a_113-=10; else RETIRE();
   break;
  case 15:case 16:case 17:
   if(word_36c==0){
    if(g_battle_difficulty==2)advance_six(5);
    if(g_battle_difficulty==3)advance_six(0);
    if(byte_194<=0 || time_counter_144>=180 || owner_398->check_469ef0()){
     word_36c=1;
     byte_194=0;
     velocity_x_f4*=0.25;
     velocity_y_f8*=0.25;
    }
   }else{
    if(color_a_113>=20)color_a_113-=20; else RETIRE();
   }
   x_ec=facing_104*velocity_x_f4+x_ec;
   y_f0=velocity_y_f8+y_f0;
   break;
  }
  if(advance_frame())--lifetime_34c;
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==1)--lifetime_34c;
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==2)--lifetime_34c;
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==3)--lifetime_34c;
  return;

    case 820:
  switch(sequence_index_13e){
  case 3:
   if(owner_398->action_id_13c!=540 && owner_398->action_id_13c!=542)RETIRE();
   if(owner_398->sequence_index_13e!=3)RETIRE();
   x_ec=owner_398->x_ec;
   y_f0=owner_398->y_f0;
   break;
  case 0:case 1:
   if(owner_398->action_id_13c!=541 && owner_398->action_id_13c!=542)RETIRE();
   if(owner_398->sequence_index_13e!=3 && owner_398->sequence_index_13e!=4){
    select_sequence(2);
    return;
   }
   x_ec=owner_398->x_ec;
   y_f0=owner_398->y_f0;
   break;
  }
  if(advance_frame())--lifetime_34c;
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==3)--lifetime_34c;
  return;

    case 826:
  switch(sequence_index_13e){
  case 0:case 1:
   if(owner_398->action_id_13c!=565 && owner_398->action_id_13c!=566)RETIRE();
   if(owner_398->sequence_index_13e>1){
    select_sequence(2);
    return;
   }
   x_ec=owner_398->x_ec;
   y_f0=owner_398->y_f0;
   break;
  }
  FRAME_EXIT();

    case 827:
  if(field_190==th123::CollisionClashOverpowered)RETIRE();
  switch(sequence_index_13e){
  case 0:case 2:
   advance_six(owner_398->skill_levels_6a4[11]*3+7);
   if(field_190==6){
    next_sequence_block();
    return;
   }
   if(field_190!=0){
    if(++word_36c>=7){field_190=0;word_36c=0;}
   }
   if(owner_398->action_id_13c<570 || owner_398->action_id_13c>574 || owner_398->sequence_index_13e!=2){
    next_sequence_block();
    return;
   }
   x_ec=owner_398->x_ec;
   y_f0=owner_398->y_f0;
   break;
  }
  if(advance_frame())--lifetime_34c;
  if(time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==2)--lifetime_34c;
  return;

    case 857:
  switch(sequence_index_13e){
  case 3:
   field_37c-=6.0;
   if(related_39c!=0){
    field_378=lookup_orientation_sine(45)*related_39c->field_378*2.0f;
    x_ec=related_39c->x_ec;
    y_f0=related_39c->y_f0;
    if(related_39c->word_36c==2 && word_36c<=1)word_36c=2;
   }else{
    word_36c=2;
    byte_194=0;
   }
   if(word_36c==0 && related_39c!=0 && related_39c->word_36c==1){
    word_36c=1;
    byte_194=1;
   }
   if(word_36c==1){
    scale_y_120+=AS_DOUBLE(0.1f);
    if(scale_y_120>1.0f)scale_y_120=1.0f;
    publish_bounds(0,static_cast<int>(scale_y_120*-20.0),static_cast<int>(field_378),
                   static_cast<int>(scale_y_120*20.0),static_cast<int>(params_35c[0]),0,0);
    advance_six(0);
   }
   if(word_36c>=2){
    byte_194=0;
    scale_y_120*=0.95f;
    if(++word_36c>=12){
     if(color_a_113>=15)color_a_113-=15; else RETIRE();
    }
   }
   break;
  case 0:case 1:
   if(time_counter_144%4==0)rotation_12c=random_float(360);
   if(word_36c==0){
    params_35c[1]*=0.85f;
    if(time_counter_144>=15){
     word_36c=1;
     if(params_35c[1]>2.0f)params_35c[1]=2.0f;
     time_counter_144=0;
    }
   }
   if(word_36c==1 && time_counter_144>=60)word_36c=2;
   if(word_36c==2){
    scale_y_120=scale_x_11c=scale_x_11c*0.92f;
    if(color_a_113>=5)color_a_113-=5; else RETIRE();
   }
   motion_004.set_components(params_35c[0],params_35c[1]);
   field_378=params_35c[1]+field_378;
   break;
  }
  x_ec=facing_104*velocity_x_f4+x_ec;
  y_f0=velocity_y_f8+y_f0;
  if(advance_frame())--lifetime_34c;
  if(sequence_index_13e==3)set_crop_rect(field_37c,0.0f,field_378,128.0f);
  return;

    case 920:
  switch(sequence_index_13e){
  case 3:
   if(owner_398->check_469ef0())word_36c=2;
   field_37c-=6.0;
   if(related_39c!=0){
    field_378=lookup_orientation_sine(45)*related_39c->field_378*2.0f;
    x_ec=related_39c->x_ec;
    y_f0=related_39c->y_f0;
    if(related_39c->word_36c==2 && word_36c<=1)word_36c=2;
   }else{
    word_36c=2;
    byte_194=0;
   }
   if(word_36c==0 && related_39c!=0 && related_39c->word_36c==1){
    word_36c=1;
    byte_194=1;
   }
   if(word_36c==1){
    scale_y_120+=AS_DOUBLE(0.1f);
    if(scale_y_120>2.0f)scale_y_120=2.0f;
    publish_bounds(0,static_cast<int>(scale_y_120*-20.0),static_cast<int>(field_378),
                   static_cast<int>(scale_y_120*20.0),static_cast<int>(params_35c[0]),0,0);
    advance_six(0);
    advance_phase(0);
    if(field_190!=0){
     if(++word_36e>=20){word_36e=0;byte_194=1;field_190=0;}
    }
   }
   if(word_36c>=2){
    byte_194=0;
    scale_y_120*=0.95f;
    if(++word_36c>=12){
     if(color_a_113>=15)color_a_113-=15; else RETIRE();
    }
   }
   break;
  case 0:case 1:
   if(owner_398->check_469ef0())word_36c=2;
   if(time_counter_144%4==0)rotation_12c=random_float(360);
   if(word_36c==0){
    field_380+=params_35c[1];
    float distance=(target_170->x_ec-field_384)*(target_170->x_ec-field_384)
       +(target_170->y_f0+100.0-field_388)*(target_170->y_f0+100.0-field_384);
    if(field_380*field_380>=distance){
     ++word_36e;
     if(params_35c[1]>3.0f)params_35c[1]=3.0f;
     if(word_36e>=20)word_36c=1;
     time_counter_144=0;
    }
    if(time_counter_144>=120){
     word_36c=1;
     if(params_35c[1]>3.0f)params_35c[1]=3.0f;
     time_counter_144=0;
    }
   }
   if(word_36c==1){
    if(time_counter_144>=static_cast<int>(params_35c[3]))word_36c=2;
   }
   if(word_36c==2){
    scale_y_120=scale_x_11c=scale_x_11c*0.92f;
    if(color_a_113>=5)color_a_113-=5; else RETIRE();
   }
   motion_004.set_components(params_35c[0],params_35c[1]);
   field_378=params_35c[1]+field_378;
   break;
  }
  x_ec=facing_104*velocity_x_f4+x_ec;
  y_f0=velocity_y_f8+y_f0;
  if(advance_frame())--lifetime_34c;
  if(sequence_index_13e==3)set_crop_rect(field_37c,0.0f,field_378,128.0f);
  return;

    case 921:
  if(sequence_index_13e==0){
   if(color_a_113>=10)color_a_113-=10; else RETIRE();
  }
  FRAME_EXIT();

    case 922:
  switch(sequence_index_13e){
  case 0:case 1:case 2:case 3:
   motion_004.set_components(params_35c[0],params_35c[1]);
   if(word_36c==0){
    if(byte_194<=0 || time_counter_144>=word_36e){
     byte_194=0;
     word_36c=1;
     params_35c[1]=1.0f;
    }
   }else{
    if(color_a_113>=10)color_a_113-=10; else RETIRE();
   }
   x_ec=facing_104*velocity_x_f4+x_ec;
   y_f0=velocity_y_f8+y_f0;
   if(x_ec>1280.0f || x_ec<-40.0f || y_f0>960.0 || y_f0<-200.0)RETIRE();
   break;
  }
  FRAME_EXIT();

    case 930:
  switch(sequence_index_13e){
  case 0:case 1: {
   advance_six(0);
   if(field_190!=0){
    if(++word_36e>=5){word_36e=0;field_190=0;}
   }
   short health_limit;
   switch(g_battle_difficulty){
   case 0:health_limit=500;break;
   case 1:health_limit=1000;break;
   case 2:health_limit=1100;break;
   case 3:health_limit=1200;break;
   }
   if(byte_194<=0 || health_184<-health_limit){
    if(health_184<-health_limit){
     owner_398->round_damage_188+=200;
     RETIRE();
    }
    select_sequence(2);
    return;
   }
   if(word_36c==0){
    if(owner_398->action_id_13c!=740){
    word_36c=2;
    byte_194=0;
    select_sequence(2);
    return;
   }
    x_ec=static_cast<float>(facing_104*owner_398->frame_data_158->offset_x_98)+owner_398->x_ec;
    y_f0=owner_398->y_f0-static_cast<float>(owner_398->frame_data_158->offset_y_9c);
    if(owner_398->sequence_index_13e==3 && owner_398->frame_index_140==8){
     word_36c=1;
     turn_heading(0.0f,180.0f,100.0f);
     owner_398->dispatch_character_wave_handle(12);
     motion_004.set_components(params_35c[0],3.0f);
     if(g_battle_difficulty==2 || g_battle_difficulty==3){
       float payload[3]={static_cast<float>(params_35c[0]+30.0),3.0f,3.0f};
       spawn_unparented(930,x_ec,y_f0,facing_104,1,payload,3);
       payload[0]=static_cast<float>(params_35c[0]-30.0);
       spawn_unparented(930,x_ec,y_f0,facing_104,1,payload,3);
      if(g_battle_difficulty==3){
       float wide[3]={static_cast<float>(params_35c[0]+60.0),3.0f,3.0f};
       spawn_unparented(930,x_ec,y_f0,facing_104,1,wide,3);
       wide[0]=static_cast<float>(params_35c[0]-60.0);
       spawn_unparented(930,x_ec,y_f0,facing_104,1,wide,3);
      }
     }
     return;
    }
   }
   if(word_36c==1 && owner_398->check_469ef0()){
    word_36c=2;
    byte_194=0;
    select_sequence(2);
    return;
   }
   break;
  }
  case 2:
   scale_y_120=scale_x_11c=scale_x_11c*0.97f;
   velocity_x_f4=0.0f;
   velocity_y_f8=0.0f;
   if(color_a_113>=10)color_a_113-=10; else RETIRE();
   break;
  case 3: {
   advance_six(0);
   if(field_190!=0){
    if(++word_36e>=5){word_36e=0;field_190=0;}
   }
   short health_limit;
   switch(g_battle_difficulty){
   case 0:health_limit=500;break;
   case 1:health_limit=1000;break;
   case 2:health_limit=1100;break;
   case 3:health_limit=1200;break;
   }
   if(byte_194<=0 || health_184<-health_limit){
    if(health_184<-health_limit){
     owner_398->round_damage_188+=200;
     RETIRE();
    }
    select_sequence(2);
    return;
   }
   if(owner_398->check_469ef0()){
    word_36c=2;
    byte_194=0;
    select_sequence(2);
    return;
   }
   break;
  }
  }
  x_ec=facing_104*velocity_x_f4+x_ec;
  y_f0=velocity_y_f8+y_f0;
  if(x_ec>=1580.0f || x_ec<=-300.0f || y_f0>1280.0f || y_f0<-500.0)RETIRE();
  FRAME_EXIT();

    case 931:case 932:case 933:
  switch(sequence_index_13e){
  case 0:case 1:
   advance_six(0);
   if(field_190!=0){
    if(++word_36e>=5){word_36e=0;field_190=0;}
   }
   if(word_36c==0){
    if(owner_398->action_id_13c!=740){
     word_36c=2;
     byte_194=0;
     return;
    }
    x_ec=static_cast<float>(facing_104*owner_398->frame_data_158->offset_x_98)+owner_398->x_ec;
    y_f0=owner_398->y_f0-static_cast<float>(owner_398->frame_data_158->offset_y_9c);
    if(owner_398->sequence_index_13e==3 && owner_398->frame_index_140==8){
     owner_398->dispatch_character_wave_handle(13);
     word_36c=1;
     turn_heading(0.0f,180.0f,100.0f);
     motion_004.set_components(params_35c[0],2.0f);
     return;
    }
   }
   if(word_36c==1 && owner_398->check_469ef0()){
    word_36c=2;
    byte_194=0;
    return;
   }
   if(word_36c==2){
    byte_194=0;
    scale_y_120=scale_x_11c=scale_x_11c*0.98f;
    if(color_a_113>=10)color_a_113-=10; else RETIRE();
   }
   break;
  }
  x_ec=facing_104*velocity_x_f4+x_ec;
  y_f0=velocity_y_f8+y_f0;
  if(x_ec>=1580.0f || x_ec<=-300.0f || y_f0>1280.0f || y_f0<-500.0)RETIRE();
  FRAME_EXIT();

    case 970:
  switch(sequence_index_13e){
  case 0:case 1:case 2:
   params_35c[1]*=0.95f;
   scale_y_120=scale_x_11c=scale_x_11c*0.98f;
   rotation_12c=field_378+rotation_12c;
   if(owner_398->check_469ef0())word_36c=2;
   if(word_36c==0){
    if(color_a_113<=240)color_a_113+=15;
    else{color_a_113=255;word_36c=1;}
    x_ec=lookup_orientation_cosine_quantized_abs(-params_35c[0])*params_35c[1]*facing_104+field_37c;
    y_f0=lookup_orientation_sine_quantized_abs(-params_35c[0])*params_35c[1]+field_380;
   }
   if(word_36c==1){
    ++word_36e;
    x_ec=lookup_orientation_cosine_quantized_abs(-params_35c[0])*params_35c[1]*facing_104+field_37c;
    y_f0=lookup_orientation_sine_quantized_abs(-params_35c[0])*params_35c[1]+field_380;
    word_36c=2;
   }
   if(word_36c==2){
    x_ec=lookup_orientation_cosine_quantized_abs(-params_35c[0])*params_35c[1]*facing_104+field_37c;
    y_f0=lookup_orientation_sine_quantized_abs(-params_35c[0])*params_35c[1]+field_380;
    if(color_a_113>5)color_a_113-=5; else RETIRE();
   }
   break;
  }
  FRAME_EXIT();

    case 971:
  switch(sequence_index_13e){
  case 0:
   velocity_x_f4*=0.995f;
   velocity_y_f8+=0.25;
   scale_y_120=scale_x_11c=scale_x_11c+AS_DOUBLE(0.01f);
   if(time_counter_144>=20){
    if(color_a_113>=5)color_a_113-=5; else RETIRE();
   }
   break;
  case 1:
   params_35c[1]*=0.99f;
   scale_y_120=scale_x_11c=scale_x_11c+AS_DOUBLE(0.02f);
   motion_004.set_components(params_35c[0],params_35c[1]);
   if(color_a_113>=5)color_a_113-=5; else RETIRE();
   break;
  }
  x_ec=facing_104*velocity_x_f4+x_ec;
  y_f0=velocity_y_f8+y_f0;
  FRAME_EXIT();

    case KNOCKDOWN_EFFECT: {
        color_a_113 = owner_398->color_a_113;
        if (sequence_index_13e == EFFECT_FOLLOW_TUMBLE || sequence_index_13e == EFFECT_FOLLOW_GETUP)
            y_f0 = owner_398->y_f0;
        else
            y_f0 = owner_398->stage_surface_height();
        x_ec = owner_398->x_ec;
        owner_398->knockdown_effect_spawned = 1;
        ReimuUpdateFighterView *const owner = owner_398;
        if (owner->sequence_index_13e == 0 && owner->frame_index_140 == 0 &&
                ((owner->action_id_13c >= FighterAirHit && owner->action_id_13c <= FighterAirHitBlownBackGroundBounce) ||
                owner->action_id_13c == FighterAirRecoverBackward ||
                owner->action_id_13c == FighterAirRecoverForward ||
                owner->action_id_13c == FighterAirGuardCrush)) {
            --lifetime_34c;
            owner_398->knockdown_effect_spawned = 0;
            return;
        }
        if (owner->sequence_index_13e == 0 && owner->frame_index_140 == 0 &&
                owner->action_id_13c >= FighterHeldDazed && owner->action_id_13c <= FighterHeldRangeEnd - 1) {
            --lifetime_34c;
            owner_398->knockdown_effect_spawned = 0;
            return;
        }
        if (sequence_index_13e == EFFECT_FOLLOW_TUMBLE &&
            (owner->action_id_13c == FighterGroundImpact - 1 ||
             owner->action_id_13c == FighterGroundImpact) &&
            owner->sequence_index_13e == 3) {
            next_sequence_block();
            rotation_12c = 0.0f;
            return;
        }
        if (sequence_index_13e == EFFECT_WAIT_ON_STAGE &&
            (owner->action_id_13c == FighterGetUp || owner->action_id_13c == FighterGetUpBack ||
             owner->action_id_13c == FighterGetUpForward ||
             owner->action_id_13c == FighterStoryReturnRight || owner->action_id_13c == FighterStorySpellDeclare + 1) &&
            owner->sequence_index_13e == 0 && owner->frame_index_140 == 3) {
            next_sequence_block();
            return;
        }
        if (sequence_index_13e == EFFECT_FOLLOW_GETUP &&
            (owner->action_id_13c == FighterGetUp || owner->action_id_13c == FighterGetUpBack ||
             owner->action_id_13c == FighterGetUpForward ||
             owner->action_id_13c == FighterStoryReturnRight) &&
            owner->sequence_index_13e == 2) {
            --lifetime_34c;
            owner_398->knockdown_effect_spawned = 0;
            return;
        }
        if (sequence_index_13e == EFFECT_FOLLOW_TUMBLE || sequence_index_13e == EFFECT_FOLLOW_GETUP)
            rotation_12c = static_cast<float>(rotation_12c - 35.0);
        if (sequence_index_13e == EFFECT_WAIT_ON_STAGE && frame_index_140 == 4)
            return;
        {
            if (advance_frame())
                --lifetime_34c;
            return;
        }
    }
    case FighterObjectParticle:
        update_ping_pong_motion();
        {
            if (advance_frame())
                --lifetime_34c;
            return;
        }

    case FighterObjectGuardBarrier:
        rotation_12c = static_cast<float>(rotation_12c + 5.0);
        if (sequence_index_13e == 0) {
            // The owner is reread after the virtual sequence operation below.
            ReimuUpdateFighterView *const owner = owner_398;
            if (owner->action_id_13c > FighterCrouchingGuardFirst - 1 &&
                    owner->action_id_13c < FighterAirGuard) {
                x_ec = static_cast<float>(facing_104 * 57 +
                    owner->x_ec);
                y_f0 = static_cast<float>(owner->y_f0 + 60.0);
            }
            if (owner->action_id_13c > FighterHitReactionLast &&
                    owner->action_id_13c < FighterCrouchingGuardFirst) {
                x_ec = static_cast<float>(facing_104 * 57 +
                    owner->x_ec);
                y_f0 = static_cast<float>(owner->y_f0 + 94.0);
            }
            if (owner->action_id_13c == FighterAirGuard) {
                x_ec = static_cast<float>(facing_104 * 57 +
                    owner->x_ec);
                y_f0 = static_cast<float>(owner->y_f0 + 100.0);
            }
            if (owner->action_id_13c < FighterStandingGuardFirst ||
                    owner->action_id_13c > FighterAirGuard) {
                next_sequence_block();
                owner_398->byte_7f5 = 0;
            }
        }
        if (sequence_index_13e == 1) {
            if (color_a_113 >= 10) {
                color_a_113 = static_cast<unsigned char>(color_a_113 - 10);
            } else {
                --lifetime_34c;
                return;
            }
        }
        {
            if (advance_frame())
                --lifetime_34c;
            return;
        }

    case FighterObjectStoryCarrier:
        switch (sequence_index_13e) {
        case 0: case 1: case 2: case 3:
            owner_398->x_ec = x_ec;
            if (x_ec > 1480.0f || x_ec < -200.0)
                {
            --lifetime_34c;
            return;
        }
            if (sequence_index_13e >= 1)
                velocity_y_f8 -= gravity_100;
            break;
        case 4: {
            velocity_y_f8 = static_cast<float>(velocity_y_f8 - static_cast<double>(0.35f));
            const double projected_y = static_cast<double>(velocity_y_f8) + y_f0;
            if (stage_surface_height() >= projected_y) {
                owner_398->story_effect_phase_done_86c = 1;
                y_f0 = stage_surface_height();
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                gravity_100 = 0.0f;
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
        case 7: case 8:
            if (sequence_index_13e >= 8)
                velocity_y_f8 -= gravity_100;
            break;
        }
        x_ec += static_cast<float>(facing_104) * velocity_x_f4;
        y_f0 += velocity_y_f8;
        if (advance_frame())
            --lifetime_34c;
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
                sequence_index_13e == 1) {
            velocity_x_f4 = 15.0f;
            velocity_y_f8 = 15.0f;
            gravity_100 = 0.2f;
        }
        if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
                sequence_index_13e == 8) {
            velocity_x_f4 = 15.0f;
            velocity_y_f8 = 15.0f;
            gravity_100 = 0.2f;
        }
        return;

    default:
        advance_frame();
        return;
    }

}

} // namespace th123
