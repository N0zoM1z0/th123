namespace th123 {

class Character {
public:
    Character(int init_arg);
    virtual ~Character();
protected:
    unsigned char unknown_004[0x134];
    float field_138;
    unsigned char unknown_13c[0x5bc];
    void *owned_manager_6f8;
    unsigned char unknown_6fc[0x198];
    int field_894;
};

#define TH123_DECLARE_ROSTER_CTOR(Name)                                      \
class Name;                                                                  \
class Name##ObjectManager {                                                  \
public:                                                                      \
    Name##ObjectManager(Name *owner);                                        \
private:                                                                     \
    unsigned char storage_00[0x68];                                          \
};                                                                           \
class Name : public Character {                                              \
public:                                                                      \
    Name(int init_arg);                                                      \
};                                                                           \
Name::Name(int init_arg) : Character(init_arg)                               \
{                                                                            \
    owned_manager_6f8 = new Name##ObjectManager(this);                       \
}

TH123_DECLARE_ROSTER_CTOR(Reimu)
TH123_DECLARE_ROSTER_CTOR(Marisa)
TH123_DECLARE_ROSTER_CTOR(Sakuya)
TH123_DECLARE_ROSTER_CTOR(Patchouli)
TH123_DECLARE_ROSTER_CTOR(Remilia)
TH123_DECLARE_ROSTER_CTOR(Yuyuko)
TH123_DECLARE_ROSTER_CTOR(Yukari)
TH123_DECLARE_ROSTER_CTOR(Suika)
TH123_DECLARE_ROSTER_CTOR(Udonge)
TH123_DECLARE_ROSTER_CTOR(Komachi)
TH123_DECLARE_ROSTER_CTOR(Aya)
TH123_DECLARE_ROSTER_CTOR(Tenshi)
TH123_DECLARE_ROSTER_CTOR(Chirno)
TH123_DECLARE_ROSTER_CTOR(Meirin)
TH123_DECLARE_ROSTER_CTOR(Sanae)
TH123_DECLARE_ROSTER_CTOR(Suwako)
TH123_DECLARE_ROSTER_CTOR(Namazu)

#define TH123_DECLARE_ROSTER_CTOR_F138(Name)                                 \
class Name;                                                                  \
class Name##ObjectManager {                                                  \
public:                                                                      \
    Name##ObjectManager(Name *owner);                                        \
private:                                                                     \
    unsigned char storage_00[0x68];                                          \
};                                                                           \
class Name : public Character {                                              \
public:                                                                      \
    Name(int init_arg);                                                      \
};                                                                           \
Name::Name(int init_arg) : Character(init_arg)                               \
{                                                                            \
    field_138 = -6.0f;                                                       \
    owned_manager_6f8 = new Name##ObjectManager(this);                       \
}

TH123_DECLARE_ROSTER_CTOR_F138(Alice)
TH123_DECLARE_ROSTER_CTOR_F138(Iku)

class Utsuho;
class UtsuhoObjectManager {
public:
    UtsuhoObjectManager(Utsuho *owner);
private:
    unsigned char storage_00[0x68];
};
class Utsuho : public Character {
public:
    Utsuho(int init_arg);
};
Utsuho::Utsuho(int init_arg) : Character(init_arg)
{
    field_894 = 0;
    owned_manager_6f8 = new UtsuhoObjectManager(this);
}

#undef TH123_DECLARE_ROSTER_CTOR
#undef TH123_DECLARE_ROSTER_CTOR_F138

} // namespace th123
