#ifndef TH123_CHARACTER_OBJECT_CONSTRUCTION_HPP
#define TH123_CHARACTER_OBJECT_CONSTRUCTION_HPP

#include <stddef.h>
#include <new>
#include <list>
#include "battle/AnimationSpriteState.hpp"

namespace th123 {

class SecondaryAnimationRenderRuntimeView;
struct AuxiliarySpriteRuntimeView;

namespace construction {

// Constructor-visible prefix views with the native RTTI ancestry.
// Pool allocation spans are modeled separately in RosterObjectPools.cpp;
// this header establishes the member offsets consumed by these functions.
class AnimationObjectBase {
public:
    AnimationSpriteState effect_000;
};

// This minimal empty-base view is compatible with the already accepted
// AnimationObject construction prefix. RTTI does not prove original emptiness.
class Environment {};

class AnimationObject : public AnimationObjectBase, public Environment {
public:
    AnimationObject()
    {
        auxiliary_154 = 0;
        flag_134 = 0;
        flag_135 = 0;
    }
    virtual ~AnimationObject();
    virtual int set_action_sequence(short action, int sequence);
    virtual int set_action(short action);
    virtual int select_sequence(int sequence);
    virtual int reset_sequence();
    virtual unsigned char next_sequence_block();
    virtual int previous_sequence_block();
    virtual int select_frame(short frame);
    virtual unsigned char next_sequence_frame();
    virtual int previous_sequence_frame();
    virtual void update_action_state() = 0;
    virtual void render_slot_2c();
    virtual void render_slot_30();
    virtual void render_slot_34();
    virtual void render_slot_38();

    unsigned unknown_130;
    unsigned char flag_134;
    unsigned char flag_135;
    unsigned char unknown_136[0x154 - 0x136];
    AuxiliarySpriteRuntimeView *auxiliary_154;
};

class AttackObject : public AnimationObject {
public:
    AttackObject();
    // Native destructor callers retain body-unwind state across this final
    // base call. This imported summary does not constrain derived bodies.
    __declspec(nothrow) virtual ~AttackObject();
    virtual int set_action_sequence(short action, int sequence);
    virtual int set_action(short action);
    virtual int select_sequence(int sequence);
    virtual int reset_sequence();
    virtual unsigned char next_sequence_block();
    virtual int previous_sequence_block();
    virtual int select_frame(short frame);
    virtual unsigned char next_sequence_frame();
    virtual int previous_sequence_frame();
    virtual void initialize_action_entry() = 0;
    virtual void slot40();

    void adopt_parent(AttackObject *parent);

    unsigned char unknown_158[0x168 - 0x158];
    void *owner_168;
    void *related_16c;
    void *related_170;
    AttackObject *parent_174;
    std::list<AttackObject *> children_178;
    short health_184;
    short health_186;
    unsigned field_188;
    signed char index_18c;
    unsigned char unknown_18d[3];
    unsigned field_190;
    unsigned char field_194;
    unsigned char unknown_195;
    unsigned short field_196;
    unsigned char unknown_198[8];
    unsigned char flag_1a0;
    unsigned char flag_1a1;
    unsigned char unknown_1a2[0xa];
    unsigned char flag_1ac;
    unsigned char unknown_1ad[3];
    unsigned char *owned_1b0;
    unsigned char unknown_1b4[0xc];
    void *pointer_1c0;
    unsigned char unknown_1c4[7];
    unsigned char flag_1cb;
    unsigned char flag_1cc;
    unsigned char unknown_1cd[0x320 - 0x1cd];
    unsigned reset_words_320[10];
    unsigned field_348;
};

// A real zero-initializing scalar handle member gives the observed350-before-
// 34C construction order. It adds no storage beyond the native DWORD handle.
class ObjectHandleValue {
public:
    ObjectHandleValue() : value(0) {}
    unsigned value;
};

class CObjectBase {
public:
    CObjectBase() { lifetime_000 = 1; }
    unsigned lifetime_000;
    ObjectHandleValue handle_004;
};

// RTTI direct-base order is CObjectBase then AttackObject. MSVC places the
// primary polymorphic AttackObject at0 and the nonpoly lifetime base at34C.
class CharacterObject : public CObjectBase, public AttackObject {
public:
    CharacterObject();
    virtual ~CharacterObject();

    SecondaryAnimationRenderRuntimeView *renderer_354;
    unsigned char unknown_358[4];
    unsigned *copied_words_35c;
    short field_360;
    short field_362;
};

// These are the first two additional slots in the original85BE14 table.
// The forwarded DWORD argument slots are represented without narrowing.
// This does not establish the original nominal byte/signedness spellings.
class CharacterObjectExBase : public CharacterObject {
public:
    virtual ~CharacterObjectExBase();
    virtual CharacterObjectExBase *spawn_unparented(
        int action, float x, float y, int facing_slot, int layer_slot,
        const unsigned *copied_words, int copied_word_count) = 0;
    virtual CharacterObjectExBase *spawn_parented(
        int action, float x, float y, int facing_slot, int layer_slot,
        const unsigned *copied_words, int copied_word_count) = 0;
};

#define CONSTRUCTION_OFFSET_CHECK(T, M, OFF) \
    typedef char Construction_##T##_##M[offsetof(T, M) == OFF ? 1 : -1]

CONSTRUCTION_OFFSET_CHECK(AnimationObject, effect_000, 0x004);
CONSTRUCTION_OFFSET_CHECK(AnimationObject, unknown_130, 0x130);
CONSTRUCTION_OFFSET_CHECK(AnimationObject, auxiliary_154, 0x154);
CONSTRUCTION_OFFSET_CHECK(AttackObject, owner_168, 0x168);
CONSTRUCTION_OFFSET_CHECK(AttackObject, related_16c, 0x16c);
CONSTRUCTION_OFFSET_CHECK(AttackObject, related_170, 0x170);
CONSTRUCTION_OFFSET_CHECK(AttackObject, parent_174, 0x174);
CONSTRUCTION_OFFSET_CHECK(AttackObject, children_178, 0x178);
CONSTRUCTION_OFFSET_CHECK(AttackObject, health_184, 0x184);
CONSTRUCTION_OFFSET_CHECK(AttackObject, health_186, 0x186);
CONSTRUCTION_OFFSET_CHECK(AttackObject, field_188, 0x188);
CONSTRUCTION_OFFSET_CHECK(AttackObject, index_18c, 0x18c);
CONSTRUCTION_OFFSET_CHECK(AttackObject, field_190, 0x190);
CONSTRUCTION_OFFSET_CHECK(AttackObject, field_194, 0x194);
CONSTRUCTION_OFFSET_CHECK(AttackObject, field_196, 0x196);
CONSTRUCTION_OFFSET_CHECK(AttackObject, flag_1a0, 0x1a0);
CONSTRUCTION_OFFSET_CHECK(AttackObject, flag_1a1, 0x1a1);
CONSTRUCTION_OFFSET_CHECK(AttackObject, flag_1ac, 0x1ac);
CONSTRUCTION_OFFSET_CHECK(AttackObject, owned_1b0, 0x1b0);
CONSTRUCTION_OFFSET_CHECK(AttackObject, pointer_1c0, 0x1c0);
CONSTRUCTION_OFFSET_CHECK(AttackObject, flag_1cb, 0x1cb);
CONSTRUCTION_OFFSET_CHECK(AttackObject, flag_1cc, 0x1cc);
CONSTRUCTION_OFFSET_CHECK(AttackObject, reset_words_320, 0x320);
CONSTRUCTION_OFFSET_CHECK(AttackObject, field_348, 0x348);
CONSTRUCTION_OFFSET_CHECK(CharacterObject, lifetime_000, 0x34c);
CONSTRUCTION_OFFSET_CHECK(CharacterObject, handle_004, 0x350);
CONSTRUCTION_OFFSET_CHECK(CharacterObject, renderer_354, 0x354);
CONSTRUCTION_OFFSET_CHECK(CharacterObject, copied_words_35c, 0x35c);
CONSTRUCTION_OFFSET_CHECK(CharacterObject, field_360, 0x360);
CONSTRUCTION_OFFSET_CHECK(CharacterObject, field_362, 0x362);

#undef CONSTRUCTION_OFFSET_CHECK

// Deliberately no sizeof(CharacterObject/CharacterObjectExBase) assertion or
// allocation helper, and no declaration assigning float378 to an ancestor.
} // namespace construction
} // namespace th123
#endif
