#include <deque>
#include <stddef.h>

namespace {

struct YoumuObjectRecord {
    unsigned char raw[0x2c];
};

typedef char CheckYoumuRecordSize[sizeof(YoumuObjectRecord) == 0x2c ? 1 : -1];

} // namespace

class Character {
public:
    Character(int init_arg);
    virtual ~Character() = 0;

public:
    unsigned char unknown_004[0x6f4];
    void *owned_manager_6f8;
};

typedef char CheckYoumuOwnedManagerOffset[
    offsetof(Character, owned_manager_6f8) == 0x6f8 ? 1 : -1];

class CharacterEx : public Character {
public:
    CharacterEx(int init_arg) : Character(init_arg) {}
    virtual ~CharacterEx() {}
};

class Youmu;

template <typename FighterType, typename ObjectType>
class CharacterObjectManager {
public:
    CharacterObjectManager(FighterType *owner);

private:
    unsigned char storage_00[0x68];
};

class YoumuObject;

class Youmu : public CharacterEx {
public:
    Youmu(int init_arg);

    unsigned char unknown_6fc[0x1c0];
    std::deque<YoumuObjectRecord> records_8bc;
};

typedef char CheckYoumuDequeOffset[
    offsetof(Youmu, records_8bc) == 0x8bc ? 1 : -1];

Youmu::Youmu(int init_arg) : CharacterEx(init_arg)
{
    owned_manager_6f8 = new CharacterObjectManager<Youmu, YoumuObject>(this);
}
