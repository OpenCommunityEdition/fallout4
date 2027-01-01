#include "f4_common.h"


// @f4 0x1405a5500
// TESFaction::GetPCAnEnemy   tesfaction.cpp:954
namespace f4m_1405a5510 {
// Object whose refresh request is stored as a single bit in its flag word.
struct Refreshable {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(int mode);

    char pad0[0x50];
    uint32_t unusedBits : 3;
    uint32_t pending : 1;
    uint32_t otherBits : 28;
    char pad1[0xa0];
    float value;             // +0xfc
};

extern "C" const float DAT_142c48d68;
extern "C" const int DAT_14371bb28;
extern "C" const float DAT_142cb8f90;
extern "C" void* DAT_1458d0ac0;
extern "C" void* DAT_1458cee98;
extern "C" void* pPlayer;

extern "C" float Calendar_GetDaysPassedExact(void* obj);
extern "C" void ProcessLists_RemoveCrimeFactionCrime(void* a, void* b);
extern "C" void Actor_ClearCachedFactionFightReaction(void* a, bool flag);

bool TESFaction_GetPCAnEnemy(Refreshable* self)
{
    const bool pending = self->pending != 0;
    do {
        if (!pending)
            break;

        const float v = self->value;
        if (v != DAT_142c48d68) {
            const float adjusted = static_cast<float>(DAT_14371bb28) + v;
            const float scaled = Calendar_GetDaysPassedExact(DAT_1458d0ac0) * DAT_142cb8f90;
            if (adjusted >= scaled)
                break;
        }

        self->pending = 0;
        self->v13(2);
        ProcessLists_RemoveCrimeFactionCrime(DAT_1458cee98, self);
        Actor_ClearCachedFactionFightReaction(pPlayer, true);
        return false;
    } while (false);
    return pending;
}
}   // namespace f4m_1405a5510

// @f4 0x1405a60e0
// TESFaction::IsPlayerResistingArrest   tesfaction.cpp:553
namespace f4m_1405a60f0 {
// An object with a timeout stamp at +0xf8; the stamp holds either a recent
// time value or the negative sentinel.  src: reasoned name
struct TimedObject {
    char pad00[0xf8];
    float stamp;  // +0xf8
};

// The current 1.0-scale value and the 300.0 limit used by the timeout test.
// src: reasoned name
extern "C" float AITimer_fTimer;
extern "C" float DAT_14371bb10;

// The manager inspected by Actor_IsInCombatWithGuard.  src: reasoned name
extern "C" void* pPlayer;

extern "C" bool TESFaction_GetPCAnEnemy(TimedObject* self);
extern "C" void* Actor_IsInCombatWithGuard(void* manager);

// Reports whether the object may act: the negative sentinel means never, a
// recent stamp means yes, and an expired one is checked against the manager.
// A failed check restamps the object so it stays disabled.  src: reasoned name
extern "C" bool TESFaction_IsPlayerResistingArrest(TimedObject* self)
{
    if (self->stamp == -3.4028234663852886e+38f)
        return false;

    if (!(TESFaction_GetPCAnEnemy(self) && (AITimer_fTimer - self->stamp) < DAT_14371bb10)) {
        if (Actor_IsInCombatWithGuard(pPlayer) != NULL)
            return true;
        self->stamp = -3.4028234663852886e+38f;
        return false;
    }
    return true;
}
}   // namespace f4m_1405a60f0
