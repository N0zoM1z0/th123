#pragma once

#include "battle/BackgroundBase.hpp"

namespace th123 {

#define TH123_BG_OVERRIDES() \
    virtual void slot_04(); \
    virtual void slot_08(); \
    virtual void slot_0c(); \
    virtual void slot_10(); \
    virtual void render_sprite(CSpriteEx *sprite)

struct BGCommon : BackgroundBase {
    BGCommon(int background_id, int variant, int alternate);
    virtual ~BGCommon();
    TH123_BG_OVERRIDES();
};

struct BG02 : BackgroundBase {
    int state_64;
    BG02();
    virtual ~BG02();
    TH123_BG_OVERRIDES();
};

struct BG04 : BackgroundBase {
    int state_64;
    BG04();
    virtual ~BG04();
    TH123_BG_OVERRIDES();
};

struct BG16 : BackgroundBase {
    int state_64;
    BG16();
    virtual ~BG16();
    TH123_BG_OVERRIDES();
};


struct BG12 : BackgroundBase {
    int state_64;
    BG12();
    virtual ~BG12();
    TH123_BG_OVERRIDES();
};
typedef char bg12_size_must_be_0x68[(sizeof(BG12) == 0x68) ? 1 : -1];

struct BG33 : BackgroundBase {
    int state_64;
    BG33();
    virtual ~BG33();
    TH123_BG_OVERRIDES();
};
typedef char bg33_size_must_be_0x68[(sizeof(BG33) == 0x68) ? 1 : -1];

struct BG34 : BackgroundBase {
    int state_64;
    unsigned char unknown_68[8];
    BG34();
    virtual ~BG34();
    TH123_BG_OVERRIDES();
};
typedef char bg34_size_must_be_0x70[(sizeof(BG34) == 0x70) ? 1 : -1];

struct BG36 : BackgroundBase {
    int state_64;
    float scroll_x_68;
    float scroll_y_6c;
    BG36();
    virtual ~BG36();
    TH123_BG_OVERRIDES();
};
typedef char bg36_size_must_be_0x70[(sizeof(BG36) == 0x70) ? 1 : -1];

struct BG37 : BackgroundBase {
    int state_64;
    float scroll_x_68;
    float scroll_y_6c;
    BG37();
    virtual ~BG37();
    TH123_BG_OVERRIDES();
};
typedef char bg37_size_must_be_0x70[(sizeof(BG37) == 0x70) ? 1 : -1];

struct BG38 : BackgroundBase {
    int state_64;
    float scroll_x_68;
    float scroll_y_6c;
    BG38();
    virtual ~BG38();
    TH123_BG_OVERRIDES();
};
typedef char bg38_size_must_be_0x70[(sizeof(BG38) == 0x70) ? 1 : -1];

#undef TH123_BG_OVERRIDES

typedef char bgcommon_size_must_be_0x64[(sizeof(BGCommon) == 0x64) ? 1 : -1];
typedef char bg02_size_must_be_0x68[(sizeof(BG02) == 0x68) ? 1 : -1];
typedef char bg04_size_must_be_0x68[(sizeof(BG04) == 0x68) ? 1 : -1];
typedef char bg16_size_must_be_0x68[(sizeof(BG16) == 0x68) ? 1 : -1];

} // namespace th123
