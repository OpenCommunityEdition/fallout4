#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/tescondition.h"
#include "shared/misc/bgsdynamicpersistencemanager.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"

class Actor;
class BGSBaseAlias;
class BGSDialogueBranch;
class BGSKeyword;
class BGSLocAlias;
class BGSLocation;
class BGSLocationRefType;
class BGSQuestObjective;
class BGSRefAlias;
class BSTArrayHeapAllocator;
class PeriodicUpdateTimer;
class TESCondition;
class TESForm;
class TESNPC;
class TESObjectREFR;
class TESQuest;
class TESQuestTarget;
class TESTopic;
class TESWorldSpace;
struct BGSLocationReferenceIDArray;
struct SpecialRefData;
struct UniqueNPCData;
struct UnloadedRefData;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSTArray;
template <class T> class BSScrapArray;
template <class T> class NiPointer;
template <int T, int U> class BSUntypedPointerHandle;

namespace `anonymous-namespace' {

struct TextDataClearFunc {
    BSContainer::ForEachResult operator()(BGSBaseAlias *);
};

}  // namespace `anonymous-namespace'

struct BGSLocationReferenceIDArray {
    BGSLocation * pLocation;  // 0x0
    BSTArray<unsigned int, BSTArrayHeapAllocator> ReferenceIDArray;  // 0x8
};

class QueuedPromoteQuestTask : public QueuedPromoteReferencesTask {
public:
    QueuedPromoteQuestTask(TESQuest * apQuest);
    virtual bool GetDescription(char * apDescription, unsigned int aiSize) const;
    void AddReference(unsigned int aiFormID, BGSLocation * apLocation);
    virtual void Run();
    virtual void Finish();
    virtual void PostProcess();
protected:
    TESQuest * pQuest;  // 0x78
    BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator> LocationReferencesArray;  // 0x80
};

class FindUnloadedDataForSpecialRefVisitor {
public:
    FindUnloadedDataForSpecialRefVisitor(UnloadedRefData * apOutData, unsigned int auiSearchID);
    BSContainer::ForEachResult operator()(const SpecialRefData & aData);
private:
    UnloadedRefData * pFoundData;  // 0x0
    unsigned int uiSearchID;  // 0x8
};

namespace `anonymous-namespace' {

struct UNLOADED_NPC_DATA {
    UNLOADED_NPC_DATA();
    unsigned int uiRefFormID;  // 0x0
    TESNPC * pNPC;  // 0x8
    BGSLocation * pLocation;  // 0x10
    BGSLocation * pEditorLoc;  // 0x18
};

class FindUnloadedUniqueNPCRefsForAliasVisitor {
public:
    FindUnloadedUniqueNPCRefsForAliasVisitor(BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator> *, BGSRefAlias *, BGSLocation *, const TESQuest *);
    BSContainer::ForEachResult operator()(const UniqueNPCData &);
private:
    BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator> * pGoodRefArray;  // 0x0
    BGSRefAlias * pAlias;  // 0x8
    const TESQuest * pQuest;  // 0x10
    BGSLocation * pThisLoc;  // 0x18
    NiPointer<TESObjectREFR> spTestRef;  // 0x20
    ConditionCheckParams ParamData;  // 0x28
};

class FindUnloadedSpecialRefsForRefTypeVisitor {
public:
    FindUnloadedSpecialRefsForRefTypeVisitor(BSTArray<SpecialRefData, BSTArrayHeapAllocator> *, BGSRefAlias *);
    BSContainer::ForEachResult operator()(const SpecialRefData &);
private:
    BSTArray<SpecialRefData, BSTArrayHeapAllocator> * pGoodDataArray;  // 0x0
    const BGSLocationRefType * pRefType;  // 0x8
    const BGSRefAlias * pAlias;  // 0x10
    bool bAllowDead;  // 0x18
    bool bAllowDisabled;  // 0x19
    bool bAllowReserved;  // 0x1a
    bool bAllowDestroyed;  // 0x1b
};

class CheckRefAgainstConditionsFunc : public TESObjectREFRDef::ILinkedReferenceFunctor {
public:
    CheckRefAgainstConditionsFunc();
    void SetEvalData(const TESCondition *, const TESQuest *, bool, bool, bool, bool);
    BSContainer::ForEachResult operator()(TESObjectREFR *) const;
    virtual BSContainer::ForEachResult operator()(BGSKeyword *, TESObjectREFR *) const;
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >) const;
    void Clear();
    bool QTimedOut() const;
    void ReGetTimedOutRef(NiPointer<TESObjectREFR> &);
    bool QContinued() const;
    void ClearContinued();
    void SetTimer(PeriodicUpdateTimer *);
    void SetOutputArray(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> *);
private:
    ConditionCheckParams ParamData;  // 0x8
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * pGoodDataArray;  // 0x70
    PeriodicUpdateTimer * pTimer;  // 0x78
    const TESCondition * pConditions;  // 0x80
    TESObjectREFR * pTimeOutRef;  // 0x88
    unsigned int uiTimeOutID;  // 0x90
    bool bAllowDead;  // 0x94
    bool bAllowDisabled;  // 0x95
    bool bAllowReserved;  // 0x96
    bool bAllowDestroyed;  // 0x97
    bool bContinued;  // 0x98
};

struct FindRefConditionalStateData {
    FindRefConditionalStateData();
    void Reset();
    void Clear();
    `anonymous-namespace'::CheckRefAgainstConditionsFunc ConditionChecker;  // 0x0
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> GoodLoadedRefs;  // 0xa0
    BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator> GoodUnloadedRefs;  // 0xb8
    BGSLocation * pTimeOutLoc;  // 0xd0
    bool bCheckedLoaded;  // 0xd8
    bool bCheckedUnloaded;  // 0xd9
    bool bCheckedAttached;  // 0xda
    bool bFillingCache;  // 0xdb
};

struct SharedConditionCache {
    TESCondition * pConditions;  // 0x0
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> ValidLoadedRefA;  // 0x8
    BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator> ValidUnloadedRefA;  // 0x20
};

template <class T>
struct ForEachWorldSpaceFunctor {
    // TODO ForEachWorldSpaceFunctor: DEPENDENT ForEachWorldSpaceFunctor(const `anonymous-namespace'::ForEachWorldSpaceFunctor<T> &)
    // TODO ForEachWorldSpaceFunctor: DEPENDENT ForEachWorldSpaceFunctor(`anonymous-namespace'::CheckRefAgainstConditionsFunc *, DEPENDENT, DEPENDENT, TESWorldSpace *)
    BSContainer::ForEachResult operator()(TESForm *);
protected:
    `anonymous-namespace'::ForEachWorldSpaceFunctor<T> & operator=(const `anonymous-namespace'::ForEachWorldSpaceFunctor<T> &);
    // TODO uiStartKey: its type differs between instantiations, such as unsigned int
    // TODO uiInvalidCellKey: its type differs between instantiations, such as unsigned int
    // TODO bRun: its type differs between instantiations, such as bool
public:
    BSContainer::ForEachResult fer;
    `anonymous-namespace'::CheckRefAgainstConditionsFunc * pFunc;
    TESWorldSpace * pStartingWorld;
};

class FindUnloadedUniqueActorForAliasVisitor {
public:
    FindUnloadedUniqueActorForAliasVisitor(`anonymous-namespace'::UNLOADED_NPC_DATA *, BGSRefAlias *);
    BSContainer::ForEachResult operator()(const UniqueNPCData &);
    bool QFound() const;
private:
    `anonymous-namespace'::UNLOADED_NPC_DATA * pOutData;  // 0x0
    BGSRefAlias * pAlias;  // 0x8
    bool bFound;  // 0x10
};

struct LocationUnloadedUniqueActorFunctor {
private:
    LocationUnloadedUniqueActorFunctor(const `anonymous-namespace'::LocationUnloadedUniqueActorFunctor &);
public:
    LocationUnloadedUniqueActorFunctor(`anonymous-namespace'::FindUnloadedUniqueActorForAliasVisitor &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    `anonymous-namespace'::LocationUnloadedUniqueActorFunctor & operator=(const `anonymous-namespace'::LocationUnloadedUniqueActorFunctor &);
public:
    `anonymous-namespace'::FindUnloadedUniqueActorForAliasVisitor & rFunc;  // 0x0
    BGSLocation * pLoc;  // 0x8
};

struct CheckUnloadedRefsFunctor {
private:
    CheckUnloadedRefsFunctor(const `anonymous-namespace'::CheckUnloadedRefsFunctor &);
public:
    CheckUnloadedRefsFunctor(`anonymous-namespace'::FindRefConditionalStateData &, BGSRefAlias *, const TESQuest *, PeriodicUpdateTimer *);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    `anonymous-namespace'::CheckUnloadedRefsFunctor & operator=(const `anonymous-namespace'::CheckUnloadedRefsFunctor &);
public:
    `anonymous-namespace'::FindRefConditionalStateData & rStateData;  // 0x0
    BGSRefAlias * pAlias;  // 0x8
    const TESQuest * pQuest;  // 0x10
    PeriodicUpdateTimer * pTimer;  // 0x18
};

struct GetAllGoodLocationsFunctor {
private:
    GetAllGoodLocationsFunctor(const `anonymous-namespace'::GetAllGoodLocationsFunctor &);
public:
    GetAllGoodLocationsFunctor(BGSLocAlias *, const TESQuest *, BSScrapArray<BGSLocation *> &, BSScrapArray<BGSLocation *> &, BGSKeyword *);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    `anonymous-namespace'::GetAllGoodLocationsFunctor & operator=(const `anonymous-namespace'::GetAllGoodLocationsFunctor &);
public:
    BGSLocAlias * pAlias;  // 0x0
    NiPointer<TESObjectREFR> spRef;  // 0x8
    BSScrapArray<BGSLocation *> & rClearedLocs;  // 0x10
    BSScrapArray<BGSLocation *> & rUnclearedLocs;  // 0x18
    const TESQuest * pQuest;  // 0x20
    BGSKeyword * pForcedKeyword;  // 0x28
    bool bSetTempData;  // 0x30
};

struct OLD_QUEST_DATA {
    OLD_QUEST_DATA();
    unsigned char ucFlags;  // 0x0
    unsigned char ucPriority;  // 0x1
    float fQuestDelayTime;  // 0x4
    QUEST_TYPE eQuestType;  // 0x8
};

template <class T, class U>
struct TargetsUpdater {
    TargetsUpdater(BSTArray<TESQuestTarget *, U> &, TESQuest *, BGSQuestObjective *, bool);
    BSContainer::ForEachResult operator()(TESQuestTarget *);
private:
    `anonymous-namespace'::TargetsUpdater<TESQuestTarget *, U> & operator=(const `anonymous-namespace'::TargetsUpdater<TESQuestTarget *, U> &);
public:
    BSTArray<TESQuestTarget *, U> & TargetArray;
    TESQuest * pQuest;
    BGSQuestObjective * pObjective;
    bool bForceRepath;
};

struct QuestSorter {
    int operator()(const TESQuest *, const TESQuest *) const;
};

struct ActorDialogueChecker {
private:
    ActorDialogueChecker();
public:
    ActorDialogueChecker(TESQuest *);
    BSContainer::ForEachResult operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >);
    bool QSafe() const;
private:
    TESQuest * pTestQuest;  // 0x0
    bool bSafe;  // 0x8
};

class ContainsKeywordDialogueFunctor {
public:
    ContainsKeywordDialogueFunctor(BGSKeyword *, BGSDialogueBranch *);
    BSContainer::ForEachResult operator()(TESTopic *);
    TESTopic * pResult;  // 0x0
    BGSKeyword * pKeyword;  // 0x8
    BGSDialogueBranch * pBranch;  // 0x10
};

struct FindForceIntoFunc {
    FindForceIntoFunc(unsigned int);
    BSContainer::ForEachResult operator()(const BGSBaseAlias *);
    bool bFound;  // 0x0
    unsigned int uiSearchID;  // 0x4
};

struct SetForcedIntoFunc {
    SetForcedIntoFunc(const TESQuest *);
    BSContainer::ForEachResult operator()(BGSBaseAlias *);
    const TESQuest * pQuest;  // 0x0
};

}  // namespace `anonymous-namespace'
