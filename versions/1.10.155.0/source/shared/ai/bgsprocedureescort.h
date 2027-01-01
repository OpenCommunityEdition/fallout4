#pragma once
#include "bscore/bstarray.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "shared/ai/bgsdeferredpathhelper.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class Actor;
class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedureEscortExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSVisitProceduresInitActorLocation;
class BSActorPathingMessageQueue;
class BSPathingLocation;
class BSPathingRequest;
class BSTArrayHeapAllocator;
class CustomActorPackageData;
class IAIWorldLocation;
class IPackageDataAIWorldLocationHandle;
class IProcedureTreeExecState;
class PathingRequest;
class TESPackage;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSTArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

extern const BGSProcedureParamInfo kProcedureEscortParamTypes[];

class BGSProcedureEscort : public BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes> {
public:
    BGSProcedureEscort() {}
    virtual ~BGSProcedureEscort() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual void InitActorAnimPose(BGSProcessContext & arContext) const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * GetEscortTargets(BGSProcessContext & arContext) const;
#ifdef BETAVERSION
protected:
    virtual void RenderDebugInfo(BGSProcedureTreeDebugInfoContext & arDebugInfoContext) const;
public:
#endif
    static void InitSDM();
protected:
    void ProcessHigh(BGSProcessContext & arContext) const;
    void ProcessLow(BGSProcessContext & arContext) const;
    void InitFollowers(BGSProcessContext & arContext) const;
    bool ShouldWaitForEscortTarget(BGSProcessContext & arContext, Actor * apActor, Actor * apEscortedActor, BSPathingLocation & goalLoc, float afGoalRadius, float afWaitDistance, bool * abSlowDownOut, bool * apbResultAvailable, float * apfDistEscorterToGoal, float * apfDistEscortedToGoal) const;
    void CreateFollower(Actor & arFollower, Actor & arLeader, IPackageDataAIWorldLocationHandle * apDestination, TESPackage * apEscortPack, float afMinRadius, float afMaxRadius, bool abRideHorse) const;
};

class BGSProcedureEscortExecState : public BGSTypedItem<BGSProcedureEscortExecState, IProcedureTreeExecState> {
public:
    BGSProcedureEscortExecState();
    virtual ~BGSProcedureEscortExecState();
    virtual void RecycleChildren();
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    virtual void CleanUp(BGSProcedureCleanUpContext & arContext);
    const IAIWorldLocation * pDestination;  // 0x8
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> EscortedActorsA;  // 0x10
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;  // 0x28
    BGSDeferredPathHelper DeferredPathHelper;  // 0x30
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spMeToGoalRequest;  // 0x48
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spEscortedToGoalRequest;  // 0x50
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spMeToGoalMessageQueue;  // 0x58
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spEscortedToGoalMessageQueue;  // 0x60
    float fStartStopDelay;  // 0x68
    AITimeStamp WaitEventTime;  // 0x6c
    float fDistEscorterToGoal;  // 0x70
    float fDistEscortedToGoal;  // 0x74
    bool bInitialized;  // 0x78
    bool bPreferPreferredPath;  // 0x79
    bool bWaitingForEscortedActors;  // 0x7a
    bool bEscorterArrived;  // 0x7b
    bool bSucceeded;  // 0x7c
};
