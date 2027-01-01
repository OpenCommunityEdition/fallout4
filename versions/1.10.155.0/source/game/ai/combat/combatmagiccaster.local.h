#pragma once
#include "bscore/bscoretypes.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/ai/combat/combatobject.h"
#include "shared/magic/effectarchetype.h"

class ActiveEffect;
class ActorMagicCaster;
class CombatInventoryItemMagic;
class CombatInventoryItemPotion;
class CombatInventoryItemScroll;
class CombatInventoryItemStaff;
class CombatMagicItemData;
class EffectItem;
class GameSettingCollection;
class MagicItem;
class TESForm;
struct CombatMagicEffectData;
template <class T, class U> class CombatInventoryItemMagicT;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class SettingT;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace `anonymous-namespace' {

template <class T>
class AutoRegisterCombatMagicCaster : public AutoRegisterCombatObject<T>, public AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemMagic, T> >, public AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemStaff, T> >, public AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemPotion, T> >, public AutoRegisterCombatObject<CombatInventoryItemMagicT<CombatInventoryItemScroll, T> > {
};

}  // namespace `anonymous-namespace'

struct CombatMagicEffectData {
    EffectArchetypes::ArchetypeID eArchetype;  // 0x0
    unsigned int ActorValueID;  // 0x4
    bool bSelf;  // 0x8
    bool bHostile;  // 0x9
    float fScoreMult;  // 0xc
    SettingT<GameSettingCollection> * pMinimumCastTime;  // 0x10
    CombatInventoryItemMagic * (*CreateItem)(CombatInventoryItem::TYPE, TESForm *, float);  // 0x18
    float (*GetEffectMagnitude)(const CombatMagicItemData *, EffectItem *, CombatMagicEffectData *);  // 0x20
    float (*GetEffectScore)(const CombatMagicItemData *, EffectItem *, CombatMagicEffectData *, float);  // 0x28
};

namespace `anonymous-namespace' {

struct MagicCastOnTarget {
    MagicCastOnTarget(const MagicItem *);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &);
    const MagicItem * pMagic;  // 0x0
    bool bFound;  // 0x8
};

}  // namespace `anonymous-namespace'

class CheckForHostileCasterFunctor {
public:
    CheckForHostileCasterFunctor(float afDistanceSquared, bool abCheckCharge);
    bool operator()(ActorMagicCaster * apMagicCaster);
    bool QHostileCaster() const;
protected:
    float fDistanceSquared;  // 0x0
    bool bCheckCharge;  // 0x4
    bool bHostileCaster;  // 0x5
};
