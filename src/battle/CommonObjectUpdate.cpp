#include <math.h>

namespace th123 {

float __cdecl lookup_orientation_sine_quantized_abs(float);
float __cdecl lookup_orientation_cosine_quantized_abs(float);
unsigned int __cdecl selector_random_roll(int);

struct CommonInfoManagerView {
    unsigned char pad_000[0x494];
    int field_494;
};

extern CommonInfoManagerView *g_info_manager;

struct CommonObjectMotionView {
    void set_components(float, float);
};

struct CommonObjectAuxView {
    unsigned char pad_000[0xe8];
    float x_e8;
    float y_ec;
    unsigned char pad_0f0[0x8];
    float field_f8;
    float field_fc;
    unsigned char pad_100[0x4];
    signed char facing_104;
};

struct CommonObjectFighterView {
    virtual void vslot_00();
    virtual void vslot_04();
    virtual void set_action(short);

    unsigned char pad_004[0xe8];
    float x_ec;
    float y_f0;
    float vx_f4;
    float vy_f8;
    unsigned char pad_0fc[0x8];
    signed char facing_104;
    unsigned char pad_105[0x37];
    short action_id_13c;
    unsigned char pad_13e[0x46];
    short word_184;
    short word_186;
    int field_188;
    unsigned char pad_18c[0x18];
    float field_1a4;
    float field_1a8;
    unsigned char pad_1ac[0x30e];
    short word_4ba;
    unsigned char pad_4bc[0x2];
    short word_4be;
    unsigned char pad_4c0[0x4];
    unsigned char byte_4c4;
    unsigned char pad_4c5[0x8];
    unsigned char byte_4cd;
    unsigned char pad_4ce[0x37e];
    short word_84c;
    unsigned char pad_84e[0x1c];
    short word_86a;
    unsigned char pad_86c[0x16];
    short word_882;
    short word_884;
    short word_886;
    short word_888;

    float get_ground_y();
    unsigned char check_469ef0();
    unsigned char check_469f10();
    unsigned char check_469f30();
    void publish_layout_scalar(float);
    void dispatch_indexed_event(unsigned int);
};

struct CommonObjectUpdateView {
    virtual void vslot_00();
    virtual void vslot_04();
    virtual void vslot_08();
    virtual void set_sequence(short);
    virtual void vslot_10();
    virtual void next_sequence();
    virtual void vslot_18();
    virtual void set_frame(short);
    virtual void vslot_20();
    virtual void vslot_24();
    virtual void vslot_28();
    virtual void vslot_2c();
    virtual void vslot_30();
    virtual void vslot_34();
    virtual void vslot_38();
    virtual void vslot_3c();
    virtual void vslot_40();
    virtual void spawn_unparented(int, float, float, unsigned char, signed char, const float *, int);

    CommonObjectMotionView motion_004;
    unsigned char pad_005[0xe7];
    float x_ec;
    float y_f0;
    float vx_f4;
    float vy_f8;
    unsigned char pad_0fc[0x4];
    float acc_y_100;
    signed char facing_104;
    unsigned char pad_105[0xb];
    unsigned char color_b_110;
    unsigned char color_g_111;
    unsigned char color_r_112;
    unsigned char alpha_113;
    int blend_mode_114;
    unsigned char color2_b_118;
    unsigned char color2_g_119;
    unsigned char color2_r_11a;
    unsigned char color2_a_11b;
    float scale_x_11c;
    float scale_y_120;
    float rot_x_124;
    float rot_y_128;
    float rot_z_12c;
    unsigned char pad_130[0xc];
    short action_id_13c;
    short sequence_13e;
    short frame_140;
    short frame_timer_142;
    int action_timer_144;
    unsigned char pad_148[0xc];
    CommonObjectAuxView *aux_154;
    unsigned char pad_158[0x18];
    CommonObjectFighterView *target_170;
    unsigned char pad_174[0x1c];
    int hit_result_190;
    unsigned char byte_194;
    unsigned char pad_195[0x1b7];
    int lifetime_34c;
    unsigned char pad_350[0xc];
    float *params_35c;
    short word_360;
    unsigned char pad_362[0x2];
    CommonObjectFighterView *owner_364;
    CommonObjectUpdateView *parent_368;
    short word_36c;
    short word_36e;
    short word_370;
    short word_372;
    short word_374;
    unsigned char pad_376[0x2];
    float field_378;
    float field_37c;
    float field_380;
    float field_384;
    float field_388;
    unsigned char pad_38c[0x8];
    short word_394;

    unsigned char advance_frame_and_dispatch();
    void emit_fighter_effect(int, float, float, unsigned char, int);
    void set_crop_rect(float, float, float, float);
    void publish_layout_scalar(float);
    void dispatch_indexed_event(unsigned int);
    float get_ground_y();
    void attach_aux_object(int);
    void steer_toward_target(float, float, float);

    void update_common_object();
};

void CommonObjectUpdateView::update_common_object()
{
    switch (action_id_13c) {
    case 1002:
        if (owner_364->word_84c > 0 && word_36c == 0) {
            if (alpha_113 < 220)
                alpha_113 += 25;
            else
                alpha_113 = 255;
        } else {
            word_36c = 1;
        }
        if (word_36c == 1) {
            if (alpha_113 > 10)
                alpha_113 -= 10;
            else {
                --lifetime_34c;
                return;
            }
        }
        break;

    case 1006:
        switch (sequence_13e) {
        case 1:
            if (word_36c == 0) {
                if (hit_result_190 != 0) {
                    hit_result_190 = 0;
                    byte_194 = 1;
                }
                if (action_timer_144 >= 360)
                    word_36c = 1;
                x_ec = owner_364->x_ec;
                y_f0 = owner_364->y_f0;
                facing_104 = owner_364->facing_104;
            }
            if (word_36c == 1) {
                byte_194 = 0;
                if (alpha_113 >= 15) {
                    alpha_113 -= 15;
                    color_b_110 -= 15;
                    color_g_111 -= 15;
                } else {
                    --lifetime_34c;
                    return;
                }
            }
            break;
        }
        advance_frame_and_dispatch();
        break;

    case 1007:
        switch (sequence_13e) {
        case 1:
            if (word_36c == 0) {
                steer_toward_target(0.0f, 2.0f, 100.0f);
                params_35c[1] = static_cast<float>(params_35c[1] * static_cast<double>(0.95f));
                if (params_35c[1] <= 1.0f) {
                    word_36c = 1;
                    steer_toward_target(0.0f, 180.0f, 100.0f);
                }
            }
            if (word_36c == 1) {
                steer_toward_target(0.0f, 1.0f, 100.0f);
                params_35c[1] = static_cast<float>(params_35c[1] + 0.25);
            }
            if (action_timer_144 % 3 == 0) {
                float p[3];
                p[0] = 0.0f;
                const float r30 = static_cast<float>(selector_random_roll(30));
                const double d30 = r30;
                p[1] = static_cast<float>(d30 * static_cast<double>(0.1f) + 4.0);
                p[2] = 2.0f;
                spawn_unparented(
                    1007,
                    static_cast<float>(20.0 + x_ec - static_cast<float>(selector_random_roll(40))),
                    static_cast<float>(y_f0 + 20.0 - static_cast<float>(selector_random_roll(40))),
                    static_cast<unsigned char>(facing_104), 1, p, 3);
            }
            motion_004.set_components(params_35c[0], params_35c[1]);
            if (hit_result_190 == 6) {
                ++word_394;
                if (word_394 < 5) {
                    ++byte_194;
                    hit_result_190 = 0;
                }
            }
            if (hit_result_190 != 0) {
                for (int i = 0; i < 6; ++i) {
                    float p[3];
                    p[0] = static_cast<float>(selector_random_roll(360));
                    p[1] = static_cast<float>(static_cast<float>(selector_random_roll(7)) + 4.0);
                    p[2] = 3.0f;
                    spawn_unparented(1007, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, p, 3);
                }
                --lifetime_34c;
                return;
            }
            break;
        case 2:
            vy_f8 = static_cast<float>(vy_f8 + 0.5);
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.98f));
            if (alpha_113 >= 10)
                alpha_113 -= 10;
            else {
                --lifetime_34c;
                return;
            }
            break;
        case 3:
            { const float p1 = params_35c[1]; const double dp1 = p1; params_35c[1] = static_cast<float>(dp1 * static_cast<double>(0.97f)); }
            field_378 = static_cast<float>(field_378 + 0.25);
            motion_004.set_components(params_35c[0], params_35c[1]);
            vy_f8 = field_378 + vy_f8;
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.98f));
            if (alpha_113 >= 10)
                alpha_113 -= 10;
            else {
                --lifetime_34c;
                return;
            }
            break;
        }
        if (x_ec > 1580.0f || x_ec < -300.0f || y_f0 > 1280.0f || y_f0 < -300.0f) {
            --lifetime_34c;
            return;
        }
        x_ec += facing_104 * vx_f4;
        y_f0 += vy_f8;
        advance_frame_and_dispatch();
        if (sequence_13e == 1 && action_timer_144 % 4 == 0)
            scale_y_120 = scale_x_11c = static_cast<float>(static_cast<float>(selector_random_roll(20)) * static_cast<double>(0.01f) + static_cast<double>(0.9f));
        break;

    case 1010:
        switch (sequence_13e) {
        case 1:
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.15f));
            break;
        }
        if (advance_frame_and_dispatch())
            --lifetime_34c;
        break;

    case 1016:
        switch (sequence_13e) {
        case 1:
            if (word_36c == 0) {
                field_378 = static_cast<float>(field_378 + 2.0);
                if (field_378 > 90.0f) {
                    field_378 = 90.0f;
                    byte_194 = 1;
                }
                if (fabsf(x_ec - target_170->x_ec) <= 150.0f &&
                    target_170->y_f0 <= target_170->get_ground_y() &&
                    !target_170->check_469ef0() &&
                    !target_170->check_469f30() &&
                    !target_170->check_469f10() &&
                    target_170->action_id_13c >= 6 &&
                    target_170->action_id_13c <= 299) {
                    target_170->field_1a4 = static_cast<float>(-target_170->vx_f4 * 0.75);
                    target_170->field_1a8 = 10.0f;
                    target_170->word_4be = 100;
                    target_170->set_action(77);
                    target_170->word_4ba = 6000;
                    owner_364->dispatch_indexed_event(1);
                    emit_fighter_effect(2, target_170->x_ec, target_170->y_f0, static_cast<unsigned char>(facing_104), 1);
                    ++word_36e;
                }
                if (fabsf(x_ec - owner_364->x_ec) <= 150.0f &&
                    owner_364->y_f0 <= owner_364->get_ground_y() &&
                    owner_364->action_id_13c <= 299 &&
                    !owner_364->check_469ef0() &&
                    !owner_364->check_469f30() &&
                    !owner_364->check_469f10() &&
                    owner_364->action_id_13c >= 6 &&
                    owner_364->action_id_13c <= 299) {
                    owner_364->field_1a4 = static_cast<float>(-owner_364->vx_f4 * 0.75);
                    owner_364->field_1a8 = 10.0f;
                    owner_364->word_4be = 100;
                    owner_364->set_action(77);
                    owner_364->word_4ba = 6000;
                    owner_364->dispatch_indexed_event(1);
                    emit_fighter_effect(2, owner_364->x_ec, owner_364->y_f0, static_cast<unsigned char>(facing_104), 1);
                    ++word_36e;
                }
                if (hit_result_190 == 6) {
                    ++word_394;
                    ++byte_194;
                    hit_result_190 = 0;
                }
                if (action_timer_144 >= 600 || hit_result_190 != 0 || word_36e >= 3) {
                    word_36c = 1;
                    byte_194 = 0;
                }
                if (action_timer_144 % 60 == 0) {
                    for (float i = 0.0f; i < 12.0f; i += 1.0) {
                        float p[3];
                        p[0] = static_cast<float>(i * 30.0 + static_cast<float>(selector_random_roll(20)));
                        p[1] = static_cast<float>(static_cast<float>(selector_random_roll(30)) * static_cast<double>(0.1f) + 12.0);
                        p[2] = 2.0f;
                        spawn_unparented(
                            1016, x_ec, y_f0, static_cast<unsigned char>(facing_104),
                            static_cast<signed char>(1 - 2 * (lookup_orientation_sine_quantized_abs(-p[0]) > 0.0f)),
                            p, 3);
                    }
                }
                scale_y_120 = scale_x_11c = lookup_orientation_sine_quantized_abs(field_378);
            } else {
                scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.99f));
                if (alpha_113 >= 7)
                    alpha_113 -= 7;
                else {
                    --lifetime_34c;
                    return;
                }
            }
            break;
        case 2:
            if (word_36c == 0) {
                if (alpha_113 <= 245)
                    alpha_113 += 10;
                else {
                    alpha_113 = 255;
                    word_36c = 1;
                }
            } else {
                if (alpha_113 >= 10)
                    alpha_113 -= 10;
                else {
                    --lifetime_34c;
                    return;
                }
            }
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.005f));
            { double rot = rot_z_12c; rot_z_12c = static_cast<float>(rot + field_378); }
            field_378 = static_cast<float>(field_378 * static_cast<double>(0.98f));
            params_35c[1] = static_cast<float>(params_35c[1] * static_cast<double>(0.97f));
            motion_004.set_components(params_35c[0], params_35c[1]);
            x_ec += facing_104 * vx_f4;
            y_f0 = static_cast<float>(vy_f8 * static_cast<double>(0.2f) + y_f0);
            break;
        case 3:
            rot_z_12c += field_378;
            vy_f8 = static_cast<float>(vy_f8 - static_cast<double>(0.2f));
            vx_f4 = static_cast<float>(vx_f4 * static_cast<double>(0.99f));
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.98f));
            if (alpha_113 >= 6) {
                alpha_113 -= 6;
                x_ec += facing_104 * vx_f4;
                y_f0 += vy_f8;
            } else {
                --lifetime_34c;
                return;
            }
            break;
        }
        if (advance_frame_and_dispatch())
            --lifetime_34c;
        break;

    case 1020:
        switch (sequence_13e) {
        case 1:
            vy_f8 = static_cast<float>(vy_f8 - static_cast<double>(0.15f));
            if (word_36c == 0) {
                if (y_f0 - get_ground_y() < 640.0) {
                    owner_364->dispatch_indexed_event(70);
                    word_36c = 1;
                }
            }
            if (y_f0 + vy_f8 <= get_ground_y() && owner_364->byte_4c4 == 0) {
                y_f0 = get_ground_y();
                vy_f8 = 0.0f;
                next_sequence();
                float p[3] = { 0.0f, 0.0f, 7.0f };
                spawn_unparented(1020, 640.0f, y_f0, static_cast<unsigned char>(facing_104), 1, p, 3);
                for (float i = 0.0f; i < 18.0f; i += 1.0) {
                    p[0] = static_cast<float>(i * 20.0 + static_cast<float>(selector_random_roll(10)));
                    p[1] = static_cast<float>(static_cast<float>(selector_random_roll(7)) + 15.0);
                    p[2] = 8.0f;
                    spawn_unparented(
                        1020,
                        static_cast<float>(lookup_orientation_cosine_quantized_abs(p[0]) * (facing_104 * 200) * facing_104 + x_ec),
                        static_cast<float>(lookup_orientation_sine_quantized_abs(-p[0]) * 40.0 + y_f0),
                        static_cast<unsigned char>(facing_104),
                        static_cast<signed char>(1 - 2 * (lookup_orientation_sine_quantized_abs(-p[0]) > 0.0f)),
                        p, 3);
                }
                owner_364->publish_layout_scalar(20.0f);
                owner_364->dispatch_indexed_event(71);
                return;
            }
            if (y_f0 <= -800.0) {
                --lifetime_34c;
                return;
            }
            break;

        case 3:
            if (action_timer_144 >= 60) {
                next_sequence();
                return;
            }
            break;

        case 5:
            vy_f8 -= acc_y_100;
            if (vy_f8 < 0.0f) {
                attach_aux_object(1099);
                aux_154->x_e8 = static_cast<float>(facing_104 * 640 + x_ec);
                aux_154->y_ec = 0.0f;
                aux_154->field_f8 = 40.0f;
                aux_154->field_fc = 20.0f;
                aux_154->facing_104 = facing_104;
            }
            if (y_f0 <= -600.0f) {
                --lifetime_34c;
                return;
            }
            break;

        case 7:
            if (action_timer_144 >= 10) {
                --lifetime_34c;
                return;
            }
            break;

        case 8:
            if (word_36c == 0) {
                if (alpha_113 <= 245)
                    alpha_113 += 10;
                else {
                    alpha_113 = 255;
                    word_36c = 1;
                }
            } else {
                if (alpha_113 >= 6)
                    alpha_113 -= 6;
                else {
                    --lifetime_34c;
                    return;
                }
            }
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.005f));
            { double rot = rot_z_12c; rot_z_12c = static_cast<float>(rot + field_378); }
            field_378 = static_cast<float>(field_378 * static_cast<double>(0.98f));
            params_35c[1] = static_cast<float>(params_35c[1] * static_cast<double>(0.97f));
            motion_004.set_components(params_35c[0], params_35c[1]);
            vy_f8 = static_cast<float>(vy_f8 * static_cast<double>(0.2f));
            break;
        }
        x_ec += facing_104 * vx_f4;
        y_f0 += vy_f8;
        if (advance_frame_and_dispatch())
            --lifetime_34c;
        if (action_timer_144 == 0 && frame_timer_142 == 0 && frame_140 == 0 && sequence_13e == 5) {
            vy_f8 = 10.0f;
            acc_y_100 = 0.5f;
        }
        if (action_timer_144 == 0 && frame_timer_142 == 0 && frame_140 == 0 && sequence_13e == 7) {
            --lifetime_34c;
            return;
        }
        break;

    case 1110:
        switch (sequence_13e) {
        case 0:
            if (word_36c == 0) {
                if (field_37c == 0.0f) {
                    if (alpha_113 <= 235)
                        alpha_113 += 20;
                    else {
                        alpha_113 = 255;
                        field_37c = 1.0f;
                    }
                }
                if (field_37c != 0.0f) {
                    alpha_113 = static_cast<unsigned char>(192 - static_cast<int>(lookup_orientation_cosine_quantized_abs(field_37c) * -63.0));
                    field_37c = static_cast<float>(field_37c + 2.0);
                }
                if (owner_364->byte_4cd != 0) {
                    x_ec = owner_364->x_ec;
                    y_f0 = 0.0f;
                } else {
                    word_36c = 1;
                }
                if (action_timer_144 % 20 == 0) {
                    float p[3] = { 0.0f, 0.0f, 1.0f };
                    spawn_unparented(
                        1110,
                        static_cast<float>(x_ec + 100.0 - static_cast<float>(selector_random_roll(200))),
                        static_cast<float>(y_f0 + 150.0 + static_cast<float>(selector_random_roll(200))),
                        static_cast<unsigned char>(facing_104), 1, p, 3);
                }
            } else {
                scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.98f));
                if (alpha_113 >= 10)
                    alpha_113 -= 10;
                else {
                    --lifetime_34c;
                    return;
                }
            }
            break;
        case 1:
            rot_z_12c += field_378;
            vy_f8 = static_cast<float>(vy_f8 - static_cast<double>(0.1f));
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c * static_cast<double>(0.98f));
            if (word_36c == 0) {
                if (alpha_113 <= 235)
                    alpha_113 += 20;
                else {
                    alpha_113 = 255;
                    word_36c = 1;
                }
            } else {
                if (alpha_113 >= 8)
                    alpha_113 -= 8;
                else {
                    --lifetime_34c;
                    return;
                }
            }
            x_ec += facing_104 * vx_f4;
            y_f0 += vy_f8;
            break;
        }
        if (advance_frame_and_dispatch())
            --lifetime_34c;
        break;

    case 1201:
        switch (sequence_13e) {
        case 0:
            if (word_36c == 0) {
                if (frame_140 != 0)
                    set_frame(0);
                if ((static_cast<double>(owner_364->word_186) - static_cast<double>(owner_364->field_188)) / static_cast<double>(owner_364->word_186) <= static_cast<double>(0.33f)) {
                    if (blend_mode_114 == 0)
                        blend_mode_114 = 3;
                    color2_r_11a = static_cast<unsigned char>(128.0 - lookup_orientation_cosine_quantized_abs(field_378) * 127.0);
                    color2_g_119 = 0;
                    color2_b_118 = 0;
                    field_378 = static_cast<float>(field_378 + 8.0);
                } else {
                    if (blend_mode_114 != 0)
                        blend_mode_114 = 0;
                    field_378 = 0.0f;
                }
                if (owner_364->word_882 == 2) {
                    if (frame_140 != 1)
                        set_frame(1);
                    if (owner_364->word_184 <= 0) {
                        float p[3] = { 0.0f, 0.0f, 2.0f };
                        spawn_unparented(1201, x_ec, y_f0, 1, 2, p, 3);
                        --lifetime_34c;
                        return;
                    } else {
                        float p[3] = { 0.0f, 0.0f, 2.0f };
                        spawn_unparented(1201, x_ec, y_f0, 1, 2, p, 3);
                        word_36c = 1;
                        field_378 = 0.0f;
                        return;
                    }
                }
                scale_x_11c = 1.0f;
                scale_y_120 = 1.0f;
            }
            if (word_36c == 1) {
                if (frame_140 != 1)
                    set_frame(1);
                if (owner_364->word_882 == 2) {
                    if (blend_mode_114 != 0)
                        blend_mode_114 = 0;
                } else {
                    if (blend_mode_114 != 0)
                        blend_mode_114 = 0;
                    field_378 = 0.0f;
                    word_36c = 0;
                }
                if (owner_364->word_882 == 2 && owner_364->word_184 <= 0) {
                    float p[3] = { 0.0f, 0.0f, 2.0f };
                    spawn_unparented(1201, x_ec, y_f0, 1, 2, p, 3);
                    --lifetime_34c;
                    return;
                }
                scale_x_11c = 1.0f;
                scale_y_120 = 1.0f;
            }
            break;
        case 1:
            if (word_36c == 0) {
                if (owner_364->word_882 == 2) {
                    if (owner_364->word_184 > 0) {
                        field_378 = 0.0f;
                        word_36c = 1;
                        return;
                    }
                    --lifetime_34c;
                    return;
                }
                float target_w = static_cast<float>((static_cast<float>(owner_364->word_186) - static_cast<float>(owner_364->field_188)) / static_cast<float>(owner_364->word_186) * 266.0);
                if (target_w > 266.0f)
                    target_w = 266.0f;
                else if (target_w < 0.0f)
                    target_w = 0.0f;
                field_37c = static_cast<float>((target_w - field_37c) * 0.25 + field_37c);
                if (fabsf(target_w - field_37c) <= 1.0f)
                    field_37c = target_w;
                if (blend_mode_114 == 0)
                    blend_mode_114 = 3;
                field_378 = static_cast<float>(field_378 + 4.0);
                unsigned char c = static_cast<unsigned char>(64.0 - lookup_orientation_cosine_quantized_abs(field_378) * 64.0);
                color2_r_11a = c;
                color2_g_119 = c;
                color2_b_118 = c;
            }
            if (word_36c == 1) {
                if (owner_364->word_882 == 2) {
                    if (owner_364->word_184 <= 0) {
                        --lifetime_34c;
                        return;
                    }
                } else {
                    word_36c = 0;
                    field_378 = 0.0f;
                }
                float target_w = static_cast<float>((static_cast<float>(owner_364->word_886) - static_cast<float>(owner_364->word_884)) / static_cast<float>(owner_364->word_886) * 266.0);
                if (target_w > 266.0f)
                    target_w = 266.0f;
                else if (target_w < 0.0f)
                    target_w = 0.0f;
                field_37c = static_cast<float>((target_w - field_37c) * 0.25 + field_37c);
                if (fabsf(target_w - field_37c) <= 1.0f)
                    field_37c = target_w;
                if (blend_mode_114 == 0)
                    blend_mode_114 = 3;
                field_378 = static_cast<float>(field_378 + 32.0);
                unsigned char c = static_cast<unsigned char>(64.0 - lookup_orientation_cosine_quantized_abs(field_378) * 64.0);
                color2_r_11a = c;
                color2_g_119 = c;
                color2_b_118 = c;
            }
            break;
        case 2:
            scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
            break;
        }
        if (advance_frame_and_dispatch())
            --lifetime_34c;
        if (sequence_13e == 1)
            set_crop_rect(0.0f, 0.0f, field_37c, 8.0f);
        if (action_timer_144 == 0 && frame_timer_142 == 0 && frame_140 == 0 && sequence_13e == 3)
            --lifetime_34c;
        break;

    case 1202:
        switch (sequence_13e) {
        case 1:
            rot_z_12c += 1.0f;
            field_378 += 1.0f;
            rot_x_124 = lookup_orientation_cosine_quantized_abs(field_378) * field_37c;
            rot_y_128 = lookup_orientation_sine_quantized_abs(field_378) * field_37c;
            field_37c = static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(field_378 * 0.5)) * 30.0);
            if (word_36c == 0) {
                x_ec = owner_364->x_ec;
                if (x_ec > 1280.0f)
                    x_ec = 1280.0f;
                if (x_ec < 0.0f)
                    x_ec = 0.0f;
                y_f0 = static_cast<float>(owner_364->y_f0 + 100.0);
                if (y_f0 < 100.0)
                    y_f0 = 100.0f;
                if (owner_364->word_86a >= 3) {
                    scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c - static_cast<double>(0.05f));
                    if (alpha_113 >= 25)
                        alpha_113 -= 25;
                    else {
                        scale_x_11c = 1.5f;
                        scale_y_120 = 1.5f;
                        alpha_113 = 0;
                        set_sequence(3);
                        return;
                    }
                }
                if (owner_364->word_86a == 2) {
                    rot_x_124 = 0.0f;
                    rot_y_128 = 0.0f;
                    alpha_113 = 0;
                    set_sequence(3);
                    return;
                }
                if (owner_364->word_86a == 1) {
                    scale_x_11c = 1.0f;
                    scale_y_120 = 1.0f;
                    if (alpha_113 < 245)
                        alpha_113 += 10;
                    else
                        alpha_113 = 255;
                }
                if (owner_364->word_86a == 0)
                    word_36c = 1;
            }
            if (word_36c == 1) {
                rot_z_12c = static_cast<float>(rot_z_12c + 4.0);
                scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
                scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.1f));
                if (alpha_113 >= 15)
                    alpha_113 -= 15;
                else {
                    --lifetime_34c;
                    return;
                }
            }
            break;

        case 2:
            rot_z_12c = static_cast<float>(rot_z_12c + 2.0);
            rot_x_124 = 0.0f;
            rot_y_128 = 0.0f;
            if (word_36c == 0) {
                rot_x_124 = 0.0f;
                x_ec = owner_364->x_ec;
                if (x_ec > 1280.0f)
                    x_ec = 1280.0f;
                if (x_ec < 0.0f)
                    x_ec = 0.0f;
                y_f0 = static_cast<float>(owner_364->y_f0 + 100.0);
                if (y_f0 < 100.0)
                    y_f0 = 100.0f;
                if (owner_364->word_86a == 1) {
                    scale_x_11c = static_cast<float>(scale_x_11c - static_cast<double>(0.05f));
                    if (scale_x_11c < 1.0f)
                        scale_x_11c = 1.0f;
                    scale_y_120 = scale_x_11c;
                    if (alpha_113 >= 25)
                        alpha_113 -= 25;
                    else {
                        scale_x_11c = 1.0f;
                        scale_y_120 = 1.0f;
                        field_378 = 0.0f;
                        field_37c = 0.0f;
                        alpha_113 = 0;
                        set_sequence(1);
                        return;
                    }
                }
                if (owner_364->word_86a == 2) {
                    rot_x_124 = 0.0f;
                    rot_y_128 = 0.0f;
                    alpha_113 = 0;
                    set_sequence(3);
                    return;
                }
                if (owner_364->word_86a >= 3) {
                    scale_x_11c = static_cast<float>(scale_x_11c - static_cast<double>(0.05f));
                    if (scale_x_11c < 1.0f)
                        scale_x_11c = 1.0f;
                    scale_y_120 = scale_x_11c;
                    if (alpha_113 < 205)
                        alpha_113 += 50;
                    else
                        alpha_113 = 255;
                }
                if (owner_364->word_86a == 0)
                    word_36c = 1;
            }
            if (word_36c == 1) {
                rot_z_12c = static_cast<float>(rot_z_12c + 4.0);
                scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
                scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.1f));
                if (alpha_113 >= 15)
                    alpha_113 -= 15;
                else {
                    --lifetime_34c;
                    return;
                }
            }
            break;

        case 3:
            rot_z_12c = static_cast<float>(rot_z_12c + 3.0);
            field_378 = static_cast<float>(field_378 + 2.0);
            field_37c = static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(field_378 * 0.5)) * 45.0);
            if (word_36c == 0) {
                x_ec = owner_364->x_ec;
                if (x_ec > 1280.0f)
                    x_ec = 1280.0f;
                if (x_ec < 0.0f)
                    x_ec = 0.0f;
                y_f0 = static_cast<float>(owner_364->y_f0 + 100.0);
                if (y_f0 < 100.0)
                    y_f0 = 100.0f;
                if (owner_364->word_86a == 1) {
                    scale_x_11c = 1.0f;
                    scale_y_120 = 1.0f;
                    if (alpha_113 >= 25)
                        alpha_113 -= 25;
                    else {
                        scale_x_11c = 1.0f;
                        scale_y_120 = 1.0f;
                        field_378 = 0.0f;
                        field_37c = 0.0f;
                        alpha_113 = 0;
                        set_sequence(1);
                        return;
                    }
                }
                if (owner_364->word_86a >= 3) {
                    if (alpha_113 >= 25) {
                        alpha_113 -= 25;
                        return;
                    }
                    scale_x_11c = 1.0f;
                    scale_y_120 = 1.0f;
                    alpha_113 = 0;
                    set_sequence(2);
                    return;
                }
                if (owner_364->word_86a == 2) {
                    alpha_113 = 255;
                    scale_y_120 = scale_x_11c = static_cast<float>(static_cast<float>(owner_364->word_884) / static_cast<float>(owner_364->word_886) * 0.5 + 1.0);
                }
                if (owner_364->word_86a == 0)
                    word_36c = 1;
            }
            if (word_36c == 1) {
                rot_z_12c = static_cast<float>(rot_z_12c + 4.0);
                scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
                scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.1f));
                if (alpha_113 >= 15)
                    alpha_113 -= 15;
                else {
                    --lifetime_34c;
                    return;
                }
            }
            break;

        case 4:
            rot_z_12c += 1.0f;
            field_378 += 1.0f;
            if (word_36c == 0) {
                if (parent_368 == 0) {
                    --lifetime_34c;
                    return;
                }
                word_36c = parent_368->word_36c;
                rot_y_128 = parent_368->rot_x_124;
                rot_x_124 = parent_368->rot_y_128;
                x_ec = parent_368->x_ec;
                y_f0 = parent_368->y_f0;
                scale_x_11c = parent_368->scale_x_11c;
                scale_y_120 = parent_368->scale_y_120;
                alpha_113 = parent_368->alpha_113;
                if (parent_368->sequence_13e == 2)
                    set_sequence(5);
                if (parent_368->sequence_13e == 3)
                    set_sequence(6);
            } else {
                rot_z_12c = static_cast<float>(rot_z_12c + 4.0);
                scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
                scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.1f));
                if (alpha_113 >= 15)
                    alpha_113 -= 15;
                else {
                    --lifetime_34c;
                    return;
                }
            }
            break;

        case 5:
            rot_z_12c = static_cast<float>(rot_z_12c + 2.0);
            rot_x_124 = 0.0f;
            rot_y_128 = 0.0f;
            field_378 = static_cast<float>(field_378 + 1.0);
            if (word_36c == 0) {
                if (parent_368 == 0) {
                    --lifetime_34c;
                    return;
                }
                word_36c = parent_368->word_36c;
                rot_x_124 = parent_368->rot_x_124;
                rot_y_128 = parent_368->rot_y_128;
                x_ec = parent_368->x_ec;
                y_f0 = parent_368->y_f0;
                scale_x_11c = parent_368->scale_x_11c;
                scale_y_120 = parent_368->scale_y_120;
                alpha_113 = parent_368->alpha_113;
                if (parent_368->sequence_13e == 1)
                    set_sequence(4);
                if (parent_368->sequence_13e == 3)
                    set_sequence(6);
            } else {
                rot_z_12c = static_cast<float>(rot_z_12c + 4.0);
                scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
                scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.1f));
                if (alpha_113 >= 15)
                    alpha_113 -= 15;
                else {
                    --lifetime_34c;
                    return;
                }
            }
            break;

        case 6:
            rot_z_12c = static_cast<float>(rot_z_12c + 3.0);
            field_378 += 1.0f;
            if (word_36c == 0) {
                if (parent_368 == 0) {
                    --lifetime_34c;
                    return;
                }
                word_36c = parent_368->word_36c;
                rot_y_128 = parent_368->rot_x_124;
                rot_x_124 = parent_368->rot_y_128;
                x_ec = parent_368->x_ec;
                y_f0 = parent_368->y_f0;
                scale_y_120 = scale_x_11c = static_cast<float>(owner_364->word_884) / static_cast<float>(owner_364->word_886) + 1.0f;
                alpha_113 = parent_368->alpha_113;
                if (parent_368->sequence_13e == 2)
                    set_sequence(5);
                if (parent_368->sequence_13e == 1)
                    set_sequence(4);
            } else {
                rot_z_12c = static_cast<float>(rot_z_12c + 4.0);
                scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.1f));
                scale_y_120 = static_cast<float>(scale_y_120 + static_cast<double>(0.1f));
                if (alpha_113 >= 15)
                    alpha_113 -= 15;
                else {
                    --lifetime_34c;
                    return;
                }
            }
            break;
        }
        if (advance_frame_and_dispatch())
            --lifetime_34c;
        break;

    case 1203:
        switch (sequence_13e) {
        case 0:
            if (g_info_manager->field_494 != 0) {
                --lifetime_34c;
                return;
            }
            if (word_36c == 0) {
                if (owner_364->word_888 <= -1) {
                    --lifetime_34c;
                    return;
                }
                if (owner_364->word_888 <= 9) {
                    if (blend_mode_114 == 0)
                        blend_mode_114 = 3;
                    color2_r_11a = static_cast<unsigned char>(128.0 - lookup_orientation_cosine_quantized_abs(field_378) * 127.0);
                    color2_g_119 = 0;
                    color2_b_118 = 0;
                    field_378 = static_cast<float>(field_378 + 8.0);
                    if (owner_364->word_888 <= 5)
                        field_378 = static_cast<float>(field_378 + 8.0);
                } else {
                    if (blend_mode_114 != 0)
                        blend_mode_114 = 0;
                    field_378 = 0.0f;
                }
                scale_x_11c = 1.0f;
                scale_y_120 = 1.0f;
            }
            break;

        case 1:
            if (g_info_manager->field_494 != 0) {
                --lifetime_34c;
                return;
            }
            if (owner_364->word_888 <= 9)
                set_sequence(2);
            if (owner_364->word_888 <= 9)
                alpha_113 = 0;
            if (owner_364->word_888 >= 0)
                set_frame(owner_364->word_888 / 10);
            break;

        case 2:
            if (g_info_manager->field_494 != 0) {
                --lifetime_34c;
                return;
            }
            if (owner_364->word_888 <= 9)
                alpha_113 = 0;
            if (owner_364->word_888 >= 0)
                set_frame(owner_364->word_888 / 10);
            break;

        case 3:
            if (g_info_manager->field_494 != 0) {
                --lifetime_34c;
                return;
            }
            if (owner_364->word_888 <= 9) {
                set_sequence(4);
                x_ec = static_cast<float>(x_ec - 17.0);
            }
            if (owner_364->word_888 >= 0)
                set_frame(owner_364->word_888 % 10);
            break;

        case 4:
            if (g_info_manager->field_494 != 0) {
                --lifetime_34c;
                return;
            }
            if (owner_364->word_888 <= -1) {
                --lifetime_34c;
                return;
            }
            if (owner_364->word_888 >= 0)
                set_frame(owner_364->word_888 % 10);
            break;

        case 5:
            if (action_timer_144 >= 120) {
                if (alpha_113 >= 5)
                    alpha_113 -= 5;
                else {
                    --lifetime_34c;
                    return;
                }
            }
            if (advance_frame_and_dispatch())
                --lifetime_34c;
            break;

        case 6:
            { double scale = scale_x_11c; scale_y_120 = scale_x_11c = static_cast<float>(scale + field_378); }
            field_378 = static_cast<float>(field_378 * static_cast<double>(0.92f));
            if (alpha_113 >= 10)
                alpha_113 -= 10;
            else {
                --lifetime_34c;
                return;
            }
            break;
        }
        break;

    case 1250:
    case 1251:
        if (word_36c == 0) {
            if (alpha_113 <= 255 - static_cast<int>(params_35c[0]))
                alpha_113 += static_cast<unsigned char>(params_35c[0]);
            else {
                alpha_113 = 255;
                word_36c = 1;
            }
        }
        if (word_36c == 1) {
            if (params_35c[1] != 0.0f) {
                params_35c[1] = static_cast<float>(params_35c[1] - 1.0);
                if (params_35c[1] <= 0.0f)
                    word_36c = 2;
            }
        }
        if (word_36c == 2) {
            if (alpha_113 >= static_cast<int>(params_35c[2]))
                alpha_113 -= static_cast<unsigned char>(params_35c[2]);
            else {
                --lifetime_34c;
                return;
            }
        }
        break;

    case 1260:
        rot_y_128 = static_cast<float>(rot_y_128 + 4.0);
        scale_y_120 = scale_x_11c = static_cast<float>(scale_x_11c + static_cast<double>(0.01f));
        if (word_36c == 0) {
            if (alpha_113 <= 245)
                alpha_113 += 10;
            else {
                alpha_113 = 255;
                word_36c = 1;
            }
        } else {
            if (alpha_113 >= 10)
                alpha_113 -= 10;
            else {
                --lifetime_34c;
                return;
            }
        }
        break;
    }
}

} // namespace th123
