#include "battle/FighterPhaseContextRuntime.hpp"
#include "battle/Collision.hpp"
#include "config/ScoreData.hpp"
#include "input/InputSelection.hpp"

namespace th123 {

// Allocation extents and base-at-zero conversions are taken from the native
// character factory. These are allocation/constructor-facing views, not recovered
// character body layouts. The common storage prefix is the minimum native
// allocation extent; unresolved fields remain opaque.
namespace roster_factory {
struct Character {
    virtual ~Character();
    unsigned char unknown_004[0x890];
};
struct Reimu : Character {
    Reimu(MatchSetup::Side *side);
    unsigned char unknown_894[0x28];
};
typedef char ReimuAllocationSize[sizeof(Reimu) == 0x8bc ? 1 : -1];
struct Marisa : Character {
    Marisa(MatchSetup::Side *side);
    unsigned char unknown_894[0x18];
};
typedef char MarisaAllocationSize[sizeof(Marisa) == 0x8ac ? 1 : -1];
struct Sakuya : Character {
    Sakuya(MatchSetup::Side *side);
    unsigned char unknown_894[0xc];
};
typedef char SakuyaAllocationSize[sizeof(Sakuya) == 0x8a0 ? 1 : -1];
struct Youmu : Character {
    Youmu(MatchSetup::Side *side);
    unsigned char unknown_894[0x58];
};
typedef char YoumuAllocationSize[sizeof(Youmu) == 0x8ec ? 1 : -1];
struct Alice : Character {
    Alice(MatchSetup::Side *side);
    unsigned char unknown_894[0x30];
};
typedef char AliceAllocationSize[sizeof(Alice) == 0x8c4 ? 1 : -1];
struct Patchouli : Character {
    Patchouli(MatchSetup::Side *side);
    unsigned char unknown_894[0x14];
};
typedef char PatchouliAllocationSize[sizeof(Patchouli) == 0x8a8 ? 1 : -1];
struct Remilia : Character {
    Remilia(MatchSetup::Side *side);
};
typedef char RemiliaAllocationSize[sizeof(Remilia) == 0x894 ? 1 : -1];
struct Yuyuko : Character {
    Yuyuko(MatchSetup::Side *side);
    unsigned char unknown_894[0x18];
};
typedef char YuyukoAllocationSize[sizeof(Yuyuko) == 0x8ac ? 1 : -1];
struct Yukari : Character {
    Yukari(MatchSetup::Side *side);
    unsigned char unknown_894[0x40];
};
typedef char YukariAllocationSize[sizeof(Yukari) == 0x8d4 ? 1 : -1];
struct Suika : Character {
    Suika(MatchSetup::Side *side);
    unsigned char unknown_894[0x4];
};
typedef char SuikaAllocationSize[sizeof(Suika) == 0x898 ? 1 : -1];
struct Aya : Character {
    Aya(MatchSetup::Side *side);
    unsigned char unknown_894[0x4];
};
typedef char AyaAllocationSize[sizeof(Aya) == 0x898 ? 1 : -1];
struct Udonge : Character {
    Udonge(MatchSetup::Side *side);
    unsigned char unknown_894[0x24];
};
typedef char UdongeAllocationSize[sizeof(Udonge) == 0x8b8 ? 1 : -1];
struct Komachi : Character {
    Komachi(MatchSetup::Side *side);
    unsigned char unknown_894[0x4];
};
typedef char KomachiAllocationSize[sizeof(Komachi) == 0x898 ? 1 : -1];
struct Iku : Character {
    Iku(MatchSetup::Side *side);
    unsigned char unknown_894[0x14];
};
typedef char IkuAllocationSize[sizeof(Iku) == 0x8a8 ? 1 : -1];
struct Tenshi : Character {
    Tenshi(MatchSetup::Side *side);
    unsigned char unknown_894[0x9c];
};
typedef char TenshiAllocationSize[sizeof(Tenshi) == 0x930 ? 1 : -1];
struct Chirno : Character {
    Chirno(MatchSetup::Side *side);
};
typedef char ChirnoAllocationSize[sizeof(Chirno) == 0x894 ? 1 : -1];
struct Meirin : Character {
    Meirin(MatchSetup::Side *side);
};
typedef char MeirinAllocationSize[sizeof(Meirin) == 0x894 ? 1 : -1];
struct Sanae : Character {
    Sanae(MatchSetup::Side *side);
    unsigned char unknown_894[0x1c];
};
typedef char SanaeAllocationSize[sizeof(Sanae) == 0x8b0 ? 1 : -1];
struct Suwako : Character {
    Suwako(MatchSetup::Side *side);
    unsigned char unknown_894[0x14];
};
typedef char SuwakoAllocationSize[sizeof(Suwako) == 0x8a8 ? 1 : -1];
struct Utsuho : Character {
    Utsuho(MatchSetup::Side *side);
    unsigned char unknown_894[0x14];
};
typedef char UtsuhoAllocationSize[sizeof(Utsuho) == 0x8a8 ? 1 : -1];
struct Namazu : Character {
    Namazu(MatchSetup::Side *side);
    unsigned char unknown_894[0xc];
};
typedef char NamazuAllocationSize[sizeof(Namazu) == 0x8a0 ? 1 : -1];
} // namespace roster_factory

struct FighterSlotStorage {
    unsigned char unknown_00[0x28];
    roster_factory::Character *owned_28[3];
};

void FighterPhaseContextRuntimeView::initialize_slot_sync_4642f0(unsigned slot, MatchSetup::Side *side)
{
    using namespace roster_factory;
    Character *created = 0;
    switch (side->character_key_00) {
    case 0: created = new Reimu(side); break;
    case 1: created = new Marisa(side); break;
    case 2: created = new Sakuya(side); break;
    case 5: created = new Youmu(side); break;
    case 3: created = new Alice(side); break;
    case 4: created = new Patchouli(side); break;
    case 6: created = new Remilia(side); break;
    case 7: created = new Yuyuko(side); break;
    case 8: created = new Yukari(side); break;
    case 9: created = new Suika(side); break;
    case 11: created = new Aya(side); break;
    case 10: created = new Udonge(side); break;
    case 12: created = new Komachi(side); break;
    case 13: created = new Iku(side); break;
    case 14: created = new Tenshi(side); break;
    case 16: created = new Chirno(side); break;
    case 17: created = new Meirin(side); break;
    case 15: created = new Sanae(side); break;
    case 19: created = new Suwako(side); break;
    case 18: created = new Utsuho(side); break;
    case 21: created = new Namazu(side); break;
    }
    reinterpret_cast<Fighter *>(created)->initialize_fighter_spell_resources();
    reinterpret_cast<FighterSlotStorage *>(this)->owned_28[slot] = created;
    get_score_data()->mark_secondary_available(side->character_key_00);
}
}
