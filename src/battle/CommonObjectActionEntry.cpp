namespace th123 {

unsigned int __cdecl selector_random_roll(int);

struct CommonObjectMotionView {
    void set_components(float, float);
};

struct CommonObjectAnimDataView {
    unsigned char pad_000[0x98];
    int width_98;
    int height_9c;
};

struct CommonObjectOwnerView {
    unsigned char pad_000[0x184];
    short word_184;
    unsigned char pad_186[0x702];
    short word_888;
};

struct CommonObjectActionEntryView {
    virtual void vslot_00();
    virtual void vslot_04();
    virtual void vslot_08();
    virtual void set_sequence(short);
    virtual void vslot_10();
    virtual void vslot_14();
    virtual void vslot_18();
    virtual void set_frame(int);
    virtual void vslot_20();
    virtual void vslot_24();
    virtual void vslot_28();
    virtual void vslot_2c();
    virtual void vslot_30();
    virtual void vslot_34();
    virtual void vslot_38();
    virtual void vslot_3c();
    virtual void vslot_40();
    virtual void spawn_unparented(int, float, float, signed char, int, const float *, int);
    virtual void spawn_parented(int, float, float, signed char, int, const float *, int);

    CommonObjectMotionView motion_004;
    unsigned char pad_005[0xe7];
    float x_ec;
    float y_f0;
    unsigned char pad_0f4[0x10];
    signed char facing_104;
    unsigned char pad_105[0x3];
    float width_108;
    float height_10c;
    unsigned char pad_110[0x3];
    unsigned char alpha_113;
    unsigned char pad_114[0x8];
    float scale_x_11c;
    float scale_y_120;
    unsigned char pad_124[0x4];
    float rot_y_128;
    float rot_z_12c;
    unsigned char pad_130[0x4];
    unsigned char byte_134;
    unsigned char pad_135[0x7];
    short action_id_13c;
    short sequence_13e;
    unsigned char pad_140[0x18];
    CommonObjectAnimDataView *anim_data_158;
    unsigned char pad_15c[0x34];
    int field_190;
    unsigned char byte_194;
    unsigned char pad_195[0x3];
    float field_198;
    unsigned char pad_19c[0x6];
    short word_1a2;
    unsigned char pad_1a4[0x1a8];
    int lifetime_34c;
    unsigned char pad_350[0xc];
    float *params_35c;
    short word_360;
    unsigned char pad_362[0x2];
    CommonObjectOwnerView *owner_364;
    unsigned char pad_368[0x4];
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

    void initialize_common_object_action_entry();
};

void CommonObjectActionEntryView::initialize_common_object_action_entry()
{
    field_378 = 0.0f;
    field_37c = 0.0f;
    field_380 = 0.0f;
    field_384 = 0.0f;
    field_388 = 0.0f;
    word_36c = 0;
    word_36e = 0;
    field_198 = 1.0f;
    word_370 = 0;
    scale_x_11c = 1.0f;
    word_372 = 0;
    scale_y_120 = 1.0f;
    word_374 = 0;
    word_1a2 = 0;
    byte_194 = 0;
    field_190 = 0;

    switch (action_id_13c) {
    case 1002:
        set_sequence(static_cast<short>(params_35c[2]));
        word_360 = 1;
        alpha_113 = 0;
        break;

    case 1006:
        set_sequence(static_cast<short>(params_35c[2]));
        if (sequence_13e == 1)
            byte_194 = 1;
        break;

    case 1007:
        set_sequence(static_cast<short>(params_35c[2]));
        if (sequence_13e == 1) {
            rot_z_12c = static_cast<float>(selector_random_roll(360));
            byte_194 = 1;
            scale_y_120 = scale_x_11c = static_cast<float>(static_cast<float>(selector_random_roll(20)) * static_cast<double>(0.01f) + static_cast<double>(0.9f));
        }
        if (sequence_13e == 2) {
            rot_z_12c = static_cast<float>(selector_random_roll(360));
            scale_y_120 = scale_x_11c = static_cast<float>(static_cast<float>(selector_random_roll(50)) * static_cast<double>(0.01f) + 0.75);
        }
        if (sequence_13e == 3) {
            rot_z_12c = static_cast<float>(selector_random_roll(360));
            scale_y_120 = scale_x_11c = static_cast<float>(static_cast<float>(selector_random_roll(50)) * static_cast<double>(0.01f) + 0.75);
        }
        break;

    case 1010:
        set_sequence(static_cast<short>(params_35c[2]));
        break;

    case 1016:
        set_sequence(static_cast<short>(params_35c[2]));
        if (sequence_13e == 1) {
            word_36c = 0;
            scale_x_11c = 0.0f;
            scale_y_120 = 0.0f;
            for (int i = 0; i < 12; ++i) {
                float p[3];
                p[0] = -static_cast<float>(selector_random_roll(180));
                p[1] = static_cast<float>(static_cast<float>(selector_random_roll(75)) * static_cast<double>(0.1f) + 13.0);
                p[2] = 3.0f;
                spawn_unparented(1016, x_ec, y_f0, facing_104, 1, p, 3);
            }
        }
        if (sequence_13e == 2) {
            alpha_113 = 0;
            field_378 = static_cast<float>(static_cast<float>(selector_random_roll(9)) - 4.0);
            rot_z_12c = static_cast<float>(selector_random_roll(360));
            scale_y_120 = scale_x_11c = static_cast<float>(static_cast<float>(selector_random_roll(50)) * static_cast<double>(0.01f) + 0.75);
        }
        if (sequence_13e == 3) {
            rot_z_12c = static_cast<float>(selector_random_roll(360));
            scale_y_120 = scale_x_11c = static_cast<float>(static_cast<float>(selector_random_roll(50)) * static_cast<double>(0.01f) + 0.75);
            motion_004.set_components(params_35c[0], params_35c[1]);
        }
        break;

    case 1020:
        set_sequence(static_cast<short>(params_35c[2]));
        if (sequence_13e == 7)
            byte_194 = 1;
        if (sequence_13e == 8) {
            field_378 = static_cast<float>(static_cast<float>(selector_random_roll(9)) - 4.0);
            rot_z_12c = static_cast<float>(selector_random_roll(360));
            scale_y_120 = scale_x_11c = static_cast<float>(static_cast<float>(selector_random_roll(50)) * static_cast<double>(0.01f) + 0.75);
        }
        break;

    case 1110:
        set_sequence(static_cast<short>(params_35c[2]));
        if (sequence_13e == 0) {
            alpha_113 = 0;
            word_36c = 0;
        }
        if (sequence_13e == 1) {
            alpha_113 = 0;
            field_378 = static_cast<float>(static_cast<float>(selector_random_roll(30)) * static_cast<double>(0.1f) - 1.5);
            scale_x_11c = static_cast<float>(static_cast<float>(selector_random_roll(10)) * static_cast<double>(0.1f) + 0.5);
            scale_y_120 = static_cast<float>(static_cast<float>(selector_random_roll(10)) * static_cast<double>(0.1f) + 0.5);
        }
        break;

    case 1201:
        set_sequence(static_cast<short>(params_35c[2]));
        word_360 = 1;
        byte_134 = 1;
        if (sequence_13e == 0) {
            float p[3] = { 0.0f, 0.0f, 1.0f };
            spawn_unparented(1201, x_ec, y_f0, 1, 2, p, 3);
        }
        if (sequence_13e == 2) {
            width_108 = static_cast<float>(anim_data_158->width_98);
            height_10c = static_cast<float>(anim_data_158->height_9c);
        }
        break;

    case 1202:
        set_sequence(static_cast<short>(params_35c[2]));
        word_360 = 1;
        if (sequence_13e == 1) {
            alpha_113 = 0;
            float p[3] = { 0.0f, 0.0f, 4.0f };
            spawn_parented(1202, x_ec, y_f0, 1, 2, p, 3);
        }
        break;

    case 1203:
        set_sequence(static_cast<short>(params_35c[2]));
        word_360 = 1;
        byte_134 = 1;
        if (owner_364->word_184 <= 0) {
            --lifetime_34c;
            return;
        }
        if (sequence_13e == 0) {
            float p[3] = { 0.0f, 0.0f, 1.0f };
            spawn_unparented(1203, x_ec, static_cast<float>(y_f0 + 10.0), 1, 3, p, 3);
            p[2] = 3.0f;
            spawn_unparented(1203, x_ec, static_cast<float>(y_f0 + 10.0), 1, 3, p, 3);
        }
        if (sequence_13e == 1) {
            if (owner_364->word_888 <= 10)
                set_sequence(2);
            if (owner_364->word_888 >= 0)
                set_frame(owner_364->word_888 / 10);
        }
        if (sequence_13e == 3) {
            if (owner_364->word_888 <= 10) {
                set_sequence(4);
                x_ec = static_cast<float>(x_ec - 17.0);
            }
            if (owner_364->word_888 >= 0)
                set_frame(owner_364->word_888 % 10);
        }
        if (sequence_13e == 6) {
            scale_x_11c = 0.5f;
            scale_y_120 = 0.5f;
            field_378 = 0.25f;
        }
        break;

    case 1250:
    case 1251:
        if (params_35c[3] != 0.0f)
            set_sequence(static_cast<short>(params_35c[3]));
        byte_134 = 1;
        word_360 = 1;
        alpha_113 = 0;
        break;

    case 1260:
        alpha_113 = 0;
        scale_y_120 = scale_x_11c = static_cast<float>(static_cast<float>(selector_random_roll(50)) * static_cast<double>(0.01f) + 0.75);
        rot_y_128 = static_cast<float>(selector_random_roll(360));
        word_360 = 1;
        break;
    }
}

} // namespace th123
