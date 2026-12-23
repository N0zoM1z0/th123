// TH123 JP 1.10a Patchouli object update at 0x00558DF0.
#include "PatchouliObjectUpdate.hpp"

namespace th123 {

enum PatchouliUpdateConstants {
    DifficultyEasy = 0,
    DifficultyHard = 2,
    DifficultyLunatic = 3,
    DifficultyNormal = 1,
    ELEMENT_ORB = 855,
    FIGHTER_USE_GUARD_REVERSAL_CARD = 696,
    FighterAirAttack2A = 308,
    FighterAirAttack6A = 307,
    FighterAirAttack8A = 309,
    FighterAirAttackA = 306,
    FighterAirGuard = 158,
    FighterAttackAA = 320,
    FighterAttackFarA = 301,
    FighterCrouchingGuardFirst = 154,
    FighterDashAttackA = 305,
    FighterDashShotB = 408,
    FighterDashShotC = 418,
    FighterHitReactionLast = 149,
    FighterObjectGuardBarrier = 998,
    FighterObjectParticle = 980,
    FighterSkillActionFirst = 500,
    FighterSkillActionLast = 599,
    FighterSkillSlot2First = 520,
    FighterSkillSlot3First = 540,
    FighterSkillSlot4First = 560,
    FighterSkillSlot5First = 580,
    FighterSpellActionFirst = 600,
    FighterSpellActionLast = 689,
    FighterStandingGuardFirst = 150,
    FighterStoryIdle = 700,
    ORB_APPEARING = 0,
    ORB_ARMED = 1,
    ORB_EXPIRING = 3,
    ORB_RECHARGING = 2,
    PatchouliLevelAutumnEdge = 3,
    PatchouliLevelCondensedBubble = 6,
    PatchouliLevelFlashOfSpring = 7,
    PatchouliLevelSummerRed = 0,
    PatchouliLevelWinterElement = 1,
    PatchouliObjectAutumnBlade = 826,
    PatchouliObjectAutumnEdge = 825,
    PatchouliObjectCondensedBubble = 816,
    PatchouliObjectDoyouSpear = 830,
    PatchouliObjectElementalHarvester = 852,
    PatchouliObjectEmeraldCity = 831,
    PatchouliObjectFlashOfSpring = 821,
    PatchouliObjectJellyfishPrincess = 856,
    PatchouliObjectJellyfishPrincessChild = 910,
    PatchouliObjectMelee = 848,
    PatchouliObjectNoachianDeluge = 851,
    PatchouliObjectPhotosynthesis = 860,
    PatchouliObjectRoyalFlare = 853,
    PatchouliObjectSatelliteHimawari = 857,
    PatchouliObjectShot4B = 800,
    PatchouliObjectShotC = 801,
    PatchouliObjectSilentSelene = 854,
    PatchouliObjectSpringWind = 820,
    PatchouliObjectStElmoPillarA = 850,
    PatchouliObjectStElmoPillarB = 890,
    PatchouliObjectSummerFlame = 811,
    PatchouliObjectSummerRed = 810,
    PatchouliObjectUnlistedSkillSlot4 = 827,
    PatchouliObjectWinterElement = 815,
    PatchouliSkillAutumnEdge = 560,
    PatchouliSkillDoyouSpear = 580,
    PatchouliSkillFlashOfSpring = 545,
    PatchouliSkillSpringWind = 540,
    PatchouliSkillWinterElement = 520,
    PatchouliSpellElementalHarvester = 602,
    PatchouliSpellJellyfishPrincess = 606,
    PatchouliSpellPhotosynthesis = 610,
    PatchouliSpellRoyalFlare = 603,
    PatchouliSpellSilentSelene = 604,
    PatchouliSpellStElmoPillar = 600,
    PatchouliStoryObjectAkibaSummer = 900,
    PatchouliStoryObjectSunshineReflector = 920,
    ScatterOnOwnerHit = 0,
    SkillStrong = 1,
    SpawnParamHeading = 0,
    SpawnParamSpeed = 1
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

#define RANDOM_BELOW(n) static_cast<unsigned>(selector_random_roll(n))
#define RANDOM_FLOAT(n) static_cast<float>(RANDOM_BELOW(n))
#define MOVE() do { x_ec = facing_104 * velocity_x_f4 + x_ec; y_f0 = velocity_y_f8 + y_f0; } while (0)
#define STEP() do { if (advance_frame()) { retire(); return; } } while (0)



void PatchouliObjectUpdateView::update_action_state()
{
    switch (action_id_13c) {
    case PatchouliObjectShot4B:
        {
            if (x_ec > 1380.0f) {
                retire();
                return;
            }
            if (x_ec < -100.0 || y_f0 > 1240.0 || y_f0 < -240.0 ||
                field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 0)
                replace_secondary(991, 10.0f, 10, 1, 2);
            switch (sequence_index_13e) {
            case 0:
                if (frame_index_140 <= 1) {
                    if (emit_repeated(ScatterOnOwnerHit, 0, 5)) {
                        retire();
                        return;
                    }
                    turn_heading(0.0f, 0.5f, 100.0f);
                    motion_004.set_components(params_35c[SpawnParamHeading], static_cast<float>(word_36c*static_cast<double>(0.1f)+params_35c[SpawnParamSpeed]));
                    scale_x_11c = static_cast<float>((selector_random_range(0, 4)-2)*0.05+1.0);
                    scale_y_120 = scale_x_11c;
                    advance_six(3);
                    advance_phase(3);
                    if (field_190 != 0 && frame_index_140 == 1) {
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        set_sequence_frame(2);
                        release_secondary();
                        for (int count = 0;count < 6;++count) {
                            float packet[3];
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(static_cast<float>(RANDOM_FLOAT(70)*static_cast<double>(0.1f))+8.0);
                            packet[2] = 1.0f;
                            spawn_unparented(
                                PatchouliObjectShot4B, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        return;
                    }
                }
                if (frame_index_140 == 2) {
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    scale_x_11c *= 0.99f;
                    scale_y_120 = 0.99f*scale_y_120;
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        color_a_113 = 0;
                        retire();
                        return;
                    }
                }
                word_36c += 2;
                MOVE();
                break;
            case 1:
                {
                    scale_x_11c *= 0.95f;
                    scale_y_120 = 0.95f*scale_y_120;
                    motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                    params_35c[SpawnParamSpeed] -= 0.25;
                    if (params_35c[SpawnParamSpeed] < 0.5f) params_35c[SpawnParamSpeed] = 0.5f;
                    if (color_a_113 >= 20) {
                        color_a_113 -= 20;
                    } else {
                        color_a_113 = 0;
                        retire();
                        return;
                    }
                    MOVE();
                    break;
                }
            case 2:
                {
                    rotation_12c += 12.5;
                    if (advance_six(5)) byte_194 = 0;
                    params_35c[SpawnParamSpeed] -= 0.75;
                    if (params_35c[SpawnParamSpeed] <= 2.0f) params_35c[SpawnParamSpeed] = 2.0f;
                    motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                    if (field_190 != 0 && ++word_36c >= 5) {
                        word_36c = 0;
                        field_190 = 0;
                    }
                    if (byte_194 <= 0) {
                        scale_x_11c *= 0.9f;
                        scale_y_120 = scale_x_11c;
                        if (color_a_113 >= 20) {
                            color_a_113 -= 20;
                        } else {
                            color_a_113 = 0;
                            retire();
                            return;
                        }
                    } else {
                        if (emit_repeated(ScatterOnOwnerHit, 0, 5)) {
                            retire();
                            return;
                        }
                        if (time_counter_144 >= 60) byte_194 = 0;
                        if (time_counter_144%10 == 0) {
                            float packet[3] = {
                                rotation_12c, 0.2f, 3.0f
                            }
                            ;
                            spawn_unparented(
                                PatchouliObjectShot4B, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                    }
                    MOVE();
                    break;
                }
            case 3:
                scale_x_11c += 0.1f;
                scale_y_120 = scale_x_11c;
                rotation_12c += 12.5;
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                } else {
                    color_a_113 = 0;
                    retire();
                    return;
                }
                MOVE();
                break;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
            return;
        }
    case PatchouliObjectShotC:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0 || y_f0 < -100.0) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (emit_repeated(ScatterOnOwnerHit, 0, 4)) {
                        retire();
                        return;
                    }
                    field_378 += static_cast<double>(0.3f);
                    turn_heading(0.0f, 2.0f, 100.0f);
                    rotation_12c = params_35c[SpawnParamHeading];
                    motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]+field_378);
                    advance_six(6);
                    advance_phase(2);
                    if (frame_timer_142 >= 180 || field_190 != 0) {
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        select_sequence(3);
                        float packet[3] = {
                            0.0f, 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented(
                            PatchouliObjectShotC, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                    break;
                }
            case 2:
                scale_x_11c = field_378+scale_x_11c;
                scale_y_120 = scale_x_11c;
                field_378 *= static_cast<double>(0.8f);
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                    color_g_111 -= 15;
                    color_b_110 -= 15;
                } else {
                    retire();
                    return;
                }
                break;
            case 3:
                scale_x_11c -= static_cast<double>(0.02f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                    color_g_111 -= 15;
                    color_b_110 -= 15;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
                scale_x_11c += static_cast<double>(0.2f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 25) {
                    color_a_113 -= 25;
                    color_g_111 -= 25;
                    color_b_110 -= 25;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                {
                    rotation_12c = params_35c[SpawnParamHeading];
                    motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]+field_378);
                    double nextY;
                    if (field_190 != 0 ||
                        (nextY = static_cast<double>(velocity_y_f8) + y_f0,
                         stage_surface_height() >= nextY)) {
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        select_sequence(3);
                        float packet[3] = {
                            0.0f, 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented(
                            PatchouliObjectShotC, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                    break;
                }
            case 6:
                if (frame_index_140 == 0) {
                    if (emit_repeated(ScatterOnOwnerHit, 0, 4)) {
                        retire();
                        return;
                    }
                    advance_six(3);
                    if (field_190 != 0) {
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        set_sequence_frame(1);
                        scale_x_11c = 2.0f;
                        scale_y_120 = 2.0f;
                        float packet[3];
                        packet[2] = 8.0f;
                        for (int count = 0;count < 3;++count) {
                            packet[0] = RANDOM_FLOAT(360);
                            float speed = static_cast<float>(RANDOM_FLOAT(20)*static_cast<double>(0.1f));
                            packet[1] = static_cast<float>(speed+4.0);
                            spawn_unparented(
                                PatchouliObjectShotC, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        return;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c *= 0.99f;
                    scale_y_120 = 0.99f*scale_y_120;
                    if (color_a_113 >= 30) {
                        color_a_113 -= 30;
                    } else {
                        color_a_113 = 0;
                        retire();
                        return;
                    }
                }
                break;
            case 7:
                scale_x_11c += static_cast<double>(0.01f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 30) {
                    color_a_113 -= 30;
                    color_g_111 -= 30;
                    color_r_112 -= 30;
                } else {
                    retire();
                    return;
                }
                break;
            case 8:
                scale_x_11c = field_378+scale_x_11c;
                scale_y_120 = scale_x_11c;
                velocity_y_f8 -= static_cast<double>(0.3f);
                field_378 -= static_cast<double>(0.3f);
                if (field_378 < 0.05f) field_378 = 0.05f;
                if (time_counter_144 >= 30) {
                    if (color_a_113 >= 15) {
                        color_a_113 -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 9:
                if (emit_repeated(ScatterOnOwnerHit, 3, 5)) {
                    retire();
                    return;
                }
                advance_six(0);
                velocity_x_f4 -= 0.25;
                if (velocity_x_f4 < 1.0f) velocity_x_f4 = 1.0f;
                velocity_y_f8 += static_cast<double>(0.2f);
                if (velocity_y_f8 > 2.0f) velocity_y_f8 = 2.0f;
                if (time_counter_144 >= 60 || byte_194 <= 0) {
                    retire();
                    return;
                }
                if (field_190 != 0) {
                    if (field_190 == 4) byte_194 = 0;
                    if (++word_36c >= 5) {
                        word_36c = 0;
                        field_190 = 0;
                    }
                }
                if (time_counter_144%2 == 0) {
                    float packet[3];
                    packet[0] = RANDOM_FLOAT(360);
                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+5.0);
                    packet[2] = 10.0f;
                    spawn_unparented(PatchouliObjectShotC, x_ec, y_f0,
                                                    static_cast<unsigned char>(facing_104), 1,
                                                    packet, 3);
                }
                break;
            case 10:
                {
                    rotation_12c = field_378+rotation_12c;
                    field_37c += static_cast<double>(0.1f);
                    field_378 *= static_cast<double>(0.95f);
                    scale_x_11c += static_cast<double>(0.005f);
                    scale_y_120 = scale_x_11c;
                    params_35c[SpawnParamSpeed] -= 0.25;
                    if (params_35c[SpawnParamSpeed] < 0.0f) params_35c[SpawnParamSpeed] = 0.0f;
                    motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                    velocity_y_f8 += field_37c;
                    if (time_counter_144 >= 10) {
                        if (color_a_113 >= 8) {
                            color_a_113 -= 8;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 12:
                {
                    if (time_counter_144 % 4 == 0) rotation_12c = RANDOM_FLOAT(360);
                    scale_x_11c = static_cast<float>(RANDOM_FLOAT(20)*static_cast<double>(0.01f) + static_cast<double>(0.9f));
                    scale_y_120 = scale_x_11c;
                    velocity_y_f8 -= gravity_100;
                    double currentY;
                    if (velocity_y_f8 <= 0.0f && (currentY = y_f0, stage_surface_height() >= currentY)) {
                        if (currentY = y_f0, currentY - stage_surface_height() <= 10.0) {
                            velocity_y_f8 = 0.0f;
                            velocity_x_f4 = 3.0f;
                            y_f0 = stage_surface_height();
                        } else {
                            word_36c = 1;
                            byte_194 = 0;
                            gravity_100 = velocity_y_f8 = velocity_x_f4 = 0.0f;
                        }
                    }
                    if (word_36c == 0) {
                        advance_six(6);
                        if (byte_194 > 0 && time_counter_144 < 60) {
                            if (field_190 != 0) {
                                if (field_190 == 4) byte_194 = 0;
                                if (field_190 == 6) {
                            float packet[3];
                                    packet[2] = 10.0f;
                                    for (int count = 0; count < 8; ++count) {
                                        packet[0] = RANDOM_FLOAT(360);
                                        packet[1] = static_cast<float>(RANDOM_FLOAT(8) + 8.0);
                                        spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                                    }
                                    word_36c = 1;
                                    byte_194 = 0;
                                    return;
                                } else {
                                    if (++word_36e >= 10) {
                                        word_36e = 0;
                                        field_190 = 0;
                                    }
                                }
                            }
                            if (time_counter_144 % 2 == 0) {
                                float packet[3] = { RANDOM_FLOAT(360), static_cast<float>(RANDOM_FLOAT(3) + 3.0), 10.0f };
                                spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                            }
                        } else {
                            float packet[3];
                            packet[2] = 10.0f;
                            for (int count = 0; count < 8; ++count) {
                                packet[0] = RANDOM_FLOAT(360);
                                packet[1] = static_cast<float>(RANDOM_FLOAT(8) + 8.0);
                                spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                            }
                            word_36c = 1;
                            byte_194 = 0;
                            return;
                        }
                    } else {
                        if (color_a_113 < 20) {
                            retire();
                            return;
                        }
                        color_b_110 -= 20;
                        color_g_111 -= 20;
                        color_a_113 -= 20;
                    }
                    break;
                }
            }
            MOVE();
            STEP();
            return;
        }
    case PatchouliObjectSummerRed:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                if (emit_repeated(ScatterOnOwnerHit, 3, 5)) {
                    retire();
                    return;
                }
                if (time_counter_144%6 == 0) {
                    float packet[3];
                    packet[0] = RANDOM_FLOAT(360);
                    packet[1] = static_cast<float>(RANDOM_FLOAT(50)*static_cast<double>(0.1f));
                    packet[2] = 5.0f;
                    spawn_unparented(
                        PatchouliObjectSummerRed, static_cast<float>(static_cast<double>(RANDOM_FLOAT(100)) + x_ec - 50.0),
                        static_cast<float>(static_cast<double>(RANDOM_FLOAT(100)) + y_f0 - 50.0),
                        static_cast<unsigned char>(facing_104), 1,
                        packet, 3);
                }
                advance_six(0);
                advance_phase(10);
                double currentY;
                if (field_190 != 0 || (currentY = y_f0, stage_surface_height() >= currentY)) {
                    owner_398->dispatch_character_wave_handle(4);
                    float packet[3] = {
                        0.0f, 0.0f, 2.0f
                    }
                    ;
                    spawn_unparented(PatchouliObjectSummerRed, x_ec, y_f0,
                                                    static_cast<unsigned char>(facing_104), 1,
                                                    packet, 3);
                    packet[2] = 3.0f;
                    spawn_unparented(PatchouliObjectSummerRed, x_ec, y_f0,
                                                    static_cast<unsigned char>(facing_104), 1,
                                                    packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 1) {
                if (emit_repeated(ScatterOnOwnerHit, 3, 5)) {
                    retire();
                    return;
                }
                advance_six(0);
                advance_phase(3);
                double currentY;
                if (field_190 != 0 || (currentY = y_f0, stage_surface_height() >= currentY)) {
                    owner_398->dispatch_character_wave_handle(4);
                    float packet[3] = {
                        0.0f, 0.0f, 2.0f
                    }
                    ;
                    spawn_unparented(PatchouliObjectSummerRed, x_ec, y_f0,
                                                    static_cast<unsigned char>(facing_104), 1,
                                                    packet, 3);
                    packet[2] = 3.0f;
                    spawn_unparented(PatchouliObjectSummerRed, x_ec, y_f0,
                                                    static_cast<unsigned char>(facing_104), 1,
                                                    packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 2) {
                scale_x_11c -= static_cast<double>(0.01f);
                scale_y_120 -= static_cast<double>(0.01f);
                if (time_counter_144 > 10) {
                    if (color_a_113 > 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    if (color_b_110 > 20) {
                        color_b_110 -= 20;
                        color_g_111 -= 20;
                    }
                }
            }
            if (sequence_index_13e == 3) {
                scale_x_11c = static_cast<float>(lookup_orientation_cosine(3*time_counter_144)*static_cast<double>(0.1f)+scale_x_11c);
                scale_y_120 = scale_x_11c;
                if (color_g_111 > 10) {
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                }
                if (time_counter_144 > 10) {
                    if (color_a_113 > 15) {
                        color_a_113 -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 5) {
                rotation_12c = field_378+rotation_12c;
                field_378 *= static_cast<double>(0.92f);
                scale_x_11c += static_cast<double>(0.05f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 8) {
                    color_a_113 -= 8;
                    color_g_111 -= 8;
                    color_b_110 -= 8;
                } else {
                    retire();
                    return;
                }
                velocity_y_f8 += static_cast<double>(0.1f);
            }
            if (sequence_index_13e == 6) {
                if (emit_repeated(ScatterOnOwnerHit, 3, 5)) {
                    retire();
                    return;
                }
                if (owner_398->skill_levels_6a4[PatchouliLevelSummerRed] <= 3) {
                    if (time_counter_144%6 == 0) {
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = static_cast<float>(RANDOM_FLOAT(50)*static_cast<double>(0.1f));
                        packet[2] = 5.0f;
                        spawn_unparented(
                            PatchouliObjectSummerRed,
                            static_cast<float>(static_cast<double>(RANDOM_FLOAT(100)) + x_ec - 50.0),
                            static_cast<float>(static_cast<double>(RANDOM_FLOAT(100)) + y_f0 - 50.0),
                            static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                } else if (time_counter_144%5 == 0) {
                    float packet[3];
                    packet[0] = static_cast<float>(lookup_orientation_sine_quantized_abs(
                                                       static_cast<float>(time_counter_144 * 6.0)) *
                                                       70.0 -
                                                   rotation_12c);
                    packet[1] = 15.0f;
                    packet[2] = 7.0f;
                    spawn_unparented(
                        PatchouliObjectSummerRed, x_ec,
                        static_cast<float>(lookup_orientation_sine_quantized_abs(
                                               static_cast<float>(time_counter_144 * 6.0)) *
                                               50.0 +
                                           y_f0),
                        static_cast<unsigned char>(-static_cast<unsigned char>(facing_104)), 1,
                        packet, 3);
                    packet[0] = -packet[0]-rotation_12c;
                    packet[1] = 15.0f;
                    packet[2] = 7.0f;
                    spawn_unparented(
                        PatchouliObjectSummerRed, x_ec,
                        static_cast<float>(
                            lookup_orientation_sine_quantized_abs(
                                static_cast<float>(-static_cast<float>(time_counter_144)) * 6.0f) *
                                50.0 +
                            y_f0),
                        static_cast<unsigned char>(-static_cast<unsigned char>(facing_104)), 1,
                        packet, 3);
                }
                advance_six(0);
                advance_phase(10);
                double currentY;
                if (field_190 != 0 || (currentY = y_f0, stage_surface_height() >= currentY)) {
                    owner_398->dispatch_character_wave_handle(4);
                    float packet[3] = {
                        0.0f, 0.0f, 2.0f
                    }
                    ;
                    spawn_unparented(PatchouliObjectSummerRed, x_ec, y_f0,
                                                    static_cast<unsigned char>(facing_104), 1,
                                                    packet, 3);
                    packet[2] = 3.0f;
                    spawn_unparented(PatchouliObjectSummerRed, x_ec, y_f0,
                                                    static_cast<unsigned char>(facing_104), 1,
                                                    packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 7) {
                scale_x_11c += static_cast<double>(0.005f);
                scale_y_120 = scale_x_11c;
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                params_35c[SpawnParamSpeed] *= static_cast<double>(0.95f);
                if (time_counter_144 >= 15) {
                    byte_194 = 0;
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0 || y_f0 < -100.0) {
                retire();
                return;
            }
            MOVE();
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) retire();
            return;
        }
    case PatchouliObjectSummerFlame:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 1:
                {
                    int lower = static_cast<int>(scale_x_11c*-20.0);
                    publish_bounds(lower, static_cast<int>(scale_x_11c*20.0), static_cast<int>(scale_x_11c*20.0), lower, 0, 0, 0);
                    if (emit_repeated(ScatterOnOwnerHit, 0, 2)) {
                        retire();
                        return;
                    }
                    params_35c[1] -= 0.25;
                    if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
                    field_37c += static_cast<double>(0.2f);
                    if (field_37c > 4.0f) field_37c = 4.0f;
                    velocity_y_f8 += field_37c;
                    rotation_12c += field_378;
                    field_378 *= static_cast<double>(0.95f);
                    if (time_counter_144 < 30 && byte_194 > 0) {
                        scale_x_11c += static_cast<double>(0.025f);
                        scale_y_120 = scale_x_11c;
                    } else {
                        byte_194 = 0;
                        if (color_g_111 < 10) {
                            retire();
                            return;
                        }
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                        color_a_113 -= 10;
                    }
                    MOVE();
                    break;
                }
            case 0:
                {
                    int lower = static_cast<int>(scale_x_11c*-20.0);
                    publish_bounds(lower, static_cast<int>(scale_x_11c*20.0), static_cast<int>(scale_x_11c*20.0), lower, 0, 0, 0);
                    if (emit_repeated(ScatterOnOwnerHit, 0, 2)) {
                        retire();
                        return;
                    }
                    velocity_x_f4 -= 0.25;
                    if (velocity_x_f4 < 1.0f) velocity_x_f4 = 1.0f;
                    velocity_y_f8 += static_cast<double>(0.2f);
                    if (velocity_y_f8 > 4.0f) velocity_y_f8 = 4.0f;
                    rotation_12c += field_378;
                    field_378 *= static_cast<double>(0.95f);
                    if (time_counter_144 < 45 && byte_194 > 0) {
                        scale_x_11c += static_cast<double>(0.05f);
                        scale_y_120 = scale_x_11c;
                    } else {
                        byte_194 = 0;
                        if (color_g_111 >= 10) {
                            color_g_111 -= 10;
                            color_b_110 -= 10;
                        } else {
                            if (color_a_113 < 10) {
                                retire();
                                return;
                            }
                            color_a_113 -= 10;
                        }
                    }
                    MOVE();
                    break;
                }
            }
            STEP();
            return;
        }
    case 812:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
            case 2:
                if (owner_398->action_id_13c < 510 || owner_398->action_id_13c > 514) {
                    retire();
                    return;
                }
                x_ec = facing_104*params_35c[0] + owner_398->x_ec;
                y_f0 = params_35c[1] + owner_398->y_f0;
                if (field_190 != 0) {
                    owner_398->field_190 = field_190;
                    if (++word_36c >= 10) {
                        word_36c = 0;
                        field_190 = 0;
                    }
                }
                break;
            case 1:
                rotation_12c += field_378;
                field_378 *= static_cast<double>(0.98f);
                scale_x_11c += static_cast<double>(0.01f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 < 5) {
                    retire();
                    return;
                }
                color_a_113 -= 5;
                motion_004.set_components(params_35c[0], params_35c[1] *= static_cast<double>(0.95f));
                velocity_y_f8 *= static_cast<double>(0.2f);
                velocity_y_f8 += field_37c;
                field_37c += static_cast<double>(0.05f);
                break;
            }
            MOVE();
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) {
                retire();
                return;
            }
            return;
        }
    case PatchouliObjectWinterElement:
        {
            if (sequence_index_13e == 0) {
                {
                    double currentY = y_f0;
                    publish_bounds(static_cast<int>(scale_x_11c*-35.0), 0, static_cast<int>(scale_x_11c*35.0),
                        static_cast<int>(currentY - stage_surface_height() + velocity_y_f8), 0, 0, 0);
                }
                if (velocity_y_f8 > 0.0f) {
                    velocity_y_f8 -= 2.0;
                    if (velocity_y_f8 < 0.0f) velocity_y_f8 = 0.0f;
                    if (scale_y_120*400.0 - y_f0 <= 100.0) velocity_y_f8 *= 0.5;
                }
                if (emit_repeated(ScatterOnOwnerHit, 0, 0)) {
                    next_sequence_block();
                    byte_194 = 0;
                    return;
                }
                if (time_counter_144%15 == 0) {
                    float packet[3] = { 0.0f, scale_x_11c, 2.0f };
                    spawn_unparented(815, x_ec, stage_surface_height(), facing_104, 1, packet, 3);
                    packet[2] = 3.0f;
                    spawn_unparented(815, x_ec, stage_surface_height(), facing_104, -1, packet, 3);
                }
                advance_six(0);
                if (field_190 != 0 && byte_194 > 0 && ++word_36e > 10) {
                    word_36e = 0;
                    field_190 = 0;
                }
                if (time_counter_144 >= 30 ||
                    ((owner_398->action_id_13c == 520 || owner_398->action_id_13c == 521) &&
                     owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0)) {
                    next_sequence_block();
                    byte_194 = 0;
                    return;
                }
            }
            if (sequence_index_13e == 1) {
                scale_x_11c *= static_cast<double>(0.95f);
                velocity_y_f8 = -2.0f;
                if (color_a_113 < 15) {
                    retire();
                    return;
                }
                color_a_113 -= 15;
            }
            if (sequence_index_13e == 2) {
                scale_x_11c += static_cast<double>(0.05f);
                if (field_378 > 0.0f) field_378 -= static_cast<double>(0.1f);
                if (field_378 <= 0.0f) {
                    field_378 = 0.0f;
                    if (color_a_113 >= 5) {
                        color_a_113 -= 5;
                        color_g_111 -= 5;
                        color_r_112 -= 5;
                    } else {
                        retire();
                        return;
                    }
                }
                double scale = scale_y_120;
                float rounded = static_cast<float>(scale+field_378);
                scale_y_120 = static_cast<float>(rounded*static_cast<double>(0.98f));
            }
            if (sequence_index_13e == 3) {
                if (word_36c == 0) {
                    if (color_a_113 <= 235) {
                        color_a_113 += 25;
                    } else {
                        color_a_113 = 255;
                        word_36c = 1;
                    }
                } else {
                    if (color_a_113 < 10) {
                        retire();
                        return;
                    }
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                }
                scale_x_11c += static_cast<double>(0.025f);
                scale_y_120 = scale_x_11c;
            }
            if (sequence_index_13e == 4) {
                if (emit_repeated(ScatterOnOwnerHit, 0, 0)) {
                    retire();
                    return;
                }
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                if (time_counter_144%10 == 0) {
                    float packet[3] = {
                        0.0f, 0.0f, 3.0f
                    }
                    ;
                    spawn_unparented(PatchouliObjectWinterElement, x_ec,
                                                    stage_surface_height(),
                                                    static_cast<unsigned char>(facing_104), -1,
                                                    packet, 3);
                }
                if (time_counter_144 > params_35c[SpawnParamSpeed]) {
                    owner_398->dispatch_character_wave_handle(5);
                    float packet[3];
                    switch (owner_398->skill_levels_6a4[1]) {
                    case 0:
                        packet[0] = 1.25f;
                        packet[1] = 60.0f;
                        packet[2] = 0.0f;
                        break;
                    case 1:
                        packet[0] = 1.5f;
                        packet[1] = 60.0f;
                        packet[2] = 0.0f;
                        break;
                    case 2:
                        packet[0] = 1.75f;
                        packet[1] = 70.0f;
                        packet[2] = 0.0f;
                        break;
                    case 3:
                        packet[0] = 2.0f;
                        packet[1] = 70.0f;
                        packet[2] = 0.0f;
                        break;
                    case 4:
                        packet[0] = 3.0f;
                        packet[1] = 80.0f;
                        packet[2] = 0.0f;
                        break;
                    }
                    spawn_unparented(815, x_ec, stage_surface_height(), facing_104, -1, packet, 3);
                    for (int count = 0;count < 6;++count) {
                        packet[0] = static_cast<float>(-60.0-static_cast<double>(RANDOM_FLOAT(60)));
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                        packet[2] = 5.0f;
                        spawn_unparented(
                            PatchouliObjectWinterElement, x_ec, stage_surface_height(),
                            static_cast<unsigned char>(facing_104), -1,
                            packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 5) {
                velocity_x_f4 *= static_cast<double>(0.95f);
                velocity_y_f8 -= static_cast<double>(0.35f);
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                    color_r_112 -= 5;
                    color_g_111 -= 5;
                } else {
                    retire();
                    return;
                }
            }
            MOVE();
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) retire();
            return;
        }
    case PatchouliObjectCondensedBubble:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (owner_398->check_469f50()) {
                        owner_398->dispatch_character_wave_handle(13);
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                            packet[2] = 2.0f;
                            spawn_unparented(816,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 + x_ec),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 + y_f0),
                                facing_104, 1, packet, 3);
                        }
                        retire();
                        return;
                    }
                    velocity_x_f4 = field_378;
                    velocity_y_f8 = static_cast<float>(lookup_orientation_sine(2*time_counter_144)*2.0+field_37c);
                    field_378 *= static_cast<double>(0.98f);
                    field_37c = static_cast<float>(static_cast<double>(0.98f)*field_37c);
                    field_380 += 4.0;
                    scale_x_11c = static_cast<float>((lookup_orientation_sine_quantized_abs(field_380)*static_cast<double>(0.05f) + 1.0)*field_384);
                    scale_y_120 = static_cast<float>((lookup_orientation_sine_quantized_abs(static_cast<float>(field_380 + 120.0))*static_cast<double>(0.05f) + 1.0)*field_384);
                    if (frame_index_140 == 0) {
                        field_384 += static_cast<double>(0.1f);
                        if (field_384 > 1.0f) field_384 = 1.0f;
                    }
                    if (frame_index_140 == 1 && ++word_374 >= 180) {
                        owner_398->dispatch_character_wave_handle(13);
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                            packet[2] = 2.0f;
                            spawn_unparented(
                                PatchouliObjectCondensedBubble,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 +
                                    x_ec),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    y_f0),
                                static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        if (owner_398->skill_levels_6a4[6] >= 2) {
                            for (float index = 0.0f;index < 6.0f;index += 1.0) {
                                packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(40))+index*60.0);
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(15))+10.0);
                                packet[2] = 5.0f;
                                spawn_unparented(
                                    PatchouliObjectCondensedBubble,
                                    static_cast<float>(
                                        lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                            static_cast<double>(facing_104) +
                                        x_ec),
                                    static_cast<float>(
                                        lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                        y_f0),
                                    static_cast<unsigned char>(facing_104), 1,
                                    packet, 3);
                            }
                        }
                        retire();
                        return;
                    }
                    if (health_184 < 0) {
                        owner_398->dispatch_character_wave_handle(13);
                        next_sequence_block();
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                            packet[2] = 2.0f;
                            spawn_unparented(
                                PatchouliObjectCondensedBubble,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing_104) +
                                    x_ec),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    y_f0),
                                static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        velocity_y_f8 = velocity_x_f4 = 0.0f;
                        return;
                    }
                    break;
                }
            case 1:
            case 4:
                scale_x_11c += static_cast<double>(0.2f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                } else {
                    retire();
                    return;
                }
                break;
            case 2:
                if (time_counter_144 >= 20) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                velocity_y_f8 -= 0.25;
                velocity_x_f4 *= static_cast<double>(0.98f);
                break;
            case 3:
                {
                    if (owner_398->check_469f50()) {
                        owner_398->dispatch_character_wave_handle(13);
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                            packet[2] = 2.0f;
                            spawn_unparented(816,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 + x_ec),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 + y_f0),
                                facing_104, 1, packet, 3);
                        }
                        retire();
                        return;
                    }
                    velocity_x_f4 = field_378;
                    velocity_y_f8 = static_cast<float>(lookup_orientation_sine(2*time_counter_144)*2.0+field_37c);
                    field_378 *= static_cast<double>(0.98f);
                    field_37c = static_cast<float>(static_cast<double>(0.98f)*field_37c);
                    if (frame_index_140 == 0) {
                        scale_x_11c += static_cast<double>(0.1f);
                        if (scale_x_11c > 1.0f) scale_x_11c = 1.0f;
                        scale_y_120 = scale_x_11c;
                    }
                    if (frame_index_140 == 1 && ++word_374 >= 180) {
                        owner_398->dispatch_character_wave_handle(13);
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                            packet[2] = 2.0f;
                            spawn_unparented(
                                PatchouliObjectCondensedBubble,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 +
                                    x_ec),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    y_f0),
                                static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        for (float index = 0.0f;index < 8.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(40))+index*45.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(15))+10.0);
                            packet[2] = 6.0f;
                            spawn_unparented(
                                PatchouliObjectCondensedBubble,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing_104) +
                                    x_ec),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    y_f0),
                                static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    if (health_184 < 0) {
                        owner_398->dispatch_character_wave_handle(13);
                        next_sequence_block();
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                            packet[2] = 2.0f;
                            spawn_unparented(
                                PatchouliObjectCondensedBubble,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing_104) +
                                    x_ec),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    y_f0),
                                static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        velocity_y_f8 = velocity_x_f4 = 0.0f;
                        return;
                    }
                    break;
                }
            case 5:
                {
                    if (frame_index_140 == 0) {
                        if (emit_repeated(ScatterOnOwnerHit, 0, 4)) {
                            retire();
                            return;
                        }
                        if (owner_398->health_184 <= 0 || field_190 != 0) {
                            next_sequence_frame();
                            return;
                        }
                    }
                    if (frame_index_140 == 1) {
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        scale_x_11c += static_cast<double>(0.2f);
                        scale_y_120 = scale_x_11c;
                        if (color_a_113 >= 20) {
                            color_a_113 -= 20;
                        } else {
                            retire();
                            return;
                        }
                    }
                    motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                    params_35c[SpawnParamSpeed] *= static_cast<double>(0.9f);
                    if (params_35c[SpawnParamSpeed] < 3.0f) params_35c[SpawnParamSpeed] = 3.0f;
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -200.0f) {
                        retire();
                        return;
                    }
                    break;
                }
            case 6:
                {
                    if (frame_index_140 == 0) {
                        if (emit_repeated(ScatterOnOwnerHit, 0, 4)) {
                            retire();
                            return;
                        }
                        if (owner_398->health_184 <= 0 || field_190 != 0) {
                            next_sequence_frame();
                            return;
                        }
                    }
                    if (frame_index_140 == 1) {
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        scale_x_11c += static_cast<double>(0.2f);
                        scale_y_120 = scale_x_11c;
                        if (color_a_113 >= 20) {
                            color_a_113 -= 20;
                        } else {
                            retire();
                            return;
                        }
                    }
                    motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                    params_35c[SpawnParamSpeed] *= static_cast<double>(0.9f);
                    if (params_35c[SpawnParamSpeed] < 6.0f) params_35c[SpawnParamSpeed] = 6.0f;
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -200.0f) {
                        retire();
                        return;
                    }
                    break;
                }
            }
            x_ec = static_cast<float>(velocity_x_f4*static_cast<double>(facing_104)+x_ec);
            y_f0 = velocity_y_f8+y_f0;
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) {
                owner_398->dispatch_character_wave_handle(13);
                float packet[3];
                for (float index = 0.0f;index < 12.0f;index += 1.0) {
                    packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                    packet[2] = 2.0f;
                    spawn_unparented(
                        PatchouliObjectCondensedBubble,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) *
                                               60.0 +
                                           x_ec),
                        static_cast<float>(
                            lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 + y_f0),
                        static_cast<unsigned char>(facing_104), 1,
                        packet, 3);
                }
                {
                    retire();
                    return;
                }
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 4) {
                owner_398->dispatch_character_wave_handle(13);
                float packet[3];
                for (float index = 0.0f;index < 12.0f;index += 1.0) {
                    packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                    packet[2] = 2.0f;
                    spawn_unparented(
                        PatchouliObjectCondensedBubble,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) *
                                               60.0 +
                                           x_ec),
                        static_cast<float>(
                            lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 + y_f0),
                        static_cast<unsigned char>(facing_104), 1,
                        packet, 3);
                }
                retire();
            }
            return;
        }
    case 817:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                if (word_36c == 0) {
                    velocity_x_f4 -= static_cast<double>(0.075f);
                    if (velocity_x_f4 < 0.0f) velocity_x_f4 = 0.0f;
                    velocity_y_f8 += static_cast<double>(0.15f);
                    if (emit_repeated(ScatterOnOwnerHit, 0, 4)) {
                        retire();
                        return;
                    }
                    scale_x_11c += field_380*static_cast<double>(0.1f);
                    if (scale_x_11c > field_380) scale_x_11c = field_380;
                    scale_y_120 = scale_x_11c;
                    if (field_190 == 7) {
                        owner_398->dispatch_character_wave_handle(13);
                        field_378 = static_cast<float>(RANDOM_FLOAT(30) + (target_170->x_ec - x_ec) - 15.0);
                        field_37c = static_cast<float>(RANDOM_FLOAT(30) + (target_170->y_f0 - y_f0) - 15.0);
                        next_sequence_block();
                        scale_x_11c = 1.0f;
                        scale_y_120 = 1.0f;
                        ++owner_398->word_89e;
                        if (owner_398->word_89e == 10) {
                            float packet[3] = { 0.0f, 0.0f, 3.0f };
                            spawn_unparented(817, target_170->x_ec, static_cast<float>(target_170->y_f0 + 100.0), facing_104, 1, packet, 3);
                        }
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        return;
                    }
                    if (field_190 != 0 || time_counter_144 >= static_cast<int>(params_35c[3])) {
                        word_36c = 1;
                        byte_194 = 0;
                    }
                } else {
                    scale_x_11c += static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 < 20) {
                        retire();
                        return;
                    }
                    color_a_113 -= 20;
                }
                break;
            case 1:
                if (word_36c == 0) {
                    x_ec = target_170->x_ec - field_378;
                    y_f0 = target_170->y_f0 - field_37c;
                    if (time_counter_144 >= owner_398->skill_levels_6a4[11]*120 + 780) {
                        word_36c = 1;
                        --owner_398->word_89e;
                        if (owner_398->word_89e < 0) owner_398->word_89e = 0;
                    }
                    if (owner_398->word_89e >= 10) word_36c = 1;
                } else {
                    scale_x_11c += static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 < 20) {
                        retire();
                        return;
                    }
                    color_a_113 -= 20;
                }
                break;
            case 2:
                if (time_counter_144 >= 20) {
                    if (color_a_113 < 10) {
                        retire();
                        return;
                    }
                    color_a_113 -= 10;
                }
                velocity_y_f8 -= 0.25;
                velocity_x_f4 *= static_cast<double>(0.98f);
                break;
            case 3:
                if (word_36c == 0) {
                    scale_x_11c = static_cast<float>((lookup_orientation_sine_quantized_abs(field_380)*static_cast<double>(0.05f) + 1.0)*field_384);
                    scale_y_120 = static_cast<float>((lookup_orientation_sine_quantized_abs(static_cast<float>(field_380 + 120.0))*static_cast<double>(0.05f) + 1.0)*field_384);
                    field_380 += 4.0;
                    field_384 += static_cast<double>(0.1f);
                    if (field_384 > 1.0f) field_384 = 1.0f;
                    if (color_a_113 <= 225) color_a_113 += 30;
                    else color_a_113 = 255;
                    if (field_190 == 1) word_36c = 1;
                    if (time_counter_144 == 2) {
                        word_36c = 2;
                        owner_398->word_89e = 0;
                    }
                }
                if (word_36c == 1) {
                    scale_x_11c = static_cast<float>((lookup_orientation_sine_quantized_abs(field_380)*static_cast<double>(0.05f) + 1.0)*field_384);
                    scale_y_120 = static_cast<float>((lookup_orientation_sine_quantized_abs(static_cast<float>(field_380 + 120.0))*static_cast<double>(0.05f) + 1.0)*field_384);
                    field_380 += 4.0;
                    field_384 += static_cast<double>(0.1f);
                    if (field_384 > 1.0f) field_384 = 1.0f;
                    if (color_a_113 <= 225) color_a_113 += 30;
                    else color_a_113 = 255;
                    velocity_y_f8 -= static_cast<double>(0.2f);
                    if (velocity_y_f8 < 1.0f) velocity_y_f8 = 1.0f;
                    if (velocity_x_f4 > 0.0f) {
                        velocity_x_f4 -= static_cast<double>(0.1f);
                        if (velocity_x_f4 < 0.0f) velocity_x_f4 = 0.0f;
                    }
                    if (velocity_x_f4 < 0.0f) {
                        velocity_x_f4 += static_cast<double>(0.1f);
                        if (velocity_x_f4 > 0.0f) velocity_x_f4 = 0.0f;
                    }
                    if (0.0f < facing_104*velocity_x_f4 && x_ec > 1240.0f) velocity_x_f4 = -velocity_x_f4;
                    if (0.0f < facing_104*velocity_x_f4 && x_ec > 1240.0f) velocity_x_f4 = -velocity_x_f4;
                    if (target_170->health_184 <= 0) {
                        word_36c = 2;
                        owner_398->dispatch_character_wave_handle(13);
                        for (float shard = 0.0f; shard < 12.0f; ++shard) {
                            float packet[3];
                            packet[0] = static_cast<float>(RANDOM_FLOAT(20) + shard*30.0);
                            packet[1] = static_cast<float>(RANDOM_FLOAT(5) + 10.0);
                            packet[2] = 2.0f;
                            spawn_unparented(817,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0 + x_ec),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0 + y_f0),
                                facing_104, 1, packet, 3);
                        }
                        target_170->word_4ba = 20;
                        target_170->set_action(71);
                        target_170->x_ec = x_ec;
                        target_170->y_f0 = static_cast<float>(y_f0 - 100.0);
                        target_170->velocity_x_f4 = 0.0f;
                        target_170->velocity_y_f8 = 0.0f;
                        owner_398->word_89e = 0;
                        return;
                    }
                    if (time_counter_144 <= 150) {
                        target_170->word_4ba = 60;
                        target_170->set_action(71);
                        target_170->hit_stop_196 = 10;
                        target_170->x_ec = x_ec;
                        target_170->y_f0 = static_cast<float>(y_f0 - 100.0);
                        target_170->velocity_x_f4 = 0.0f;
                        target_170->velocity_y_f8 = 0.0f;
                    } else {
                        word_36c = 2;
                        owner_398->dispatch_character_wave_handle(13);
                        for (float shard = 0.0f; shard < 12.0f; ++shard) {
                            float packet[3];
                            packet[0] = static_cast<float>(RANDOM_FLOAT(20) + shard*30.0);
                            packet[1] = static_cast<float>(RANDOM_FLOAT(5) + 10.0);
                            packet[2] = 2.0f;
                            spawn_unparented(817,
                                static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0 + x_ec),
                                static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0 + y_f0),
                                facing_104, 1, packet, 3);
                        }
                        target_170->word_4be = 100;
                        target_170->word_4ba = 600;
                        target_170->set_action(71);
                        target_170->x_ec = x_ec;
                        target_170->y_f0 = static_cast<float>(y_f0 - 100.0);
                        target_170->velocity_x_f4 = 0.0f;
                        target_170->velocity_y_f8 = 0.0f;
                        owner_398->word_89e = 0;
                        return;
                    }
                }
                if (word_36c == 2) {
                    scale_x_11c += static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 < 20) {
                        retire();
                        return;
                    }
                    color_a_113 -= 20;
                }
                break;
            }
            MOVE();
            STEP();
            return;
        }
    case PatchouliObjectSpringWind:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                scale_x_11c += static_cast<double>(0.01f);
                scale_y_120 += static_cast<double>(0.01f);
                if (color_a_113 > 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                velocity_y_f8 *= 0.25;
            }
            if (sequence_index_13e == 1) {
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                if (field_378 < 0.5f) field_378 = 0.5f;
                rotation_12c = field_378+rotation_12c;
                scale_x_11c += static_cast<double>(0.03f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 > 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 2) {
                advance_six(6);
                if (byte_194 <= 0 || time_counter_144 >= 60) {
                    byte_194 = 0;
                    next_sequence_block();
                    params_35c[SpawnParamSpeed] = 2.0f;
                    motion_004.set_components(params_35c[SpawnParamHeading], 2.0f);
                    return;
                }
                params_35c[SpawnParamSpeed] *= static_cast<double>(0.95f);
                if (params_35c[SpawnParamSpeed] <= 2.0f) params_35c[SpawnParamSpeed] = 2.0f;
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0 || y_f0 < -100.0) {
                retire();
                return;
            }
            MOVE();
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 4) retire();
            return;
        }
    case PatchouliObjectFlashOfSpring:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    position_relative(100, 110);
                    rotation_12c += 5.0;
                    if (time_counter_144%5 == 0) {
                        float packet[3] = {
                            RANDOM_FLOAT(360), 15.0f, 2.0f
                        }
                        ;
                        spawn_parented(
                            PatchouliObjectFlashOfSpring, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                    if (time_counter_144%20 == 0) {
                        float packet[3] = {
                            static_cast<float>(time_counter_144), 0.0f, 1.0f
                        }
                        ;
                        spawn_parented(
                            PatchouliObjectFlashOfSpring, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                    if (owner_398->action_id_13c >= 545 && owner_398->action_id_13c <= 549) {
                        if (owner_398->sequence_index_13e == 3) {
                            float packet[3] = { 0.2f, 0.0f, 4.0f };
                            spawn_unparented(821, x_ec, y_f0, facing_104, 1, packet, 3);
                            retire();
                            return;
                        }
                        if (owner_398->sequence_index_13e == 2) {
                            float packet[3] = {
                                0.2f, 5.0f, 4.0f
                            }
                            ;
                            spawn_unparented(
                                PatchouliObjectFlashOfSpring, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                            packet[0] = 0.4f;
                            packet[1] = 7.0f;
                            spawn_unparented(
                                PatchouliObjectFlashOfSpring, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                            packet[0] = 0.6f;
                            packet[1] = 9.0f;
                            spawn_unparented(
                                PatchouliObjectFlashOfSpring, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                            packet[0] = 0.0f;
                            packet[1] = 100.0f;
                            packet[2] = 3.0f;
                            spawn_unparented(
                                PatchouliObjectFlashOfSpring, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                            owner_398->dispatch_character_wave_handle(15);
                            for (float index = 0.0f;index < 8.0f;index += 1.0) {
                                packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*45.0);
                                packet[1] = 15.0f;
                                packet[2] = 7.0f;
                                if (packet[0] <= 180.0f)
                                    spawn_unparented(
                                        PatchouliObjectFlashOfSpring, x_ec, stage_surface_height(),
                                        static_cast<unsigned char>(facing_104), 1,
                                        packet, 3);
                                else
                                    spawn_unparented(
                                        PatchouliObjectFlashOfSpring, x_ec, stage_surface_height(),
                                        static_cast<unsigned char>(facing_104), -1,
                                        packet, 3);
                            }
                            {
                                retire();
                                return;
                            }
                        }
                    } else {
                        float packet[3] = { 0.2f, 0.0f, 4.0f };
                        spawn_unparented(821, x_ec, y_f0, facing_104, 1, packet, 3);
                        retire();
                        return;
                    }
                    break;
                }
            case 1:
                {
                    if (!related_39c) {
                        retire();
                        return;
                    }
                    x_ec = related_39c->x_ec;
                    y_f0 = related_39c->y_f0;
                    rotation_12c -= 5.0;
                    scale_x_11c -= static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 <= 245) color_a_113 += 10;
                    if (scale_x_11c < 0.1f) {
                        retire();
                        return;
                    }
                    break;
                }
            case 2:
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                } else {
                    retire();
                    return;
                }
                MOVE();
                break;
            case 3:
                {
                    motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                    if (emit_repeated(ScatterOnOwnerHit, 3, 7)) {
                        retire();
                        return;
                    }
                    float packet[3] = {
                        RANDOM_FLOAT(360), 2.0f, 5.0f
                    }
                    ;
                    spawn_unparented(PatchouliObjectFlashOfSpring, x_ec, y_f0,
                                                    static_cast<unsigned char>(facing_104), 1,
                                                    packet, 3);
                    packet[0] = RANDOM_FLOAT(360);
                    packet[1] = 1.0f;
                    spawn_unparented(PatchouliObjectFlashOfSpring, x_ec - 50 * facing_104, y_f0,
                                                    static_cast<unsigned char>(facing_104), 1,
                                                    packet, 3);
                    if (owner_398->skill_levels_6a4[PatchouliLevelFlashOfSpring] >= 3 &&
                        (field_190 == th123::CollisionClashInterrupted ||
                         field_190 == th123::CollisionClashResisted)) {
                        float burst[3] = {
                            0.0f, 0.5f, 6.0f
                        }
                        ;
                        spawn_unparented(
                            PatchouliObjectFlashOfSpring, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            burst, 3);
                        burst[0] = 40.0f;
                        burst[1] = 15.0f;
                        if (owner_398->skill_levels_6a4[PatchouliLevelFlashOfSpring] >= 4) burst[1] = 30.0f;
                        burst[2] = 8.0f;
                        spawn_unparented(
                            PatchouliObjectFlashOfSpring, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            burst, 3);
                        for (float index = 0.0f;index < 3.0f;index += 1.0) {
                            burst[1] = 3.0f;
                            burst[2] = 9.0f;
                            spawn_unparented(
                                PatchouliObjectFlashOfSpring, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                                burst, 3);
                        }
                        for (float index = 0.0f;index < 8.0f;index += 1.0) {
                            burst[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*45.0);
                            burst[1] = 15.0f;
                            burst[2] = 7.0f;
                            if (burst[0] <= 180.0f)
                                spawn_unparented(
                                    PatchouliObjectFlashOfSpring, x_ec, stage_surface_height(),
                                    static_cast<unsigned char>(facing_104), 1,
                                    burst, 3);
                            else
                                spawn_unparented(
                                    PatchouliObjectFlashOfSpring, x_ec, stage_surface_height(),
                                    static_cast<unsigned char>(facing_104), -1,
                                    burst, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    if (field_190 != 0) {
                        float burst[3] = {
                            0.0f, 0.5f, 6.0f
                        }
                        ;
                        spawn_unparented(
                            PatchouliObjectFlashOfSpring, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            burst, 3);
                        for (float index = 0.0f;index < 8.0f;index += 1.0) {
                            burst[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*45.0);
                            burst[1] = 15.0f;
                            burst[2] = 7.0f;
                            if (burst[0] <= 180.0f)
                                spawn_unparented(
                                    PatchouliObjectFlashOfSpring, x_ec, stage_surface_height(),
                                    static_cast<unsigned char>(facing_104), 1,
                                    burst, 3);
                            else
                                spawn_unparented(
                                    PatchouliObjectFlashOfSpring, x_ec, stage_surface_height(),
                                    static_cast<unsigned char>(facing_104), -1,
                                    burst, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    x_ec = static_cast<float>(velocity_x_f4*static_cast<double>(facing_104)+x_ec);
                    y_f0 = velocity_y_f8+y_f0;
                    break;
                }
            case 4:
                {
                    motion_004.set_components(0.0f, params_35c[SpawnParamSpeed]);
                    scale_x_11c = params_35c[SpawnParamHeading]+scale_x_11c;
                    scale_y_120 = scale_x_11c;
                    params_35c[SpawnParamHeading] *= static_cast<double>(0.9f);
                    params_35c[SpawnParamSpeed] = static_cast<float>(static_cast<double>(0.9f)*params_35c[SpawnParamSpeed]);
                    if (color_a_113 >= 5) {
                        color_a_113 -= 5;
                    } else {
                        retire();
                        return;
                    }
                    MOVE();
                    break;
                }
            case 5:
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                params_35c[SpawnParamSpeed] *= static_cast<double>(0.98f);
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                MOVE();
                break;
            case 6:
                {
                    rotation_12c += 20.0;
                    scale_x_11c = params_35c[SpawnParamSpeed]+scale_x_11c;
                    scale_y_120 = scale_x_11c;
                    params_35c[SpawnParamSpeed] *= static_cast<double>(0.9f);
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    MOVE();
                    break;
                }
            case 7:
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                params_35c[SpawnParamSpeed] *= static_cast<double>(0.95f);
                scale_x_11c += static_cast<double>(0.005f);
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 10) {
                    if (color_a_113 >= 5) {
                        color_a_113 -= 5;
                    } else {
                        retire();
                        return;
                    }
                }
                x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                y_f0 = static_cast<float>(velocity_y_f8*static_cast<double>(0.2f)+y_f0);
                break;
            case 8:
                {
                    float dir = facing_104;
                    x_ec = dir*params_35c[SpawnParamSpeed]+x_ec;
                    params_35c[SpawnParamSpeed] *= static_cast<double>(0.85f);
                    if (params_35c[SpawnParamSpeed] < 0.5f) params_35c[SpawnParamSpeed] = 0.5f;
                    if (frame_index_140 >= 1) {
                        retire();
                        return;
                    }
                    if (time_counter_144 >= params_35c[SpawnParamHeading]) {
                        next_sequence_frame();
                        return;
                    }
                    if (time_counter_144%15 == 0) {
                        float packet[3] = {
                            0.0f, 3.0f, 9.0f
                        }
                        ;
                        spawn_unparented(
                            PatchouliObjectFlashOfSpring, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                    advance_six(0);
                    advance_phase(0);
                    break;
                }
            case 9:
                {
                    scale_x_11c = static_cast<float>(4.0-params_35c[SpawnParamSpeed]);
                    scale_y_120 = scale_x_11c;
                    params_35c[SpawnParamSpeed] *= static_cast<double>(0.95f);
                    rotation_12c -= 27.0;
                    if (time_counter_144 >= 5) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 10:
                rotation_12c += 2.0;
                if (word_36c == 0) {
                    if (color_a_113 <= 235) color_a_113 += 20;
                    else color_a_113 = 255;
                    if (owner_398->action_id_13c == 547 || owner_398->action_id_13c == 548) {
                        if (owner_398->sequence_index_13e <= 1 ||
                            (owner_398->sequence_index_13e == 2 && owner_398->frame_index_140 <= 8)) {
                            x_ec = owner_398->x_ec;
                            y_f0 = owner_398->y_f0;
                        } else {
                            word_36c = 1;
                        }
                    } else {
                        word_36c = 1;
                    }
                } else {
                    if (color_a_113 < 15) {
                        retire();
                        return;
                    }
                    color_a_113 -= 15;
                }
                break;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0 || y_f0 < -100.0) {
                retire();
                return;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
            return;
        }
    case 822:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 3:
            case 4:
                if (owner_398->action_id_13c >= 550 && owner_398->action_id_13c <= 554) {
                    if (word_36c == 0) {
                        if (owner_398->sequence_index_13e == 1) {
                            x_ec = facing_104*owner_398->frame_data_158->offset_x_98 + owner_398->x_ec;
                            y_f0 = owner_398->y_f0 - owner_398->frame_data_158->offset_y_9c;
                        } else {
                            word_36c = 1;
                        }
                    }
                    advance_six(0);
                } else {
                    word_36c = 1;
                }
                break;
            case 0:
                if (owner_398->action_id_13c < 550 || owner_398->action_id_13c > 554 ||
                    owner_398->sequence_index_13e != 1) {
                    next_sequence_block();
                    return;
                }
                x_ec = facing_104*owner_398->frame_data_158->offset_x_98 + owner_398->x_ec;
                y_f0 = owner_398->y_f0 - owner_398->frame_data_158->offset_y_9c;
                if (owner_398->word_7d0 == 1) {
                    next_sequence_block();
                    return;
                }
                advance_six(0);
                if (field_190 != 0) {
                    if (++word_36e >= 10) {
                        word_36e = 0;
                        field_190 = 0;
                    }
                }
                break;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 4) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 5) {
                retire();
                return;
            }
            return;
        }
    case PatchouliObjectAutumnEdge:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (emit_repeated(ScatterOnOwnerHit, 0, 0)) word_36c = 2;
                    short action = owner_398->action_id_13c;
                    if ((action != PatchouliSkillAutumnEdge &&
                         action != PatchouliSkillAutumnEdge + SkillStrong) ||
                        owner_398->word_7d0 == 2)
                        word_36c = 2;
                    if (word_36c <= 1) {
                        x_ec = owner_398->x_ec+field_378;
                        y_f0 = owner_398->y_f0+field_37c;
                    }
                    if (word_36c == 0) {
                        scale_y_120 += static_cast<double>(0.1f);
                        if (scale_y_120 > 1.0f) scale_y_120 = 1.0f;
                    }
                    if (word_36c == 1) {
                        if (color_a_113 >= 5) {
                            color_a_113 -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (word_36c == 2) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 1:
                scale_x_11c += static_cast<double>(0.15f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 2:
                {
                    if (emit_repeated(ScatterOnOwnerHit, 1, 2)) {
                        retire();
                        return;
                    }
                    short action = owner_398->action_id_13c;
                    if (action == PatchouliSkillAutumnEdge || action == PatchouliSkillAutumnEdge + SkillStrong) {
                        if (owner_398->word_7d0 == 2) {
                            scale_y_120 = scale_x_11c = 1.0f;
                            float packet[3] = {
                                params_35c[SpawnParamHeading], 0.0f, 1.0f
                            }
                            ;
                            spawn_unparented(
                                PatchouliObjectAutumnEdge, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                            next_sequence_block();
                            color_a_113 = 255;
                            return;
                        }
                    } else word_36c = 2;
                    if (word_36c <= 1) {
                        x_ec = owner_398->x_ec+field_378;
                        y_f0 = owner_398->y_f0+field_37c;
                    }
                    if (word_36c == 0) {
                        scale_y_120 += static_cast<double>(0.1f);
                        if (scale_y_120 > 1.0f) scale_y_120 = 1.0f;
                    }
                    if (word_36c == 1) {
                        if (color_a_113 >= 5) {
                            color_a_113 -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (word_36c == 2) {
                        if (color_a_113 >= 20) {
                            color_a_113 -= 20;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 3:
                {
                    advance_six(0);
                    if (emit_repeated(ScatterOnOwnerHit, 1, 2)) {
                        retire();
                        return;
                    }
                    if (byte_194 <= 0) {
                        scale_y_120 *= static_cast<double>(0.9f);
                        scale_x_11c += static_cast<double>(0.1f);
                        if (color_a_113 >= 15) {
                            color_a_113 -= 15;
                        } else {
                            retire();
                            return;
                        }
                        params_35c[SpawnParamSpeed] *= static_cast<double>(0.95f);
                    } else {
                        float packet[3] = {
                            params_35c[SpawnParamHeading], 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented(825, facing_104*velocity_x_f4 + x_ec, velocity_y_f8 + y_f0, facing_104, -1, packet, 3);
                    }
                    motion_004.set_components(
                        params_35c[SpawnParamHeading],
                        static_cast<float>(
                            (lookup_orientation_cosine_quantized_abs(params_35c[SpawnParamHeading]) * 0.5 + 0.5) *
                            params_35c[SpawnParamSpeed]));
                    if (word_36c == 0) {
                        if (field_190 == th123::CollisionHitConfirm ||
                            field_190 ==
                                th123::CollisionHitBelowReactionThreshold ||
                            field_190 == th123::CollisionGuardContact) {
                            if (owner_398->skill_levels_6a4[3] >= 1) {
                                owner_398->linked_shot_redirect_ticks_89c = 2;
                                word_36c = 1;
                            }
                        }
                        if (word_36c == 0 && owner_398->linked_shot_redirect_ticks_89c != 0) {
                            select_sequence(5);
                            byte_194 = 0;
                            field_190 = 0;
                            velocity_x_f4 = 0.0f;
                            velocity_y_f8 = 0.0f;
                            return;
                        }
                    }
                    MOVE();
                    break;
                }
            case 4:
                scale_x_11c += static_cast<double>(0.2f);
                scale_y_120 *= static_cast<double>(0.92f);
                if (color_a_113 < 10) {
                    retire();
                    return;
                }
                color_a_113 -= 10;
                color_r_112 -= 10;
                break;
            case 5:
                if (frame_index_140 == 0) rotation_12c += 35.0;
                else {
                    motion_004.set_components(field_380, field_37c);
                    field_37c += 2.0;
                    float packet[3] = {
                        field_380, 0.0f, 4.0f
                    }
                    ;
                    spawn_unparented(PatchouliObjectAutumnEdge, x_ec, y_f0,
                                                    static_cast<unsigned char>(facing_104), -1,
                                                    packet, 3);
                }
                MOVE();
                break;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1460.0f || y_f0 < -500.0) {
                retire();
                return;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            if (sequence_index_13e == 5 && frame_timer_142 == 0 && frame_index_140 == 1) {
                float dx = static_cast<float>((target_170->x_ec-static_cast<double>(x_ec))*facing_104);
                field_380 = -atan2_degrees(static_cast<float>(target_170->y_f0+100.0-y_f0), dx);
                rotation_12c = field_380;
                field_37c = 20.0f;
                byte_194 = 1;
                field_190 = 0;
            }
            return;
        }
    case PatchouliObjectAutumnBlade:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    rotation_12c += 60.0;
                    if (emit_repeated(ScatterOnOwnerHit, 1, 5)) {
                        retire();
                        return;
                    }
                    if (time_counter_144%5 == 0) {
                        float packet[3] = {
                            rotation_12c, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented(
                            PatchouliObjectAutumnBlade, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1,
                            packet, 3);
                    }
                    if (y_f0 <= 0.0f && velocity_y_f8 < 0.0f) velocity_y_f8 = -velocity_y_f8;
                    advance_six(0);
                    if (byte_194 <= 0) {
                        retire();
                        return;
                    }
                    if (field_190 != 0) field_190 = 0;
                    MOVE();
                }
                break;
            case 1:
                {
                    if (!related_39c) {
                        retire();
                        return;
                    }
                    x_ec = related_39c->x_ec;
                    y_f0 = related_39c->y_f0;
                    rotation_12c = related_39c->rotation_12c;
                }
                break;
            case 2:
                {
                    rotation_12c += 60.0;
                    scale_x_11c += static_cast<double>(0.05f);
                    scale_y_120 = scale_x_11c;
                    if (color_r_112 >= 25) {
                        color_r_112 -= 25;
                        color_g_111 -= 25;
                    } else {
                        if (color_a_113 >= 25) {
                            color_a_113 -= 25;
                        } else {
                            retire();
                            return;
                        }
                    }
                }
                break;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0 || y_f0 < -100.0) {
                retire();
                return;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
            return;
        }
#define ERUPT() \
    do { \
        replace_auxiliary(990); \
        aux_154->scale_y_fc = aux_154->scale_x_f8 = 10.0f; \
        aux_154->field_e8 = x_ec; \
        aux_154->field_ec = stage_surface_height(); \
        aux_154->facing_104 = facing_104; \
        select_sequence(2); \
        owner_398->dispatch_character_wave_handle(20); \
        float packet[3] = { params_35c[0], 0.3f, 6.0f }; \
        spawn_unparented(827, x_ec, y_f0, facing_104, 1, packet, 3); \
    } while (0)
    case PatchouliObjectUnlistedSkillSlot4:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index_13e == 0 || sequence_index_13e == 1) {
                velocity_y_f8 -= static_cast<double>(0.1f);
                if (velocity_y_f8 <= 0.0f) velocity_y_f8 = 0.0f;
                if (emit_repeated(ScatterOnOwnerHit, 0, 5)) {
                    retire();
                    return;
                }
                if (word_36c == 0) {
                    if (owner_398->action_id_13c >= 570 && owner_398->action_id_13c <= 574) {
                        if (owner_398->sequence_index_13e == 2) word_36e = 1;
                        if (owner_398->sequence_index_13e == 4 && owner_398->byte_7f4 != 0) word_36c = 1;
                    } else if (word_36e == 0) {
                        select_sequence(5);
                        return;
                    }
                    if (word_36e != 0) {
                        field_380 += 1.0;
                        if (field_380 >= params_35c[3]) {
                            ERUPT();
                            return;
                        }
                    }
                } else {
                    if ((owner_398->input_b_760 == 0 || time_counter_144 >= 300) && sequence_index_13e == 0) word_36e = 1;
                    if ((owner_398->input_c_764 == 0 || time_counter_144 >= 300) && sequence_index_13e == 1) word_36e = 1;
                    if (word_36e != 0) {
                        field_380 += 1.0;
                        if (field_380 >= params_35c[3]) {
                            if (sequence_index_13e == 0) {
                                ERUPT();
                                return;
                            } else {
                                ERUPT();
                                return;
                            }
                        }
                    }
                }
                field_378 += 3.0;
                if (field_378 > 90.0f) field_378 = 90.0f;
                rotation_12c = lookup_orientation_cosine_quantized_abs(field_378)*field_37c + params_35c[0];
            }
            if (sequence_index_13e == 2) {
                aux_154->field_e8 = x_ec;
                aux_154->field_ec = stage_surface_height();
                motion_004.set_components(params_35c[0], params_35c[1]);
                advance_six(0);
                double currentY = y_f0;
                if (stage_surface_height() >= currentY) {
                    velocity_x_f4 = velocity_y_f8 = 0.0f;
                    next_sequence_block();
                    return;
                }
                if (emit_repeated(ScatterOnOwnerHit, 0, 5)) {
                    retire();
                    return;
                }
                float packet[3] = { params_35c[0], 0.0f, 8.0f };
                spawn_unparented(827, x_ec, y_f0, facing_104, -1, packet, 3);
                params_35c[1] += 1.0;
                rotation_12c = params_35c[0];
                motion_004.set_components(params_35c[0], params_35c[1]);
                advance_six(0);
                if (field_190 == 2 || field_190 == 4 || field_190 == 8) {
                    velocity_x_f4 = static_cast<float>(-RANDOM_FLOAT(50)*static_cast<double>(0.1f) - 6.0);
                    velocity_y_f8 = static_cast<float>(RANDOM_FLOAT(9) + 3.0);
                    select_sequence(5);
                    return;
                }
                if (x_ec > 1480.0f || x_ec < -200.0) {
                    --lifetime_34c;
                    return;
                }
            }
            if (sequence_index_13e == 3) {
                aux_154->field_e8 = x_ec;
                aux_154->field_ec = stage_surface_height();
                if (color_a_113 < 5) {
                    retire();
                    return;
                }
                color_a_113 -= 5;
            }
            if (sequence_index_13e == 4) {
                if (!related_39c) {
                    retire();
                    return;
                }
                x_ec = related_39c->facing_104*related_39c->velocity_x_f4 + related_39c->x_ec;
                y_f0 = related_39c->velocity_y_f8+related_39c->y_f0;
                rotation_12c = related_39c->rotation_12c;
                if (related_39c->sequence_index_13e >= 2) {
                    retire();
                    return;
                }
                if (color_a_113 < 5) {
                    retire();
                    return;
                }
                color_a_113 -= 5;
            }
            if (sequence_index_13e == 5) {
                rotation_12c -= 30.0;
                velocity_y_f8 -= 0.5;
                double currentY;
                if (velocity_y_f8 < 0.0f && (currentY = y_f0, stage_surface_height() >= currentY))
                    velocity_y_f8 *= -0.75;
                if (color_a_113 < 6) {
                    retire();
                    return;
                }
                color_a_113 -= 6;
            }
            if (sequence_index_13e == 6) {
                scale_x_11c += params_35c[1];
                scale_y_120 *= static_cast<double>(0.92f);
                params_35c[1] *= static_cast<double>(0.9f);
                if (color_a_113 < 6) {
                    retire();
                    return;
                }
                color_a_113 -= 6;
            }
            if (sequence_index_13e == 7) {
                scale_x_11c += params_35c[1];
                scale_y_120 = scale_x_11c;
                params_35c[1] *= static_cast<double>(0.9f);
                if (params_35c[1] <= 0.01f) params_35c[1] = 0.01f;
                if (color_a_113 < 10) {
                    retire();
                    return;
                }
                color_a_113 -= 10;
            }
            if (sequence_index_13e == 8) {
                scale_x_11c += static_cast<double>(0.01f);
                scale_y_120 *= static_cast<double>(0.99f);
                if (color_a_113 < 12) {
                    retire();
                    return;
                }
                color_a_113 -= 12;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                retire();
                return;
            }
            MOVE();
            if (advance_frame()) --lifetime_34c;
            return;
        }
#undef ERUPT
    case PatchouliObjectDoyouSpear:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                if (emit_repeated(ScatterOnOwnerHit, 1, 5)) {
                    retire();
                    return;
                }
                if (y_f0 >= 1300.0f) {
                    if (params_35c[3] <= 0.0f) {
                        next_sequence_block();
                        y_f0 = 1300.0f;
                        rotation_12c = 0.0f;
                        velocity_y_f8 = -20.0f;
                        release_auxiliary_renderer();
                        return;
                    }
                    params_35c[3] -= 1.0;
                }
            }
            if (sequence_index_13e == 1) {
                velocity_y_f8 -= 0.75;
                if (emit_repeated(ScatterOnOwnerHit, 1, 5)) {
                    retire();
                    return;
                }
                advance_six(0);
                double nextY = static_cast<double>(velocity_y_f8)+y_f0;
                if (stage_surface_height()+50.0 >= nextY || field_190 != 0) {
                    owner_398->dispatch_character_wave_handle(10);
                    for (float index = 0.0f;index < 4.0f;index += 1.0) {
                        float packet[3];
                        packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(10))-(index*40.0+20.0)-5.0);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                        packet[2] = 5.0f;
                        spawn_unparented(
                            PatchouliObjectDoyouSpear, x_ec, static_cast<float>(y_f0 - 50.0),
                            static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
                if (static_cast<unsigned>(selector_random_roll(100)) <= 5) {
                    float packet[3];
                    packet[0] = 0.0f;
                    packet[1] = static_cast<float>(3.0-RANDOM_FLOAT(60)*static_cast<double>(0.1f));
                    packet[2] = 4.0f;
                    spawn_unparented(
                        PatchouliObjectDoyouSpear, static_cast<float>(static_cast<double>(RANDOM_FLOAT(100)) + x_ec - 50.0),
                        static_cast<float>(static_cast<double>(RANDOM_FLOAT(150)) + y_f0),
                        static_cast<unsigned char>(facing_104), 1,
                        packet, 3);
                }
            }
            if (sequence_index_13e == 2) {
                velocity_y_f8 -= static_cast<double>(0.85f);
                rotation_12c = field_378+rotation_12c;
                velocity_x_f4 *= static_cast<double>(0.95f);
                if (static_cast<unsigned char>(crossed_surface_descending()) || byte_194 <= 0) {
                    for (float index = 0.0f;index < 4.0f;index += 1.0) {
                        float packet[3];
                        packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(10))-(index*40.0+20.0)-5.0);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+10.0);
                        packet[2] = 5.0f;
                        spawn_unparented(
                            PatchouliObjectDoyouSpear, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 3) {
                scale_x_11c += static_cast<double>(0.01f);
                scale_y_120 += static_cast<double>(0.01f);
                if (color_a_113 > 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                velocity_y_f8 *= 0.25;
            }
            if (sequence_index_13e == 4) {
                rotation_12c = params_35c[SpawnParamSpeed]+rotation_12c;
                params_35c[SpawnParamSpeed] *= static_cast<double>(0.98f);
                scale_x_11c -= static_cast<double>(0.005f);
                scale_y_120 -= static_cast<double>(0.005f);
                if (color_a_113 > 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                velocity_y_f8 -= static_cast<double>(0.05f);
            }
            if (sequence_index_13e == 5) {
                velocity_x_f4 = static_cast<float>(static_cast<double>(0.98f)*velocity_x_f4);
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                velocity_y_f8 -= 0.5;
                rotation_12c = field_378+rotation_12c;
                if (static_cast<unsigned char>(crossed_surface_descending())) {
                    retire();
                    return;
                }
            }
            MOVE();
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) retire();
            return;
        }
    case PatchouliObjectEmeraldCity:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (y_f0 >= aux_154->field_ec-200.0) params_35c[SpawnParamSpeed] *= 0.5;
                    if (y_f0 >= aux_154->field_ec) params_35c[SpawnParamSpeed] = 0.0f;
                    if (params_35c[SpawnParamSpeed] <= 10.0f) byte_194 = 0;
                    else {
                        float packet[3] = {
                            RANDOM_FLOAT(360), 1.0f, 2.0f
                        }
                        ;
                        double centerX = x_ec+100.0;
                        spawn_unparented(
                            PatchouliObjectEmeraldCity, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))),
                            static_cast<float>(static_cast<double>(RANDOM_FLOAT(200)) +
                                               (static_cast<double>(y_f0) + 150.0)),
                            static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                    advance_six(0);
                    advance_phase(0);
                    if (time_counter_144 >= 50) {
                        rotation_12c -= field_378;
                        field_378 += static_cast<double>(0.01f);
                        velocity_y_f8 -= static_cast<double>(0.05f);
                        if (color_a_113 >= 5) {
                            color_a_113 -= 5;
                        } else {
                            retire();
                            return;
                        }
                    } else motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                    MOVE();
                    break;
                }
            case 1:
                {
                    motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                    params_35c[SpawnParamSpeed] -= 0.5;
                    if (params_35c[SpawnParamSpeed] < 0.5f) params_35c[SpawnParamSpeed] = 0.5f;
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 = static_cast<float>(velocity_y_f8*0.25+y_f0);
                    rotation_12c = field_378+rotation_12c;
                    scale_x_11c += static_cast<double>(0.02f);
                    scale_y_120 = scale_x_11c;
                    if (time_counter_144 >= 0) {
                        if (color_a_113 > 5) {
                            color_a_113 -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 2:
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                params_35c[SpawnParamSpeed] *= static_cast<double>(0.995f);
                MOVE();
                rotation_12c = field_378+rotation_12c;
                scale_x_11c += static_cast<double>(0.001f);
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 0) {
                    if (color_a_113 > 5) {
                        color_a_113 -= 5;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 3:
                {
                    if (y_f0 >= aux_154->field_ec-150.0) params_35c[SpawnParamSpeed] *= 0.5;
                    if (y_f0 >= aux_154->field_ec) params_35c[SpawnParamSpeed] = 0.0f;
                    if (params_35c[SpawnParamSpeed] <= 10.0f) byte_194 = 0;
                    else {
                        float packet[3] = {
                            RANDOM_FLOAT(360), 1.0f, 2.0f
                        }
                        ;
                        double centerX = x_ec+100.0;
                        spawn_unparented(
                            PatchouliObjectEmeraldCity, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))),
                            static_cast<float>(static_cast<double>(RANDOM_FLOAT(200)) +
                                               (static_cast<double>(y_f0) + 150.0)),
                            static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                    advance_six(0);
                    advance_phase(0);
                    if (time_counter_144 >= 50) {
                        rotation_12c -= field_378;
                        field_378 += static_cast<double>(0.01f);
                        velocity_y_f8 -= static_cast<double>(0.05f);
                        if (color_a_113 >= 5) {
                            color_a_113 -= 5;
                        } else {
                            retire();
                            return;
                        }
                    } else motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                    MOVE();
                    break;
                }
            }
            STEP();
            return;
        }
    case 832:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 2:
                if (time_counter_144 >= 30) {
                    if (color_a_113 < 20) {
                        retire();
                        return;
                    }
                    color_a_113 -= 20;
                    velocity_y_f8 -= static_cast<double>(0.3f);
                } else {
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    params_35c[1] *= static_cast<double>(0.7f);
                    if (params_35c[1] < 1.0f) params_35c[1] = 0.0f;
                }
                MOVE();
                break;
            case 1:
                if (owner_398->word_8a0 <= 0) {
                    retire();
                    return;
                }
                x_ec = owner_398->x_ec;
                y_f0 = owner_398->y_f0;
                if (owner_398->action_id_13c >= 590 && owner_398->action_id_13c <= 594 &&
                    owner_398->sequence_index_13e == 0) {
                    --lifetime_34c;
                    return;
                }
                break;
            case 0:
                if (owner_398->action_id_13c < 590 || owner_398->action_id_13c > 594) {
                    retire();
                    return;
                }
                x_ec = facing_104*owner_398->frame_data_158->offset_x_98 + owner_398->x_ec;
                y_f0 = owner_398->y_f0 - owner_398->frame_data_158->offset_y_9c;
                if (owner_398->sequence_index_13e == 2 && owner_398->frame_index_140 >= 3) {
                    retire();
                    return;
                }
                if (owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0) {
                    --lifetime_34c;
                    return;
                }
                break;
            }
            STEP();
            return;
        }
    case PatchouliObjectMelee:
        {
            {
                int collision = field_190;
                if (collision == th123::CollisionClashOverpowered) {
                    retire();
                    return;
                }
                switch (sequence_index_13e) {
                case 0:
                    {
                        short action = owner_398->action_id_13c;
                        if ((action != FighterAttackFarA && action != FIGHTER_USE_GUARD_REVERSAL_CARD &&
                             action != FighterDashShotC) ||
                            owner_398->sequence_index_13e != 0 ||
                            owner_398->frame_index_140 < 1) {
                            retire();
                            return;
                        }
                        x_ec = owner_398->x_ec;
                        y_f0 = owner_398->y_f0;
                        break;
                    }
                case 1:
                    {
                    if (owner_398->action_id_13c != FighterAttackFarA ||
                        owner_398->sequence_index_13e != 1 || owner_398->frame_index_140 < 1) {
                        retire();
                        return;
                    }
                        x_ec = owner_398->x_ec;
                        y_f0 = owner_398->y_f0;
                        break;
                    }
                case 5:
                    {
                    if (owner_398->action_id_13c != FighterAirAttack6A ||
                        owner_398->frame_index_140 < 5 || owner_398->frame_index_140 > 12) {
                        retire();
                        return;
                    }
                        owner_398->field_190 = collision;
                        if (field_190 != 0 && byte_194 > 0 && ++word_36e >= 8) {
                            word_36e = 0;
                            field_190 = 0;
                        }
                        scale_x_11c += static_cast<double>(0.1f);
                        if (scale_x_11c > 1.0f) scale_x_11c = 1.0f;
                        scale_y_120 = scale_x_11c;
                        motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                        params_35c[SpawnParamSpeed] -= 3.0;
                        if (params_35c[SpawnParamSpeed] < 0.5f) params_35c[SpawnParamSpeed] = 0.5f;
                        field_378 = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+field_378);
                        field_37c = velocity_y_f8+field_37c;
                        x_ec = owner_398->x_ec+field_378;
                        y_f0 = owner_398->y_f0+field_37c;
                        break;
                    }
                case 6:
                    {
                        word_36c = 1;
                        short action = owner_398->action_id_13c;
                        if (action == FighterDashAttackA && owner_398->frame_index_140 >= 5 && owner_398->frame_index_140 <= 12) {
                            facing_104 = owner_398->facing_104;
                            x_ec = static_cast<float>(static_cast<double>(110*facing_104)+owner_398->x_ec);
                            y_f0 = static_cast<float>(owner_398->y_f0+86.0);
                        } else if (action == FighterAirAttackA && owner_398->frame_index_140 >= 2 && owner_398->frame_index_140 <= 8) {
                            facing_104 = owner_398->facing_104;
                            x_ec = static_cast<float>(static_cast<double>(63*facing_104)+owner_398->x_ec);
                            y_f0 = static_cast<float>(owner_398->y_f0+53.0);
                        } else {
                            retire();
                            return;
                        }
                        break;
                    }
                case 7:
                    {
                        if (owner_398->action_id_13c != FighterAirAttack2A) {
                            retire();
                            return;
                        }
                        if (owner_398->sequence_index_13e == 0 &&
                            owner_398->frame_index_140 >= 3 &&
                            owner_398->frame_index_140 <= 5) {
                            facing_104 = owner_398->facing_104;
                            x_ec = static_cast<float>(static_cast<double>(40*facing_104)+owner_398->x_ec);
                            y_f0 = static_cast<float>(owner_398->y_f0+47.0);
                        } else if (owner_398->sequence_index_13e == 1 &&
                                   owner_398->frame_index_140 >= 1 &&
                                   owner_398->frame_index_140 <= 3) {
                            facing_104 = owner_398->facing_104;
                            x_ec = static_cast<float>(static_cast<double>(40*facing_104)+owner_398->x_ec);
                            y_f0 = static_cast<float>(owner_398->y_f0+47.0);
                        } else {
                            retire();
                            return;
                        }
                        break;
                    }
                case 8:
                    {
                    if (owner_398->action_id_13c != FighterDashShotB ||
                        owner_398->frame_index_140 < 4 || owner_398->frame_index_140 > 12) {
                        retire();
                        return;
                    }
                        scale_x_11c += static_cast<double>(0.1f);
                        if (scale_x_11c > 1.0f) scale_x_11c = 1.0f;
                        scale_y_120 = scale_x_11c;
                        motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                        params_35c[SpawnParamSpeed] -= 3.0;
                        if (params_35c[SpawnParamSpeed] < 0.5f) params_35c[SpawnParamSpeed] = 0.5f;
                        field_378 = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+field_378);
                        field_37c = velocity_y_f8+field_37c;
                        x_ec = owner_398->x_ec+field_378;
                        y_f0 = owner_398->y_f0+field_37c;
                        if (owner_398->hit_stop_196 > 0) return;
                        break;
                    }
                case 9:
                    {
                    if (owner_398->action_id_13c != FighterAttackAA ||
                        owner_398->frame_index_140 > 11 || owner_398->frame_index_140 < 1) {
                        retire();
                        return;
                    }
                        position_relative(122, 133);
                        if (owner_398->hit_stop_196 > 0) return;
                        break;
                    }
                case 10:
                    rotation_12c += 10.0;
                    scale_x_11c *= static_cast<double>(0.99f);
                    scale_y_120 = scale_x_11c;
                    if (time_counter_144 >= 10) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                case 11:
                    rotation_12c -= 10.0;
                    scale_x_11c += static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 15) {
                        color_a_113 -= 15;
                    } else {
                        retire();
                        return;
                    }
                    break;
                case 12:
                    {
                        if (owner_398->action_id_13c != FighterAirAttack8A) {
                            retire();
                            return;
                        }
                        if (owner_398->sequence_index_13e >= 2) {
                            byte_194 = 0;
                            params_35c[SpawnParamHeading] = 90.0f;
                            params_35c[SpawnParamSpeed] = 15.0f;
                            if (owner_398->frame_timer_142 >= 1) {
                                retire();
                                return;
                            }
                        } else {
                            owner_398->field_190 = collision;
                            if (time_counter_144 >= 3) {
                                if (time_counter_144 == 3) byte_194 = 1;
                                if (time_counter_144%5 == 0) {
                                    float packet[3] = {
                                        0.0f, 0.0f, 13.0f
                                    }
                                    ;
                                    spawn_unparented(
                                        PatchouliObjectMelee, x_ec, static_cast<float>(y_f0 + 90.0),
                                        static_cast<unsigned char>(facing_104), 1,
                                        packet, 3);
                                }
                            }
                        }
                        motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                        field_378 = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+field_378);
                        field_37c = velocity_y_f8+field_37c;
                        params_35c[SpawnParamSpeed] *= static_cast<double>(0.6f);
                        position_relative(static_cast<int>(field_378)+34, static_cast<int>(field_37c)+122);
                        break;
                    }
                case 13:
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    if (field_378 < 0.5f) field_378 = 0.5f;
                    rotation_12c = field_378+rotation_12c;
                    scale_x_11c += static_cast<double>(0.03f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 > 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
                if (advance_frame()) {
                    retire();
                    return;
                }
                if (frame_index_140 == 0 && frame_timer_142 == 0 && word_36c == 0) retire();
                return;
            }
        }
    case PatchouliObjectStElmoPillarA:
        {
            switch (sequence_index_13e) {
            case 0:
                scale_x_11c += static_cast<double>(0.1f);
                scale_y_120 += static_cast<double>(0.1f);
                if (scale_x_11c > 2.0f) scale_x_11c = 2.0f;
                if (scale_y_120 > 2.0f) scale_y_120 = 2.0f;
                if (owner_398->action_id_13c != PatchouliSpellStElmoPillar) {
                    retire();
                    return;
                }
                position_relative(-55, 230);
                if (owner_398->frame_index_140 == 8) {
                    next_sequence_block();
                    float groundX =
                        static_cast<float>(target_170->x_ec -
                                           lookup_orientation_ratio_quantized_abs(-20) *
                                               target_170->y_f0 * (-facing_104));
                    float dx = static_cast<float>((groundX-static_cast<double>(x_ec))*facing_104);
                    float angle = -atan2_degrees(-y_f0, dx);
                    params_35c[SpawnParamHeading] = angle;
                    if (angle >= 60.0f) params_35c[SpawnParamHeading] = 60.0f;
                    if (params_35c[SpawnParamHeading] <= 10.0f) params_35c[SpawnParamHeading] = 10.0f;
                }
                break;
            case 1:
                {
                    motion_004.set_components(params_35c[SpawnParamHeading], 40.0f);
                    float packet[3] = {
                        0.0f, 0.0f, 6.0f
                    }
                    ;
                    double centerY = y_f0+40.0;
                    double centerX = x_ec+40.0;
                    spawn_unparented(
                        PatchouliObjectStElmoPillarA, static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(80))),
                        static_cast<float>(centerY - static_cast<double>(RANDOM_FLOAT(80))),
                        static_cast<unsigned char>(facing_104), 1,
                        packet, 3);
                    double currentY = y_f0;
                    if (stage_surface_height() >= currentY) {
                        owner_398->dispatch_character_wave_handle(51);
                        publish_battle_layout_scalar(10.0f);
                        float burst[3] = {
                            15.0f, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented(
                            PatchouliObjectStElmoPillarA, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            burst, 3);
                        burst[0] = 0.0f;
                        burst[1] = 0.0f;
                        burst[2] = 3.0f;
                        spawn_unparented(
                            PatchouliObjectStElmoPillarA, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            burst, 3);
                        for (int count = 0;count < 16;++count) {
                            burst[0] = RANDOM_FLOAT(360);
                            burst[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(25))+5.0);
                            burst[2] = 4.0f;
                            spawn_unparented(
                                PatchouliObjectStElmoPillarA, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                                burst, 3);
                        }
                        for (int angle = 0;angle < 360;angle += 45) {
                            burst[0] = static_cast<float>(static_cast<unsigned>(angle+selector_random_roll(40)));
                            burst[1] = 22.0f;
                            burst[2] = 5.0f;
                            spawn_unparented(
                                PatchouliObjectStElmoPillarA, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                                burst, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    x_ec = static_cast<float>(velocity_x_f4*static_cast<double>(facing_104)+x_ec);
                    y_f0 = velocity_y_f8+y_f0;
                    break;
                }
            case 2:
                advance_six(0);
                advance_phase(5);
                break;
            case 3:
                scale_x_11c = field_378+scale_x_11c;
                scale_y_120 = scale_x_11c;
                field_378 *= static_cast<double>(0.9f);
                if (color_a_113 >= 8) {
                    color_a_113 -= 8;
                    color_g_111 -= 8;
                    color_b_110 -= 8;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
                if (time_counter_144 >= word_36c) {
                    if (color_a_113 >= 8) {
                        color_a_113 -= 8;
                        color_g_111 -= 8;
                        color_b_110 -= 8;
                    } else {
                        retire();
                        return;
                    }
                }
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                params_35c[SpawnParamSpeed] *= static_cast<double>(0.95f);
                MOVE();
                break;
            case 5:
                if (color_a_113 >= 8) {
                    color_a_113 -= 8;
                    color_g_111 -= 8;
                    color_b_110 -= 8;
                } else {
                    retire();
                    return;
                }
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                params_35c[SpawnParamSpeed] *= static_cast<double>(0.9f);
                rotation_12c = field_378+rotation_12c;
                field_378 *= static_cast<double>(0.97f);
                x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                y_f0 = static_cast<float>(velocity_y_f8*static_cast<double>(0.2f)+y_f0);
                break;
            case 6:
                if (color_a_113 >= 8) {
                    color_a_113 -= 8;
                    color_g_111 -= 8;
                    color_b_110 -= 8;
                } else {
                    retire();
                    return;
                }
                scale_x_11c += static_cast<double>(0.02f);
                scale_y_120 = scale_x_11c;
                velocity_y_f8 -= static_cast<double>(0.3f);
                y_f0 = velocity_y_f8+y_f0;
                break;
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) retire();
            return;
        }
    case PatchouliObjectNoachianDeluge:
        {
            {
                int collision = field_190;
                if (collision == th123::CollisionClashOverpowered) {
                    retire();
                    return;
                }
                if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0 || y_f0 < -100.0) {
                    retire();
                    return;
                }
                switch (sequence_index_13e) {
                case 1:
                    {
                        if (frame_index_140 == 0 && collision != 0) {
                            advance_six(0);
                            if (static_cast<unsigned char>(byte_194) == 0 || field_190 != 0) {
                                velocity_x_f4 = 0.0f;
                                velocity_y_f8 = 0.0f;
                                set_sequence_frame(1);
                                scale_x_11c = 2.0f;
                                scale_y_120 = 2.0f;
                                float packet[3];
                                packet[2] = 3.0f;
                                for (int count = 0;count < 2;++count) {
                                    packet[0] = RANDOM_FLOAT(360);
                                    float speed = static_cast<float>(RANDOM_FLOAT(20)*static_cast<double>(0.1f));
                                    packet[1] = static_cast<float>(speed+4.0);
                                    spawn_unparented(
                                        PatchouliObjectNoachianDeluge, x_ec, y_f0,
                                        static_cast<unsigned char>(facing_104), 1,
                                        packet, 3);
                                }
                                return;
                            }
                        }
                        if (frame_index_140 == 1) {
                            scale_x_11c *= 0.99f;
                            scale_y_120 = 0.99f*scale_y_120;
                            if (color_a_113 >= 30) {
                                color_a_113 -= 30;
                            } else {
                                color_a_113 = 0;
                                retire();
                                return;
                            }
                        }
                    }
                    break;
                case 2:
                    {
                        scale_x_11c += static_cast<double>(0.01f);
                        scale_y_120 = scale_x_11c;
                        if (color_a_113 >= 30) {
                            color_a_113 -= 30;
                            color_g_111 -= 30;
                            color_r_112 -= 30;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                case 3:
                    {
                        scale_x_11c = field_378+scale_x_11c;
                        scale_y_120 = scale_x_11c;
                        velocity_y_f8 -= static_cast<double>(0.3f);
                        field_378 -= static_cast<double>(0.3f);
                        if (field_378 < 0.05f) field_378 = 0.05f;
                        if (time_counter_144 >= 10) {
                            if (color_a_113 >= 15) {
                                color_a_113 -= 15;
                            } else {
                                retire();
                                return;
                            }
                        }
                    }
                    break;
                }
                MOVE();
                STEP();
                return;
            }
        }
    case PatchouliObjectElementalHarvester:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                rotation_12c -= 15.0;
                if (word_36c == 0) {
                    scale_x_11c += static_cast<double>(0.1f);
                    if (scale_x_11c >= 1.0f) scale_x_11c = 1.0f;
                    scale_y_120 = scale_x_11c;
                    if (owner_398->action_id_13c == PatchouliSpellElementalHarvester && owner_398->sequence_index_13e == 1) {
                        x_ec = owner_398->x_ec;
                        y_f0 = static_cast<float>(owner_398->y_f0+100.0);
                    } else word_36c = 1;
                }
                if (word_36c == 1) {
                    scale_x_11c -= static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 1:
                rotation_12c += 15.0;
                if (word_36c == 0) {
                    scale_x_11c += static_cast<double>(0.1f);
                    if (scale_x_11c >= 1.0f) scale_x_11c = 1.0f;
                    scale_y_120 = scale_x_11c;
                    if (owner_398->action_id_13c == PatchouliSpellElementalHarvester && owner_398->sequence_index_13e == 1) {
                        x_ec = static_cast<float>(
                            lookup_orientation_cosine_quantized_abs(
                                static_cast<float>(time_counter_144 * 6.0 - params_35c[SpawnParamHeading])) *
                                150.0 * static_cast<double>(facing_104) +
                            owner_398->x_ec);
                        y_f0 = static_cast<float>(
                            lookup_orientation_sine_quantized_abs(
                                static_cast<float>(time_counter_144 * 6.0 - params_35c[SpawnParamHeading])) *
                                150.0 +
                            (owner_398->y_f0 + 100.0));
                    } else word_36c = 1;
                }
                if (word_36c == 1) {
                    scale_x_11c -= static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                rotation_12c -= 20.0;
                if (word_36c == 0) {
                    scale_x_11c += static_cast<double>(0.1f);
                    if (scale_x_11c >= 1.0f) scale_x_11c = 1.0f;
                    scale_y_120 = scale_x_11c;
                    if (owner_398->action_id_13c == PatchouliSpellElementalHarvester && owner_398->sequence_index_13e == 1) {
                        x_ec = static_cast<float>(
                            lookup_orientation_cosine_quantized_abs(
                                static_cast<float>(-params_35c[SpawnParamHeading] - time_counter_144 * 9.0)) *
                                params_35c[1] * static_cast<double>(facing_104) +
                            owner_398->x_ec);
                        y_f0 = static_cast<float>(
                            lookup_orientation_sine_quantized_abs(
                                static_cast<float>(-params_35c[SpawnParamHeading] - time_counter_144 * 9.0)) *
                                params_35c[1] +
                            (owner_398->y_f0 + 100.0));
                    } else word_36c = 1;
                }
                if (word_36c == 1) {
                    scale_x_11c -= static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 3:
                rotation_12c -= field_378;
                field_378 *= static_cast<double>(0.98f);
                scale_x_11c += static_cast<double>(0.005f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                } else {
                    retire();
                    return;
                }
                break;
            }
            STEP();
            return;
        }
    case PatchouliObjectRoyalFlare:
        {
            switch (sequence_index_13e) {
            case 0:
                {
                    x_ec = static_cast<float>(static_cast<double>(20*owner_398->facing_104)+owner_398->x_ec);
                    if (time_counter_144%5 == 0) {
                        float packet[3] = {
                            RANDOM_FLOAT(360), 12.0f, 5.0f
                        }
                        ;
                        spawn_unparented(
                            PatchouliObjectRoyalFlare, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                    if (time_counter_144%3 == 0) {
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(200))+60.0);
                        packet[2] = 6.0f;
                        spawn_parented(
                            PatchouliObjectRoyalFlare,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) *
                                                   packet[1] * static_cast<double>(facing_104) +
                                               x_ec),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0]) *
                                                   packet[1] +
                                               y_f0),
                            static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                    y_f0 += 0.5;
                    if (owner_398->action_id_13c != PatchouliSpellRoyalFlare) {
                        retire();
                        return;
                    }
                    if (owner_398->sequence_index_13e == 1) {
                        owner_398->dispatch_character_wave_handle(54);
                        next_sequence_block();
                        byte_194 = 99;
                        field_190 = 0;
                        float packet[3];
                        for (float index = 0.0f;index < 3.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(40))+index*120.0);
                            packet[1] = 0.0f;
                            packet[2] = 4.0f;
                            spawn_parented(
                                PatchouliObjectRoyalFlare, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        for (float index = 0.0f;index < 4.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(45))+index*90.0+160.0);
                            packet[1] = 1.0f;
                            packet[2] = 4.0f;
                            spawn_parented(
                                PatchouliObjectRoyalFlare, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                    }
                    break;
                }
            case 1:
                if (word_36c == 0) {
                    scale_x_11c = static_cast<float>((1.0-field_378)*25.0+1.0);
                    scale_y_120 = scale_x_11c;
                    field_378 *= static_cast<double>(0.95f);
                    int lower = static_cast<int>(scale_x_11c*-70.0);
                    publish_bounds(lower, static_cast<int>(scale_x_11c*70.0), static_cast<int>(scale_x_11c*70.0), lower, 0, 0, 0);
                    advance_six(0);
                    if (time_counter_144%2 == 0) {
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(40))+20.0);
                        packet[2] = 2.0f;
                        spawn_unparented(
                            PatchouliObjectRoyalFlare, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                    if (time_counter_144%2 == 0) {
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(15))+10.0);
                        packet[2] = 7.0f;
                        spawn_unparented(
                            PatchouliObjectRoyalFlare, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                    if (time_counter_144%15 == 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(
                            PatchouliObjectRoyalFlare, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                    if (field_190 != 0 && ++word_36e >= 3) {
                        word_36e = 0;
                        field_190 = 0;
                    }
                    if (color_a_113 >= 196) {
                        color_a_113 -= 8;
                        color_g_111 -= 8;
                        color_b_110 -= 8;
                    } else {
                        color_a_113 = 196;
                        color_g_111 = 196;
                        color_b_110 = 196;
                    }
                    if (owner_398->action_id_13c == PatchouliSpellRoyalFlare &&
                        owner_398->sequence_index_13e == 1)
                        x_ec =
                            static_cast<float>(static_cast<double>(20 * owner_398->facing_104) +
                                               owner_398->x_ec);
                    else word_36c = 1;
                }
                if (word_36c == 1) {
                    byte_194 = 0;
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_b_110 -= 10;
                        color_g_111 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                scale_x_11c += static_cast<double>(0.1f);
                scale_y_120 *= static_cast<double>(0.99f);
                if (time_counter_144 >= 15) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                MOVE();
                break;
            case 3:
                scale_x_11c += 1.0;
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
                rotation_12c = field_380+rotation_12c;
                if (word_36c == 0) {
                    scale_y_120 = static_cast<float>((1.0-field_37c)*field_378);
                    field_37c *= static_cast<double>(0.9f);
                    if (!related_39c) word_36c = 1;
                    else {
                        x_ec = related_39c->x_ec;
                        y_f0 = related_39c->y_f0;
                        if (related_39c->word_36c == 1) word_36c = 1;
                    }
                }
                if (word_36c == 1) {
                    field_380 *= static_cast<double>(0.98f);
                    scale_y_120 *= static_cast<double>(0.85f);
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 5:
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                if (time_counter_144 >= 15) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                MOVE();
                break;
            case 6:
                {
                    if (!related_39c) {
                        retire();
                        return;
                    }
                    x_ec = static_cast<float>(
                        lookup_orientation_cosine_quantized_abs(-params_35c[SpawnParamHeading]) *
                            params_35c[SpawnParamSpeed] * static_cast<double>(facing_104) +
                        related_39c->x_ec);
                    y_f0 = static_cast<float>(
                        lookup_orientation_sine_quantized_abs(-params_35c[SpawnParamHeading]) * params_35c[SpawnParamSpeed] +
                        related_39c->y_f0);
                    params_35c[SpawnParamSpeed] *= static_cast<double>(0.95f);
                    if (word_36c == 0) {
                        if (color_a_113 <= 235) {
                            color_a_113 += 20;
                            color_g_111 += 20;
                            color_b_110 += 20;
                        } else {
                            color_a_113 = 255;
                            color_g_111 = 255;
                            color_b_110 = 255;
                        }
                        if (time_counter_144 >= 30) word_36c = 1;
                    }
                    if (word_36c == 1) {
                        if (color_a_113 >= 5) {
                            color_a_113 -= 5;
                            color_g_111 -= 5;
                            color_b_110 -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 7:
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                params_35c[SpawnParamSpeed] *= static_cast<double>(0.9f);
                if (time_counter_144 >= 15) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                MOVE();
                break;
            }
            STEP();
            return;
        }
    case PatchouliObjectSilentSelene:
        {
            switch (sequence_index_13e) {
            case 0:
                rotation_12c -= 1.0;
                if (word_36c == 0) {
                    if (owner_398->action_id_13c != PatchouliSpellSilentSelene || owner_398->sequence_index_13e >= 3) {
                        word_36c = 2;
                        return;
                    }
                    scale_x_11c = static_cast<float>((1.0-field_378)*2.0);
                    scale_y_120 = scale_x_11c;
                    field_378 *= static_cast<double>(0.97f);
                    if (field_378 <= 0.01f) field_378 = 0.0f;
                    position_relative(0, 0);
                    short phase = owner_398->sequence_index_13e;
                    if (phase == 1 || phase == 2) {
                        if (time_counter_144%10 == 0) {
                            float packet[3];
                            packet[2] = 4.0f;
                            if (word_36e%2 == 0) {
                                packet[0] = 0.0f;
                                packet[1] = 150.0f;
                                spawn_parented(854, x_ec, y_f0, 1, 1, packet, 3);
                            } else {
                                packet[0] = 0.0f;
                                packet[1] = 250.0f;
                                spawn_parented(854, x_ec, y_f0, 1, -1, packet, 3);
                            }
                            owner_398->dispatch_character_wave_handle(56);
                            ++word_36e;
                        }
                        if (time_counter_144%20 == 0) {
                            float packet[3] = {
                                RANDOM_FLOAT(360), 0.0f, 3.0f
                            }
                            ;
                            if (word_370 % 2 == 0)
                                spawn_parented(
                                    PatchouliObjectSilentSelene, x_ec, y_f0, static_cast<unsigned char>(facing_104),
                                    1, packet, 3);
                            else
                                spawn_parented(
                                    PatchouliObjectSilentSelene, x_ec, y_f0,
                                    static_cast<unsigned char>(-static_cast<unsigned char>(facing_104)),
                                    1, packet, 3);
                            ++word_370;
                        }
                    }
                }
                if (word_36c == 2) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_r_112 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 1:
                {
                    if (!related_39c) {
                        retire();
                        return;
                    }
                    rotation_12c = related_39c->rotation_12c;
                    if (related_39c->word_36c == 0) {
                        scale_x_11c = related_39c->scale_x_11c;
                        scale_y_120 = scale_x_11c;
                        position_relative(0, 0);
                        color_a_113 = static_cast<unsigned char>(
                            static_cast<int>(127.0 - lookup_orientation_cosine_quantized_abs(
                                                         static_cast<float>(4 * time_counter_144)) *
                                                         127.0));
                    }
                    if (related_39c->word_36c == 2) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                            color_g_111 -= 10;
                            color_r_112 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 2:
                {
                    if (!related_39c) {
                        retire();
                        return;
                    }
                    rotation_12c = -related_39c->rotation_12c;
                    if (related_39c->word_36c == 0) {
                        scale_x_11c = related_39c->scale_x_11c;
                        scale_y_120 = scale_x_11c;
                        position_relative(0, 0);
                    }
                    if (related_39c->word_36c == 2) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                            color_g_111 -= 10;
                            color_r_112 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 3:
                if (related_39c) {
                    scale_x_11c = related_39c->scale_x_11c;
                    scale_y_120 = scale_x_11c;
                    rotation_12c = field_378+rotation_12c;
                    if (word_36c == 0) {
                        if (color_a_113 <= 235) {
                            color_a_113 += 20;
                            color_g_111 += 20;
                            color_r_112 += 20;
                        } else {
                            color_a_113 = 255;
                            color_g_111 = 255;
                            color_r_112 = 255;
                            time_counter_144 = 0;
                            word_36c = 1;
                            return;
                        }
                    }
                    if (word_36c == 1 && time_counter_144 >= 40) word_36c = 2;
                    if (word_36c == 2) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                            color_g_111 -= 10;
                            color_r_112 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                } else {
                    rotation_12c = field_378+rotation_12c;
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_r_112 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 4:
                if (related_39c) {
                    scale_y_120 += 2.0;
                    if (scale_y_120 >= 40.0f) scale_y_120 = 40.0f;
                    scale_x_11c += static_cast<double>(0.05f);
                    if (scale_x_11c >= 0.75f) scale_x_11c = 0.75f;
                    publish_bounds(static_cast<int>(scale_x_11c * -30.0),
                                              static_cast<int>(scale_y_120 * -32.0),
                                              static_cast<int>(scale_x_11c * 30.0), 0, 0, 0, 0);
                    params_35c[SpawnParamHeading] += 3.0;
                    x_ec = static_cast<float>(
                        lookup_orientation_cosine_quantized_abs(-params_35c[SpawnParamHeading]) *
                            params_35c[SpawnParamSpeed] * static_cast<double>(facing_104) +
                        related_39c->x_ec);
                    double orbitY = lookup_orientation_sine_quantized_abs(-params_35c[SpawnParamHeading]);
                    y_f0 = static_cast<float>(orbitY*params_35c[SpawnParamSpeed]*static_cast<double>(0.2f)+related_39c->y_f0);
                    byte_358 = (static_cast<int>(params_35c[SpawnParamHeading])%360 <= 180) ? 1 : -1;
                    advance_six(0);
                    advance_phase(0);
                    if (field_190 != 0 && ++word_36c >= 6) {
                        word_36c = 0;
                        byte_194 = 1;
                        field_190 = 0;
                    }
                    if (time_counter_144 >= 60) {
                        byte_194 = 0;
                        scale_x_11c *= static_cast<double>(0.9f);
                        if (color_a_113 >= 6) {
                            color_a_113 -= 6;
                            color_g_111 -= 6;
                            color_r_112 -= 6;
                        } else {
                            retire();
                            return;
                        }
                    }
                } else {
                    byte_194 = 0;
                    scale_x_11c *= static_cast<double>(0.8f);
                    if (scale_x_11c < 0.01f) {
                        retire();
                        return;
                    }
                }
                break;
            case 5:
                if (related_39c) {
                    x_ec = related_39c->x_ec;
                    y_f0 = related_39c->y_f0;
                    scale_x_11c = related_39c->scale_x_11c;
                    scale_y_120 = scale_x_11c;
                    byte_358 = related_39c->byte_358;
                } else {
                    byte_194 = 0;
                    scale_x_11c *= static_cast<double>(0.8f);
                    scale_y_120 = scale_x_11c;
                    if (scale_x_11c < 0.01f) {
                        retire();
                        return;
                    }
                }
                break;
            case 6:
                if (related_39c) {
                    if (time_counter_144%2 == 0 && y_f0 <= 960.0f) {
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(360);
                        float speed = static_cast<float>(RANDOM_FLOAT(60)*static_cast<double>(0.1f));
                        packet[1] = static_cast<float>(speed+2.0);
                        packet[2] = 7.0f;
                        spawn_unparented(
                            PatchouliObjectSilentSelene, x_ec, y_f0, static_cast<unsigned char>(facing_104),
                            byte_358, packet, 3);
                    }
                    x_ec = related_39c->x_ec;
                    y_f0 = static_cast<float>(related_39c->scale_y_120*32.0+related_39c->y_f0);
                    scale_x_11c = related_39c->scale_x_11c;
                    scale_y_120 = scale_x_11c;
                    byte_358 = related_39c->byte_358;
                } else {
                    byte_194 = 0;
                    scale_x_11c *= static_cast<double>(0.8f);
                    scale_y_120 = scale_x_11c;
                    if (scale_x_11c < 0.01f) {
                        retire();
                        return;
                    }
                }
                break;
            case 7:
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                params_35c[SpawnParamSpeed] *= static_cast<double>(0.9f);
                MOVE();
                if (time_counter_144 >= 20) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_r_112 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 8:
                {
                    position_relative(0, 0);
                    scale_x_11c = params_35c[SpawnParamSpeed]+scale_x_11c;
                    scale_y_120 = scale_x_11c;
                    params_35c[SpawnParamSpeed] *= static_cast<double>(0.96f);
                    if (params_35c[SpawnParamSpeed] <= 0.05f) params_35c[SpawnParamSpeed] = 0.05f;
                    rotation_12c += 2.0;
                    if (time_counter_144%8 == 0) {
                        float packet[4] = {
                            rotation_12c, static_cast<float>(color_a_113), 9.0f, scale_x_11c
                        }
                        ;
                        spawn_unparented(
                            PatchouliObjectSilentSelene, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            packet, 4);
                    }
                    if (time_counter_144 >= 20) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                            color_g_111 -= 10;
                            color_r_112 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 9:
                rotation_12c -= 2.0;
                if (color_a_113 >= 7) {
                    color_a_113 -= 7;
                    color_g_111 -= 7;
                    color_r_112 -= 7;
                } else {
                    retire();
                    return;
                }
                y_f0 += 12.0;
                break;
            }
            STEP();
            return;
        }
    case ELEMENT_ORB:
        {
            if (advance_frame()) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                {
                    params_35c[SpawnParamHeading] += 2.0;
                    if (word_36c == ORB_APPEARING) {
                        if (owner_398->element_orb_ticks_890 <= 0) {
                            word_36c = ORB_EXPIRING;
                            return;
                        }
                        if (color_a_113 < 245) color_a_113 += 10;
                        else {
                            color_a_113 = 255;
                            word_36c = ORB_ARMED;
                        }
                        if (lookup_orientation_sine_quantized_abs(-params_35c[SpawnParamHeading]) >= 0.0) byte_358 = -1;
                        else byte_358 = 1;
                        params_35c[SpawnParamSpeed] = static_cast<float>(150.0-field_380*150.0);
                        field_380 *= static_cast<double>(0.98f);
                        double orbitX = lookup_orientation_cosine_quantized_abs(-params_35c[SpawnParamHeading]);
                        x_ec = static_cast<float>(orbitX*params_35c[SpawnParamSpeed]*static_cast<double>(facing_104)+owner_398->x_ec);
                        y_f0 = static_cast<float>(
                            lookup_orientation_sine_quantized_abs(-params_35c[SpawnParamHeading]) *
                                params_35c[SpawnParamSpeed] * static_cast<double>(0.2f) +
                            (owner_398->y_f0 + 100.0));
                    }
                    if (word_36c == ORB_ARMED) {
                        if (owner_398->element_orb_ticks_890 <= 0) {
                            word_36c = ORB_EXPIRING;
                            return;
                        }
                        if (lookup_orientation_sine_quantized_abs(-params_35c[SpawnParamHeading]) >= 0.0) byte_358 = -1;
                        else byte_358 = 1;
                        params_35c[SpawnParamSpeed] = static_cast<float>(150.0-field_380*150.0);
                        field_380 *= static_cast<double>(0.95f);
                        double orbitX = lookup_orientation_cosine_quantized_abs(-params_35c[SpawnParamHeading]);
                        x_ec = static_cast<float>(orbitX*params_35c[SpawnParamSpeed]*static_cast<double>(facing_104)+owner_398->x_ec);
                        y_f0 = static_cast<float>(
                            lookup_orientation_sine_quantized_abs(-params_35c[SpawnParamHeading]) *
                                params_35c[SpawnParamSpeed] * static_cast<double>(0.2f) +
                            (owner_398->y_f0 + 100.0));
                        if ((sequence_index_13e == 0 &&
                             owner_398->action_id_13c >= FighterSkillActionFirst &&
                             owner_398->action_id_13c <= FighterSkillSlot2First - 1) ||
                            (sequence_index_13e == 1 &&
                             owner_398->action_id_13c >= PatchouliSkillWinterElement &&
                             owner_398->action_id_13c <= FighterSkillSlot3First - 1) ||
                            (sequence_index_13e == 2 &&
                             owner_398->action_id_13c >= PatchouliSkillSpringWind &&
                             owner_398->action_id_13c <= FighterSkillSlot4First - 1) ||
                            (sequence_index_13e == 3 &&
                             owner_398->action_id_13c >= PatchouliSkillAutumnEdge &&
                             owner_398->action_id_13c <= FighterSkillSlot5First - 1) ||
                            (sequence_index_13e == 4 &&
                             owner_398->action_id_13c >= PatchouliSkillDoyouSpear &&
                             owner_398->action_id_13c <= FighterSkillActionLast)) {
                            float packet[3];
                            for (int count = 0;count < 8;++count) {
                                packet[0] = RANDOM_FLOAT(360);
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(15))+10.0);
                                packet[2] = static_cast<float>(sequence_index_13e+5.0);
                                spawn_unparented(
                                    ELEMENT_ORB, x_ec, y_f0,
                                    static_cast<unsigned char>(facing_104), 1,
                                    packet, 3);
                            }
                            packet[0] = 0.0f;
                            packet[1] = 0.25f;
                            packet[2] = static_cast<float>(sequence_index_13e+10.0);
                            for (float index = 0.0f;index < 8.0f;index += 1.0) {
                                packet[0] = static_cast<float>(index*45.0);
                                packet[1] = 35.0f;
                                packet[2] = static_cast<float>(sequence_index_13e+15.0);
                                spawn_unparented(
                                    ELEMENT_ORB, x_ec, y_f0,
                                    static_cast<unsigned char>(facing_104), 1,
                                    packet, 3);
                            }
                            spawn_unparented(
                                ELEMENT_ORB, x_ec, y_f0,
                                static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                            owner_398->dispatch_character_wave_handle(60);
                            color_a_113 = 0;
                            word_36e = 0;
                            word_36c = ORB_RECHARGING;
                        }
                    }
                    if (word_36c == ORB_RECHARGING) {
                        if (owner_398->element_orb_ticks_890 <= 0) {
                            word_36c = ORB_EXPIRING;
                            return;
                        }
                        if (++word_36e >= 210) {
                            word_36e = 0;
                            float packet[3];
                            for (int count = 0;count < 8;++count) {
                                packet[0] = RANDOM_FLOAT(360);
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(15))+10.0);
                                packet[2] = static_cast<float>(sequence_index_13e+5.0);
                                spawn_unparented(
                                    ELEMENT_ORB, x_ec, y_f0,
                                    static_cast<unsigned char>(facing_104), 1,
                                    packet, 3);
                            }
                            packet[0] = 0.0f;
                            packet[1] = 0.25f;
                            packet[2] = static_cast<float>(sequence_index_13e+10.0);
                            spawn_unparented(
                                ELEMENT_ORB, x_ec, y_f0,
                                static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                            color_a_113 = 255;
                            word_36c = ORB_ARMED;
                        }
                        if (lookup_orientation_sine_quantized_abs(-params_35c[SpawnParamHeading]) >= 0.0) byte_358 = -1;
                        else byte_358 = 1;
                        params_35c[SpawnParamSpeed] = static_cast<float>(100.0-field_380*100.0);
                        field_380 *= static_cast<double>(0.95f);
                        double orbitX = lookup_orientation_cosine_quantized_abs(-params_35c[SpawnParamHeading]);
                        x_ec = static_cast<float>(orbitX*params_35c[SpawnParamSpeed]*static_cast<double>(facing_104)+owner_398->x_ec);
                        y_f0 = static_cast<float>(
                            lookup_orientation_sine_quantized_abs(-params_35c[SpawnParamHeading]) *
                                params_35c[SpawnParamSpeed] * static_cast<double>(0.2f) +
                            (owner_398->y_f0 + 100.0));
                    }
                    if (word_36c == ORB_EXPIRING) {
                        float packet[3];
                        for (int count = 0;count < 8;++count) {
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(15))+10.0);
                            packet[2] = static_cast<float>(sequence_index_13e+5.0);
                            spawn_unparented(
                                ELEMENT_ORB, x_ec, y_f0,
                                static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        packet[0] = 0.0f;
                        packet[1] = 0.5f;
                        packet[2] = static_cast<float>(sequence_index_13e+10.0);
                        spawn_unparented(
                            ELEMENT_ORB, x_ec, y_f0,
                            static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                        retire();
                        return;
                    }
                    break;
                }
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                params_35c[SpawnParamSpeed] *= static_cast<double>(0.95f);
                if (time_counter_144 >= 5) {
                    scale_x_11c *= static_cast<double>(0.99f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 7) {
                        color_a_113 -= 7;
                    } else {
                        retire();
                        return;
                    }
                }
                MOVE();
                break;
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
                {
                    scale_x_11c = params_35c[SpawnParamSpeed]+scale_x_11c;
                    scale_y_120 = scale_x_11c;
                    params_35c[SpawnParamSpeed] *= static_cast<double>(0.95f);
                    if (params_35c[SpawnParamSpeed] < 0.05f) params_35c[SpawnParamSpeed] = 0.05f;
                    if (color_a_113 >= 20) {
                        color_a_113 -= 20;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
                if (owner_398->health_184 <= 0) word_36c = ORB_RECHARGING;
                if (word_36c == ORB_APPEARING) {
                    if (owner_398->check_469ef0() && time_counter_144 <= 19) {
                        word_36c = ORB_RECHARGING;
                        byte_194 = 0;
                        return;
                    }
                    params_35c[SpawnParamSpeed] *= static_cast<double>(0.8f);
                    turn_heading(0.0f, 0.25f, 100.0f);
                    if (params_35c[SpawnParamSpeed] <= 0.1f) {
                        params_35c[SpawnParamSpeed] = 0.0f;
                        word_36c = ORB_ARMED;
                        turn_heading(0.0f, 360.0f, 100.0f);
                        if (sequence_index_13e == 15) replace_secondary(994, 10.0f, 15, 1, 2);
                        if (sequence_index_13e == 16) replace_secondary(991, 10.0f, 15, 1, 2);
                        if (sequence_index_13e == 17) replace_secondary(993, 10.0f, 15, 1, 2);
                        if (sequence_index_13e == 18) replace_secondary(992, 10.0f, 15, 1, 2);
                        if (sequence_index_13e == 19) replace_secondary(995, 10.0f, 15, 1, 2);
                        byte_194 = 1;
                    }
                }
                if (word_36c == ORB_ARMED) {
                    params_35c[SpawnParamSpeed] += 0.75;
                    if (params_35c[SpawnParamSpeed] >= 30.0f) params_35c[SpawnParamSpeed] = 30.0f;
                    turn_heading(0.0f, 0.5f, 100.0f);
                    if (byte_194 <= 0) word_36c = ORB_RECHARGING;
                    if (x_ec > 1480.0f || x_ec < -200.0 || y_f0 > 1000.0 || y_f0 < -300.0) {
                        retire();
                        return;
                    }
                }
                if (word_36c == ORB_RECHARGING) {
                    float packet[3];
                    for (int count = 0;count < 4;++count) {
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(15))+10.0);
                        packet[2] = static_cast<float>(sequence_index_13e+-10.0);
                        spawn_unparented(
                            ELEMENT_ORB, x_ec, y_f0,
                            static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                    packet[0] = 0.0f;
                    packet[1] = 0.25f;
                    packet[2] = static_cast<float>(sequence_index_13e-5.0);
                    spawn_unparented(ELEMENT_ORB, x_ec, y_f0,
                                                    static_cast<unsigned char>(facing_104), 1,
                                                    packet, 3);
                    retire();
                    return;
                } else {
                    motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                    MOVE();
                }
                break;
            case 20:
            case 21:
            case 22:
            case 23:
            case 24:
                scale_x_11c = field_378 + scale_x_11c;
                scale_y_120 = scale_x_11c;
                field_378 *= static_cast<double>(0.95f);
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                params_35c[SpawnParamSpeed] *= static_cast<double>(0.95f);
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                MOVE();
                break;
            }
            return;
        }
    case PatchouliObjectJellyfishPrincess:
        {
            switch (sequence_index_13e) {
            case 0:
                {
                    owner_398->melee_invulnerable_time_51c = 3;
                    owner_398->bullet_invulnerable_time_520 = 3;
                    owner_398->field_54c = 0.0f;
                    x_ec = owner_398->x_ec;
                    y_f0 = static_cast<float>(owner_398->y_f0+100.0);
                    if (owner_398->story_target_respawn_ticks_8a2 <= 0) {
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                            packet[2] = 2.0f;
                            spawn_unparented(
                                PatchouliObjectJellyfishPrincess,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing_104) +
                                    x_ec),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    y_f0),
                                static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        select_sequence(2);
                        return;
                    }
                    short action = owner_398->action_id_13c;
                    if (action < PatchouliSpellStElmoPillar || target_170->action_id_13c > FighterSpellActionLast ||
                        (action == PatchouliSpellJellyfishPrincess && owner_398->sequence_index_13e >= 1)) {
                        if (frame_index_140 == 0) {
                            scale_x_11c += static_cast<double>(0.1f);
                            if (scale_x_11c > 1.0f) scale_x_11c = 1.0f;
                            scale_y_120 = scale_x_11c;
                        }
                        if (frame_index_140 == 1) {
                            scale_x_11c =
                                static_cast<float>(lookup_orientation_sine_quantized_abs(
                                                       static_cast<float>(time_counter_144 * 12.0)) *
                                                       field_378 +
                                                   1.0);
                            scale_y_120 = static_cast<float>(
                                lookup_orientation_sine_quantized_abs(
                                    static_cast<float>(time_counter_144 * 12.0 + 90.0)) *
                                    field_378 +
                                1.0);
                            scale_x_11c =
                                static_cast<float>(lookup_orientation_sine_quantized_abs(
                                                       static_cast<float>(time_counter_144 * 3.0)) *
                                                       static_cast<double>(0.1f) +
                                                   scale_x_11c);
                            scale_y_120 = static_cast<float>(
                                lookup_orientation_sine_quantized_abs(
                                    static_cast<float>(time_counter_144 * 3.0 + 90.0)) *
                                    static_cast<double>(0.1f) +
                                scale_y_120);
                            if (field_378 > 0.0f) {
                                field_378 -= static_cast<double>(0.025f);
                                if (field_378 < 0.0f) field_378 = 0.0f;
                            }
                            if (word_36e != health_184) {
                                word_36e = health_184;
                                field_378 = 0.3f;
                            }
                            if (static_cast<double>(health_184) < -3000.0) {
                                owner_398->dispatch_character_wave_handle(13);
                                owner_398->story_target_respawn_ticks_8a2 = 0;
                                next_sequence_block();
                                float packet[3];
                                for (float index = 0.0f;index < 12.0f;index += 1.0) {
                                    packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                                    packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented(
                                        PatchouliObjectJellyfishPrincess,
                                        static_cast<float>(
                                            lookup_orientation_cosine_quantized_abs(-packet[0]) *
                                                60.0 * static_cast<double>(facing_104) +
                                            x_ec),
                                        static_cast<float>(
                                            lookup_orientation_sine_quantized_abs(-packet[0]) *
                                                60.0 +
                                            y_f0),
                                        static_cast<unsigned char>(facing_104), 1,
                                        packet, 3);
                                }
                                return;
                            }
                        }
                    } else {
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                            packet[2] = 2.0f;
                            spawn_unparented(
                                PatchouliObjectJellyfishPrincess,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing_104) +
                                    x_ec),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    y_f0),
                                static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        owner_398->story_target_respawn_ticks_8a2 = 0;
                        select_sequence(2);
                        return;
                    }
                    break;
                }
            case 1:
                scale_x_11c += static_cast<double>(0.2f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                } else {
                    owner_398->word_892 = 360;
                    retire();
                    return;
                }
                break;
            case 2:
            case 4:
                if (time_counter_144 >= 20) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                velocity_y_f8 -= 0.25;
                velocity_x_f4 *= static_cast<double>(0.98f);
                break;
            case 3:
                if (word_36c == 0) {
                    advance_six(0);
                    advance_phase(3);
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += 0.5;
                        if (scale_x_11c > 1.0f) {
                            scale_x_11c = 1.0f;
                            byte_194 = 1;
                        }
                        scale_y_120 = scale_x_11c;
                    }
                    if (owner_398->health_184 <= 0 || field_190 != 0) {
                        word_36c = 1;
                        float packet[3];
                        for (float index = 0.0f;index < 4.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(60))+index*90.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                            packet[2] = 4.0f;
                            spawn_unparented(
                                PatchouliObjectJellyfishPrincessChild,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing_104) +
                                    x_ec),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    y_f0),
                                static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                    }
                    if (x_ec < 0.0f || x_ec > 1280.0 || y_f0 < 0.0f || y_f0 > 900.0) {
                        word_36c = 1;
                        float packet[3];
                        for (float index = 0.0f;index < 4.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(60))+index*90.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                            packet[2] = 4.0f;
                            spawn_unparented(
                                PatchouliObjectJellyfishPrincessChild,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing_104) +
                                    x_ec),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    y_f0),
                                static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        switch (g_battle_difficulty) {
                        case DifficultyLunatic:
                            for (float index = 0.0f;index < 4.0f;index += 1.0) {
                                packet[0] = static_cast<float>(RANDOM_FLOAT(360));
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(10))+5.0);
                                packet[2] = 5.0f;
                                spawn_unparented(
                                    PatchouliObjectJellyfishPrincessChild,
                                    static_cast<float>(
                                        lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                            static_cast<double>(facing_104) +
                                        x_ec),
                                    static_cast<float>(
                                        lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                        y_f0),
                                    static_cast<unsigned char>(facing_104), 1,
                                    packet, 3);
                            }
                            break;
                        case DifficultyHard:
                            for (float index = 0.0f;index < 2.0f;index += 1.0) {
                                packet[0] = static_cast<float>(RANDOM_FLOAT(360));
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+4.0);
                                packet[2] = 5.0f;
                                spawn_unparented(
                                    PatchouliObjectJellyfishPrincessChild,
                                    static_cast<float>(
                                        lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                            static_cast<double>(facing_104) +
                                        x_ec),
                                    static_cast<float>(
                                        lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                        y_f0),
                                    static_cast<unsigned char>(facing_104), 1,
                                    packet, 3);
                            }
                            break;
                        }
                    }
                }
                if (word_36c == 1) {
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    scale_x_11c += static_cast<double>(0.2f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 20) {
                        color_a_113 -= 20;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 5:
                if (word_36c == 0 &&
                    (owner_398->health_184 <= 0 ||
                     field_190 != 0 || time_counter_144 >= 120)) {
                    word_36c = 1;
                    float packet[3];
                    for (float index = 0.0f;index < 3.0f;index += 1.0) {
                        packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(60))+index*90.0);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                        packet[2] = 4.0f;
                        spawn_unparented(
                            PatchouliObjectJellyfishPrincessChild,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) *
                                                   60.0 * static_cast<double>(facing_104) +
                                               x_ec),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0]) *
                                                   60.0 +
                                               y_f0),
                            static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                }
                if (word_36c == 1) {
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    scale_x_11c += static_cast<double>(0.2f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 20) {
                        color_a_113 -= 20;
                    } else {
                        retire();
                        return;
                    }
                }
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                {
                    params_35c[SpawnParamSpeed] *= static_cast<double>(0.9f);
                    if (params_35c[SpawnParamSpeed] < 2.0f) params_35c[SpawnParamSpeed] = 2.0f;
                }
                if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -200.0) {
                    retire();
                    return;
                }
                break;
            }
            MOVE();
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) retire();
            return;
        }
    case PatchouliObjectSatelliteHimawari:
        {
            switch (sequence_index_13e) {
            case 0:
            case 1:
                {
                x_ec =
                    static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_35c[SpawnParamHeading]) *
                                           params_35c[SpawnParamSpeed] * static_cast<double>(facing_104) +
                                       field_378);
                y_f0 =
                    static_cast<float>(lookup_orientation_sine_quantized_abs(-params_35c[SpawnParamHeading]) *
                                           (params_35c[SpawnParamSpeed] * static_cast<double>(0.15f)) +
                                       field_37c);
                double scale = 2.0 - lookup_orientation_cosine_quantized_abs(
                                         static_cast<float>(6 * time_counter_144));
                scale_x_11c = static_cast<float>(scale);
                scale_y_120 = scale_x_11c;
                params_35c[SpawnParamHeading] -= 3.0;
                params_35c[SpawnParamSpeed] =
                    static_cast<float>(field_380 + static_cast<double>(1.7f) + params_35c[SpawnParamSpeed]);
                field_37c += 2.0;
                field_380 *= static_cast<double>(0.95f);
                int phaseAge = time_counter_144 % 60;
                if (phaseAge == 30 || phaseAge == 33 || phaseAge == 36 || phaseAge == 39 ||
                    phaseAge == 42 || phaseAge == 45) {
                    float packet[3] = {
                        90.0f,
                        static_cast<float>(7.0 - (static_cast<double>(time_counter_144 % 60) - 30.0) *
                                                     static_cast<double>(0.2f)),
                        static_cast<float>((sequence_index_13e == 1) + 4.0)};
                    spawn_unparented(PatchouliObjectSatelliteHimawari, x_ec, y_f0,
                                                    static_cast<unsigned char>(facing_104), 1,
                                                    packet, 3);
                    packet[2] = static_cast<float>((sequence_index_13e == 1) + 12.0);
                    spawn_unparented(857, x_ec, y_f0, facing_104, 1, packet, 3);
                    owner_398->dispatch_character_wave_handle(0);
                }
                    phaseAge = time_counter_144%60;
                    if (phaseAge == 30 || phaseAge == 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 2.0f+static_cast<float>(sequence_index_13e == 1)
                        }
                        ;
                        spawn_parented(
                            PatchouliObjectSatelliteHimawari, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                    if (target_170->health_184 > 0 &&
                        owner_398->health_184 > 0 && time_counter_144 < 360)
                        break;
                    float packet[3] = {
                        0.0f, 0.0f, static_cast<float>((sequence_index_13e == 1)+8.0)
                    }
                    ;
                    spawn_unparented(PatchouliObjectSatelliteHimawari, x_ec, y_f0,
                                                    static_cast<unsigned char>(facing_104), 1,
                                                    packet, 3);
                    for (int count = 0;count < 12;++count) {
                        packet[0] = RANDOM_FLOAT(360);
                        float speed = static_cast<float>(RANDOM_FLOAT(50)*static_cast<double>(0.1f));
                        packet[1] = static_cast<float>(speed+5.0);
                        packet[2] = static_cast<float>((sequence_index_13e == 1)+10.0);
                        spawn_unparented(
                            PatchouliObjectSatelliteHimawari, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
            case 2:
            case 3:
                if (related_39c) {
                    x_ec = related_39c->x_ec;
                    y_f0 = related_39c->y_f0;
                }
                scale_x_11c = static_cast<float>(2.0-field_378);
                scale_y_120 = scale_x_11c;
                field_378 *= static_cast<double>(0.98f);
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
            case 5:
                {
                    motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                    rotation_12c = static_cast<float>(params_35c[SpawnParamHeading] - 90.0);
                    advance_six(3);
                    if (!(y_f0 <= 0.0f) && byte_194 > 0 && time_counter_144 < 600) {
                        MOVE();
                        break;
                    }
                    float packet[3] = {
                        0.0f, 0.0f, static_cast<float>((sequence_index_13e == 5)+6.0)
                    }
                    ;
                    spawn_unparented(PatchouliObjectSatelliteHimawari, x_ec, y_f0,
                                                    static_cast<unsigned char>(facing_104), 1,
                                                    packet, 3);
                    for (int count = 0;count < 4;++count) {
                        packet[0] = RANDOM_FLOAT(360);
                        float speed = static_cast<float>(RANDOM_FLOAT(40)*static_cast<double>(0.1f));
                        packet[1] = static_cast<float>(speed+3.0);
                        packet[2] = static_cast<float>((sequence_index_13e == 5)+10.0);
                        spawn_unparented(
                            PatchouliObjectSatelliteHimawari, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
            case 6:
            case 7:
                scale_x_11c *= static_cast<double>(0.7f);
                scale_y_120 = scale_x_11c;
                if (scale_x_11c <= 0.5f) {
                    if (color_a_113 >= 15) {
                        color_a_113 -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 8:
            case 9:
                scale_x_11c = static_cast<float>(2.5-field_378*1.5);
                scale_y_120 = scale_x_11c;
                field_378 *= static_cast<double>(0.94f);
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 10:
            case 11:
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                params_35c[SpawnParamSpeed] *= static_cast<double>(0.9f);
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                MOVE();
                break;
            case 12:
            case 13:
                scale_x_11c *= static_cast<double>(0.98f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 < 5) {
                    retire();
                    return;
                }
                color_a_113 -= 5;
                break;
            }
            STEP();
            return;
        }
    case PatchouliObjectPhotosynthesis:
        {
            if (sequence_index_13e == 0) {
                if (word_36c == 0) {
                    scale_x_11c = static_cast<float>(1.0-field_378*0.75);
                    field_378 *= static_cast<double>(0.92f);
                    if (color_a_113 <= 250) color_a_113 += 5;
                    else {
                        color_a_113 = 255;
                        scale_x_11c = 1.0f;
                        word_36c = 1;
                    }
                }
                if (word_36c == 1) {
                    field_37c += 1.0;
                    scale_x_11c = static_cast<float>(lookup_orientation_sine_quantized_abs(field_378)*static_cast<double>(0.1f)+1.0);
                    ++word_36e;
                    if (target_170->health_184 <= 0) {
                        word_36c = 2;
                        return;
                    }
                    PatchouliUpdateFighterView *owner = owner_398;
                    if (owner->health_184 <= 0 || word_36e >= 500 ||
                        (owner->action_id_13c >= 600 && owner->action_id_13c <= 699 &&
                         (owner->action_id_13c != 610 || owner->sequence_index_13e == 0))) {
                        word_36c = 2;
                        return;
                    }
                    if (absolute_scalar_float(owner->x_ec-x_ec) <= 100.0f) {
                        owner->word_49e += 10;
                        if (owner_398->health_184 > 0) {
                            owner_398->health_184 += 3;
                            if (owner_398->health_184 > owner_398->max_health_186)
                                owner_398->health_184 = owner_398->max_health_186;
                            owner_398->word_5e4 += 3;
                        }
                    }
                    if (x_ec > owner_398->x_ec) {
                        x_ec -= 2.0;
                        if (owner_398->x_ec > x_ec) x_ec = owner_398->x_ec;
                    }
                    if (x_ec < owner_398->x_ec) {
                        x_ec += 2.0;
                        if (owner_398->x_ec < x_ec) x_ec = owner_398->x_ec;
                    }
                }
                if (word_36c == 2) {
                    scale_x_11c *= static_cast<double>(0.97f);
                    if (color_a_113 >= 5) {
                        color_a_113 -= 5;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            STEP();
            return;
        }
    case 861:
        {
            switch (sequence_index_13e) {
            case 0:
                if (time_counter_144 % 4 == 0) {
                    float packet[3];
                    packet[0] = RANDOM_FLOAT(360);
                    packet[1] = static_cast<float>(RANDOM_FLOAT(30)*static_cast<double>(0.1f));
                    packet[2] = 4.0f;
                    spawn_unparented(861,
                        static_cast<float>(x_ec + 20.0 - RANDOM_FLOAT(40)),
                        static_cast<float>(y_f0 + 20.0 - RANDOM_FLOAT(40)),
                        facing_104, 1, packet, 3);
                }
                if (y_f0 > 860.0) {
                    owner_398->dispatch_character_wave_handle(63);
                    float packet[3] = { 180.0f, 0.0f, 3.0f };
                    spawn_unparented(861, x_ec, y_f0, facing_104, 1, packet, 3);
                    owner_398->publish_battle_layout_scalar(6.0f);
                    --lifetime_34c;
                    return;
                }
                break;
            case 1:
                if (time_counter_144 % 4 == 0) {
                    float packet[3];
                    packet[0] = RANDOM_FLOAT(360);
                    packet[1] = static_cast<float>(RANDOM_FLOAT(30)*static_cast<double>(0.1f));
                    packet[2] = 4.0f;
                    spawn_unparented(861,
                        static_cast<float>(x_ec + 20.0 - RANDOM_FLOAT(40)),
                        static_cast<float>(y_f0 + 20.0 - RANDOM_FLOAT(40)),
                        facing_104, 1, packet, 3);
                }
                if (y_f0 < stage_surface_height()) {
                    owner_398->dispatch_character_wave_handle(63);
                    float packet[3] = { 0.0f, 0.1f, 2.0f };
                    spawn_unparented(861, x_ec, stage_surface_height(), facing_104, 1, packet, 3);
                    owner_398->publish_battle_layout_scalar(6.0f);
                    --lifetime_34c;
                    return;
                }
                break;
            case 2:
            case 3:
                advance_six(0);
                scale_x_11c += params_35c[1];
                params_35c[1] *= static_cast<double>(0.85f);
                scale_y_120 = scale_x_11c;
                if (time_counter_144 == 6) {
                    if ((facing_104 == 1 && x_ec < 1280.0f) || (facing_104 == -1 && x_ec > 0.0f)) {
                        float packet[3] = { params_35c[0], 0.1f, static_cast<float>(sequence_index_13e) };
                        spawn_unparented(861, static_cast<float>(x_ec + facing_104*80), y_f0, facing_104, 1, packet, 3);
                    }
                }
                break;
            case 4:
            case 5:
                params_35c[1] *= static_cast<double>(0.98f);
                motion_004.set_components(params_35c[0], params_35c[1]);
                scale_x_11c += static_cast<double>(0.005f);
                scale_y_120 = scale_x_11c;
                field_378 *= static_cast<double>(0.98f);
                rotation_12c = field_378+rotation_12c;
                if (color_a_113 < 7) {
                    retire();
                    return;
                }
                color_a_113 -= 7;
                break;
            }
            MOVE();
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 4) retire();
            return;
        }
    case 862:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                if (y_f0 >= aux_154->field_ec-150.0) params_35c[1] *= 0.5;
                if (y_f0 >= aux_154->field_ec) params_35c[1] = 0.0f;
                if (params_35c[1] <= 10.0f) byte_194 = 0;
                else {
                    float packet[3] = { RANDOM_FLOAT(360), 1.0f, 2.0f };
                    double centerX = x_ec+100.0;
                    spawn_unparented(831,
                        static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))),
                        static_cast<float>(static_cast<double>(RANDOM_FLOAT(200)) + (static_cast<double>(y_f0) + 150.0)),
                        facing_104, 1, packet, 3);
                }
                advance_six(0);
                advance_phase(0);
                if (time_counter_144 == 25 && params_35c[3] < 3.0f) {
                    owner_398->publish_battle_layout_scalar(5.0f);
                    owner_398->dispatch_character_wave_handle(17);
                    float packet[4] = { -90.0f, 100.0f, 0.0f, static_cast<float>(params_35c[3] + 1.0) };
                    spawn_unparented(862, static_cast<float>(x_ec + facing_104*150),
                        static_cast<float>(stage_surface_height() - 512.0), facing_104, -1, packet, 4);
                }
                if (time_counter_144 < 180 && health_184 >= 0) {
                    motion_004.set_components(params_35c[0], params_35c[1]);
                } else {
                    if (time_counter_144 % 5 == 0) {
                        float packet[3];
                        packet[1] = 3.0f;
                        packet[2] = 1.0f;
                        packet[0] = RANDOM_FLOAT(360);
                        double centerX = x_ec+75.0;
                        spawn_unparented(831,
                            static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(150))),
                            stage_surface_height(), facing_104, 1, packet, 3);
                    }
                    velocity_y_f8 -= static_cast<double>(0.025f);
                    if (y_f0 <= -512.0f) {
                        --lifetime_34c;
                        return;
                    }
                }
                MOVE();
                break;
            case 1:
                motion_004.set_components(params_35c[0], params_35c[1]);
                params_35c[1] -= 0.5;
                if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
                x_ec = facing_104*velocity_x_f4 + x_ec;
                y_f0 = static_cast<float>(velocity_y_f8*0.25 + y_f0);
                rotation_12c = field_378+rotation_12c;
                scale_x_11c += static_cast<double>(0.02f);
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 0) {
                    if (color_a_113 > 5) {
                        color_a_113 -= 5;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                motion_004.set_components(params_35c[0], params_35c[1]);
                params_35c[1] *= static_cast<double>(0.995f);
                MOVE();
                rotation_12c = field_378+rotation_12c;
                scale_x_11c += static_cast<double>(0.001f);
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 0) {
                    if (color_a_113 > 5) {
                        color_a_113 -= 5;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 3:
                if (y_f0 >= aux_154->field_ec-150.0) params_35c[1] *= 0.5;
                if (y_f0 >= aux_154->field_ec) params_35c[1] = 0.0f;
                if (params_35c[1] <= 10.0f) byte_194 = 0;
                else {
                    float packet[3] = { RANDOM_FLOAT(360), 1.0f, 2.0f };
                    double centerX = x_ec+100.0;
                    spawn_unparented(831,
                        static_cast<float>(centerX - static_cast<double>(RANDOM_FLOAT(200))),
                        static_cast<float>(static_cast<double>(RANDOM_FLOAT(200)) + (static_cast<double>(y_f0) + 150.0)),
                        facing_104, 1, packet, 3);
                }
                advance_six(0);
                advance_phase(0);
                if (time_counter_144 >= 50) {
                    rotation_12c -= field_378;
                    field_378 += static_cast<double>(0.01f);
                    velocity_y_f8 -= static_cast<double>(0.05f);
                    if (color_a_113 >= 5) {
                        color_a_113 -= 5;
                    } else {
                        retire();
                        return;
                    }
                } else motion_004.set_components(params_35c[0], params_35c[1]);
                MOVE();
                break;
            }
            if (advance_frame()) --lifetime_34c;
            return;
        }
    case 863:
        {
            switch (sequence_index_13e) {
            case 0:
                if (word_36c == 0) {
                    scale_x_11c += field_378;
                    scale_y_120 = scale_x_11c;
                    field_378 *= static_cast<double>(0.98f);
                    if (time_counter_144 >= 30) {
                        word_36c = 1;
                        byte_194 = 0;
                    }
                    if (time_counter_144 == 6 && params_35c[1] <= 72.0f && owner_398->health_184 > 0 && target_170->health_184 > 0) {
                        owner_398->dispatch_character_wave_handle(65);
                        float packet[4];
                        packet[0] = static_cast<float>(params_35c[0] - 10.0);
                        packet[1] = static_cast<float>(params_35c[1] + 1.0);
                        packet[2] = 0.0f;
                        packet[3] = params_35c[3];
                        double offsetY = lookup_orientation_sine_quantized_abs(-params_35c[3])*5.0;
                        double offsetX = lookup_orientation_cosine_quantized_abs(-params_35c[3])*5.0;
                        spawn_unparented(863,
                            static_cast<float>((lookup_orientation_cosine_quantized_abs(-packet[0])*60.0 + offsetX)*facing_104 + x_ec),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0 + y_f0 + offsetY),
                            facing_104, 1, packet, 4);
                    }
                }
                if (word_36c == 1) {
                    scale_x_11c *= static_cast<double>(0.995f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 < 3) {
                        retire();
                        return;
                    }
                    color_a_113 -= 3;
                }
                break;
            case 1:
                if (byte_194 <= 0) {
                    for (int count = 0; count < 8; ++count) {
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = static_cast<float>(RANDOM_FLOAT(15) + 5.0);
                        packet[2] = 2.0f;
                        spawn_unparented(863, x_ec, y_f0, facing_104, 1, packet, 3);
                    }
                    --lifetime_34c;
                    return;
                }
                if (time_counter_144 >= 120) {
                    if (x_ec > 1380.0f || y_f0 < -100.0 || y_f0 > 1000.0) {
                        retire();
                        return;
                    }
                    if (y_f0 < -200.0) {
                        --lifetime_34c;
                        return;
                    }
                }
                break;
            case 2:
                params_35c[1] -= 0.25;
                if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
                motion_004.set_components(params_35c[0], params_35c[1]);
                if (time_counter_144 >= 10) {
                    scale_x_11c *= static_cast<double>(0.99f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 < 6) {
                        retire();
                        return;
                    }
                    color_a_113 -= 6;
                }
                break;
            case 3:
                if (owner_398->action_id_13c != 613) {
                    retire();
                    return;
                }
                x_ec = facing_104*owner_398->frame_data_158->offset_x_98 + owner_398->x_ec;
                y_f0 = owner_398->y_f0 - owner_398->frame_data_158->offset_y_9c;
                if (owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 <= 3) {
                    retire();
                    return;
                }
                if (owner_398->sequence_index_13e == 2 && owner_398->frame_index_140 >= 3) {
                    --lifetime_34c;
                    return;
                }
                break;
            case 4:
                if (related_39c != 0) {
                    scale_x_11c += static_cast<double>(0.005f);
                    scale_y_120 = scale_x_11c;
                    params_35c[1] += field_378;
                    field_378 -= static_cast<double>(0.85f);
                    if (field_378 <= 1.0f) field_378 = 1.0f;
                    if (time_counter_144 % 4 == 0) {
                        float packet[3];
                        packet[0] = RANDOM_FLOAT(360);
                        packet[1] = static_cast<float>(RANDOM_FLOAT(25)*static_cast<double>(0.1f) + 2.0);
                        packet[2] = 2.0f;
                        spawn_unparented(863, x_ec, y_f0, facing_104, 1, packet, 3);
                    }
                    if (time_counter_144 % 4 == 0) {
                        owner_398->dispatch_character_wave_handle(65);
                        float packet[3];
                        packet[0] = static_cast<float>(params_35c[0] + 90.0);
                        packet[1] = 10.0f;
                        packet[2] = 1.0f;
                        spawn_unparented(863, x_ec, y_f0, facing_104, 1, packet, 3);
                    }
                    params_35c[0] += field_37c;
                    field_37c += 0.5;
                    if (field_37c >= 7.0) field_37c = 7.0f;
                    x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0])*params_35c[1]*facing_104 + related_39c->x_ec;
                    y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0])*params_35c[1] + related_39c->y_f0;
                    break;
                }
                if (word_36c == 0) {
                    word_36c = 1;
                    params_35c[0] += 90.0;
                    params_35c[1] = 20.0f;
                } else {
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    params_35c[0] -= 2.0;
                    MOVE();
                    set_secondary_alpha(static_cast<unsigned char>(word_370));
                    word_370 -= 12;
                    if (word_370 <= 0) word_370 = 0;
                }
                if (word_370 == 0) {
                    if (x_ec > 1480.0f || x_ec < -200.0 || y_f0 > 1160.0f) {
                        retire();
                        return;
                    }
                    if (y_f0 <= -400.0) {
                        --lifetime_34c;
                        return;
                    }
                }
                break;
            case 5:
                if (time_counter_144 >= 300 || owner_398->health_184 <= 0) {
                    retire();
                    return;
                }
                if (owner_398->action_id_13c >= 600 && owner_398->action_id_13c <= 689) {
                    if (owner_398->action_id_13c != 613) {
                        retire();
                        return;
                    }
                    if (owner_398->sequence_index_13e == 0) {
                        --lifetime_34c;
                        return;
                    }
                }
                break;
            }
            MOVE();
            STEP();
            return;
        }
    case PatchouliObjectStElmoPillarB:
        {
            if (owner_398->action_id_13c != PatchouliSpellStElmoPillar) {
                retire();
                return;
            }
            position_relative(66, 67);
            if (owner_398->frame_index_140 >= 13) {
                retire();
                return;
            }
            STEP();
            return;
        }
    case PatchouliStoryObjectAkibaSummer:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                if (x_ec > 1580.0f || x_ec < -300.0 || y_f0 > 1000.0) {
                    retire();
                    return;
                }
                if (word_36c == 0) {
                    int lower = static_cast<int>(scale_x_11c*-20.0);
                    publish_bounds(lower, static_cast<int>(scale_x_11c*20.0), static_cast<int>(scale_x_11c*20.0), lower, 0, 0, 0);
                    if (owner_398->health_184 <= 0) {
                        word_36c = 2;
                        return;
                    }
                    field_37c += static_cast<double>(0.2f);
                    if (field_37c > 2.0f) field_37c = 2.0f;
                    motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                    velocity_y_f8 += field_37c;
                    params_35c[SpawnParamSpeed] *= static_cast<double>(0.98f);
                    if (params_35c[SpawnParamSpeed] < 1.0f) params_35c[SpawnParamSpeed] = 1.0f;
                    rotation_12c = field_378+rotation_12c;
                    field_378 *= static_cast<double>(0.95f);
                    advance_six(0);
                    advance_phase(3);
                    if (time_counter_144 >= word_372 || byte_194 <= 0) {
                        word_36c = 2;
                        return;
                    }
                    scale_x_11c += static_cast<double>(0.05f);
                    scale_y_120 = scale_x_11c;
                    double currentY = y_f0;
                    if (stage_surface_height() >= currentY) {
                        for (int count = 0;count < 3;++count) {
                            float packet[3];
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(RANDOM_FLOAT(30)*static_cast<double>(0.1f)+params_35c[SpawnParamSpeed]);
                            packet[2] = 1.0f;
                            spawn_unparented(
                                PatchouliStoryObjectAkibaSummer, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                }
                if (word_36c == 2) {
                    velocity_x_f4 *= static_cast<double>(0.9f);
                    velocity_y_f8 = static_cast<float>(static_cast<double>(0.9f)*velocity_y_f8);
                    rotation_12c = field_378+rotation_12c;
                    field_378 *= static_cast<double>(0.95f);
                    byte_194 = 0;
                    if (color_g_111 >= 10) {
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                }
                MOVE();
                break;
            case 1:
                {
                    field_37c += static_cast<double>(0.2f);
                    if (field_37c > 2.0f) field_37c = 2.0f;
                    motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                    velocity_y_f8 += field_37c;
                    params_35c[SpawnParamSpeed] *= static_cast<double>(0.92f);
                    if (params_35c[SpawnParamSpeed] < 1.0f) params_35c[SpawnParamSpeed] = 1.0f;
                    rotation_12c = field_378+rotation_12c;
                    field_378 *= static_cast<double>(0.95f);
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 = static_cast<float>(velocity_y_f8*static_cast<double>(0.2f)+y_f0);
                    break;
                }
            case 2:
                if (x_ec > 1580.0f || x_ec < -300.0 || y_f0 > 1000.0) {
                    retire();
                    return;
                }
                if (word_36c == 0) {
                    int lower = static_cast<int>(scale_x_11c*-20.0);
                    publish_bounds(lower, static_cast<int>(scale_x_11c*20.0), static_cast<int>(scale_x_11c*20.0), lower, 0, 0, 0);
                    if (owner_398->health_184 <= 0) {
                        word_36c = 2;
                        return;
                    }
                    field_37c += static_cast<double>(0.2f);
                    if (field_37c > 2.0f) field_37c = 2.0f;
                    motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                    velocity_y_f8 += field_37c;
                    params_35c[SpawnParamSpeed] *= static_cast<double>(0.98f);
                    if (params_35c[SpawnParamSpeed] < 1.0f) params_35c[SpawnParamSpeed] = 1.0f;
                    rotation_12c = field_378+rotation_12c;
                    field_378 *= static_cast<double>(0.95f);
                    advance_six(0);
                    advance_phase(3);
                    if (time_counter_144 >= 75 || byte_194 <= 0) {
                        word_36c = 2;
                        return;
                    }
                    scale_x_11c += static_cast<double>(0.05f);
                    scale_y_120 = scale_x_11c;
                    double currentY = y_f0;
                    if (stage_surface_height() >= currentY) {
                        for (int count = 0;count < 3;++count) {
                            float packet[3];
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(RANDOM_FLOAT(30)*static_cast<double>(0.1f)+params_35c[SpawnParamSpeed]);
                            packet[2] = 3.0f;
                            spawn_unparented(
                                PatchouliStoryObjectAkibaSummer, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                }
                if (word_36c == 2) {
                    velocity_x_f4 *= static_cast<double>(0.9f);
                    velocity_y_f8 = static_cast<float>(static_cast<double>(0.9f)*velocity_y_f8);
                    rotation_12c = field_378+rotation_12c;
                    field_378 *= static_cast<double>(0.95f);
                    byte_194 = 0;
                    if (color_g_111 >= 10) {
                        color_g_111 -= 10;
                        color_r_112 -= 10;
                    } else {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                }
                MOVE();
                break;
            case 3:
                {
                    field_37c += static_cast<double>(0.2f);
                    if (field_37c > 2.0f) field_37c = 2.0f;
                    motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                    velocity_y_f8 += field_37c;
                    params_35c[SpawnParamSpeed] *= static_cast<double>(0.92f);
                    if (params_35c[SpawnParamSpeed] < 1.0f) params_35c[SpawnParamSpeed] = 1.0f;
                    rotation_12c = field_378+rotation_12c;
                    field_378 *= static_cast<double>(0.95f);
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 = static_cast<float>(velocity_y_f8*static_cast<double>(0.2f)+y_f0);
                    break;
                }
            case 4:
            case 5:
                velocity_x_f4 *= static_cast<double>(0.95f);
                velocity_y_f8 *= static_cast<double>(0.95f);
                rotation_12c = field_378+rotation_12c;
                field_378 = static_cast<float>(static_cast<double>(0.95f)*field_378);
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                MOVE();
                break;
            }
            STEP();
            return;
        }
    case PatchouliObjectJellyfishPrincessChild:
        {
            switch (sequence_index_13e) {
            case 0:
                {
                    owner_398->melee_invulnerable_time_51c = 3;
                    owner_398->bullet_invulnerable_time_520 = 3;
                    x_ec = owner_398->x_ec;
                    y_f0 = static_cast<float>(owner_398->y_f0+100.0);
                    if (owner_398->health_184 <= 0) {
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                            packet[2] = 2.0f;
                            spawn_unparented(
                                PatchouliObjectJellyfishPrincessChild,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing_104) +
                                    x_ec),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    y_f0),
                                static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                    }
                    if (frame_index_140 == 0) {
                        scale_x_11c += static_cast<double>(0.1f);
                        if (scale_x_11c > 1.0f) scale_x_11c = 1.0f;
                        scale_y_120 = scale_x_11c;
                    }
                    if (frame_index_140 == 1) {
                        scale_x_11c = static_cast<float>(lookup_orientation_sine_quantized_abs(
                                                         static_cast<float>(time_counter_144 * 12.0)) *
                                                         field_378 +
                                                     1.0);
                        scale_y_120 = static_cast<float>(
                            lookup_orientation_sine_quantized_abs(
                                static_cast<float>(time_counter_144 * 12.0 + 90.0)) *
                                field_378 +
                            1.0);
                        scale_x_11c = static_cast<float>(lookup_orientation_sine_quantized_abs(
                                                         static_cast<float>(time_counter_144 * 3.0)) *
                                                         static_cast<double>(0.1f) +
                                                     scale_x_11c);
                        scale_y_120 =
                            static_cast<float>(lookup_orientation_sine_quantized_abs(
                                                   static_cast<float>(time_counter_144 * 3.0 + 90.0)) *
                                                   static_cast<double>(0.1f) +
                                               scale_y_120);
                        if (field_378 > 0.0f) {
                            field_378 -= static_cast<double>(0.025f);
                            if (field_378 < 0.0f) field_378 = 0.0f;
                        }
                        if (word_36e != health_184) {
                            word_36e = health_184;
                            field_378 = 0.3f;
                        }
                        int count;
                        float threshold;
                        switch (g_battle_difficulty) {
                        case DifficultyLunatic:
                            count = 6;
                            threshold = -4000.0f;
                            break;
                        case DifficultyHard:
                            count = 4;
                            threshold = -2750.0f;
                            break;
                        case DifficultyNormal:
                            count = 2;
                            threshold = -1200.0f;
                            break;
                        case DifficultyEasy:
                            count = 1;
                            threshold = -600.0f;
                            break;
                        }
                        if (health_184 < -500*word_370) {
                            ++word_370;
                            for (int i = 0;i < count;++i) {
                                float packet[3];
                                packet[0] = RANDOM_FLOAT(360);
                                packet[1] = static_cast<float>(RANDOM_FLOAT(60)*static_cast<double>(0.1f)+4.0);
                                packet[2] = 3.0f;
                                spawn_unparented(
                                    PatchouliObjectJellyfishPrincessChild, x_ec, y_f0, static_cast<unsigned char>(facing_104),
                                    1, packet, 3);
                            }
                        }
                        if (health_184 < threshold) {
                            owner_398->dispatch_character_wave_handle(13);
                            next_sequence_block();
                            float packet[3];
                            for (float index = 0.0f;index < 12.0f;index += 1.0) {
                                packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(20))+index*30.0);
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                                packet[2] = 2.0f;
                                spawn_unparented(
                                    PatchouliObjectJellyfishPrincessChild,
                                    static_cast<float>(
                                        lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                            static_cast<double>(facing_104) +
                                        x_ec),
                                    static_cast<float>(
                                        lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                        y_f0),
                                    static_cast<unsigned char>(facing_104), 1,
                                    packet, 3);
                            }
                        } else {
                            if (frame_index_140 != 1) break;
                            ++time_counter_144;
                        }
                        return;
                    }
                    break;
                }
            case 1:
                scale_x_11c += static_cast<double>(0.2f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                } else {
                    owner_398->story_target_respawn_ticks_8a2 = 360;
                    retire();
                    return;
                }
                break;
            case 2:
            case 4:
                if (time_counter_144 >= 20) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                velocity_y_f8 -= 0.25;
                velocity_x_f4 *= static_cast<double>(0.98f);
                break;
            case 3:
                if (word_36c == 0) {
                    advance_six(0);
                    advance_phase(3);
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += 0.5;
                        if (scale_x_11c > 1.0f) {
                            scale_x_11c = 1.0f;
                            byte_194 = 1;
                        }
                        scale_y_120 = scale_x_11c;
                    }
                    if (owner_398->health_184 <= 0 || field_190 != 0) {
                        word_36c = 1;
                        float packet[3];
                        for (float index = 0.0f;index < 4.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(60))+index*90.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                            packet[2] = 4.0f;
                            spawn_unparented(
                                PatchouliObjectJellyfishPrincessChild,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing_104) +
                                    x_ec),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    y_f0),
                                static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                    }
                    if (x_ec < 0.0f || x_ec > 1280.0 || y_f0 < 0.0f || y_f0 > 900.0) {
                        word_36c = 1;
                        float packet[3];
                        for (float index = 0.0f;index < 4.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(60))+index*90.0);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                            packet[2] = 4.0f;
                            spawn_unparented(
                                PatchouliObjectJellyfishPrincessChild,
                                static_cast<float>(
                                    lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                        static_cast<double>(facing_104) +
                                    x_ec),
                                static_cast<float>(
                                    lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                    y_f0),
                                static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        switch (g_battle_difficulty) {
                        case DifficultyLunatic:
                            for (float index = 0.0f;index < 4.0f;index += 1.0) {
                                packet[0] = static_cast<float>(RANDOM_FLOAT(360));
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(10))+5.0);
                                packet[2] = 5.0f;
                                spawn_unparented(
                                    PatchouliObjectJellyfishPrincessChild,
                                    static_cast<float>(
                                        lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                            static_cast<double>(facing_104) +
                                        x_ec),
                                    static_cast<float>(
                                        lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                        y_f0),
                                    static_cast<unsigned char>(facing_104), 1,
                                    packet, 3);
                            }
                            break;
                        case DifficultyHard:
                            for (float index = 0.0f;index < 2.0f;index += 1.0) {
                                packet[0] = static_cast<float>(RANDOM_FLOAT(360));
                                packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+4.0);
                                packet[2] = 5.0f;
                                spawn_unparented(
                                    PatchouliObjectJellyfishPrincessChild,
                                    static_cast<float>(
                                        lookup_orientation_cosine_quantized_abs(-packet[0]) * 60.0 *
                                            static_cast<double>(facing_104) +
                                        x_ec),
                                    static_cast<float>(
                                        lookup_orientation_sine_quantized_abs(-packet[0]) * 60.0 +
                                        y_f0),
                                    static_cast<unsigned char>(facing_104), 1,
                                    packet, 3);
                            }
                            break;
                        }
                    }
                }
                if (word_36c == 1) {
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    scale_x_11c += static_cast<double>(0.2f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 20) {
                        color_a_113 -= 20;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 5:
                if (word_36c == 0 &&
                    (owner_398->health_184 <= 0 ||
                     field_190 != 0 || time_counter_144 >= 120)) {
                    word_36c = 1;
                    float packet[3];
                    for (float index = 0.0f;index < 3.0f;index += 1.0) {
                        packet[0] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(60))+index*90.0);
                        packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(5))+3.0);
                        packet[2] = 4.0f;
                        spawn_unparented(
                            PatchouliObjectJellyfishPrincessChild,
                            static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) *
                                                   60.0 * static_cast<double>(facing_104) +
                                               x_ec),
                            static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0]) *
                                                   60.0 +
                                               y_f0),
                            static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                    }
                }
                if (word_36c == 1) {
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    scale_x_11c += static_cast<double>(0.2f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 20) {
                        color_a_113 -= 20;
                    } else {
                        retire();
                        return;
                    }
                }
                motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                {
                    params_35c[SpawnParamSpeed] *= static_cast<double>(0.9f);
                    if (params_35c[SpawnParamSpeed] < 2.0f) params_35c[SpawnParamSpeed] = 2.0f;
                }
                if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -200.0) {
                    retire();
                    return;
                }
                break;
            }
            MOVE();
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) retire();
            return;
        }
    case PatchouliStoryObjectSunshineReflector:
        {
            switch (sequence_index_13e) {
            case 0:
                if (word_36c == 0) {
                    rotation_y_128 *= static_cast<double>(0.8f);
                    if (rotation_y_128 <= 1.0f) {
                        rotation_y_128 = 0.0f;
                        word_36c = 1;
                        float packet[3];
                        if (params_35c[3] == 0.0f) {
                            packet[0] = 0.0f;
                            packet[1] = 0.0f;
                            packet[2] = 1.0f;
                            spawn_unparented(
                                PatchouliStoryObjectSunshineReflector, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1,
                                packet, 3);
                        } else {
                            packet[0] = 0.0f;
                            packet[1] = 0.0f;
                            packet[2] = 2.0f;
                            spawn_unparented(
                                PatchouliStoryObjectSunshineReflector, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1,
                                packet, 3);
                        }
                    }
                    if (owner_398->health_184 <= 0) {
                        word_36c = 1;
                        return;
                    }
                }
                if (word_36c == 1) {
                    byte_358 = 1;
                    scale_x_11c += static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 20) {
                        color_a_113 -= 20;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 1:
                if (word_36c == 0) {
                    if (time_counter_144 >= 90 || owner_398->health_184 <= 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(
                            PatchouliStoryObjectSunshineReflector, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                        packet[2] = 9.0f;
                        for (int count = 0;count < 6;++count) {
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(RANDOM_FLOAT(10)*static_cast<double>(0.1f)+10.0);
                            spawn_unparented(
                                PatchouliStoryObjectSunshineReflector, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        owner_398->dispatch_character_wave_handle(62);
                        {
                            retire();
                            return;
                        }
                    }
                    if (health_184 < 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(
                            PatchouliStoryObjectSunshineReflector, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                        float count, speed;
                        switch (g_battle_difficulty) {
                        case DifficultyLunatic:
                            count = 4.0f;
                            speed = 15.0f;
                            break;
                        case DifficultyHard:
                            count = 4.0f;
                            speed = 12.0f;
                            break;
                        case DifficultyNormal:
                            count = 4.0f;
                            speed = 9.0f;
                            break;
                        case DifficultyEasy:
                            count = 4.0f;
                            speed = 6.0f;
                            break;
                        }
                        packet[2] = 7.0f;
                        double limit = count;
                        for (int index = 0;index < limit;++index) {
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(RANDOM_FLOAT(50)*static_cast<double>(0.1f)+speed);
                            spawn_unparented(
                                PatchouliStoryObjectSunshineReflector,
                                static_cast<float>(static_cast<double>(RANDOM_FLOAT(200)) + x_ec -
                                                   100.0),
                                static_cast<float>(static_cast<double>(RANDOM_FLOAT(200)) + y_f0 -
                                                   100.0),
                                static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        owner_398->dispatch_character_wave_handle(62);
                        {
                            retire();
                            return;
                        }
                    }
                }
                break;
            case 2:
                if (word_36c == 0) {
                    if (time_counter_144 >= 90) {
                        float packet[3] = {
                            0.0f, 0.0f, 5.0f
                        }
                        ;
                        spawn_unparented(
                            PatchouliStoryObjectSunshineReflector, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                        float count, speed;
                        switch (g_battle_difficulty) {
                        case DifficultyLunatic:
                            count = 4.0f;
                            speed = 15.0f;
                            break;
                        case DifficultyHard:
                            count = 4.0f;
                            speed = 12.0f;
                            break;
                        case DifficultyNormal:
                            count = 4.0f;
                            speed = 9.0f;
                            break;
                        case DifficultyEasy:
                            count = 4.0f;
                            speed = 6.0f;
                            break;
                        }
                        packet[2] = 8.0f;
                        double limit = count;
                        for (int index = 0;index < limit;++index) {
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(RANDOM_FLOAT(50)*static_cast<double>(0.1f)+speed);
                            spawn_unparented(
                                PatchouliStoryObjectSunshineReflector,
                                static_cast<float>(static_cast<double>(RANDOM_FLOAT(200)) + x_ec -
                                                   100.0),
                                static_cast<float>(static_cast<double>(RANDOM_FLOAT(200)) + y_f0 -
                                                   100.0),
                                static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        owner_398->dispatch_character_wave_handle(62);
                        {
                            retire();
                            return;
                        }
                    }
                    if (health_184 < 0 || owner_398->health_184 <= 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 5.0f
                        }
                        ;
                        spawn_unparented(
                            PatchouliStoryObjectSunshineReflector, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                            packet, 3);
                        packet[2] = 10.0f;
                        for (int count = 0;count < 6;++count) {
                            packet[0] = RANDOM_FLOAT(360);
                            packet[1] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(10))+10.0);
                            spawn_unparented(
                                PatchouliStoryObjectSunshineReflector, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1,
                                packet, 3);
                        }
                        owner_398->dispatch_character_wave_handle(62);
                        {
                            retire();
                            return;
                        }
                    }
                }
                break;
            case 3:
            case 5:
                scale_x_11c += static_cast<double>(0.1f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
            case 6:
                scale_x_11c += static_cast<double>(0.3f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 7:
            case 8:
                if (word_36c <= 2) {
                    motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                    if (owner_398->health_184 <= 0) {
                        byte_194 = 0;
                        scale_x_11c *= 3.0;
                        scale_y_120 = static_cast<float>(3.0*scale_y_120);
                        word_36c = 3;
                        return;
                    }
                }
                if (word_36c == 0) {
                    params_35c[SpawnParamSpeed] *= static_cast<double>(0.9f);
                    if (params_35c[SpawnParamSpeed] <= 0.1f) {
                        params_35c[SpawnParamSpeed] = 0.0f;
                        word_36c = 1;
                        return;
                    }
                }
                if (word_36c == 1 && ++word_36e >= 10) {
                    word_36c = 2;
                    byte_194 = 1;
                    turn_heading(0.0f, 360.0f, 100.0f);
                    params_35c[SpawnParamHeading] = static_cast<float>(static_cast<double>(RANDOM_FLOAT(30))-15.0+params_35c[SpawnParamHeading]);
                    rotation_12c = params_35c[SpawnParamHeading];
                    field_380 = 0.3f;
                    return;
                }
                if (word_36c == 2) {
                    params_35c[SpawnParamSpeed] += 0.75;
                    scale_x_11c = field_380 + scale_x_11c;
                    field_380 = static_cast<float>(static_cast<double>(0.9f)*field_380);
                    scale_y_120 *= static_cast<double>(0.95f);
                    if (scale_y_120 < 0.25f) scale_y_120 = 0.25f;
                    advance_six(1);
                    if (field_190 != 0) {
                        byte_194 = 0;
                        scale_x_11c *= 3.0;
                        scale_y_120 = static_cast<float>(3.0*scale_y_120);
                        word_36c = 3;
                        return;
                    }
                }
                if (word_36c == 3) {
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    scale_x_11c = static_cast<float>(static_cast<double>(0.9f)*scale_x_11c);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 15) {
                        color_a_113 -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 960.0 || y_f0 < -200.0f) {
                    retire();
                    return;
                }
                break;
            case 9:
            case 10:
                {
                    params_35c[SpawnParamSpeed] *= static_cast<double>(0.95f);
                    motion_004.set_components(params_35c[SpawnParamHeading], params_35c[SpawnParamSpeed]);
                    rotation_12c = field_378+rotation_12c;
                    field_378 *= static_cast<double>(0.9f);
                    scale_x_11c *= static_cast<double>(0.99f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            }
            MOVE();
            STEP();
            return;
        }
    case 970:
        {
            switch (sequence_index_13e) {
            case 0:
            case 1:
                params_35c[1] *= static_cast<double>(0.95f);
                scale_x_11c *= static_cast<double>(0.98f);
                scale_y_120 = scale_x_11c;
                rotation_12c = field_378+rotation_12c;
                if (owner_398->check_469ef0()) word_36c = 2;
                if (word_36c == 0) {
                    if (color_a_113 <= 240) {
                        color_a_113 += 15;
                    } else {
                        color_a_113 = 255;
                        word_36c = 1;
                    }
                    x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0])*params_35c[1]*facing_104 + field_37c;
                    y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0])*params_35c[1] + field_380;
                }
                if (word_36c == 1) {
                    ++word_36e;
                    x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0])*params_35c[1]*facing_104 + field_37c;
                    y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0])*params_35c[1] + field_380;
                    word_36c = 2;
                }
                if (word_36c == 2) {
                    x_ec = lookup_orientation_cosine_quantized_abs(-params_35c[0])*params_35c[1]*facing_104 + field_37c;
                    y_f0 = lookup_orientation_sine_quantized_abs(-params_35c[0])*params_35c[1] + field_380;
                    if (color_a_113 > 5) {
                        color_a_113 -= 5;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            }
            STEP();
            return;
        }
    case FighterObjectParticle:
        {
            update_ping_pong_motion();
            STEP();
            return;
        }
    case FighterObjectGuardBarrier:
        {
            rotation_12c += 1.0;
            if (sequence_index_13e == 0) {
                if (owner_398->action_id_13c > FighterCrouchingGuardFirst - 1) {
                    if (owner_398->action_id_13c < FighterAirGuard) {
                        x_ec = static_cast<float>(static_cast<double>(57*facing_104)+owner_398->x_ec);
                        y_f0 = static_cast<float>(owner_398->y_f0+60.0);
                    }
                }
                if (owner_398->action_id_13c > FighterHitReactionLast) {
                    if (owner_398->action_id_13c < FighterCrouchingGuardFirst) {
                        x_ec = static_cast<float>(static_cast<double>(57*facing_104)+owner_398->x_ec);
                        y_f0 = static_cast<float>(owner_398->y_f0+94.0);
                    }
                }
                if (owner_398->action_id_13c == FighterAirGuard) {
                    x_ec = static_cast<float>(static_cast<double>(57*facing_104)+owner_398->x_ec);
                    y_f0 = static_cast<float>(owner_398->y_f0+100.0);
                }
                if (owner_398->action_id_13c < FighterStandingGuardFirst || owner_398->action_id_13c > FighterAirGuard) {
                    next_sequence_block();
                    owner_398->byte_7f5 = 0;
                }
            }
            if (sequence_index_13e == 1) {
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            STEP();
            return;
        }
    default:
        advance_frame();
        return;
    }
}

namespace th105 {
}

} // namespace th123
