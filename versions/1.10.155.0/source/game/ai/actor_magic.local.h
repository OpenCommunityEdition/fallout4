#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "game/ai/actor.h"
#include "game/gameenums.h"
#include "shared/magic/magicitemtraversalfunctor.h"
#include "shared/misc/bgsinventoryequipslots.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"

class ActiveEffect;
class Actor;
class ActorMagicCaster;
class BGSInventoryItem;
class BGSRefAlias;
class BGSSaveFormBuffer;
class CastPermanentMagicFunctor;
class EffectItem;
class ExtraDataList;
class MagicCaster;
class MagicItem;
class MagicTarget;
class ShadowSceneNode;
class SpellItem;
class TESBoundObject;
class TESObjectREFR;
struct CastPowerItem;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct CastPowerItem {
    CastPowerItem();
    unsigned int GetCount() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    SpellItem * pPower;  // 0x0
    float fTimeRemaining;  // 0x8
    CastPowerItem * pNext;  // 0x10
};

class InterruptCastMagicCasterVisitor {
public:
    InterruptCastMagicCasterVisitor(bool abRefund);
    bool operator()(ActorMagicCaster * apCaster);
private:
    bool bRefund;  // 0x0
};

class CheckCastMagicCasterVisitor {
public:
    CheckCastMagicCasterVisitor(MagicItem * apSpell, bool abDualCast, MagicSystem::CannotCastReason * apReason);
    CheckCastMagicCasterVisitor(MagicItem *);
    bool QCastOK() const;
    bool operator()(ActorMagicCaster * apCaster);
private:
    MagicItem * pSpell;  // 0x0
    bool bCastOK;  // 0x8
    bool bDualCast;  // 0x9
    MagicSystem::CannotCastReason * pReason;  // 0x10
};

namespace `anonymous-namespace' {

struct CanCastWornEnchantmentVisitor {
    CanCastWornEnchantmentVisitor(EffectItem *);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &);
    EffectItem * pToEquip;  // 0x0
    bool bCanCast;  // 0x8
};

class FindEquippedWeaponMagicItemFunctor {
public:
    FindEquippedWeaponMagicItemFunctor(const BGSObjectInstance &, BGSInventoryEquipSlotIndex, MagicItem * (*)(const BGSObjectInstance &, const BGSInventoryItem::Stack &));
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack &);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
    MagicItem * QMagicFound() const;
private:
    BGSObjectInstance Object;  // 0x0
    BGSInventoryEquipSlotIndex SlotIndex;  // 0x10
    MagicItem * pFoundMagic;  // 0x18
    MagicItem * (*CheckFn)(const BGSObjectInstance &, const BGSInventoryItem::Stack &);  // 0x20
};

}  // namespace `anonymous-namespace'

class FindEquippedExtraFunctor {
public:
    FindEquippedExtraFunctor(const BGSObjectInstance & arObject, BGSInventoryEquipSlotIndex aSlotIndex);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arEquippedItem);
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack & arEquippedItem);
    const ExtraDataList * QExtra() const;
private:
    BGSObjectInstance Object;  // 0x0
    BGSInventoryEquipSlotIndex SlotIndex;  // 0x10
    const ExtraDataList * pExtra;  // 0x18
};

namespace `anonymous-namespace' {

class CastWornEnchantmentsVisitor {
    CastWornEnchantmentsVisitor(const `anonymous-namespace'::CastWornEnchantmentsVisitor &);
public:
    CastWornEnchantmentsVisitor(Actor *, MagicCaster *);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
private:
    `anonymous-namespace'::CastWornEnchantmentsVisitor & operator=(const `anonymous-namespace'::CastWornEnchantmentsVisitor &);
    Actor * pActor;  // 0x0
    MagicCaster * pCaster;  // 0x8
    BSScrapArray<TESBoundObject *> UsedSourcesA;  // 0x10
};

class CastAliasSpellVisitor : public TESObjectREFRDef::IAliasFunctor {
    CastAliasSpellVisitor(const `anonymous-namespace'::CastAliasSpellVisitor &);
public:
    CastAliasSpellVisitor(CastPermanentMagicFunctor &);
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias &);
private:
    `anonymous-namespace'::CastAliasSpellVisitor & operator=(const `anonymous-namespace'::CastAliasSpellVisitor &);
    CastPermanentMagicFunctor & SpellFunc;  // 0x8
};

class DispelAliasSpellVisitor : public TESObjectREFRDef::IAliasFunctor {
    DispelAliasSpellVisitor(const `anonymous-namespace'::DispelAliasSpellVisitor &);
public:
    DispelAliasSpellVisitor(Actor *);
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias &);
private:
    `anonymous-namespace'::DispelAliasSpellVisitor & operator=(const `anonymous-namespace'::DispelAliasSpellVisitor &);
    Actor * pActor;  // 0x8
};

class DispelWornItemEnchantsVisitor {
    DispelWornItemEnchantsVisitor(const `anonymous-namespace'::DispelWornItemEnchantsVisitor &);
public:
    DispelWornItemEnchantsVisitor(MagicTarget &, bool);
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
private:
    `anonymous-namespace'::DispelWornItemEnchantsVisitor & operator=(const `anonymous-namespace'::DispelWornItemEnchantsVisitor &);
    MagicTarget & rDispeller;  // 0x0
    bool bNow;  // 0x8
};

class PreloadWornItemEnchantsVisitor {
    PreloadWornItemEnchantsVisitor(const `anonymous-namespace'::PreloadWornItemEnchantsVisitor &);
public:
    PreloadWornItemEnchantsVisitor();
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
private:
    `anonymous-namespace'::PreloadWornItemEnchantsVisitor & operator=(const `anonymous-namespace'::PreloadWornItemEnchantsVisitor &);
};

class UnloadWornItemEnchantsVisitor {
    UnloadWornItemEnchantsVisitor(const `anonymous-namespace'::UnloadWornItemEnchantsVisitor &);
public:
    UnloadWornItemEnchantsVisitor();
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
private:
    `anonymous-namespace'::UnloadWornItemEnchantsVisitor & operator=(const `anonymous-namespace'::UnloadWornItemEnchantsVisitor &);
};

}  // namespace `anonymous-namespace'

class HasSpellVisitor : public Actor::ForEachSpellVisitor {
public:
    HasSpellVisitor(SpellItem * apSearch);
    bool QFound() const;
    virtual BSContainer::ForEachResult operator()(SpellItem & arSpell);
private:
    SpellItem * pSearch;  // 0x8
    bool bFound;  // 0x10
};

class UpdateMagicCasterVisitor {
public:
    UpdateMagicCasterVisitor(float afDelta);
    bool operator()(ActorMagicCaster * apCaster);
private:
    float fDelta;  // 0x0
};

class SumHostileEffectsFunctor : public MagicItemTraversalFunctor {
public:
    SumHostileEffectsFunctor(TESObjectREFR *, TESObjectREFR *);
    float QSum() const;
    virtual BSContainer::ForEachResult operator()(EffectItem *);
private:
    TESObjectREFR * pTarget;  // 0x10
    TESObjectREFR * pCaster;  // 0x18
};

namespace `anonymous-namespace' {

struct CheckSummonedActorEffect {
    CheckSummonedActorEffect(Actor *, bool);
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &);
    ActiveEffect * pFoundEffect;  // 0x0
    Actor * pTarget;  // 0x8
    bool bDispel;  // 0x10
};

}  // namespace `anonymous-namespace'

class IsCastingMagicCasterVisitor {
public:
    IsCastingMagicCasterVisitor(MagicItem *, bool);
    IsCastingMagicCasterVisitor(MagicItem * apSpell);
    void DefaultInit(MagicItem * apSpell);
    bool QIsCasting(unsigned char aucCasters) const;
    unsigned char QCastersCasting() const;
    void SetFindAllCasters(bool abSetting);
    bool operator()(ActorMagicCaster * apCaster);
private:
    MagicItem * pSpell;  // 0x0
    bool bIgnoreReadyState;  // 0x8
    bool bFindAllCasters;  // 0x9
    unsigned char ucCastersCasting;  // 0xa
};

namespace `anonymous-namespace' {

class DispelFirstOnlyFunctor : public MagicItemTraversalFunctor {
    DispelFirstOnlyFunctor(const `anonymous-namespace'::DispelFirstOnlyFunctor &);
public:
    DispelFirstOnlyFunctor(Actor &, MagicItem *);
    virtual BSContainer::ForEachResult operator()(EffectItem *);
private:
    `anonymous-namespace'::DispelFirstOnlyFunctor & operator=(const `anonymous-namespace'::DispelFirstOnlyFunctor &);
    Actor & rTarget;  // 0x10
    MagicItem * pSpell;  // 0x18
};

class StopStartEquipabilityFunctor : public MagicItemTraversalFunctor {
    StopStartEquipabilityFunctor(const `anonymous-namespace'::StopStartEquipabilityFunctor &);
public:
    StopStartEquipabilityFunctor(Actor &, bool);
    virtual BSContainer::ForEachResult operator()(EffectItem *);
private:
    `anonymous-namespace'::StopStartEquipabilityFunctor & operator=(const `anonymous-namespace'::StopStartEquipabilityFunctor &);
    Actor & rTarget;  // 0x10
    bool bStart;  // 0x18
};

}  // namespace `anonymous-namespace'

struct FindCasterBySpellFunctor {
    FindCasterBySpellFunctor(MagicItem * apSpell);
    bool operator()(ActorMagicCaster * apCaster);
    MagicItem * pSpell;  // 0x0
    ActorMagicCaster * pCaster;  // 0x8
};

class ReAddCasterLightsVisitor {
public:
    ReAddCasterLightsVisitor(ShadowSceneNode & arShadowSceneNode);
    bool operator()(ActorMagicCaster * apCaster);
private:
    ShadowSceneNode * pShadowSceneNode;  // 0x0
};
