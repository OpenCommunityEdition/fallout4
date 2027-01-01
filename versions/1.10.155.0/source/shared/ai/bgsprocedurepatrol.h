#pragma once
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgspackagedataref.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class BGSLoadFormBuffer;
class BGSPackageDataList;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedurePatrolExecState;
class BGSProcedureSitSleepExecState;
class BGSProcedureUseIdleMarkerExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSVisitProceduresInitActorLocation;
class BSActorPathingMessageQueue;
class BSPathingSolution;
class CustomActorPackageData;
class IProcedureTreeExecState;
class PathingRequest;
class PatrolActorPackageData;
class TESObjectREFR;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

extern const BGSProcedureParamInfo kProcedurePatrolParamTypes[];

class BGSProcedurePatrol : public BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes> {
public:
    BGSProcedurePatrol() {}
    virtual ~BGSProcedurePatrol() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual void InitActorAnimPose(BGSProcessContext & arContext) const;
    virtual void Process(BGSProcessContext & arContext) const;
#ifdef BETAVERSION
    virtual void RenderDebugInfo(BGSProcedureTreeDebugInfoContext & arDebugInfoContext) const;
#endif
    static void InitSDM();
protected:
    void ProcessHigh(BGSProcessContext & arContext) const;
    void StartTravelToRef(BGSProcessContext & arContext, bool abRideHorse, bool abImperative) const;
    void StartAtRefBehavior(BGSProcessContext & arContext) const;
    void TravelingToNextRef(BGSProcessContext & arContext, bool abRideHorse) const;
    void AtRef(BGSProcessContext & arContext, bool abRideHorse) const;
    bool ShouldPathThroughReference(BGSProcessContext & arContext, const TESObjectREFR & arReferenceC) const;
    void BuildAppropriatePathingRequest(const BGSProcessContext & arContextC, const TESObjectREFR & arRefrToPathToC, const float afPatrolPointRadiusC, BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest) const;
    bool UpdateBuildQueue(BGSProcessContext & arContext, const TESObjectREFR & arCurrentPatrolReferenceC, const bool abPathRepeatableC) const;
    void CreateQueueAndBuildPathToNextAndPathToFuture(BGSProcessContext & arContext, const bool abPathRepeatableC) const;
    void ClearBuildQueueAndRequests(BGSProcessContext & arContext) const;
    bool StartUsingQueuedBuiltPath(BGSProcessContext & arContext, const bool abRideHorseC) const;
    void ProcessLow(BGSProcessContext & arContext) const;
    void StartTravelToRefLow(BGSProcessContext & arContext, bool abRideHorse) const;
    void StartAtRefBehaviorLow(BGSProcessContext & arContext) const;
    float TravelingToNextRefLow(BGSProcessContext & arContext, bool abRideHorse, float afTimeRemaining) const;
    float AtRefLow(BGSProcessContext & arContext, bool abRideHorse, float afTimeRemaining) const;
    void ProcessStaticPath(BGSProcessContext & arContext) const;
    float GetWaitTimeForPatrolPoint(const BGSPackageDataList & arPackageDataList, const TESObjectREFR * apRef) const;
};

class BGSProcedurePatrolExecState : public BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState> {
public:
    BGSProcedurePatrolExecState();
    virtual ~BGSProcedurePatrolExecState();
    virtual void RecycleChildren();
    bool QHasPatrolPoints() const;
    virtual void CleanUp(BGSProcedureCleanUpContext & arCleanUpContext);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer, CustomActorPackageData * apCustomData);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer, CustomActorPackageData * apCustomData);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    float GetPatrolPointRadius() const;
    float fStandardPatrolPointRadius;  // 0x8
    PatrolActorPackageData * pPatrolData;  // 0x10
    BGSProcedureUseIdleMarkerExecState * pUseIdleMarkerExecState;  // 0x18
    BGSProcedureSitSleepExecState * pSitSleepExecState;  // 0x20
    BGSPackageDataRef FurnTarget;  // 0x28
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;  // 0x48
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spNextPathRequest;  // 0x50
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spNextPath;  // 0x58
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spToOneAheadMarkerPathRequest;  // 0x60
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spOneToTwoAheadMarkerPathRequest;  // 0x68
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spBuildingNextPathQueue;  // 0x70
    bool bPathThroughMarker;  // 0x78
    bool bCompleted;  // 0x79
    bool bInitInFlight;  // 0x7a
};
