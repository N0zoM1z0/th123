// TH123 JP 1.10a Udonge object update at 0x00636360.
#include "UdongeObjectUpdate.hpp"

namespace th123 {

#define R(n) static_cast<unsigned>(selector_random_roll(n))
#define RF(n) static_cast<float>(R(n))

enum UdongeSkillAction {
    UdongeSkillMindExplosion = 500, // 236
    UdongeSkillMindBending = 505, // 236
    UdongeSkillMindDropping = 510, // 236
    UdongeSkillIllusionaryBlast = 520, // 214
    UdongeSkillEyesightCleaning = 525, // 214
    UdongeSkillRippleVision = 530, // 214
    UdongeSkillFieldUltraRed = 540, // 623
    UdongeSkillFieldUltraViolet = 545, // 623
    UdongeSkillUnderSenseBreak = 550, // 623
    UdongeSkillDisbeliefAspect = 560, // 2N2
    UdongeSkillDisorderEye = 565 // 2N2
};

enum UdongeSpellAction {
    UdongeSpellCorollaVision = 600,
    UdongeSpellMindStarmine = 602,
    UdongeSpellCrownVision = 603,
    UdongeSpellAction604 = 604,
    UdongeSpellLunaticRedEyes = 605,
    UdongeSpellDemotivation = 606,
    UdongeSpellDiscarder = 607,
    UdongeSpellGasWeaveBall = 608,
    UdongeSpellKokushiMusouPill = 609,
    UdongeSpellAction610 = 610,
    UdongeSpellAction611 = 611
};

enum UdongeSpellCard {
    UdongeCardCorollaVision = 200,
    UdongeCardMindStarmine = 202,
    UdongeCardCrownVision = 203,
    UdongeCardLunaticRedEyes = 205,
    UdongeCardDemotivation = 206,
    UdongeCardDiscarder = 207,
    UdongeCardGasWeaveBall = 208,
    UdongeCardKokushiMusouPill = 209
};

enum UdongeStorySpell {
    UdongeStoryObsessioner = 0,
    UdongeStoryBluffBarrage = 4,
    UdongeStoryParallelCross = 8
};

enum UdongeStoryAction {
    UdongeObsessionerPattern = 710,
    UdongeBluffBarragePatternA = 725,
    UdongeBluffBarragePatternB = 726,
    UdongeParallelCrossPattern = 730
};

enum UdongeObjectAction {
    UdongeObjectShotB = 800,
    UdongeObjectShotC = 801,
    UdongeObjectShot2C = 802,
    UdongeObjectMindExplosion = 810,
    UdongeObjectMindBending = 811,
    UdongeObjectMindDropping = 812,
    UdongeObjectIllusionaryBlast = 815,
    UdongeObjectEyesightCleaning = 816,
    UdongeObjectRippleVision = 817,
    UdongeObjectFieldUltraRed = 820,
    UdongeObjectFieldUltraViolet = 821,
    UdongeObjectUnderSenseBreak = 822,
    UdongeObjectDisbeliefAspect = 825,
    UdongeObjectDisorderEye = 826,
    UdongeObjectDisorderEyeShadow = 827,
    UdongeObjectOwnerShadow = 847,
    UdongeObjectMeleeA = 848,
    UdongeObjectMeleeB = 849,
    UdongeObjectCorollaVision = 850,
    UdongeObjectMindStarmine = 852,
    UdongeObjectCrownVision = 853,
    UdongeObjectSpell604 = 854,
    UdongeObjectLunaticRedEyes = 855,
    UdongeObjectDemotivation = 856,
    UdongeObjectDiscarder = 857,
    UdongeObjectGasWeaveBall = 858,
    UdongeObjectKokushiMusouPill = 859,
    UdongeObjectSpell610 = 860,
    UdongeObjectSpell611 = 861,
    UdongeStoryObjectObsessioner = 900,
    UdongeStoryObjectBluffBarrageA = 911,
    UdongeStoryObjectBluffBarrageB = 912,
    UdongeStoryObjectParallelCross = 920
};

enum UdongeUpdateConstants {
    DifficultyEasy = 0,
    DifficultyHard = 2,
    DifficultyLunatic = 3,
    FighterCategoryStoryOpponent = 2,
    FighterAirAttack6A = 307,
    FighterAirAttack8A = 309,
    FighterAirGuard = 158,
    FighterAttackAAA = 321,
    FighterAttackAAAA = 322,
    FighterAttackFarA = 301,
    FighterCrouchingGuardFirst = 154,
    FighterDashAttackA = 305,
    FighterHitReactionLast = 149,
    FighterLastBeforeHitReaction = 49,
    FighterShot2C = 412,
    FighterStandingGuardFirst = 150,
    FighterStoryIdle = 700,
    SkillAirborne = 2,
    SkillAirborneStrong = 3,
    SkillStrong = 1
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

void UdongeObjectUpdateView::update_action_state()
{
    int count;
    switch (action_id_13c) {
    case UdongeObjectShotB:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (emit_repeated(0, 0, 3)) {
                        retire();
                        return;
                    }
                                        params_35c[1] -= 0.5;
                    if (params_35c[1] < 3.0f) params_35c[1] = 3.0f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    advance_phase(2);
                    if (time_counter_144 > 120 || field_190 != 0) {
                        for (count = 0; count < 5; ++count) {
                            float packet[3];
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(15)+10));
                            packet[2] = 2.0f;
                            spawn_unparented(
                                UdongeObjectShotB, x_ec, y_f0, facing_104, 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            case 1:
                scale_x_11c -= 0.1f;
                scale_y_120 -= 0.1f;
                break;
            case 2:
                {
                    scale_x_11c -= 0.01f;
                    scale_y_120 -= 0.01f;
                    if (scale_x_11c < 0.5 || time_counter_144 > 10) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (scale_x_11c <= 0.0 || color_a_113 <= 0) {
                        retire();
                        return;
                    }
                                        params_35c[1] -= 1.25;
                    if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            case 3:
                {
                    if (!related_39c) {
                        retire();
                        return;
                    }
                    facing_104 = related_39c->facing_104;
                    x_ec =
                        static_cast<float>(related_39c->facing_104 * related_39c->velocity_x_f4 +
                                           related_39c->x_ec);
                    y_f0 = related_39c->velocity_y_f8+related_39c->y_f0;
                    rotation_12c = related_39c->rotation_12c;
                    color_a_113 = related_39c->color_a_113;
                    break;
                }
            case 4:
                {
                    if (emit_repeated(0, 0, 3)) {
                        retire();
                        return;
                    }
                                        params_35c[1] -= 0.5;
                    if (params_35c[1] < 3.0f) params_35c[1] = 3.0f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    advance_phase(2);
                    if (time_counter_144 > 120 || field_190 != 0) {
                        for (count = 0; count < 5; ++count) {
                            float packet[3];
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(15)+10));
                            packet[2] = 2.0f;
                            spawn_unparented(
                                UdongeObjectShotB, x_ec, y_f0, facing_104, 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0) {
                if (frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
                if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) retire();
            }
            return;
        }
    case UdongeObjectShotC:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index_13e == 0 || sequence_index_13e == 8) {
                if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 0) replace_secondary(991, 15.0f, 10, 1, 2);
                if (emit_repeated(0, 3, 5)) {
                    retire();
                    return;
                }
                params_35c[1] += 0.75;
                rotation_12c = params_35c[0];
                motion_004.set_components(params_35c[0], params_35c[1]);
                if (time_counter_144%4 == 0) {
                    float trail[3] = {
                        rotation_12c, 0.0f, 3.0f
                    }
                    ;
                    spawn_unparented(UdongeObjectShotC, x_ec, y_f0, facing_104, 1, trail, 3);
                }
                x_ec = velocity_x_f4*facing_104+x_ec;
                y_f0 = velocity_y_f8+y_f0;
                advance_six(0);
                if (field_190 == 0 && time_counter_144 < 30) {
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -300.0f) {
                        retire();
                        return;
                    }
                } else {
                    owner_398->dispatch_character_wave_handle(4);
                    float packet[3];
                    packet[0] = params_35c[0];
                    packet[1] = params_35c[1];
                    if (field_190 != 0) packet[1] *= 0.25;
                    packet[2] = 1.0f;
                    if (sequence_index_13e == 8) packet[2] = 10.0f;
                    spawn_unparented(UdongeObjectShotC, x_ec, y_f0, facing_104, 1, packet, 3);
                    packet[2] = 5.0f;
                    spawn_unparented(UdongeObjectShotC, x_ec, y_f0, facing_104, 1, packet, 3);
                    spawn_unparented(UdongeObjectShotC, x_ec, y_f0, facing_104, 1, packet, 3);
                    packet[2] = 6.0f;
                    spawn_unparented(UdongeObjectShotC, x_ec, y_f0, facing_104, 1, packet, 3);
                    spawn_unparented(UdongeObjectShotC, x_ec, y_f0, facing_104, 1, packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 1 || sequence_index_13e == 10 || sequence_index_13e == 11 || sequence_index_13e == 12) {
                motion_004.set_components(params_35c[0], params_35c[1]);
                params_35c[1] *= 0.9f;
                if (frame_index_140 == 0) {
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += 0.2f;
                        scale_y_120 += 0.2f;
                        if (scale_x_11c >= 1.0f) {
                            scale_x_11c = 1.0f;
                            scale_y_120 = 1.0f;
                            byte_194 = 4;
                            word_36e = 1;
                        }
                    }
                    if (word_36e == 1) {
                        float variation = static_cast<float>((time_counter_144%2)*static_cast<double>(0.1f));
                        scale_x_11c = static_cast<float>(variation+1.0);
                        scale_y_120 = scale_x_11c;
                    }
                    advance_six(0);
                    if (field_190 != 0) {
                        if (field_190 == th123::CollisionClashInterrupted) byte_194 = 0;
                        if (byte_194 > 0) {
                            if (++word_36c > 5) {
                                word_36c = 0;
                                field_190 = 0;
                            }
                        }
                    }
                    if (byte_194 == 0 && scale_x_11c >= 1.0f) {
                        frame_index_140 = 1;
                        frame_timer_142 = 0;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c -= 0.1f;
                    scale_y_120 -= 0.1f;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
                x_ec = facing_104*velocity_x_f4+x_ec;
                y_f0 = velocity_y_f8+y_f0;
            }
            if (sequence_index_13e == 2) {
                scale_x_11c += field_378;
                field_378 *= 0.85f;
                if (field_378 <= 0.02f) field_378 = 0.02f;
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 10) {
                    if (color_a_113 >= 8) {
                        color_a_113 -= 8;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 3) {
                scale_x_11c += 0.04f;
                scale_y_120 += 0.04f;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 4) {
                scale_x_11c += 0.01f;
                scale_y_120 += 0.01f;
                if (color_a_113 >= 40) {
                    color_a_113 -= 40;
                    color_b_110 -= 40;
                    color_g_111 -= 40;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 5) {
                rotation_12c = field_378+rotation_12c;
                field_378 *= 0.9f;
                scale_x_11c += field_37c;
                scale_y_120 = scale_x_11c;
                field_37c *= 0.95f;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 6) {
                rotation_12c -= field_378;
                field_378 = 0.95f*field_378;
                scale_x_11c += field_37c;
                scale_y_120 = scale_x_11c;
                field_37c = 0.85f*field_37c;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 7 || sequence_index_13e == 9) {
                if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 0) replace_secondary(991, 20.0f, 15, 1, 2);
                if (emit_repeated(0, 3, 5)) {
                    retire();
                    return;
                }
                params_35c[1] += 0.75;
                rotation_12c = params_35c[0];
                motion_004.set_components(params_35c[0], params_35c[1]);
                if (time_counter_144%4 == 0) {
                    float trail[3] = {
                        rotation_12c, 0.0f, 3.0f
                    }
                    ;
                    spawn_unparented(UdongeObjectShotC, x_ec, y_f0, facing_104, 1, trail, 3);
                }
                x_ec = velocity_x_f4*facing_104+x_ec;
                y_f0 = velocity_y_f8+y_f0;
                advance_six(0);
                if (field_190 == 0 && time_counter_144 < 30) {
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -300.0f) {
                        retire();
                        return;
                    }
                } else {
                    owner_398->dispatch_character_wave_handle(2);
                    float packet[3];
                    packet[0] = params_35c[0];
                    packet[1] = params_35c[1];
                    packet[2] = 12.0f;
                    if (sequence_index_13e == 9) packet[2] = 11.0f;
                    spawn_unparented(UdongeObjectShotC, x_ec, y_f0, facing_104, 1, packet, 3);
                    packet[2] = 5.0f;
                    spawn_unparented(UdongeObjectShotC, x_ec, y_f0, facing_104, 1, packet, 3);
                    spawn_unparented(UdongeObjectShotC, x_ec, y_f0, facing_104, 1, packet, 3);
                    packet[2] = 6.0f;
                    spawn_unparented(UdongeObjectShotC, x_ec, y_f0, facing_104, 1, packet, 3);
                    spawn_unparented(UdongeObjectShotC, x_ec, y_f0, facing_104, 1, packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
            return;
        }
    case UdongeObjectShot2C:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index_13e <= 1 || sequence_index_13e == 4 || sequence_index_13e == 5) {
                if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
                    owner_398->action_id_13c < FighterStandingGuardFirst) {
                    for (int offset = 80; offset < 305; offset += 15)
                        emit_effect(201,
                                    static_cast<float>(RF(15) + (offset * facing_104 +
                                                                 static_cast<double>(x_ec))),
                                    static_cast<float>(RF(60) + y_f0), static_cast<unsigned char>(facing_104), 1);
                    {
                        retire();
                        return;
                    }
                }
                if (owner_398->action_id_13c == FighterShot2C) {
                    x_ec = owner_398->facing_104 * params_35c[0] + owner_398->x_ec;
                    y_f0 = owner_398->y_f0;
                    advance_six(0);
                    if ((sequence_index_13e == 1 || sequence_index_13e == 5) && time_counter_144 >= 15) {
                        next_sequence_block();
                        return;
                    }
                } else {
                    if (sequence_index_13e <= 1) {
                        select_sequence(2);
                        return;
                    }
                    select_sequence(6);
                    return;
                }
            }
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) retire();
            return;
        }
    case UdongeObjectMindExplosion:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (emit_repeated(0, 3, 5)) {
                        retire();
                        return;
                    }
                    turn_heading(0.0f, 0.4f, 100.0f);
                                        rotation_12c = params_35c[0];
                    if (time_counter_144 == 0 || time_counter_144 == 5 || time_counter_144 == 10) {
                        float packet[3] = {
                            params_35c[0], 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented(UdongeObjectMindExplosion, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                    }
                    if (time_counter_144%2 == 0) {
                        float packet[3];
                        packet[0] = static_cast<float>(RF(14)+(params_35c[0]+180.0)-7.0);
                        packet[1] = 10.0f;
                        packet[2] = 3.0f;
                        spawn_unparented(
                            UdongeObjectMindExplosion,
                            static_cast<float>(x_ec - lookup_orientation_cosine_quantized_abs(
                                                                -params_35c[0]) *
                                                                static_cast<float>(35 * facing_104)),
                            static_cast<float>(
                                y_f0 -
                                lookup_orientation_sine_quantized_abs(-params_35c[0]) * 35.0),
                            facing_104, 1, packet, 3);
                    }
                    params_35c[1] += 0.5;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    x_ec = velocity_x_f4*facing_104+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                    advance_six(0);
                    if (field_190 != 0 || time_counter_144 >= 179) {
                        owner_398->dispatch_character_wave_handle(6);
                        float packet[3] = {
                            0.0f, 0.0f, 1.0f
                        }
                        ;
                        if (owner_398->skill_levels_6a4[0] >= 3) packet[2] = 8.0f;
                        spawn_unparented(UdongeObjectMindExplosion, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        packet[2] = 2.0f;
                        for (count = 0; count < 8; ++count) {
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<float>(RF(50)*static_cast<double>(0.1f))+15.0);
                            spawn_unparented(
                                UdongeObjectMindExplosion, x_ec, y_f0, facing_104, 1,
                                packet, 3);
                        }
                        packet[2] = 6.0f;
                        spawn_unparented(UdongeObjectMindExplosion, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        spawn_unparented(UdongeObjectMindExplosion, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        packet[2] = 7.0f;
                        spawn_unparented(UdongeObjectMindExplosion, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        spawn_unparented(UdongeObjectMindExplosion, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 1:
            case 8:
                if (frame_index_140 == 0) {
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += 0.2f;
                        scale_y_120 += 0.2f;
                        if (scale_x_11c >= 1.0f) {
                            scale_x_11c = 1.0f;
                            scale_y_120 = 1.0f;
                            byte_194 = 4;
                            word_36e = 1;
                        }
                    }
                    if (word_36e == 1) {
                        float variation = static_cast<float>((time_counter_144%2)*static_cast<double>(0.1f));
                        scale_x_11c = static_cast<float>(variation+1.0);
                        scale_y_120 = scale_x_11c;
                    }
                    advance_six(0);
                    if (field_190 != 0) {
                        if (field_190 == th123::CollisionClashInterrupted)
                            word_36c = 5;
                        if (field_190 == th123::CollisionClashInterrupted)
                            byte_194 = 0;
                        if (byte_194 > 0 && ++word_36c > 5) {
                            word_36c = 0;
                            field_190 = 0;
                        }
                    }
                    if (byte_194 == 0 && scale_x_11c >= 1.0f) {
                        frame_index_140 = 1;
                        frame_timer_142 = 0;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c -= 0.1f;
                    scale_y_120 -= 0.1f;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                {
                                        params_35c[1] -= 0.5;
                    if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    if (time_counter_144 >= 15) {
                        scale_x_11c *= 0.95f;
                        scale_y_120 = scale_x_11c;
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            case 3:
                {
                                        params_35c[1] -= 0.5;
                    if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    // Both writes are present at5D68A2/5D68AE; do not silently repair the target's overwrite.
                    scale_x_11c += 0.05f;
                    scale_x_11c = scale_y_120;
                    if (color_a_113 > 10) {
                        color_a_113 -= 10;
                        color_b_110 -= 10;
                        color_g_111 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            case 4:
                rotation_12c += 10.0;
                scale_x_11c += 0.25;
                scale_y_120 = scale_x_11c;
                if (color_a_113 > 10) {
                    color_a_113 -= 10;
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                scale_x_11c *= 0.5;
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 2) {
                    retire();
                    return;
                }
                break;
            case 6:
                rotation_12c = field_378+rotation_12c;
                field_378 *= 0.9f;
                scale_x_11c += field_37c;
                scale_y_120 = scale_x_11c;
                field_37c *= 0.95f;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 7:
                rotation_12c -= field_378;
                field_378 *= 0.95f;
                scale_x_11c += field_37c;
                scale_y_120 = scale_x_11c;
                field_37c *= 0.85f;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                retire();
                return;
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 8) retire();
            return;
        }
    case UdongeObjectMindBending:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (emit_repeated(0, 0, 4)) {
                        retire();
                        return;
                    }
                    params_35c[1] -= 0.4f;
                    if (params_35c[1] < 2.0f) params_35c[1] = 2.0f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    x_ec = velocity_x_f4*facing_104+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                    advance_six(0);
                    if (time_counter_144%2 == 0) {
                        float packet[3];
                        packet[0] = static_cast<float>(RF(14)+(params_35c[0]+180.0)-7.0);
                        packet[1] = 10.0f;
                        packet[2] = 5.0f;
                        spawn_unparented(
                            UdongeObjectMindBending,
                            static_cast<float>(x_ec - lookup_orientation_cosine_quantized_abs(
                                                                -params_35c[0]) *
                                                                static_cast<float>(35 * facing_104)),
                            static_cast<float>(
                                y_f0 -
                                lookup_orientation_sine_quantized_abs(-params_35c[0]) * 35.0),
                            facing_104, 1, packet, 3);
                    }
                    if (time_counter_144 >= 30 || field_190 != 0) {
                        float packet[4];
                        packet[0] = 0.0f;
                        packet[1] = 0.0f;
                        packet[2] = 2.0f;
                        spawn_unparented(UdongeObjectMindBending, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        packet[2] = 6.0f;
                        spawn_unparented(UdongeObjectMindBending, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        packet[2] = 7.0f;
                        float base_angle = RF(360);
                        float index = 0.0f;
                        do {
                            packet[0] = static_cast<float>(index*45.0+params_35c[0]);
                            packet[1] = static_cast<float>(owner_398->skill_levels_6a4[4]*2.5+15.0);
                            packet[3] = 15.0f;
                            spawn_unparented(
                                UdongeObjectMindBending, x_ec, y_f0, facing_104, 1,
                                packet, 4);
                            index += 1.0;
                        } while (index < 8.0f);
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 1:
            case 6:
                scale_x_11c *= 0.99f;
                scale_y_120 = scale_x_11c;
                if (frame_index_140 >= 1) {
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
            case 2:
                scale_x_11c += 0.3f;
                scale_y_120 += 0.3f;
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                } else {
                    retire();
                    return;
                }
                break;
            case 3:
                rotation_12c += 10.0;
                scale_x_11c += 0.25;
                scale_y_120 = scale_x_11c;
                if (color_a_113 > 10) {
                    color_a_113 -= 10;
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
                scale_x_11c *= 0.5;
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 4) {
                    retire();
                    return;
                }
                break;
            case 5:
                {
                                        params_35c[1] -= 0.5;
                    if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    scale_x_11c += 0.05f;
                    scale_x_11c = scale_y_120;
                    if (color_a_113 > 10) {
                        color_a_113 -= 10;
                        color_b_110 -= 10;
                        color_g_111 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            case 7:
                {
                                        params_35c[1] *= 0.9f;
                    if (params_35c[1] < 0.0f) params_35c[1] = 0.0f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    x_ec = velocity_x_f4*facing_104+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                    params_35c[3] -= 1.0;
                    if (params_35c[3] <= 0.0f) {
                        owner_398->dispatch_character_wave_handle(16);
                        float packet[3];
                        packet[0] = 0.0f;
                        packet[1] = 0.0f;
                        packet[2] = 6.0f;
                        spawn_unparented(UdongeObjectMindBending, x_ec, y_f0, facing_104, 1, packet, 3);
                        packet[0] = 0.0f;
                        packet[1] = 0.0f;
                        if (owner_398->skill_levels_6a4[4] <= 1) packet[2] = 8.0f;
                        else if (owner_398->skill_levels_6a4[4] <= 3) packet[2] = 10.0f;
                        else packet[2] = 11.0f;
                        spawn_unparented(UdongeObjectMindBending, x_ec, y_f0, facing_104, -1,
                                                        packet,
                                                        3);
                        packet[2] = 9.0f;
                        for (count = 0; count < 4; ++count) {
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(RF(10)+10.0);
                            spawn_unparented(
                                UdongeObjectMindBending, x_ec, y_f0, facing_104, -1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 8:
            case 10:
            case 11:
                if (frame_index_140 == 0) {
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += 0.2f;
                        scale_y_120 += 0.2f;
                        if (scale_x_11c >= 1.0f) {
                            scale_x_11c = 1.0f;
                            scale_y_120 = 1.0f;
                            byte_194 = 1;
                            word_36e = 1;
                        }
                    }
                    if (word_36e == 1) {
                        float variation = 0.1f*(time_counter_144%2);
                        scale_x_11c = static_cast<float>(variation+1.0);
                        scale_y_120 = scale_x_11c;
                    }
                    advance_six(0);
                    if (byte_194 == 0 && scale_x_11c >= 1.0f) {
                        next_sequence_frame();
                        return;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c -= 0.1f;
                    scale_y_120 -= 0.1f;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 9:
                {
                                        params_35c[1] -= 1.0;
                    if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    if (time_counter_144 >= 5) {
                        scale_x_11c *= 0.95f;
                        scale_y_120 = scale_x_11c;
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                retire();
                return;
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
            return;
        }
    case UdongeObjectMindDropping:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (emit_repeated(0, 3, 8)) {
                        retire();
                        return;
                    }
                    if (time_counter_144 == 0 || time_counter_144 == 5 || time_counter_144 == 10) {
                        float packet[3] = {
                            params_35c[0], 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented(UdongeObjectMindExplosion, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                    }
                    if (time_counter_144%2 == 0) {
                        float packet[3];
                        packet[0] = static_cast<float>(RF(14)+(rotation_12c+180.0)-7.0);
                        packet[1] = 10.0f;
                        packet[2] = 7.0f;
                        spawn_unparented(
                            UdongeObjectMindDropping,
                            static_cast<float>(x_ec - lookup_orientation_cosine_quantized_abs(
                                                                -params_35c[0]) *
                                                                static_cast<float>(35 * facing_104)),
                            static_cast<float>(
                                y_f0 -
                                lookup_orientation_sine_quantized_abs(-params_35c[0]) * 35.0),
                            facing_104, 1, packet, 3);
                    }
                    rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
                    params_35c[1] *= 0.94f;
                    if (params_35c[1] <= 0.5f) params_35c[1] = 0.5f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    if (params_35c[3] == 1.0f && owner_398->field_760 == 0) params_35c[3] = 0.0f;
                    if (params_35c[3] == 2.0f && owner_398->field_764 == 0) params_35c[3] = 0.0f;
                    word_374 = 0;
                    if (owner_398->action_id_13c >= 500 && owner_398->action_id_13c <= 699) {
                        if (owner_398->action_id_13c != 510 && owner_398->action_id_13c != 511) word_374 = 1;
                        else if (owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0) word_374 = 1;
                    }
                    if (word_374 == 1) {
                        owner_398->dispatch_character_wave_handle(2);
                        float packet[3] = {
                            0.0f, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented(UdongeObjectMindDropping, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        packet[2] = 6.0f;
                        spawn_unparented(UdongeObjectMindDropping, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        packet[2] = 1.0f;
                        retire();
                        return;
                    }
                    if ((time_counter_144 >= 45 || field_190 != 0) && params_35c[3] == 0.0f) {
                        owner_398->dispatch_character_wave_handle(2);
                        float packet[3] = {
                            0.0f, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented(UdongeObjectMindDropping, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        packet[2] = 6.0f;
                        spawn_unparented(UdongeObjectMindDropping, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        packet[2] = 1.0f;
                        float count = static_cast<float>(owner_398->skill_levels_6a4[8]*2.0+4.0);
                        for (float index = 0.0f; index < count; index += 1.0f) {
                            packet[0] = static_cast<float>(RF(40)+index*360.0/count);
                            packet[1] = static_cast<float>(RF(20)*static_cast<double>(0.1f)+6.0);
                            spawn_unparented(
                                UdongeObjectMindDropping, x_ec, y_f0, facing_104, 1,
                                packet, 3);
                        }
                        retire();
                        return;
                    }
                    if (time_counter_144 >= (owner_398->skill_levels_6a4[8]+6)*30) {
                        float packet[3] = {
                            0.0f, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented(UdongeObjectMindDropping, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        packet[2] = 6.0f;
                        spawn_unparented(UdongeObjectMindDropping, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        packet[2] = 1.0f;
                        retire();
                        return;
                    }
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = y_f0+velocity_y_f8;
                    if (field_190 == th123::CollisionGrazed) {
                        field_190 = 0;
                        ++byte_194;
                    }
                    break;
                }
            case 1:
                {
                    if (emit_repeated(0, 0, 4)) {
                        retire();
                        return;
                    }
                    velocity_y_f8 -= 0.5;
                    rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
                                        double next_y = static_cast<double>(y_f0)+velocity_y_f8;
                    if (!(stage_surface_height() >= next_y) && field_190 == 0) {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = y_f0+velocity_y_f8;
                    } else {
                        owner_398->dispatch_character_wave_handle(2);
                        float packet[3] = {
                            0.0f, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(UdongeObjectMindDropping, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        packet[2] = 6.0f;
                        spawn_unparented(UdongeObjectMindDropping, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 2:
                if (frame_index_140 == 0) {
                    float variation = static_cast<float>((time_counter_144%2)*static_cast<double>(0.1f));
                    scale_x_11c = static_cast<float>(variation+1.0);
                    scale_y_120 = scale_x_11c;
                    if (field_190 == th123::CollisionGrazed) {
                        field_190 = 0;
                        ++byte_194;
                    }
                    if (field_190 != 0 && byte_194 > 0 && ++word_36c > 5) {
                        word_36c = 0;
                        field_190 = 0;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c -= static_cast<double>(0.1f);
                    scale_y_120 -= static_cast<double>(0.1f);
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 3:
                if (frame_index_140 == 0) {
                    float variation = static_cast<float>((time_counter_144%2)*static_cast<double>(0.1f));
                    scale_x_11c = static_cast<float>(variation+1.0);
                    scale_y_120 = scale_x_11c;
                    if (field_190 == th123::CollisionGrazed) {
                        field_190 = 0;
                        ++byte_194;
                    }
                    if (field_190 != 0 && byte_194 > 0 && ++word_36c > 5) {
                        word_36c = 0;
                        field_190 = 0;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c *= 0.99f;
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 8) {
                        color_a_113 -= 8;
                        color_b_110 -= 8;
                        color_g_111 -= 8;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 4:
                rotation_12c += 10.0;
                scale_x_11c += 0.25;
                scale_y_120 = scale_x_11c;
                if (color_a_113 > 10) {
                    color_a_113 -= 10;
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                scale_x_11c *= 0.5;
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 2) {
                    retire();
                    return;
                }
                break;
            case 6:
                scale_x_11c += 0.2f;
                scale_y_120 += 0.2f;
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                } else {
                    retire();
                    return;
                }
                break;
            case 7:
                {
                                        params_35c[1] -= 0.5;
                    if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    scale_x_11c += 0.05f;
                    scale_x_11c = scale_y_120;
                    if (color_a_113 > 10) {
                        color_a_113 -= 10;
                        color_b_110 -= 10;
                        color_g_111 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                retire();
                return;
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
            return;
        }
    case UdongeObjectIllusionaryBlast:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index_13e <= 7) {
                                if (owner_398->action_id_13c == UdongeSkillIllusionaryBlast) {
                    x_ec = static_cast<float>(60*facing_104+owner_398->x_ec);
                    y_f0 = static_cast<float>(owner_398->y_f0+108.0);
                }
                if (owner_398->action_id_13c == UdongeSkillIllusionaryBlast + SkillStrong) {
                    x_ec = static_cast<float>(20*facing_104+owner_398->x_ec);
                    y_f0 = static_cast<float>(owner_398->y_f0+145.0);
                }
            }
            if (sequence_index_13e <= 1 || sequence_index_13e == 4 || sequence_index_13e == 5) {
                if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
                    owner_398->action_id_13c < FighterStandingGuardFirst) {
                    for (count = 0; count < 40; ++count)
                        emit_effect(
                            201,
                            static_cast<float>(
                                RF(15) + (static_cast<double>(30 * count * facing_104) + x_ec)),
                            y_f0, static_cast<unsigned char>(facing_104), 1);
                    {
                        retire();
                        return;
                    }
                }
                rotation_12c = params_35c[1]+rotation_12c;
                if (owner_398->action_id_13c != UdongeSkillIllusionaryBlast &&
                    owner_398->action_id_13c != UdongeSkillIllusionaryBlast + SkillStrong) {
                    if (sequence_index_13e <= 1) {
                        select_sequence(2);
                        return;
                    }
                    select_sequence(6);
                    return;
                }
                advance_six(0);
                if (field_190 != 0) {
                    if (field_190 == th123::CollisionClashInterrupted) byte_194 = 0;
                    if (++word_36c > 3) {
                        word_36c = 0;
                        field_190 = 0;
                    }
                }
                if (time_counter_144 >= 30 || byte_194 <= 0) {
                    next_sequence_block();
                    return;
                }
            }
            if (sequence_index_13e == 3) {
                if (related_39c) {
                    if (related_39c->sequence_index_13e == 2 || related_39c->sequence_index_13e == 6) {
                        retire();
                        return;
                    }
                } else {
                    retire();
                    return;
                }
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) retire();
            return;
        }
    case UdongeObjectEyesightCleaning:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (frame_index_140 == 0) {
                        if (field_190 != 0) {
                            field_190 = 0;
                            byte_194 = 1;
                        }
                        if ((owner_398->action_id_13c == UdongeSkillEyesightCleaning ||
                             owner_398->action_id_13c == UdongeSkillEyesightCleaning + SkillStrong) &&
                            owner_398->sequence_index_13e <= 1) {
                            x_ec = static_cast<float>(50*facing_104+owner_398->x_ec);
                            y_f0 = static_cast<float>(owner_398->y_f0+110.0);
                        } else if ((owner_398->action_id_13c == UdongeSkillEyesightCleaning + SkillAirborne ||
                                    owner_398->action_id_13c == UdongeSkillEyesightCleaning + SkillAirborneStrong) &&
                                   owner_398->sequence_index_13e <= 1) {
                            x_ec = static_cast<float>(50*facing_104+owner_398->x_ec);
                            y_f0 = static_cast<float>(owner_398->y_f0+140.0);
                        } else {
                            next_sequence_frame();
                            return;
                        }
                        if (params_35c[1] == 0.0f) rotation_12c = owner_398->field_89c;
                        else rotation_12c = -owner_398->field_89c;
                        if (owner_398->action_id_13c == UdongeSkillEyesightCleaning ||
                            owner_398->action_id_13c ==
                                UdongeSkillEyesightCleaning + SkillStrong) {
                            x_ec = static_cast<float>(50*facing_104+owner_398->x_ec);
                            y_f0 = static_cast<float>(owner_398->y_f0+110.0);
                        }
                        if (owner_398->action_id_13c ==
                                UdongeSkillEyesightCleaning + SkillAirborne ||
                            owner_398->action_id_13c ==
                                UdongeSkillEyesightCleaning + SkillAirborneStrong) {
                            x_ec = static_cast<float>(50*facing_104+owner_398->x_ec);
                            y_f0 = static_cast<float>(owner_398->y_f0+140.0);
                        }
                        scale_y_120 = static_cast<float>(lookup_orientation_sine_quantized_abs(
                                                         static_cast<float>(10 * time_counter_144)) *
                                                         0.5 +
                                                     static_cast<double>(0.6f));
                    } else {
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
                }
            case 1:
                {
                    scale_x_11c = 1.0f;
                    scale_y_120 = 1.0f;
                    if (field_190 != 0 && ++word_36c >= 3) {
                        word_36c = 0;
                        field_190 = 0;
                    }
                    if (time_counter_144%5 == 0) {
                        float packet[3] = { RF(360), 0.0f, 2.0f };
                        spawn_unparented(UdongeObjectEyesightCleaning, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                    }
                    if (byte_194 <= 0 || time_counter_144 >= 30 ||
                        owner_398->action_id_13c < UdongeSkillEyesightCleaning ||
                        owner_398->action_id_13c > UdongeSkillEyesightCleaning + SkillAirborneStrong) {
                        retire();
                        return;
                    }
                    break;
                }
            case 2:
                rotation_12c += 20.0;
                scale_x_11c += 0.1f;
                scale_y_120 += 0.1f;
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                    color_g_111 -= 20;
                    color_b_110 -= 20;
                    break;
                }
                retire();
                return;
            case 3:
                {
                if ((owner_398->action_id_13c == UdongeSkillEyesightCleaning ||
                     owner_398->action_id_13c == UdongeSkillEyesightCleaning + SkillStrong) &&
                    owner_398->sequence_index_13e == 2) {
                    x_ec = static_cast<float>(50 * facing_104 + owner_398->x_ec);
                    y_f0 = static_cast<float>(owner_398->y_f0 + 110.0);
                    break;
                }
                if ((owner_398->action_id_13c != UdongeSkillEyesightCleaning + SkillAirborne &&
                     owner_398->action_id_13c != UdongeSkillEyesightCleaning + SkillAirborneStrong) ||
                    owner_398->sequence_index_13e != 2) {
                    retire();
                    return;
                }
                    x_ec = static_cast<float>(50*facing_104+owner_398->x_ec);
                    y_f0 = static_cast<float>(owner_398->y_f0+140.0);
                    break;
                }
            case 4:
                {
                if ((owner_398->action_id_13c == UdongeSkillEyesightCleaning ||
                     owner_398->action_id_13c == UdongeSkillEyesightCleaning + SkillStrong) &&
                    owner_398->sequence_index_13e <= 1) {
                    x_ec = static_cast<float>(50 * facing_104 + owner_398->x_ec);
                    y_f0 = static_cast<float>(owner_398->y_f0 + 110.0);
                }
                if ((owner_398->action_id_13c == UdongeSkillEyesightCleaning + SkillAirborne ||
                     owner_398->action_id_13c == UdongeSkillEyesightCleaning + SkillAirborneStrong) &&
                    owner_398->sequence_index_13e <= 1) {
                    x_ec = static_cast<float>(50 * facing_104 + owner_398->x_ec);
                    y_f0 = static_cast<float>(owner_398->y_f0 + 140.0);
                }
                rotation_12c = static_cast<float>(
                    lookup_orientation_sine_quantized_abs(static_cast<float>(3 * time_counter_144)) *
                    (params_35c[1] * owner_398->field_89c));
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_b_110 -= 10;
                    break;
                }
                    retire();
                    return;
                }
            }
            if (advance_frame()) retire();
            return;
        }
    case UdongeObjectRippleVision:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                rotation_12c += 6.0;
                if (frame_index_140 == 0) {
                    if (emit_repeated(0, 3, 8)) {
                        retire();
                        return;
                    }
                    publish_bounds(-20, static_cast<int>(scale_x_11c * 50.0), 20,
                                              static_cast<int>(scale_x_11c * -50.0),
                                              static_cast<short>(static_cast<int>(params_35c[0])),
                                              0, 0);
                    scale_x_11c += 0.03f;
                    scale_y_120 = scale_x_11c;
                    if (time_counter_144%10 == 0) {
                        float packet[4] = {
                            params_35c[0], 1.0f, 2.0f, scale_x_11c
                        }
                        ;
                        if (owner_398->skill_levels_6a4[9] >= 4) packet[2] = 3.0f;
                        spawn_unparented(UdongeObjectRippleVision, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        4);
                    }
                    advance_six(0);
                    advance_phase(3);
                    if (field_190 != 0) next_sequence_frame();
                }
                if (frame_index_140 == 1) {
                                        params_35c[1] -= 0.5;
                    if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -600.0f) {
                    retire();
                    return;
                }
                motion_004.set_components(params_35c[0], params_35c[1]);
            }
            if (sequence_index_13e == 1) {
                rotation_12c += 6.0;
                if (frame_index_140 == 0) {
                    if (emit_repeated(0, 3, 8)) {
                        retire();
                        return;
                    }
                    publish_bounds(
                        static_cast<int>(scale_x_11c * -20.0), static_cast<int>(scale_x_11c * 50.0),
                        static_cast<int>(scale_x_11c * 20.0), static_cast<int>(scale_x_11c * -50.0),
                        static_cast<short>(static_cast<int>(params_35c[0])), 0, 0);
                    scale_x_11c += 0.05f;
                    scale_y_120 = scale_x_11c;
                    if (time_counter_144%5 == 0) {
                        float packet[4] = {
                            params_35c[0], 1.0f, 2.0f, scale_x_11c
                        }
                        ;
                        if (owner_398->skill_levels_6a4[9] >= 4) packet[2] = 3.0f;
                        spawn_unparented(UdongeObjectRippleVision, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        4);
                    }
                    advance_six(0);
                    if (field_190 != 0) {
                        if (byte_194 <= 0) {
                            next_sequence_frame();
                        } else {
                            if (++word_36c > 6) {
                                word_36c = 0;
                                field_190 = 0;
                            }
                        }
                    }
                }
                if (frame_index_140 == 1) {
                                        params_35c[1] -= 0.5;
                    if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (x_ec > 1580.0f || x_ec < -300.0 || y_f0 > 1060.0f || y_f0 < -600.0f) {
                    retire();
                    return;
                }
                motion_004.set_components(params_35c[0], params_35c[1]);
            }
            if (sequence_index_13e == 2) {
                motion_004.set_components(params_35c[0], params_35c[1]);
                scale_x_11c += 0.1f;
                scale_y_120 += 0.1f;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_b_110 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 3) {
                rotation_12c += 6.0;
                if (frame_index_140 == 0) {
                    if (emit_repeated(0, 0, 0)) {
                        retire();
                        return;
                    }
                    publish_bounds(-20, static_cast<int>(scale_x_11c * 50.0), 20,
                                              static_cast<int>(scale_x_11c * -50.0),
                                              static_cast<short>(static_cast<int>(params_35c[0])),
                                              0, 0);
                    scale_x_11c += 0.03f;
                    scale_y_120 = scale_x_11c;
                    advance_six(0);
                    if (field_190 != 0 || time_counter_144 >= 30) {
                        next_sequence_frame();
                        byte_194 = 0;
                    }
                }
                if (frame_index_140 == 1) {
                                        scale_x_11c += 0.03f;
                    scale_y_120 = scale_x_11c;
                    params_35c[1] -= 0.5;
                    if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                    retire();
                    return;
                }
                motion_004.set_components(params_35c[0], params_35c[1]);
            }
            {
                x_ec = facing_104*velocity_x_f4+x_ec;
                y_f0 = velocity_y_f8+y_f0;
            }
                    if (advance_frame()) retire();
            return;
        }
    case UdongeObjectFieldUltraRed:
        {
            {
                if (field_190 == th123::CollisionClashOverpowered) {
                    retire();
                    return;
                }
                if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
                    owner_398->action_id_13c < FighterStandingGuardFirst &&
                    sequence_index_13e <= 1) {
                    select_sequence(2);
                    return;
                }
                if (sequence_index_13e == 0) {
                    field_378 += 5.0;
                    if (field_378 > 90.0f) field_378 = 90.0f;
                    scale_x_11c = static_cast<float>(lookup_orientation_sine_quantized_abs(field_378)*params_35c[0]);
                    scale_y_120 = scale_x_11c;
                    if (field_378 >= 90.0f) {
                        next_sequence_block();
                        return;
                    }
                }
                if (sequence_index_13e == 1) {
                    double y_squared = square_float_value(static_cast<float>(y_f0-(target_170->y_f0+100.0)));
                    double distance_squared = square_float_value(x_ec-target_170->x_ec)+y_squared;
                    if (square_float_value(static_cast<float>(scale_x_11c*100.0)) > distance_squared) {
                        owner_398->word_898 = 3;
                    }
                    if (time_counter_144%15 == 0) {
                        float packet[3] = {
                            params_35c[0], 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(UdongeObjectFieldUltraRed, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                    }
                    if (color_a_113 >= 10) color_a_113 -= 10;
                    else color_a_113 = 0;
                    if (time_counter_144 >= params_35c[1]) {
                        next_sequence_block();
                        return;
                    }
                }
                if (sequence_index_13e == 2) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (sequence_index_13e == 3) {
                    scale_x_11c += 0.02f;
                    scale_y_120 = scale_x_11c;
                    color_a_113 = static_cast<unsigned char>(
                        static_cast<int>(lookup_orientation_sine_quantized_abs(
                                             static_cast<float>(6 * time_counter_144)) *
                                         255.0));
                    if (6*time_counter_144 >= 180) {
                        retire();
                        return;
                    }
                }
                { if (advance_frame()) retire(); return; }
            }
        }
    case UdongeObjectFieldUltraViolet:
        {
            {
                if (field_190 == th123::CollisionClashOverpowered) {
                    retire();
                    return;
                }
                if (owner_398->action_id_13c > FighterLastBeforeHitReaction &&
                    owner_398->action_id_13c < FighterStandingGuardFirst &&
                    sequence_index_13e <= 1) {
                    select_sequence(2);
                    return;
                }
                if (sequence_index_13e == 0) {
                    field_378 += 5.0;
                    if (field_378 > 90.0f) field_378 = 90.0f;
                    scale_x_11c = static_cast<float>(lookup_orientation_sine_quantized_abs(field_378)*params_35c[0]);
                    scale_y_120 = scale_x_11c;
                    if (field_378 >= 90.0f) {
                        next_sequence_block();
                        return;
                    }
                }
                if (sequence_index_13e == 1) {
                    double y_squared = square_float_value(static_cast<float>(y_f0-(target_170->y_f0+100.0)));
                    double distance_squared = square_float_value(x_ec-target_170->x_ec)+y_squared;
                    if (square_float_value(static_cast<float>(scale_x_11c*100.0)) > distance_squared) {
                        owner_398->word_89a = 3;
                    }
                    if (time_counter_144%15 == 0) {
                        float packet[3] = {
                            params_35c[0], 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(UdongeObjectFieldUltraViolet, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                    }
                    if (color_a_113 >= 10) color_a_113 -= 10;
                    else color_a_113 = 0;
                    if (time_counter_144 >= params_35c[1]) {
                        next_sequence_block();
                        return;
                    }
                }
                if (sequence_index_13e == 2) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (sequence_index_13e == 3) {
                    scale_x_11c += 0.02f;
                    scale_y_120 = scale_x_11c;
                    color_a_113 = static_cast<unsigned char>(
                        static_cast<int>(lookup_orientation_sine_quantized_abs(
                                             static_cast<float>(6 * time_counter_144)) *
                                         255.0));
                    if (6*time_counter_144 >= 180) {
                        retire();
                        return;
                    }
                }
                { if (advance_frame()) retire(); return; }
            }
        }
    case UdongeObjectUnderSenseBreak:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                if ((owner_398->action_id_13c != UdongeSkillUnderSenseBreak &&
                     owner_398->action_id_13c != UdongeSkillUnderSenseBreak + SkillStrong) ||
                    owner_398->sequence_index_13e > 1) {
                    retire();
                    return;
                }
                position_relative(0, 120);
                if (time_counter_144%5 == 0) {
                    float packet[3] = {
                        0.0f, 0.0f, 1.0f
                    }
                    ;
                    spawn_unparented(UdongeObjectUnderSenseBreak, x_ec, y_f0, facing_104, 1, packet, 3);
                }
                if (time_counter_144%8 == 0) {
                    float packet[3] = {
                        RF(360), 0.0f, 3.0f
                    }
                    ;
                    spawn_parented(
                        UdongeObjectUnderSenseBreak, x_ec, y_f0,
                        static_cast<unsigned char>(
                            1 - 2 * (static_cast<unsigned>(selector_random_roll(100)) > 50u)),
                        1, packet, 3);
                }
                if (field_190 != 0 && ++word_36c >= 4) {
                    word_36c = 0;
                    field_190 = 0;
                }
            }
            if (sequence_index_13e == 1) {
                rotation_12c += 10.0;
                scale_x_11c += 0.2f;
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 25) {
                    color_a_113 -= 25;
                    color_g_111 -= 25;
                    color_b_110 -= 25;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 2) {
                scale_x_11c += 0.02f;
                scale_y_120 = scale_x_11c;
                color_a_113 = static_cast<unsigned char>(static_cast<int>(
                    lookup_orientation_sine_quantized_abs(static_cast<float>(6 * time_counter_144)) *
                    255.0));
                if (6*time_counter_144 >= 180) {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 3) {
                if (related_39c) {
                                        x_ec = related_39c->x_ec;
                    y_f0 = related_39c->y_f0;
                }
                rotation_12c += 2.0;
                scale_x_11c += 0.1f;
                scale_y_120 *= 0.95f;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_b_110 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            { if (advance_frame()) retire(); return; }
        }
    case UdongeObjectDisbeliefAspect:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
            case 1:
                {
                                        if (owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0) {
                                            if (owner_398->action_id_13c == UdongeSkillDisbeliefAspect ||
                                                owner_398->action_id_13c == UdongeSkillDisbeliefAspect + SkillStrong)
                                                word_36c = 1;
                    }
                    if (word_36c == 0) {
                        if (emit_repeated(0, 3, 5)) {
                            retire();
                            return;
                        }
                        if (sequence_index_13e == 1 && frame_index_140 >= 18) {
                            if (color_a_113 >= 10) {
                                color_a_113 -= 10;
                            } else {
                                retire();
                                return;
                            }
                        }
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    } else {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                            return;
                        }
                        retire();
                        return;
                    }
                    break;
                }
            case 2:
            case 3:
                {
                                        if (owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0) {
                                            if (owner_398->action_id_13c == UdongeSkillDisbeliefAspect ||
                                                owner_398->action_id_13c == UdongeSkillDisbeliefAspect + SkillStrong)
                                                word_36c = 1;
                    }
                    if (word_36c == 0) {
                        if (emit_repeated(0, 3, 5)) {
                            retire();
                            return;
                        }
                        if (sequence_index_13e == 3 && frame_index_140 >= 20) {
                            if (color_a_113 >= 10) {
                                color_a_113 -= 10;
                            } else {
                                retire();
                                return;
                            }
                        }
                        velocity_y_f8 -= gravity_100;
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = y_f0+velocity_y_f8;
                    } else {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                            return;
                        }
                        retire();
                        return;
                    }
                    break;
                }
            case 4:
            case 5:
                {
                                        if (owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0) {
                                            if (owner_398->action_id_13c == UdongeSkillDisbeliefAspect ||
                                                owner_398->action_id_13c == UdongeSkillDisbeliefAspect + SkillStrong)
                                                word_36c = 1;
                    }
                    if (word_36c == 0) {
                        if (emit_repeated(0, 3, 5)) {
                            retire();
                            return;
                        }
                        if (sequence_index_13e == 5) {
                            if (word_374 == 3 || (word_374 >= 4 && word_36e >= 1)) word_36c = 1;
                        }
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    } else {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 6:
            case 7:
                {
                                        if (owner_398->sequence_index_13e == 0 && owner_398->frame_index_140 == 0) {
                                            if (owner_398->action_id_13c == UdongeSkillDisbeliefAspect ||
                                                owner_398->action_id_13c == UdongeSkillDisbeliefAspect + SkillStrong)
                                                word_36c = 1;
                    }
                    if (word_36c == 0) {
                        if (emit_repeated(0, 3, 5)) {
                            retire();
                            return;
                        }
                        if (sequence_index_13e == 7) {
                            if (word_374 == 3 || (word_374 >= 4 && word_36e >= 1)) word_36c = 1;
                        }
                        velocity_y_f8 -= gravity_100;
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = y_f0+velocity_y_f8;
                    } else {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 8:
                {
                    if (emit_repeated(0, 0, 3)) {
                        retire();
                        return;
                    }
                                        params_35c[1] -= 0.5;
                    if (params_35c[1] < 3.0f) params_35c[1] = 3.0f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    if (time_counter_144 > 120 || field_190 != 0) {
                        for (count = 0; count < 5; ++count) {
                            float packet[3] = {
                                RF(360), static_cast<float>(static_cast<unsigned>(selector_random_roll(15)+10)), 2.0f
                            }
                            ;
                            spawn_unparented(
                                UdongeObjectShotB, x_ec, y_f0, facing_104, 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            case 9:
                {
                if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
                    sequence_index_13e == 0)
                    replace_secondary(991, 15.0f, 10, 1, 2);
                if (emit_repeated(0, 3, 5)) {
                    retire();
                    return;
                }
                    params_35c[1] += 0.25;
                    turn_heading(0.0f, 0.2f, 100.0f);
                                        rotation_12c = params_35c[0];
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    if (time_counter_144%4 == 0) {
                        float packet[3] = {
                            rotation_12c, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(UdongeObjectShotC, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                    }
                    x_ec = velocity_x_f4*facing_104+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                    advance_six(0);
                    if (field_190 != 0 || time_counter_144 >= 180) {
                        owner_398->dispatch_character_wave_handle(4);
                        float packet[3] = {
                            0.0f, 0.0f, 10.0f
                        }
                        ;
                        spawn_unparented(UdongeObjectDisbeliefAspect, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        packet[2] = 5.0f;
                        spawn_unparented(UdongeObjectShotC, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        spawn_unparented(UdongeObjectShotC, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        packet[2] = 6.0f;
                        spawn_unparented(UdongeObjectShotC, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        spawn_unparented(UdongeObjectShotC, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 10:
                if (frame_index_140 == 0) {
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += 0.2f;
                        scale_y_120 += 0.2f;
                        if (scale_x_11c >= 1.0f) {
                            scale_x_11c = 1.0f;
                            scale_y_120 = 1.0f;
                            byte_194 = 4;
                            word_36e = 1;
                        }
                    }
                    if (word_36e == 1) {
                        float variation = static_cast<float>((time_counter_144%2)*static_cast<double>(0.1f));
                        scale_x_11c = static_cast<float>(variation+1.0);
                        scale_y_120 = scale_x_11c;
                    }
                    advance_six(0);
                    if (field_190 != 0 && byte_194 > 0 && ++word_36c > 5) {
                        word_36c = 0;
                        field_190 = 0;
                    }
                    if (byte_194 == 0 && scale_x_11c >= 1.0f) {
                        frame_index_140 = 1;
                        frame_timer_142 = 0;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c -= 0.1f;
                    scale_y_120 -= 0.1f;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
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
                velocity_x_f4 *= 0.2f;
                velocity_y_f8 = 0.2f*velocity_y_f8;
                gravity_100 = 0.05f;
            }
            if (sequence_index_13e == 1 && frame_timer_142 == 0) {
                if (frame_index_140 == 2 || frame_index_140 == 5 || frame_index_140 == 8 || frame_index_140 == 11 ||
                    frame_index_140 == 14 || frame_index_140 == 17 || frame_index_140 == 20) {
                    field_380 = 0.0f;
                    field_380 = static_cast<float>(RF(9)-4.0+field_380);
                    float packet[3] = {
                        field_380, 25.0f, 8.0f
                    }
                    ;
                    spawn_unparented(
                        UdongeObjectDisbeliefAspect, static_cast<float>(56 * facing_104 + x_ec),
                        static_cast<float>(y_f0 + 106.0), facing_104, 1,
                        packet, 3);
                    packet[2] = 1.0f;
                    spawn_unparented(
                        UdongeObjectShotB, static_cast<float>(56 * facing_104 + x_ec),
                        static_cast<float>(y_f0 + 106.0), facing_104, 1,
                        packet, 3);
                }
                if (word_374 == 0 && frame_timer_142 == 0 && frame_index_140 == 12) {
                    set_sequence_frame(21);
                    return;
                }
                if (word_374 == 1 && frame_timer_142 == 0 && frame_index_140 == 15) {
                    set_sequence_frame(21);
                    return;
                }
                if (word_374 <= 3 && frame_timer_142 == 0 && frame_index_140 == 18) {
                    set_sequence_frame(21);
                    return;
                }
            }
            if (sequence_index_13e == 3 && frame_timer_142 == 0) {
                if (frame_index_140 == 4 || frame_index_140 == 7 || frame_index_140 == 10 ||
                    frame_index_140 == 13 || frame_index_140 == 16 || frame_index_140 == 19 || frame_index_140 == 22) {
                    field_380 = 30.0f;
                    field_380 = static_cast<float>(RF(9)-4.0+field_380);
                    float packet[3] = {
                        field_380, 25.0f, 8.0f
                    }
                    ;
                    spawn_unparented(
                        UdongeObjectDisbeliefAspect, static_cast<float>(56 * facing_104 + x_ec),
                        static_cast<float>(y_f0 + 100.0), facing_104, 1,
                        packet, 3);
                    packet[2] = 1.0f;
                    spawn_unparented(
                        UdongeObjectShotB, static_cast<float>(56 * facing_104 + x_ec),
                        static_cast<float>(y_f0 + 100.0), facing_104, 1,
                        packet, 3);
                }
                if (word_374 == 0 && frame_timer_142 == 0 && frame_index_140 == 14) {
                    set_sequence_frame(23);
                    return;
                }
                if (word_374 == 1 && frame_timer_142 == 0 && frame_index_140 == 17) {
                    set_sequence_frame(23);
                    return;
                }
                if (word_374 <= 3 && frame_timer_142 == 0 && frame_index_140 == 20) {
                    set_sequence_frame(23);
                    return;
                }
            }
            if (sequence_index_13e == 4 && frame_timer_142 == 0 && frame_index_140 == 4) {
                field_380 = -atan2_degrees(
                    target_170->y_f0 - y_f0,
                    static_cast<float>((target_170->x_ec - x_ec) * facing_104));
                if (field_380 < -10.0) field_380 = -10.0f;
                if (field_380 > 10.0) field_380 = 10.0f;
                float packet[3] = {
                    field_380, 5.0f, 9.0f
                }
                ;
                spawn_unparented(UdongeObjectDisbeliefAspect, static_cast<float>(72 * facing_104 + x_ec),
                                                static_cast<float>(y_f0 + 95.0), facing_104, 1,
                                                packet, 3);
                packet[2] = 4.0f;
                spawn_unparented(UdongeObjectShotC, static_cast<float>(72 * facing_104 + x_ec),
                                                static_cast<float>(y_f0 + 95.0), facing_104, 1,
                                                packet, 3);
                owner_398->dispatch_character_wave_handle(3);
            }
            if (sequence_index_13e == 5 && word_374 >= 4 && time_counter_144 >= 4 && word_36e == 0) {
                select_sequence(4);
                ++word_36e;
                return;
            }
            if (sequence_index_13e == 6 && frame_timer_142 == 0 && frame_index_140 == 4) {
                field_380 = -atan2_degrees(
                    target_170->y_f0 - y_f0,
                    static_cast<float>((target_170->x_ec - x_ec) * facing_104));
                if (field_380 < 20.0) field_380 = 20.0f;
                if (field_380 > 50.0) field_380 = 50.0f;
                float packet[3] = {
                    field_380, 5.0f, 9.0f
                }
                ;
                spawn_unparented(UdongeObjectDisbeliefAspect, static_cast<float>(64 * facing_104 + x_ec),
                                                static_cast<float>(y_f0 + 105.0), facing_104, 1,
                                                packet, 3);
                packet[2] = 4.0f;
                spawn_unparented(UdongeObjectShotC, static_cast<float>(64 * facing_104 + x_ec),
                                                static_cast<float>(y_f0 + 105.0), facing_104, 1,
                                                packet, 3);
                owner_398->dispatch_character_wave_handle(3);
            }
            if (sequence_index_13e == 7 && word_374 >= 4 && time_counter_144 >= 4 && word_36e == 0) {
                select_sequence(6);
                ++word_36e;
            }
            return;
        }
    case UdongeObjectDisorderEye:
        {
            {
                if (field_190 == th123::CollisionClashOverpowered) {
                    retire();
                    return;
                }
                if (sequence_index_13e <= 3) {
                    if (emit_repeated(0, 1, 2)) {
                        retire();
                        return;
                    }
                    x_ec = static_cast<float>(
                        owner_398->x_ec +
                        lookup_orientation_cosine_quantized_abs(params_35c[0]) *
                            (owner_398->field_7dc * static_cast<double>(facing_104)));
                    y_f0 = static_cast<float>(
                        owner_398->y_f0 +
                        lookup_orientation_sine_quantized_abs(params_35c[0]) *
                            (owner_398->field_7dc * static_cast<double>(facing_104)));
                    if (sequence_index_13e == 1 && owner_398->word_7d0 == 1) next_sequence_block();
                    if (sequence_index_13e == 2 && owner_398->word_7d0 >= 20) {
                        next_sequence_block();
                        field_190 = 0;
                        byte_194 = 1;
                    }
                                        if (sequence_index_13e == 3 && owner_398->field_7dc == 0.0f) {
                        retire();
                        return;
                    }
                    if (owner_398->action_id_13c < UdongeSkillDisorderEye ||
                        owner_398->action_id_13c >
                            UdongeSkillDisorderEye + SkillAirborneStrong) {
                        retire();
                        return;
                    }
                }
                if (sequence_index_13e == 5) {
                    field_378 -= 0.1f;
                    if (field_378 < 0.01f) field_378 = 0.01f;
                    scale_x_11c += field_378;
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                { if (advance_frame()) retire(); return; }
            }
        }
    case UdongeObjectDisorderEyeShadow:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 1:
            case 2:
                if (word_36c == 0) {
                    if (owner_398->action_id_13c >= 570 &&
                        owner_398->action_id_13c <= 574 &&
                        owner_398->sequence_index_13e == 1) {
                        x_ec = static_cast<float>(
                            lookup_orientation_cosine_quantized_abs(-params_35c[0]) *
                                owner_398->field_7dc * static_cast<double>(facing_104) +
                            owner_398->x_ec);
                        y_f0 = static_cast<float>(
                            lookup_orientation_sine_quantized_abs(-params_35c[0]) *
                                (owner_398->field_7dc * 0.5) +
                            owner_398->y_f0);
                        if (x_ec < 41.0f) x_ec = 41.0f;
                        if (x_ec > 1239.0f) x_ec = 1239.0f;
                        double y = y_f0;
                        if (stage_surface_height() > y) y_f0 = static_cast<float>(stage_surface_height());
                    } else {
                        word_36c = 1;
                    }
                } else {
                    if (color_a_113 >= 20) {
                        color_a_113 -= 20;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            }
            { if (advance_frame()) retire(); return; }
        }
    case UdongeObjectOwnerShadow:
        {
            field_108 = owner_398->field_108;
            field_10c = owner_398->field_10c;
            rotation_12c = owner_398->rotation_12c;
            x_ec = owner_398->facing_104 * params_35c[1] + owner_398->x_ec;
            y_f0 = owner_398->y_f0;
            facing_104 = owner_398->facing_104;
            field_150 = frame_data_158 = owner_398->frame_data_158;
            apply_current_frame();
            if (word_36c == 0) {
                if (color_a_113 <= 245) color_a_113 += 10;
                else color_a_113 = 255;
                if (owner_398->word_8a8 <= 0) word_36c = 2;
                return;
            }
            if (word_36c == 1) {
                color_a_113 = owner_398->color_a_113;
                if (owner_398->word_8a8 <= 0) word_36c = 2;
                return;
            }
            if (color_a_113 >= 10) {
                color_a_113 -= 10;
                return;
            }
            retire();
            return;
        }
    case UdongeObjectMeleeA:
        {
            if (sequence_index_13e <= 2) {
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                if (color_a_113 > 15) color_a_113 -= 15;
                else retire();
            }
            if (sequence_index_13e == 3) {
                velocity_y_f8 -= 0.3f;
                if (color_a_113 > 15) color_a_113 -= 15;
                else retire();
                x_ec = facing_104*velocity_x_f4+x_ec;
                y_f0 = y_f0+velocity_y_f8;
            }
            if (sequence_index_13e == 4) {
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                if (color_a_113 > 15) color_a_113 -= 15;
                else retire();
            }
            if (sequence_index_13e == 5 || sequence_index_13e == 6) {
                velocity_y_f8 -= 0.5;
                                double next_y = static_cast<double>(velocity_y_f8)+y_f0;
                if (stage_surface_height() >= next_y) {
                    velocity_y_f8 = 0.0f;
                    velocity_x_f4 = 0.0f;
                    y_f0 = stage_surface_height();
                    select_sequence(7);
                    return;
                }
                x_ec = facing_104*velocity_x_f4+x_ec;
                y_f0 = y_f0+velocity_y_f8;
            }
            if (sequence_index_13e >= 5 && sequence_index_13e <= 7) {
                if (color_a_113 > 10) color_a_113 -= 10;
                else retire();
                advance_frame();
            }
            if (sequence_index_13e >= 9 && sequence_index_13e <= 10) {
                if (sequence_index_13e == 10) {
                    if (color_a_113 > 10) color_a_113 -= 10;
                    else retire();
                }
                velocity_x_f4 = params_35c[1];
                x_ec = velocity_x_f4*facing_104+x_ec;
                y_f0 = velocity_y_f8+y_f0;
                advance_frame();
            }
            return;
        }
    case UdongeObjectMeleeB:
        {
            switch (sequence_index_13e) {
            case 1:
            case 2:
                if (owner_398->action_id_13c != FighterAttackFarA && owner_398->action_id_13c != FighterAttackAAA) {
                    retire();
                    return;
                }
                position_relative(0, 0);
                if (sequence_index_13e == 2 && color_a_113 >= 12) {
                    color_a_113 -= 12;
                    color_g_111 -= 12;
                    color_b_110 -= 12;
                }
                if (owner_398->word_196 == 0) {
                    if (advance_frame()) retire();
                }
                return;
            case 3:
            case 4:
                if (owner_398->action_id_13c != FighterAirAttack6A) {
                    retire();
                    return;
                }
                position_relative(0, 0);
                if (sequence_index_13e == 4 && color_a_113 >= 12) {
                    color_a_113 -= 12;
                    color_g_111 -= 12;
                    color_b_110 -= 12;
                }
                if (owner_398->word_196 == 0) {
                    if (advance_frame()) retire();
                }
                return;
            case 5:
            case 6:
                if (owner_398->action_id_13c != FighterDashAttackA && owner_398->action_id_13c != FighterAttackAAAA) {
                    retire();
                    return;
                }
                position_relative(0, 0);
                if (sequence_index_13e == 6) {
                    if (color_a_113 >= 12) {
                        color_a_113 -= 12;
                        color_g_111 -= 12;
                        color_b_110 -= 12;
                    }
                    scale_x_11c *= 0.98f;
                    scale_y_120 = scale_x_11c;
                }
                if (owner_398->word_196 == 0) {
                    if (advance_frame()) retire();
                }
                return;
            case 7:
                if (owner_398->action_id_13c != FighterAirAttack8A) {
                    retire();
                    return;
                }
                position_relative(0, 0);
                if (sequence_index_13e >= 2) {
                    if (color_a_113 >= 12) {
                        color_a_113 -= 12;
                        color_g_111 -= 12;
                        color_b_110 -= 12;
                    }
                    scale_x_11c *= 0.98f;
                    scale_y_120 = scale_x_11c;
                }
            default:
                if (owner_398->word_196 == 0) {
                    if (advance_frame()) retire();
                }
                return;
            }
        }
    case UdongeObjectCorollaVision:
        {
            switch (sequence_index_13e) {
            case 0:
                {
                    if (frame_index_140 == 0) {
                        publish_bounds(
                            static_cast<int>(scale_x_11c * -35.0), static_cast<int>(scale_x_11c * 75.0),
                            static_cast<int>(scale_x_11c * 35.0), static_cast<int>(scale_x_11c * -75.0),
                            static_cast<short>(static_cast<int>(params_35c[0])), 0, 0);
                        scale_x_11c += 0.03f;
                        scale_y_120 = scale_x_11c;
                        advance_six(0);
                        if (field_190 != 0) {
                            if (byte_194 > 0) {
                                if (field_190 == th123::CollisionClashResisted)
                                    word_36c = 4;
                                if (field_190 == th123::CollisionClashInterrupted)
                                    byte_194 = 0;
                                if (++word_36c >= 4) {
                                    word_36c = 0;
                                    field_190 = 0;
                                }
                            } else {
                                next_sequence_frame();
                                return;
                            }
                        }
                    }
                    if (frame_index_140 == 1) {
                                                params_35c[1] -= 0.5;
                        if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                            color_g_111 -= 10;
                            color_b_110 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    motion_004.set_components(params_35c[0], params_35c[1]);
                }
                break;
            case 1:
                {
                    rotation_12c += 6.0;
                    if (!related_39c) {
                        retire();
                        return;
                    }
                    x_ec = static_cast<float>(
                        related_39c->x_ec +
                        lookup_orientation_cosine_quantized_abs(
                            static_cast<float>(params_35c[0] + 6 * time_counter_144)) *
                            static_cast<float>(2 * time_counter_144) * static_cast<double>(0.3f) *
                            facing_104);
                    y_f0 =
                        static_cast<float>(related_39c->y_f0 +
                                           lookup_orientation_sine_quantized_abs(static_cast<float>(
                                               params_35c[0] + 6 * time_counter_144)) *
                                               static_cast<float>(2 * time_counter_144));
                    scale_x_11c = related_39c->scale_x_11c;
                    scale_y_120 = scale_x_11c;
                    if (related_39c->frame_index_140 == 1) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                            color_g_111 -= 10;
                            color_b_110 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    } else if (time_counter_144%10 == 0) {
                        float packet[4] = {
                            params_35c[0], 1.0f, 2.0f, scale_x_11c
                        }
                        ;
                        spawn_unparented(UdongeObjectCorollaVision, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        4);
                    }
                }
                break;
            case 2:
                {
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    scale_x_11c += 0.1f;
                    scale_y_120 += 0.1f;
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
            }
            {
                x_ec = facing_104*velocity_x_f4+x_ec;
                y_f0 = velocity_y_f8+y_f0;
            }
            { if (advance_frame()) retire(); return; }
        }
    case UdongeObjectMindStarmine:
        {
            switch (sequence_index_13e) {
            case 0:
                {
                    rotation_12c = params_35c[0];
                    if (time_counter_144%2 == 0) {
                        float packet[3];
                        packet[0] = static_cast<float>(RF(14)+(params_35c[0]+180.0)-7.0);
                        packet[1] = 10.0f;
                        packet[2] = 3.0f;
                        spawn_unparented(
                            UdongeObjectMindStarmine,
                            static_cast<float>(x_ec - lookup_orientation_cosine_quantized_abs(
                                                                -params_35c[0]) *
                                                                static_cast<float>(35 * facing_104)),
                            static_cast<float>(
                                y_f0 -
                                lookup_orientation_sine_quantized_abs(-params_35c[0]) * 35.0),
                            facing_104, 1, packet, 3);
                    }
                                        params_35c[1] *= 0.95f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    x_ec = velocity_x_f4*facing_104+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                    advance_six(0);
                    if (time_counter_144 >= params_35c[3]) {
                        owner_398->dispatch_character_wave_handle(2);
                        float packet[3] = {
                            0.0f, 0.0f, 1.0f
                        }
                        ;
                        spawn_unparented(UdongeObjectMindStarmine, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        packet[2] = 2.0f;
                        for (count = 0; count < 4; ++count) {
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<float>(RF(50)*static_cast<double>(0.1f))+15.0);
                            spawn_unparented(
                                UdongeObjectMindStarmine, x_ec, y_f0, facing_104, 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 1:
                if (frame_index_140 == 0) {
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += 0.2f;
                        scale_y_120 += 0.2f;
                        if (scale_x_11c >= 1.0f) {
                            scale_x_11c = 1.0f;
                            scale_y_120 = 1.0f;
                            byte_194 = 1;
                            word_36e = 1;
                        }
                    }
                    if (word_36e == 1) {
                        float variation = 0.1f*(time_counter_144%2);
                        scale_x_11c = static_cast<float>(variation+1.0);
                        scale_y_120 = scale_x_11c;
                    }
                    advance_six(0);
                    advance_phase(3);
                    if (time_counter_144 >= 120) {
                        next_sequence_frame();
                        return;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c -= 0.1f;
                    scale_y_120 -= 0.1f;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                {
                                        params_35c[1] -= 0.5;
                    if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    if (time_counter_144 >= 15) {
                        scale_x_11c *= 0.95f;
                        scale_y_120 = scale_x_11c;
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            case 3:
                {
                                        params_35c[1] -= 0.5;
                    if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    scale_x_11c += 0.05f;
                    scale_x_11c = scale_y_120;
                    if (color_a_113 > 20) {
                        color_a_113 -= 20;
                        color_b_110 -= 20;
                        color_g_111 -= 20;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            case 4:
                rotation_12c += 10.0;
                scale_x_11c += 0.25;
                scale_y_120 = scale_x_11c;
                if (color_a_113 > 10) {
                    color_a_113 -= 10;
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                scale_x_11c *= 0.5;
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 2) {
                    retire();
                    return;
                }
                break;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                retire();
                return;
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
            return;
        }
    case UdongeObjectCrownVision:
        {
            switch (sequence_index_13e) {
            case 0:
            case 3:
                {
                    if (frame_index_140 == 0) {
                        publish_bounds(
                            static_cast<int>(scale_x_11c * -35.0), static_cast<int>(scale_x_11c * 75.0),
                            static_cast<int>(scale_x_11c * 35.0), static_cast<int>(scale_x_11c * -75.0),
                            static_cast<short>(static_cast<int>(params_35c[0])), 0, 0);
                        scale_x_11c += 0.2f;
                        if (scale_x_11c >= 4.0f) scale_x_11c = 4.0f;
                        scale_y_120 = scale_x_11c;
                        advance_six(0);
                        if (field_190 != 0) {
                            if (byte_194 <= 0) {
                                next_sequence_frame();
                                return;
                            }
                            if (field_190 == th123::CollisionClashResisted)
                                word_36c = 4;
                            if (field_190 == th123::CollisionClashInterrupted)
                                byte_194 = 0;
                            if (++word_36c >= 4) {
                                word_36c = 0;
                                field_190 = 0;
                            }
                        }
                    }
                    if (frame_index_140 == 1) {
                                                params_35c[1] -= 0.5;
                        if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                            color_g_111 -= 10;
                            color_b_110 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    motion_004.set_components(params_35c[0], params_35c[1]);
                }
                break;
            case 1:
                {
                    rotation_12c += 12.0;
                    if (!related_39c) {
                        retire();
                        return;
                    }
                                        x_ec = related_39c->x_ec;
                    y_f0 = related_39c->y_f0;
                    scale_x_11c = related_39c->scale_x_11c;
                    scale_y_120 = scale_x_11c;
                    if (related_39c->frame_index_140 == 1) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                            color_g_111 -= 10;
                            color_b_110 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    } else if (time_counter_144%5 == 0) {
                        float packet[4] = {
                            params_35c[0], 1.0f, 2.0f, scale_x_11c
                        }
                        ;
                        spawn_unparented(UdongeObjectCrownVision, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        4);
                    }
                }
                break;
            case 2:
                {
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    scale_x_11c += 0.02f;
                    scale_y_120 += 0.02f;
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
            }
            {
                x_ec = facing_104*velocity_x_f4+x_ec;
                y_f0 = velocity_y_f8+y_f0;
            }
            { if (advance_frame()) retire(); return; }
        }
    case UdongeObjectSpell604:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index_13e <= 3 && owner_398->action_id_13c == UdongeSpellAction604) {
                x_ec = static_cast<float>(20*facing_104+owner_398->x_ec);
                y_f0 = static_cast<float>(owner_398->y_f0+145.0);
            }
            if (sequence_index_13e <= 1) {
                rotation_12c = params_35c[1]+rotation_12c;
                if (owner_398->action_id_13c != UdongeSpellAction604) {
                    select_sequence(2);
                    return;
                }
                if (owner_398->sequence_index_13e > 1) {
                    select_sequence(2);
                    return;
                }
                advance_six(0);
                if (field_190 != 0) {
                    if (++word_36c > 3) {
                        word_36c = 0;
                        field_190 = 0;
                    }
                }
                if (time_counter_144 >= 90 || byte_194 <= 0) {
                    next_sequence_block();
                    return;
                }
            }
            if (sequence_index_13e == 3) {
                if (related_39c) {
                    if (related_39c->sequence_index_13e == 2) {
                        retire();
                        return;
                    }
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 4) {
                scale_x_11c += params_35c[1];
                scale_y_120 = scale_x_11c;
                params_35c[1] *= 0.97f;
                if (word_36c == 0) {
                    if (owner_398->action_id_13c == UdongeSpellAction604) {
                        x_ec = static_cast<float>(35*facing_104+owner_398->x_ec);
                        y_f0 = static_cast<float>(owner_398->y_f0+160.0);
                        if (owner_398->sequence_index_13e >= 2) word_36c = 1;
                    }
                } else {
                    if (color_a_113 >= 25) {
                        color_a_113 -= 25;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) retire();
            return;
        }
    case UdongeObjectLunaticRedEyes:
        {
            if (sequence_index_13e <= 1) {
                scale_x_11c += 0.8f;
                scale_y_120 = scale_x_11c;
                if (frame_index_140 >= 2) {
                    if (color_a_113 >= 30) {
                        color_a_113 -= 30;
                        color_g_111 -= 30;
                        color_b_110 -= 30;
                    } else {
                        retire();
                        return;
                    }
                }
                                if (owner_398->action_id_13c == UdongeSpellLunaticRedEyes && sequence_index_13e <= 1) {
                    x_ec = owner_398->x_ec;
                    y_f0 = static_cast<float>(owner_398->y_f0+130.0);
                }
                advance_six(0);
                if (field_190 == th123::CollisionClashResisted && word_36c < 2) {
                    ++word_36c;
                    ++byte_194;
                    field_190 = 0;
                }
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
            return;
        }
    case UdongeObjectDemotivation:
        {
            switch (sequence_index_13e) {
            case 0:
                if (time_counter_144%2 == 0) rotation_12c = RF(360);
                advance_six(0);
                break;
            case 1:
                rotation_12c = RF(360);
                scale_x_11c *= 0.85f;
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 10) {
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
            case 2:
                scale_x_11c += field_378;
                scale_y_120 = scale_x_11c;
                field_378 *= 0.85f;
                if (field_378 <= 0.01f) field_378 = 0.01f;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                    color_g_111 -= 5;
                    color_b_110 -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 3:
            case 4:
            case 5:
            case 6:
                rotation_12c = field_378+rotation_12c;
                field_378 *= 0.97f;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                    color_g_111 -= 5;
                    color_b_110 -= 5;
                } else {
                    retire();
                    return;
                }
                velocity_x_f4 += 0.25;
                velocity_y_f8 *= 0.98f;
                x_ec = facing_104*velocity_x_f4+x_ec;
                y_f0 = y_f0+velocity_y_f8;
                break;
            case 7:
                motion_004.set_components(params_35c[0], params_35c[1]);
                params_35c[1] *= 0.95f;
                if (color_a_113 >= 8) {
                    color_a_113 -= 8;
                    color_g_111 -= 8;
                    color_b_110 -= 8;
                } else {
                    retire();
                    return;
                }
                {
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                }
                break;
            case 8:
                {
                    motion_004.set_components(params_35c[0], params_35c[1]);
                                        params_35c[1] -= 0.5;
                    if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = static_cast<float>(velocity_y_f8*0.25+y_f0);
                    rotation_12c = field_37c+rotation_12c;
                    scale_x_11c += 0.02f;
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
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) {
                float packet[3];
                for (count = 0; count < 10; ++count) {
                    packet[0] = RF(360);
                    packet[1] = static_cast<float>(RF(60)*static_cast<double>(0.1f)+4.0);
                    packet[2] = static_cast<float>(RF(4)+3.0);
                    spawn_unparented(
                        UdongeObjectDemotivation,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) *
                                               (packet[1] * 10.0) * facing_104 +
                                           x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0]) *
                                               (packet[1] * 10.0) +
                                           y_f0),
                        facing_104, 1, packet, 3);
                }
                packet[2] = 7.0f;
                for (count = 0; count < 10; ++count) {
                    packet[0] = RF(360);
                    packet[1] = static_cast<float>(RF(100)*static_cast<double>(0.1f)+6.0);
                    packet[2] = 7.0f;
                    spawn_unparented(UdongeObjectDemotivation, x_ec, y_f0, facing_104, 1, packet, 3);
                }
                if ((field_190 == th123::CollisionHitConfirm ||
                     field_190 == th123::CollisionHitBelowReactionThreshold) &&
                    target_170->byte_7cc != FighterCategoryStoryOpponent) {
                    target_170->apply_guard_crush(500);
                    target_170->word_524 = 360;
                }
            }
            return;
        }
    case UdongeObjectDiscarder:
        {
            switch (sequence_index_13e) {
            case 0:
                if (time_counter_144%2 == 0) rotation_12c = RF(360);
                advance_six(0);
                break;
            case 1:
                rotation_12c = RF(360);
                scale_x_11c *= 0.85f;
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 10) {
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
            case 2:
                scale_x_11c += field_378;
                scale_y_120 = scale_x_11c;
                field_378 *= 0.85f;
                if (field_378 <= 0.01f) field_378 = 0.01f;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                    color_g_111 -= 5;
                    color_b_110 -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 3:
            case 4:
            case 5:
            case 6:
                rotation_12c = field_378+rotation_12c;
                field_378 *= 0.97f;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                    color_g_111 -= 5;
                    color_b_110 -= 5;
                } else {
                    retire();
                    return;
                }
                velocity_x_f4 += 0.35f;
                velocity_y_f8 *= 0.98f;
                x_ec = facing_104*velocity_x_f4+x_ec;
                y_f0 = y_f0+velocity_y_f8;
                break;
            case 7:
                motion_004.set_components(params_35c[0], params_35c[1]);
                params_35c[1] *= 0.95f;
                if (color_a_113 >= 8) {
                    color_a_113 -= 8;
                    color_g_111 -= 8;
                    color_b_110 -= 8;
                } else {
                    retire();
                    return;
                }
                {
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                }
                break;
            case 8:
                {
                    motion_004.set_components(params_35c[0], params_35c[1]);
                                        params_35c[1] -= 0.5;
                    if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = static_cast<float>(velocity_y_f8*0.25+y_f0);
                    rotation_12c = field_37c+rotation_12c;
                    scale_x_11c += 0.02f;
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
            case 9:
                {
                if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 &&
                    sequence_index_13e == 9)
                    replace_secondary(991, 15.0f, 5, 1, 2);
                motion_004.set_components(params_35c[0], params_35c[1]);
                params_35c[1] += 2.5;
                if (params_35c[1] >= 40.0f)
                    params_35c[1] = 40.0f;
                float packet[3] = {static_cast<float>(time_counter_144 * 10.0), 0.0f, 10.0f};
                spawn_unparented(UdongeObjectDiscarder, static_cast<float>(20 * facing_104 + x_ec),
                                                y_f0, facing_104, 1,
                                                packet, 3);
                advance_six(0);
                advance_phase(3);
                if (field_190 != 0) {
                    float explosion[3] = {0.0f, 0.0f, 0.0f};
                    spawn_unparented(UdongeObjectDiscarder, x_ec, y_f0, facing_104, 1,
                                                    explosion,
                                                    3);
                    owner_398->dispatch_character_wave_handle(55);
                    {
                        retire();
                        return;
                    }
                    }
                    if (x_ec < -100.0 || x_ec > 1380.0f || y_f0 < -200.0 || y_f0 > 1280.0) {
                        retire();
                        return;
                    }
                    x_ec = velocity_x_f4*facing_104+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                    break;
                }
            case 10:
                scale_x_11c += 0.1f;
                scale_y_120 = scale_x_11c;
                rotation_12c += 1.0;
                if (color_a_113 > 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 11:
                scale_x_11c *= 0.5;
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 3) {
                    retire();
                    return;
                }
                break;
            case 12:
                motion_004.set_components(params_35c[0], params_35c[1]);
                params_35c[1] *= 0.95f;
                {
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                }
                scale_x_11c += 0.01f;
                scale_y_120 = 0.95f*scale_y_120;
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
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) {
                float packet[3];
                for (count = 0; count < 15; ++count) {
                    packet[0] = RF(360);
                    packet[1] = static_cast<float>(RF(60)*static_cast<double>(0.1f)+4.0);
                    packet[2] = static_cast<float>(RF(5)+4.0);
                    spawn_unparented(
                        UdongeObjectDemotivation,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0]) *
                                               (packet[1] * 10.0) * facing_104 +
                                           x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0]) *
                                               (packet[1] * 10.0) +
                                           y_f0),
                        facing_104, 1, packet, 3);
                }
                packet[2] = 7.0f;
                for (count = 0; count < 10; ++count) {
                    packet[0] = RF(360);
                    packet[1] = static_cast<float>(RF(100)*static_cast<double>(0.1f)+6.0);
                    packet[2] = 7.0f;
                    spawn_unparented(UdongeObjectDemotivation, x_ec, y_f0, facing_104, 1, packet, 3);
                }
                if ((field_190 == th123::CollisionHitConfirm ||
                     field_190 == th123::CollisionHitBelowReactionThreshold) &&
                    target_170->byte_7cc != FighterCategoryStoryOpponent) {
                    target_170->apply_guard_crush(500);
                    target_170->apply_guard_crush(500);
                    target_170->word_524 = 600;
                }
            }
            return;
        }
    case UdongeObjectGasWeaveBall:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                                        double next_y = static_cast<double>(y_f0)+velocity_y_f8;
                    if (stage_surface_height() >= next_y) {
                        float packet[3] = {
                            0.0f, 0.0f, 1.0f
                        }
                        ;
                        spawn_unparented(UdongeObjectGasWeaveBall, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        packet[2] = 3.0f;
                        spawn_unparented(UdongeObjectGasWeaveBall, 640.0f, -200.0f, facing_104, 1, packet, 3);
                        owner_398->dispatch_character_wave_handle(52);
                        {
                            retire();
                            return;
                        }
                    }
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = y_f0+velocity_y_f8;
                    break;
                }
            case 1:
                if (time_counter_144%3 == 0) {
                    float packet[3];
                    packet[0] = static_cast<float>(-70.0-RF(40));
                    packet[1] = static_cast<float>(RF(5)+10.0);
                    packet[2] = 2.0f;
                    spawn_unparented(UdongeObjectGasWeaveBall, x_ec, y_f0, facing_104, 1, packet, 3);
                }
                if (time_counter_144%30 == 0) owner_398->dispatch_character_wave_handle(53);
                if (target_170->health_184 <= 0 || time_counter_144 >= 600) {
                    retire();
                    return;
                }
                break;
            case 2:
                motion_004.set_components(params_35c[0], params_35c[1]);
                scale_x_11c += 0.1f;
                scale_y_120 = scale_x_11c;
                rotation_12c = field_378+rotation_12c;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                {
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                }
                break;
            case 3:
                if (word_36c == 0) {
                    if (color_a_113 <= 250) color_a_113 += 5;
                    else color_a_113 = 255;
                                        if (target_170->y_f0 <= 200.0) {
                        if (target_170->health_184 >= 3) target_170->health_184 -= 2;
                    }
                    if (target_170->health_184 <= 0 || time_counter_144 >= 600) word_36c = 1;
                }
                if (word_36c == 1) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                scale_y_120 =
                    static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(
                                           static_cast<double>(time_counter_144) + time_counter_144)) *
                                           0.1f +
                                       3.0);
                break;
            }
            { if (advance_frame()) retire(); return; }
        }
    case UdongeObjectKokushiMusouPill:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                if (time_counter_144 == 0) {
                    float packet[3] = {
                        0.0f, 0.0f, 2.0f
                    }
                    ;
                    spawn_unparented(UdongeObjectKokushiMusouPill, x_ec, y_f0, facing_104, 1, packet, 3);
                }
                if (time_counter_144 == 0 || time_counter_144 == 10 || time_counter_144 == 20) {
                    float packet[3] = {
                        0.0f, 0.0f, 1.0f
                    }
                    ;
                    spawn_unparented(UdongeObjectKokushiMusouPill, x_ec, y_f0, facing_104, 1, packet, 3);
                }
                if (time_counter_144%5 == 0 && time_counter_144 >= 15) {
                    float packet[3] = {
                        0.0f, 0.0f, 3.0f
                    }
                    ;
                    spawn_unparented(
                        UdongeObjectKokushiMusouPill, static_cast<float>(RF(200) + (owner_398->x_ec - 100.0)),
                        static_cast<float>(RF(200) + (owner_398->y_f0 + 50.0)), facing_104,
                        1, packet, 3);
                }
                scale_x_11c *= 0.9f;
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 30) color_a_113 -= 30;
                else color_a_113 = 0;
                if (time_counter_144 >= 50) {
                    retire();
                    return;
                }
                break;
            case 1:
                rotation_12c += 5.0;
                scale_x_11c += 0.05f;
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 2:
                scale_x_11c += 0.2f;
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                } else {
                    retire();
                    return;
                }
                break;
            case 3:
                scale_x_11c *= 0.9f;
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 30) {
                    color_a_113 -= 30;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
                position_relative(0, static_cast<int>(field_378));
                field_378 += 8.0;
                if (color_a_113 >= 6) {
                    color_a_113 -= 6;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                scale_y_120 += 0.05f;
                scale_x_11c *= 0.995f;
                if (color_a_113 >= 6) {
                    color_a_113 -= 6;
                } else {
                    retire();
                    return;
                }
                break;
            case 6:
                if (time_counter_144 >= 2) byte_194 = 0;
                scale_x_11c *= 0.98f;
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 6) {
                    color_b_110 -= 6;
                    color_r_112 -= 6;
                    color_a_113 -= 6;
                } else {
                    retire();
                    return;
                }
                break;
            case 7:
            case 8:
                scale_x_11c += 0.2f;
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 6) {
                    color_b_110 -= 6;
                    color_r_112 -= 6;
                    color_a_113 -= 6;
                } else {
                    retire();
                    return;
                }
                break;
            case 10:
                {
                                        params_35c[1] *= 0.95f;
                    rotation_12c = field_378+rotation_12c;
                    field_378 *= 0.99f;
                    scale_x_11c += 0.01f;
                    scale_y_120 = scale_x_11c;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    if (color_a_113 >= 6) {
                        color_b_110 -= 6;
                        color_r_112 -= 6;
                        color_a_113 -= 6;
                    } else {
                        retire();
                        return;
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            }
            { if (advance_frame()) retire(); return; }
        }
    case UdongeObjectSpell610:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                if (time_counter_144%2 == 0) rotation_12c = RF(360);
                if (word_36e == 0) {
                    if (field_190 == th123::CollisionHitConfirm ||
                        field_190 == th123::CollisionHitBelowReactionThreshold) {
                        word_36e = 1;
                        owner_398->word_8b0 = 360;
                    }
                }
                if (owner_398->action_id_13c != UdongeSpellAction610) {
                    retire();
                    return;
                }
                if (owner_398->sequence_index_13e > 1) {
                    retire();
                    return;
                }
                position_relative(0, 120);
                if (time_counter_144%2 == 0 && time_counter_144 <= 20) {
                    float packet[3] = {
                        RF(360), 50.0f, 1.0f
                    }
                    ;
                    spawn_unparented(UdongeObjectSpell610, x_ec, y_f0, facing_104, 1, packet, 3);
                }
                if (time_counter_144%8 == 0) {
                    float packet[3] = {
                        RF(360), 0.0f, 3.0f
                    }
                    ;
                    spawn_parented(UdongeObjectSpell610, x_ec, y_f0,
                                   static_cast<unsigned char>(1 - (R(100) > 50) * 2), 1, packet, 3);
                }
                if (field_190 != 0) {
                    if (++word_36c >= 4) {
                        word_36c = 0;
                        field_190 = 0;
                    }
                }
            }
            if (sequence_index_13e == 1) {
                if (time_counter_144%2 == 0) rotation_12c = RF(360);
                scale_x_11c = static_cast<float>(RF(50)*static_cast<double>(0.01f)+0.75);
                scale_y_120 = scale_x_11c;
                params_35c[0] += RF(80)-40.0;
                params_35c[1] = static_cast<float>(RF(200)+40.0);
                motion_004.set_components(params_35c[0], params_35c[1]);
                if (word_36c >= 7) {
                    word_36c -= 7;
                    set_secondary_alpha(static_cast<unsigned char>(word_36c));
                } else {
                    retire();
                    return;
                }
                x_ec = facing_104*velocity_x_f4+x_ec;
                y_f0 = velocity_y_f8+y_f0;
            }
            if (sequence_index_13e == 2) {
                scale_x_11c += params_35c[1];
                params_35c[1] -= 0.05f;
                if (params_35c[1] <= 0.02f) params_35c[1] = 0.02f;
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 6) {
                    color_a_113 -= 6;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 3) {
                if (related_39c) {
                    x_ec = related_39c->x_ec;
                    y_f0 = related_39c->y_f0;
                }
                rotation_12c += 4.0;
                scale_x_11c += 0.1f;
                scale_y_120 *= 0.95f;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_b_110 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            { if (advance_frame()) retire(); return; }
        }
    case UdongeObjectSpell611:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            if (owner_398->health_184 <= 0) {
                select_sequence(2);
                return;
            }
            if (sequence_index_13e == 0) {
                field_378 += 5.0;
                if (field_378 > 90.0f) field_378 = 90.0f;
                scale_x_11c = lookup_orientation_sine_quantized_abs(field_378) * params_35c[0];
                scale_y_120 = scale_x_11c;
                if (field_378 >= 90.0f) {
                    next_sequence_block();
                    return;
                }
            }
            if (sequence_index_13e == 1) {
                if (time_counter_144%15 == 0) {
                    float packet[3] = {
                        params_35c[0], 0.0f, 3.0f
                    }
                    ;
                    spawn_unparented(UdongeObjectSpell611, x_ec, y_f0, facing_104, 1, packet, 3);
                }
                if (color_a_113 >= 10) color_a_113 -= 10;
                else color_a_113 = 0;
                if (owner_398->word_8b2 <= 0) {
                    next_sequence_block();
                    return;
                }
            }
            if (sequence_index_13e == 2) {
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 3) {
                scale_x_11c += 0.02f;
                scale_y_120 = scale_x_11c;
                color_a_113 = static_cast<unsigned char>(static_cast<int>(
                    lookup_orientation_sine_quantized_abs(static_cast<float>(6 * time_counter_144)) *
                    255.0));
                if (6*time_counter_144 >= 180) {
                    retire();
                    return;
                }
            }
            { if (advance_frame()) retire(); return; }
        }
    case UdongeStoryObjectObsessioner:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (owner_398->health_184 <= 0) {
                        retire();
                        return;
                    }
                    if (time_counter_144 == 0) {
                        float packet[3] = {
                            params_35c[0], 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented(UdongeStoryObjectObsessioner, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                    }
                    if (time_counter_144%4 == 0) {
                        float packet[3];
                        packet[0] = static_cast<float>(RF(14)+(params_35c[0]+180.0)-7.0);
                        packet[1] = 10.0f;
                        packet[2] = 3.0f;
                        spawn_unparented(
                            UdongeStoryObjectObsessioner,
                            static_cast<float>(x_ec - lookup_orientation_cosine_quantized_abs(
                                                                -params_35c[0]) *
                                                                static_cast<float>(35 * facing_104)),
                            static_cast<float>(
                                y_f0 -
                                lookup_orientation_sine_quantized_abs(-params_35c[0]) * 35.0),
                            facing_104, 1, packet, 3);
                    }
                                        params_35c[1] -= 1.0;
                    if (params_35c[1] <= 4.0f) params_35c[1] = 4.0f;
                    turn_heading(0.0f, 1.0f, 100.0f);
                    rotation_12c = params_35c[0];
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    x_ec = velocity_x_f4*facing_104+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                    advance_six(0);
                    advance_phase(4);
                    if (health_184 <= -600) {
                        float packet[3] = { 0.0f, 0.0f, 6.0f };
                        spawn_unparented(UdongeStoryObjectObsessioner, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        packet[2] = 7.0f;
                        spawn_unparented(UdongeStoryObjectObsessioner, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        retire();
                        return;
                    } else {
                        if (field_190 == 0 && time_counter_144 < 300) break;
                        owner_398->dispatch_character_wave_handle(6);
                        float packet[3] = { 0.0f, 0.0f, 1.0f };
                        spawn_unparented(UdongeStoryObjectObsessioner, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        packet[2] = 2.0f;
                        for (count = 0; count < 3; ++count) {
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<float>(RF(50)*static_cast<double>(0.1f))+15.0);
                            spawn_unparented(
                                UdongeStoryObjectObsessioner, x_ec, y_f0, facing_104, 1,
                                packet, 3);
                        }
                        packet[2] = 6.0f;
                        spawn_unparented(UdongeStoryObjectObsessioner, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        packet[2] = 7.0f;
                        spawn_unparented(UdongeStoryObjectObsessioner, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                        retire();
                        return;
                    }
                }
            case 1:
                if (frame_index_140 == 0) {
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += 0.2f;
                        scale_y_120 += 0.2f;
                        if (scale_x_11c >= 1.0f) {
                            scale_x_11c = 1.0f;
                            scale_y_120 = 1.0f;
                            byte_194 = 4;
                            word_36e = 1;
                        }
                    }
                    if (word_36e == 1) {
                        float variation = static_cast<float>((time_counter_144%2)*static_cast<double>(0.1f));
                        scale_x_11c = static_cast<float>(variation+1.0);
                        scale_y_120 = scale_x_11c;
                    }
                    advance_six(0);
                    if (field_190 != 0) {
                        if (field_190 == th123::CollisionClashInterrupted ||
                            field_190 == th123::CollisionClashResisted)
                            word_36c = 5;
                        if (byte_194 > 0 && ++word_36c > 5) {
                            word_36c = 0;
                            field_190 = 0;
                        }
                    }
                    if (byte_194 == 0 && scale_x_11c >= 1.0f) {
                        frame_index_140 = 1;
                        frame_timer_142 = 0;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c -= 0.1f;
                    scale_y_120 -= 0.1f;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                {
                                        params_35c[1] -= 0.5;
                    if (params_35c[1] < 0.5f) params_35c[1] = 0.5f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    if (time_counter_144 >= 15) {
                        scale_x_11c *= 0.95f;
                        scale_y_120 = scale_x_11c;
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            case 3:
                {
                                        params_35c[1] -= 0.25;
                    if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    // Both writes are present at5D68A2/5D68AE; do not silently repair the target's overwrite.
                    scale_x_11c += 0.05f;
                    scale_x_11c = scale_y_120;
                    if (color_a_113 > 15) {
                        color_a_113 -= 15;
                        color_b_110 -= 15;
                        color_g_111 -= 15;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            case 4:
                rotation_12c += 10.0;
                scale_x_11c += 0.25;
                scale_y_120 = scale_x_11c;
                if (color_a_113 > 10) {
                    color_a_113 -= 10;
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                scale_x_11c *= 0.5;
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 2) {
                    retire();
                    return;
                }
                break;
            case 6:
                rotation_12c = field_378+rotation_12c;
                field_378 *= 0.9f;
                scale_x_11c += field_37c;
                scale_y_120 = scale_x_11c;
                field_37c *= 0.95f;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 7:
                rotation_12c -= field_378;
                field_378 *= 0.95f;
                scale_x_11c += field_37c;
                scale_y_120 = scale_x_11c;
                field_37c *= 0.85f;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 8:
                {
                                        params_35c[1] *= 0.95f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    if (color_a_113 >= 4) {
                        color_a_113 -= 4;
                    } else {
                        retire();
                        return;
                    }
                    rotation_12c = field_378+rotation_12c;
                    field_378 *= 0.9f;
                    scale_x_11c += 0.005f;
                    scale_y_120 = scale_x_11c;
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = static_cast<float>(velocity_y_f8*0.25+y_f0);
                    break;
                }
            }
            { if (advance_frame()) retire(); return; }
        }
    case 910:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 1:
                scale_x_11c -= 0.1f;
                scale_y_120 -= 0.1f;
                break;
            case 2:
                {
                    scale_x_11c -= 0.01f;
                    scale_y_120 -= 0.01f;
                    if (scale_x_11c < 0.5 || time_counter_144 > 10) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (scale_x_11c <= 0.0 || color_a_113 <= 0) {
                        retire();
                        return;
                    }
                                        params_35c[1] -= 1.25;
                    if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            case 3:
                {
                    if (!related_39c) {
                        retire();
                        return;
                    }
                    facing_104 = related_39c->facing_104;
                    x_ec =
                        static_cast<float>(related_39c->facing_104 * related_39c->velocity_x_f4 +
                                           related_39c->x_ec);
                    y_f0 = related_39c->velocity_y_f8+related_39c->y_f0;
                    rotation_12c = related_39c->rotation_12c;
                    color_a_113 = related_39c->color_a_113;
                    break;
                }
            case 4:
                {
                    if (owner_398->health_184 <= 0) {
                        retire();
                        return;
                    }
                    if (owner_398->word_89a > 0) {
                        byte_194 = 1;
                        if (color_a_113 < 245) color_a_113 += 10;
                        else color_a_113 = 255;
                    } else {
                        byte_194 = 0;
                        if (color_a_113 > 68) color_a_113 -= 10;
                        else color_a_113 = 64;
                    }
                                        params_35c[1] -= 0.5;
                    if (params_35c[1] < 4.0f) params_35c[1] = 4.0f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    if (time_counter_144 > 420 || field_190 != 0) {
                        for (count = 0; count < 3; ++count) {
                            float packet[3];
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(15)+10));
                            packet[2] = 2.0f;
                            spawn_unparented(
                                910, x_ec, y_f0, facing_104, 1,
                                packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0) {
                if (frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
                if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) retire();
            }
            return;
        }
    case UdongeStoryObjectBluffBarrageA:
        {
            {
                if (field_190 == th123::CollisionClashOverpowered) {
                    retire();
                    return;
                }
                if (owner_398->health_184 <= 0 && sequence_index_13e != 2) {
                    select_sequence(2);
                    return;
                }
                if (sequence_index_13e == 0) {
                    field_378 += 5.0;
                    if (field_378 > 90.0f) field_378 = 90.0f;
                    scale_x_11c = static_cast<float>(lookup_orientation_sine_quantized_abs(field_378)*params_35c[0]);
                    scale_y_120 = scale_x_11c;
                    if (field_378 >= 90.0f) {
                        next_sequence_block();
                        return;
                    }
                }
                if (sequence_index_13e == 1) {
                    double y_squared = square_float_value(static_cast<float>(y_f0-(target_170->y_f0+100.0)));
                    double distance_squared = square_float_value(x_ec-target_170->x_ec)+y_squared;
                    if (square_float_value(static_cast<float>(scale_x_11c*100.0)) > distance_squared) {
                        owner_398->word_89a = 3;
                    }
                    if (time_counter_144%15 == 0) {
                        float packet[3] = {
                            params_35c[0], 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(UdongeStoryObjectBluffBarrageA, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                    }
                    if (color_a_113 >= 10) color_a_113 -= 10;
                    else color_a_113 = 0;
                    if (time_counter_144 >= params_35c[1]) {
                        next_sequence_block();
                        return;
                    }
                    if (g_battle_difficulty != DifficultyEasy) {
                        motion_004.set_components(field_37c, 3.0f);
                        {
                            x_ec = facing_104*velocity_x_f4+x_ec;
                            y_f0 = velocity_y_f8+y_f0;
                        }
                    }
                }
                if (sequence_index_13e == 2) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (sequence_index_13e == 3) {
                    scale_x_11c += 0.02f;
                    scale_y_120 = scale_x_11c;
                    color_a_113 = static_cast<unsigned char>(
                        static_cast<int>(lookup_orientation_sine_quantized_abs(
                                             static_cast<float>(6 * time_counter_144)) *
                                         255.0));
                    if (6*time_counter_144 >= 180) {
                        retire();
                        return;
                    }
                }
                { if (advance_frame()) retire(); return; }
            }
        }
    case UdongeStoryObjectBluffBarrageB:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (frame_index_140 == 0) {
                        if (owner_398->action_id_13c == UdongeBluffBarragePatternB && owner_398->sequence_index_13e <= 1) {
                            x_ec = static_cast<float>(50*facing_104+owner_398->x_ec);
                            y_f0 = static_cast<float>(owner_398->y_f0+110.0);
                            if (params_35c[1] == 0.0f) rotation_12c = owner_398->field_89c;
                            else rotation_12c = -owner_398->field_89c;
                            scale_y_120 =
                                static_cast<float>(lookup_orientation_sine_quantized_abs(
                                                       static_cast<float>(10 * time_counter_144)) *
                                                       0.5 +
                                                   static_cast<double>(0.6f));
                        } else {
                            next_sequence_frame();
                            return;
                        }
                    } else {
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
                }
            case 1:
                {
                    scale_x_11c = 1.0f;
                    scale_y_120 = 1.0f;
                    if (field_190 != 0 && ++word_36c >= 3) {
                        word_36c = 0;
                        field_190 = 0;
                    }
                    if (time_counter_144%5 == 0) {
                        float packet[3] = { RF(360), 0.0f, 2.0f };
                        spawn_unparented(UdongeObjectEyesightCleaning, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                    }
                    if (byte_194 <= 0 || time_counter_144 >= 30 ||
                        owner_398->action_id_13c < UdongeSkillEyesightCleaning ||
                        owner_398->action_id_13c > UdongeSkillEyesightCleaning + SkillAirborneStrong) {
                        retire();
                        return;
                    }
                    break;
                }
            case 2:
                rotation_12c += 20.0;
                scale_x_11c += 0.1f;
                scale_y_120 += 0.1f;
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                    color_g_111 -= 20;
                    color_b_110 -= 20;
                    break;
                }
                retire();
                return;
            case 3:
                {
                if ((owner_398->action_id_13c == UdongeSkillEyesightCleaning ||
                     owner_398->action_id_13c == UdongeSkillEyesightCleaning + SkillStrong) &&
                    owner_398->sequence_index_13e == 2) {
                    x_ec = static_cast<float>(50 * facing_104 + owner_398->x_ec);
                    y_f0 = static_cast<float>(owner_398->y_f0 + 110.0);
                    break;
                }
                if ((owner_398->action_id_13c != UdongeSkillEyesightCleaning + SkillAirborne &&
                     owner_398->action_id_13c != UdongeSkillEyesightCleaning + SkillAirborneStrong) ||
                    owner_398->sequence_index_13e != 2) {
                    retire();
                    return;
                }
                    x_ec = static_cast<float>(50*facing_104+owner_398->x_ec);
                    y_f0 = static_cast<float>(owner_398->y_f0+140.0);
                    break;
                }
            case 4:
                {
                    if (owner_398->action_id_13c == UdongeBluffBarragePatternB && owner_398->sequence_index_13e <= 1) {
                        x_ec = static_cast<float>(50*facing_104+owner_398->x_ec);
                        y_f0 = static_cast<float>(owner_398->y_f0+110.0);
                    }
                    rotation_12c =
                        static_cast<float>(lookup_orientation_sine_quantized_abs(
                                               static_cast<float>(3 * time_counter_144)) *
                                           (params_35c[1] * owner_398->field_89c));
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                        break;
                    }
                    retire();
                    return;
                }
            }
            if (advance_frame()) retire();
            return;
        }
    case UdongeStoryObjectParallelCross:
        {
            if (field_190 == th123::CollisionClashOverpowered) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 1:
                if (word_36c == 0) {
                    velocity_x_f4 -= 0.25;
                    if (velocity_x_f4 < 1.0f) velocity_x_f4 = 1.0f;
                    velocity_y_f8 -= 0.4f;
                    if (velocity_y_f8 < -3.0f) {
                        select_sequence(3);
                        return;
                    }
                    if (owner_398->health_184 <= 0) word_36c = 1;
                } else {
                    if (color_a_113 > 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (x_ec > 1220.0f && facing_104*static_cast<double>(velocity_x_f4) > 0.0) velocity_x_f4 = 0.0f;
                if (x_ec < 60.0 && facing_104*static_cast<double>(velocity_x_f4) < 0.0) velocity_x_f4 = 0.0f;
                {
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                }
                break;
            case 3:
            case 4:
                if (owner_398->health_184 <= 0) word_36c = 1;
                if (word_36c == 1) {
                    if (color_a_113 > 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (x_ec > 1220.0f && facing_104*static_cast<double>(velocity_x_f4) > 0.0) velocity_x_f4 = 0.0f;
                if (x_ec < 60.0 && facing_104*static_cast<double>(velocity_x_f4) < 0.0) velocity_x_f4 = 0.0f;
                {
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                }
                break;
            case 11:
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 12:
            case 13:
                {
                    if (word_36c == 0) {
                        if (owner_398->health_184 <= 0) word_36c = 1;
                        if (sequence_index_13e == 13) {
                            if (time_counter_144%5 == 0) {
                                float packet[3] = {
                                    field_37c+field_378, 15.0f, 14.0f
                                }
                                ;
                                spawn_unparented(
                                    UdongeStoryObjectParallelCross, static_cast<float>(58 * facing_104 + x_ec),
                                    static_cast<float>(y_f0 + 110.0), facing_104, 1,
                                    packet, 3);
                            }
                            field_37c *= 0.95f;
                        }
                    } else {
                        if (color_a_113 >= 5) {
                            color_a_113 -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (x_ec > 1220.0f && facing_104*static_cast<double>(velocity_x_f4) > 0.0) velocity_x_f4 = 0.0f;
                    if (x_ec < 60.0 && facing_104*static_cast<double>(velocity_x_f4) < 0.0) velocity_x_f4 = 0.0f;
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = y_f0+velocity_y_f8;
                                        double next_y = static_cast<double>(y_f0)+velocity_y_f8;
                    if (stage_surface_height() >= next_y) {
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        y_f0 = stage_surface_height();
                        select_sequence(10);
                        return;
                    }
                    break;
                }
            case 14:
                if (owner_398->health_184 <= 0) {
                    retire();
                    return;
                }
                if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                    retire();
                    return;
                }
                if (g_battle_difficulty == DifficultyLunatic) advance_six(0);
                if (field_190 != 0) {
                    for (count = 0; count < 2; ++count) {
                        float packet[3] = {
                            RF(360), static_cast<float>(static_cast<unsigned>(selector_random_roll(15)+10)), 16.0f
                        }
                        ;
                        spawn_unparented(UdongeStoryObjectParallelCross, x_ec, y_f0, facing_104, 1,
                                                        packet,
                                                        3);
                    }
                    {
                        retire();
                        return;
                    }
                }
                {
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                }
                break;
            case 15:
                scale_x_11c -= 0.1f;
                scale_y_120 -= 0.1f;
                break;
            case 16:
                {
                    scale_x_11c -= 0.01f;
                    scale_y_120 -= 0.01f;
                    if (scale_x_11c < 0.5 || time_counter_144 > 10) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (scale_x_11c <= 0.0 || color_a_113 <= 0) {
                        retire();
                        return;
                    }
                                        params_35c[1] -= 1.25;
                    if (params_35c[1] < 1.0f) params_35c[1] = 1.0f;
                    motion_004.set_components(params_35c[0], params_35c[1]);
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            case 17:
                {
                    if (!related_39c) {
                        retire();
                        return;
                    }
                    facing_104 = related_39c->facing_104;
                                        x_ec = related_39c->facing_104*related_39c->velocity_x_f4+related_39c->x_ec;
                    y_f0 = related_39c->velocity_y_f8+related_39c->y_f0;
                    rotation_12c = related_39c->rotation_12c;
                    color_a_113 = related_39c->color_a_113;
                    break;
                }
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 5) {
                select_sequence(12);
                if (facing_104 == 1 && x_ec > target_170->x_ec) {
                    facing_104 = -1;
                    velocity_x_f4 = -velocity_x_f4;
                }
                if (facing_104 == -1 && x_ec < target_170->x_ec) {
                    facing_104 = 1;
                    velocity_x_f4 = -velocity_x_f4;
                }
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 11 && params_35c[3] == 1.0f) {
                owner_398->x_ec = x_ec;
                owner_398->y_f0 = y_f0;
                owner_398->set_action(FighterStoryIdle);
                owner_398->word_81c = 60;
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 13) {
                field_378 = static_cast<float>(50.0-RF(50));
                if (g_battle_difficulty == DifficultyHard || g_battle_difficulty == DifficultyLunatic) field_37c = -30.0f;
                else field_37c = 0.0f;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 16) retire();
            return;
        }
    case 980:
        {
            update_ping_pong_motion();
            { if (advance_frame()) retire(); return; }
        }
    case 998:
        {
            {
                if (owner_398->action_id_13c > FighterCrouchingGuardFirst - 1 &&
                    owner_398->action_id_13c < FighterAirGuard) {
                    if (params_35c[1] == 0.0f) position_relative(30, 80);
                    else position_relative(70, 80);
                }
                if (owner_398->action_id_13c > FighterHitReactionLast &&
                    owner_398->action_id_13c < FighterCrouchingGuardFirst) {
                    if (params_35c[1] == 0.0f) position_relative(20, 130);
                    else position_relative(60, 130);
                }
                if (owner_398->action_id_13c == FighterAirGuard) {
                    if (params_35c[1] == 0.0f) position_relative(30, 150);
                    else position_relative(70, 150);
                }
                scale_x_11c += 0.4f;
                if (scale_x_11c > 4.0f) scale_x_11c = 1.0f;
                scale_y_120 = scale_x_11c;
                if (word_36c == 0) {
                    if (owner_398->action_id_13c < FighterStandingGuardFirst ||
                        owner_398->action_id_13c > FighterAirGuard) {
                        word_36c = 1;
                        if (params_35c[1] == 0.0f) owner_398->byte_7f5 = 0;
                    }
                }
                if (word_36c == 1) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                { if (advance_frame()) retire(); return; }
            }
        }
    default:
        update_default_action();
        return;
    }
}

namespace th105 {
}

} // namespace th123
