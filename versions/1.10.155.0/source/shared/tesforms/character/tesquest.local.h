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

namespace {

struct TextDataClearFunc {
    BSContainer::ForEachResult operator()(BGSBaseAlias *);
};

}

struct BGSLocationReferenceIDArray {
    BGSLocation *pLocation;
    BSTArray<unsigned int, BSTArrayHeapAllocator> ReferenceIDArray;
};

class QueuedPromoteQuestTask : public QueuedPromoteReferencesTask {
public:
    QueuedPromoteQuestTask(TESQuest *apQuest);
    virtual bool GetDescription(char *apDescription, unsigned int aiSize) const;
    void AddReference(unsigned int aiFormID, BGSLocation *apLocation);
    virtual void Run();
    virtual void Finish();
    virtual void PostProcess();
protected:
    TESQuest *pQuest;
    BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator> LocationReferencesArray;
};

class FindUnloadedDataForSpecialRefVisitor {
public:
    FindUnloadedDataForSpecialRefVisitor(UnloadedRefData *apOutData, unsigned int auiSearchID);
    BSContainer::ForEachResult operator()(const SpecialRefData &aData);
private:
    UnloadedRefData *pFoundData;
    unsigned int uiSearchID;
};

namespace {

struct UNLOADED_NPC_DATA {
    UNLOADED_NPC_DATA();
    unsigned int uiRefFormID;
    TESNPC *pNPC;
    BGSLocation *pLocation;
    BGSLocation *pEditorLoc;
};

class FindUnloadedUniqueNPCRefsForAliasVisitor {
public:
    FindUnloadedUniqueNPCRefsForAliasVisitor(BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator> *, BGSRefAlias *, BGSLocation *, const TESQuest *);
    BSContainer::ForEachResult operator()(const UniqueNPCData &);
private:
    BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator> *pGoodRefArray;
    BGSRefAlias *pAlias;
    const TESQuest *pQuest;
    BGSLocation *pThisLoc;
    NiPointer<TESObjectREFR> spTestRef;
    ConditionCheckParams ParamData;
};

class FindUnloadedSpecialRefsForRefTypeVisitor {
public:
    FindUnloadedSpecialRefsForRefTypeVisitor(BSTArray<SpecialRefData, BSTArrayHeapAllocator> *, BGSRefAlias *);
    BSContainer::ForEachResult operator()(const SpecialRefData &);
private:
    BSTArray<SpecialRefData, BSTArrayHeapAllocator> *pGoodDataArray;
    const BGSLocationRefType *pRefType;
    const BGSRefAlias *pAlias;
    bool bAllowDead;
    bool bAllowDisabled;
    bool bAllowReserved;
    bool bAllowDestroyed;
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
    ConditionCheckParams ParamData;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> *pGoodDataArray;
    PeriodicUpdateTimer *pTimer;
    const TESCondition *pConditions;
    TESObjectREFR *pTimeOutRef;
    unsigned int uiTimeOutID;
    bool bAllowDead;
    bool bAllowDisabled;
    bool bAllowReserved;
    bool bAllowDestroyed;
    bool bContinued;
};

struct FindRefConditionalStateData {
    FindRefConditionalStateData();
    void Reset();
    void Clear();
    CheckRefAgainstConditionsFunc ConditionChecker;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> GoodLoadedRefs;
    BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator> GoodUnloadedRefs;
    BGSLocation *pTimeOutLoc;
    bool bCheckedLoaded;
    bool bCheckedUnloaded;
    bool bCheckedAttached;
    bool bFillingCache;
};

struct SharedConditionCache {
    TESCondition *pConditions;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> ValidLoadedRefA;
    BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator> ValidUnloadedRefA;
};

template <class T>
struct ForEachWorldSpaceFunctor {
    // TODO ForEachWorldSpaceFunctor: DEPENDENT ForEachWorldSpaceFunctor(const ForEachWorldSpaceFunctor<T> &)
    // TODO ForEachWorldSpaceFunctor: DEPENDENT ForEachWorldSpaceFunctor(CheckRefAgainstConditionsFunc *, DEPENDENT, DEPENDENT, TESWorldSpace *)
    BSContainer::ForEachResult operator()(TESForm *);
protected:
    ForEachWorldSpaceFunctor<T> &operator=(const ForEachWorldSpaceFunctor<T> &);
    // TODO uiStartKey: its type differs between instantiations, such as unsigned int
    // TODO uiInvalidCellKey: its type differs between instantiations, such as unsigned int
    // TODO bRun: its type differs between instantiations, such as bool
public:
    BSContainer::ForEachResult fer;
    CheckRefAgainstConditionsFunc *pFunc;
    TESWorldSpace *pStartingWorld;
};

class FindUnloadedUniqueActorForAliasVisitor {
public:
    FindUnloadedUniqueActorForAliasVisitor(UNLOADED_NPC_DATA *, BGSRefAlias *);
    BSContainer::ForEachResult operator()(const UniqueNPCData &);
    bool QFound() const;
private:
    UNLOADED_NPC_DATA *pOutData;
    BGSRefAlias *pAlias;
    bool bFound;
};

struct LocationUnloadedUniqueActorFunctor {
private:
    LocationUnloadedUniqueActorFunctor(const LocationUnloadedUniqueActorFunctor &);
public:
    LocationUnloadedUniqueActorFunctor(FindUnloadedUniqueActorForAliasVisitor &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    LocationUnloadedUniqueActorFunctor &operator=(const LocationUnloadedUniqueActorFunctor &);
public:
    FindUnloadedUniqueActorForAliasVisitor &rFunc;
    BGSLocation *pLoc;
};

struct CheckUnloadedRefsFunctor {
private:
    CheckUnloadedRefsFunctor(const CheckUnloadedRefsFunctor &);
public:
    CheckUnloadedRefsFunctor(FindRefConditionalStateData &, BGSRefAlias *, const TESQuest *, PeriodicUpdateTimer *);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    CheckUnloadedRefsFunctor &operator=(const CheckUnloadedRefsFunctor &);
public:
    FindRefConditionalStateData &rStateData;
    BGSRefAlias *pAlias;
    const TESQuest *pQuest;
    PeriodicUpdateTimer *pTimer;
};

struct GetAllGoodLocationsFunctor {
private:
    GetAllGoodLocationsFunctor(const GetAllGoodLocationsFunctor &);
public:
    GetAllGoodLocationsFunctor(BGSLocAlias *, const TESQuest *, BSScrapArray<BGSLocation *> &, BSScrapArray<BGSLocation *> &, BGSKeyword *);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    GetAllGoodLocationsFunctor &operator=(const GetAllGoodLocationsFunctor &);
public:
    BGSLocAlias *pAlias;
    NiPointer<TESObjectREFR> spRef;
    BSScrapArray<BGSLocation *> &rClearedLocs;
    BSScrapArray<BGSLocation *> &rUnclearedLocs;
    const TESQuest *pQuest;
    BGSKeyword *pForcedKeyword;
    bool bSetTempData;
};

struct OLD_QUEST_DATA {
    OLD_QUEST_DATA();
    unsigned char ucFlags;
    unsigned char ucPriority;
    float fQuestDelayTime;
    QUEST_TYPE eQuestType;
};

template <class T, class U>
struct TargetsUpdater {
    TargetsUpdater(BSTArray<TESQuestTarget *, U> &, TESQuest *, BGSQuestObjective *, bool);
    BSContainer::ForEachResult operator()(TESQuestTarget *);
private:
    TargetsUpdater<TESQuestTarget *, U> &operator=(const TargetsUpdater<TESQuestTarget *, U> &);
public:
    BSTArray<TESQuestTarget *, U> &TargetArray;
    TESQuest *pQuest;
    BGSQuestObjective *pObjective;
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
    TESQuest *pTestQuest;
    bool bSafe;
};

class ContainsKeywordDialogueFunctor {
public:
    ContainsKeywordDialogueFunctor(BGSKeyword *, BGSDialogueBranch *);
    BSContainer::ForEachResult operator()(TESTopic *);
    TESTopic *pResult;
    BGSKeyword *pKeyword;
    BGSDialogueBranch *pBranch;
};

struct FindForceIntoFunc {
    FindForceIntoFunc(unsigned int);
    BSContainer::ForEachResult operator()(const BGSBaseAlias *);
    bool bFound;
    unsigned int uiSearchID;
};

struct SetForcedIntoFunc {
    SetForcedIntoFunc(const TESQuest *);
    BSContainer::ForEachResult operator()(BGSBaseAlias *);
    const TESQuest *pQuest;
};

}
