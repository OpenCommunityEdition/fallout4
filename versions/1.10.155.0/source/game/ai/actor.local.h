#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "game/ai/movement/movementmessagemap.h"
#include "shared/ai/packagedefs.h"
#include "shared/ai/packagelist.h"
#include "shared/animation/animationsystemutils.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"

class AIProcess;
class Actor;
class ActorKnowledge;
class BGSEquipSlot;
class BGSInventoryItem;
class BGSLoadFormBuffer;
class BGSObjectInstance;
class BGSRefAlias;
class BGSSaveFormBuffer;
class BSAnimationGraphManager;
class BSFixedString;
class BSTempEffect;
class BShkbAnimationGraph;
class Crime;
class ExtraDataList;
class FindObjRefIDFunctor;
class HandleManager;
class MagicCaster;
class MovementMessageWarpToLocation;
class NiTransform;
class PutItemInReferenceFunctor;
class TESBoundObject;
class TESFaction;
class TESForm;
class TESNPC;
class TESObjectREFR;
class TESPackage;
class bhkNPCollisionObject;
struct DamageImpactData;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSPointerHandleManagerInterface;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class NiPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

namespace `anonymous-namespace' {

struct AddPackagesToListFunc : public PackageList::IPackageVisitor {
private:
    AddPackagesToListFunc(const `anonymous-namespace'::AddPackagesToListFunc &);
    AddPackagesToListFunc();
public:
    AddPackagesToListFunc(BSScrapArray<TESPackage *> &);
    virtual BSContainer::ForEachResult VisitPackage(TESPackage *);
    BSContainer::ForEachResult operator()(TESPackage *);
private:
    const `anonymous-namespace'::AddPackagesToListFunc & operator=(const `anonymous-namespace'::AddPackagesToListFunc &);
    BSScrapArray<TESPackage *> & rListA;  // 0x8
};

class AliasAddPackagesToListFunc : public TESObjectREFRDef::IAliasFunctor {
    AliasAddPackagesToListFunc(const `anonymous-namespace'::AliasAddPackagesToListFunc &);
    AliasAddPackagesToListFunc();
public:
    AliasAddPackagesToListFunc(BSScrapArray<TESPackage *> &, const TESPackage &);
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias &);
    bool QFoundAlias();
private:
    const `anonymous-namespace'::AliasAddPackagesToListFunc & operator=(const `anonymous-namespace'::AliasAddPackagesToListFunc &);
    BSScrapArray<TESPackage *> & rListA;  // 0x8
    const TESPackage & rCurrentPackage;  // 0x10
    bool bFoundAlias;  // 0x18
};

class DeathItemAdder : public TESObjectREFRDef::IAliasFunctor {
    DeathItemAdder(const `anonymous-namespace'::DeathItemAdder &);
public:
    DeathItemAdder(Actor &);
    bool QAdded() const;
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias &);
private:
    `anonymous-namespace'::DeathItemAdder & operator=(const `anonymous-namespace'::DeathItemAdder &);
    Actor & rActor;  // 0x8
    bool bAdded;  // 0x10
};

struct QualifyAsCurrentPackage : public PackageList::IPackageVisitor {
    QualifyAsCurrentPackage(Actor *);
    virtual BSContainer::ForEachResult VisitPackage(TESPackage *);
    Actor * pActor;  // 0x8
    TESPackage * pResult;  // 0x10
};

struct RemoveSinksVisitor {
private:
    RemoveSinksVisitor(const `anonymous-namespace'::RemoveSinksVisitor &);
public:
    RemoveSinksVisitor(Actor &);
    void operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &) const;
private:
    `anonymous-namespace'::RemoveSinksVisitor & operator=(const `anonymous-namespace'::RemoveSinksVisitor &);
public:
    Actor & rActor;  // 0x0
};

struct GetActiveGraphInfoFunctor {
private:
    GetActiveGraphInfoFunctor(const `anonymous-namespace'::GetActiveGraphInfoFunctor &);
public:
    GetActiveGraphInfoFunctor(NiTransform &);
    void operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &) const;
private:
    `anonymous-namespace'::GetActiveGraphInfoFunctor & operator=(const `anonymous-namespace'::GetActiveGraphInfoFunctor &);
public:
    NiTransform & rCharacterRootTransform;  // 0x0
    bool bWrote;  // 0x8
};

}  // namespace `anonymous-namespace'

class FlagRestartMagicShaderForActorFunctor {
public:
    FlagRestartMagicShaderForActorFunctor(Actor * apTarget);
    BSContainer::ForEachResult operator()(BSTempEffect * apEffect);
private:
    Actor * pEffectTarget;  // 0x0
};

class EquipActorOutfitItemsFunctor : public TESObjectREFR::HandleOutfitItemsFunctor {
public:
    EquipActorOutfitItemsFunctor(unsigned int auiOutfitID, TESObjectREFR & arInventoryOwner, bool abQueueItem);
    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem & arTuple);
    virtual BSContainer::ForEachResult operator()(const BSTTuple<TESBoundObject *, TESObjectREFR::HandleOutfitItemsFunctor::SecondData> & arTuple);
    bool bQueueItem;  // 0x40
};

class UnequipObjectFunctor {
public:
    UnequipObjectFunctor(Actor * apActor);
    void operator()(const BGSObjectInstance & arObject, const BGSEquipSlot * apEquipSlot);
private:
    Actor * pActor;  // 0x0
};

class GetBestFoodItemFunctor {
public:
    GetBestFoodItemFunctor();
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    TESBoundObject * QObj() const;
private:
    TESBoundObject * pObj;  // 0x0
};

class HasObjectsFunctor {
public:
    HasObjectsFunctor(TESBoundObject * apObj, PACKAGE_OBJECT_TYPE aeObjectType, int aiNumber, AIProcess * apProcess, PACKAGE_OBJECT_TYPE aeMatchID);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    bool QHasObjects() const;
    PACKAGE_OBJECT_TYPE QMatchID() const;
private:
    TESBoundObject * pObj;  // 0x0
    PACKAGE_OBJECT_TYPE eObjectType;  // 0x8
    int iNumber;  // 0xc
    AIProcess * pProcess;  // 0x10
    PACKAGE_OBJECT_TYPE eMatchID;  // 0x18
    int iAmount;  // 0x1c
};

class PutItemInReferenceFunctor {
    PutItemInReferenceFunctor(const PutItemInReferenceFunctor &);
public:
    PutItemInReferenceFunctor(TESObjectREFR & arSourceRef, TESObjectREFR * apTargetRef, TESBoundObject * apObj, int aiNumber);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
private:
    PutItemInReferenceFunctor & operator=(const PutItemInReferenceFunctor &);
    TESObjectREFR & rSourceRef;  // 0x0
    TESObjectREFR * pTargetRef;  // 0x8
    TESBoundObject * pObj;  // 0x10
    int iNumber;  // 0x18
};

class CalcEquippedWeightFunctor {
public:
    CalcEquippedWeightFunctor(Actor * apOwner);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arEquippedItem);
    float QTotal() const;
private:
    Actor * pOwner;  // 0x0
    float fTotal;  // 0x8
};

class FindObjRefIDFunctor {
    FindObjRefIDFunctor(const FindObjRefIDFunctor &);
public:
    FindObjRefIDFunctor(TESBoundObject * apObject, unsigned int aiID);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    BSContainer::ForEachResult operator()(const ExtraDataList & arItem);
    bool QFound() const;
private:
    FindObjRefIDFunctor & operator=(const FindObjRefIDFunctor &);
    TESBoundObject * pObject;  // 0x0
    unsigned int iID;  // 0x8
    bool bFound;  // 0xc
};

class SaveLoadMagicCasterVisitor {
public:
    virtual ~SaveLoadMagicCasterVisitor();
    virtual bool operator()(MagicSystem::CastingSource) = 0;
    SaveLoadMagicCasterVisitor(Actor * apCastersOwner);
    unsigned char QActiveCasters() const;
protected:
    Actor * pCastersOwner;  // 0x8
    unsigned char ucActiveCasters;  // 0x10
};

class SaveGameMagicCasterVisitor : public SaveLoadMagicCasterVisitor {
public:
    SaveGameMagicCasterVisitor(BGSSaveFormBuffer * apBuffer, Actor * apCastersOwner);
    virtual bool operator()(MagicSystem::CastingSource aeCastingSource);
    void TriggerSaveMode();
private:
    BGSSaveFormBuffer * pBuffer;  // 0x18
    bool bTrackMode;  // 0x20
};

class LoadGameMagicCasterVisitor : public SaveLoadMagicCasterVisitor {
public:
    LoadGameMagicCasterVisitor(BGSLoadFormBuffer * apBuffer, Actor * apCastersOwner, unsigned char aucActiveCasters);
    virtual bool operator()(MagicSystem::CastingSource aeCastingSource);
private:
    BGSLoadFormBuffer * pBuffer;  // 0x18
};

class FinishLoadGameMagicCasterVisitor {
public:
    FinishLoadGameMagicCasterVisitor(BGSLoadFormBuffer * apLoadGameBuffer);
    bool operator()(MagicCaster * apCaster);
private:
    BGSLoadFormBuffer * pLoadGameBuffer;  // 0x0
};

class RevertSelectedSpellFunctor : public SaveLoadMagicCasterVisitor {
public:
    RevertSelectedSpellFunctor(Actor * apCastersOwner);
    virtual bool operator()(MagicSystem::CastingSource aeCastingSource);
};

class ClearActorCachedFightReactionFunctor {
public:
    ClearActorCachedFightReactionFunctor(Actor * apActor);
    bool operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
protected:
    Actor * pActor;  // 0x0
};

class ClearKnowledgeCachedFightReactionFunctor {
public:
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<ActorKnowledge> &) const;
};

class FindHorsetoRideFunctor {
public:
    FindHorsetoRideFunctor(Actor * apActor);
    bool operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);
    Actor * pActor;  // 0x0
    Actor * pHorse;  // 0x8
    bool bSteal;  // 0x10
};

namespace `anonymous-namespace' {

class ProcessDamageImpactsVisitor {
public:
    ProcessDamageImpactsVisitor(Actor *);
    BSContainer::ForEachResult operator()(bhkNPCollisionObject *, DamageImpactData *);
private:
    Actor * pActor;  // 0x0
};

class FindActorsToRespondToCrimeinHighListVisitor {
    FindActorsToRespondToCrimeinHighListVisitor(const `anonymous-namespace'::FindActorsToRespondToCrimeinHighListVisitor &);
public:
    FindActorsToRespondToCrimeinHighListVisitor(BSScrapArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > &, const Crime &);
    bool operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > &);
private:
    `anonymous-namespace'::FindActorsToRespondToCrimeinHighListVisitor & operator=(const `anonymous-namespace'::FindActorsToRespondToCrimeinHighListVisitor &);
    BSScrapArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > & arActorArray;  // 0x0
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spCriminal;  // 0x8
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spTarget;  // 0x10
};

}  // namespace `anonymous-namespace'

struct FindNPCActorInFactionFunctor {
    FindNPCActorInFactionFunctor(TESFaction * apFaction);
    BSContainer::ForEachResult operator()(TESForm * apForm);
    TESNPC * pNPC;  // 0x0
    Actor * pActor;  // 0x8
    TESFaction * pFaction;  // 0x10
};

namespace `anonymous-namespace' {

struct CalculateFactionFightReactionFunctor {
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<ActorKnowledge> &);
};

}  // namespace `anonymous-namespace'

class ClearMagicNodeVisitor {
public:
    bool operator()(MagicCaster * apCaster);
};

namespace `anonymous-namespace' {

class DefaultMessageMap : public ActorMovementMessageMap<16>, public BSTSingletonSDM<DefaultMessageMap, BSTSingletonSDMOpStaticBuffer> {
public:
    DefaultMessageMap();
};

struct OnWarpToMultipleAdapter {
private:
    OnWarpToMultipleAdapter(const `anonymous-namespace'::OnWarpToMultipleAdapter &);
public:
    OnWarpToMultipleAdapter(Actor &);
    BSContainer::ForEachResult operator()(const MovementMessageWarpToLocation &);
private:
    const `anonymous-namespace'::OnWarpToMultipleAdapter & operator=(const `anonymous-namespace'::OnWarpToMultipleAdapter &);
    Actor & rActor;  // 0x0
};

class GetClothingValueVisitor {
    GetClothingValueVisitor(const `anonymous-namespace'::GetClothingValueVisitor &);
public:
    GetClothingValueVisitor(float, float);
    float QTotal() const;
    BSContainer::ForEachResult operator()(const BGSInventoryItem &);
private:
    `anonymous-namespace'::GetClothingValueVisitor & operator=(const `anonymous-namespace'::GetClothingValueVisitor &);
    float fTotal;  // 0x0
    float fArmorScale;  // 0x4
    float fArmorBase;  // 0x8
};

struct SetSubGraphFloatVariableFunctor {
private:
    SetSubGraphFloatVariableFunctor(const `anonymous-namespace'::SetSubGraphFloatVariableFunctor &);
public:
    SetSubGraphFloatVariableFunctor(const BSFixedString &, float);
    BSContainer::ForEachResult operator()(BSAnimationGraphManager &);
private:
    `anonymous-namespace'::SetSubGraphFloatVariableFunctor & operator=(const `anonymous-namespace'::SetSubGraphFloatVariableFunctor &);
    AnimationSystemUtils::SetGraphVariableFunctor<float> SetVariableFunctor;  // 0x0
};

class EnsureAliasCanBePickpocketedFunc : public TESObjectREFRDef::IAliasFunctor {
public:
    EnsureAliasCanBePickpocketedFunc();
    virtual BSContainer::ForEachResult operator()(const BGSRefAlias &);
    bool CanBePickpocketed;  // 0x8
};

}  // namespace `anonymous-namespace'
