#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "shared/ai/bgspackagedataref.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/sharedenums.h"
#ifdef BETAVERSION
class IDebugText;
class NiNode;
#endif

class Actor;
class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedureSandboxExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSVisitProceduresInitActorLocation;
class BSActorPathingMessageQueue;
class BSPathingRequest;
class BSTArrayHeapAllocator;
class CustomActorPackageData;
class IAIWorldLocation;
class IProcedureTreeExecState;
class PackageTarget;
class SandBoxTarget;
class SandboxFurnitureInfo;
class TESObjectREFR;
class TESQuest;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

namespace BGSSandbox {

enum PROCEDURE {
    PROCEDURE_NONE = -1,
    PROCEDURE_SIT,
    PROCEDURE_SLEEP,
    PROCEDURE_EAT,
    PROCEDURE_EAT_SITTING,
    PROCEDURE_WANDER,
    PROCEDURE_USE_IDLE_MARKER,
    PROCEDURE_OTHER_FURNITURE,
    NUM_PROCEDURES,
};

enum ACTIVITY {
    ACTIVITY_NONE = -1,
    ACTIVITY_SLEEP,
    ACTIVITY_BREAKFAST,
    ACTIVITY_LUNCH,
    ACTIVITY_DINNER,
    NUM_ACTIVITIES,
};

}  // namespace BGSSandbox

class SandBoxTarget {
public:
    SandBoxTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahtarget, BGSSandbox::PROCEDURE aeProcedure, int aiScore, unsigned int auiFurnitureIndex);
    SandBoxTarget();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTarget() const { return hTarget; }
    BGSSandbox::PROCEDURE GetSandboxProcedure() const { return eProcedure; }
    int GetBaseScore() const { return iBaseScore; }
    int GetCachedScore() const { return iCachedScore; }
    int GetFurnitureIndex() const { return iFurnitureIndex; }
    void SetCachedScore(int aScore) const { iCachedScore = aScore; }
    void ResetCachedScore() const { iCachedScore = iBaseScore; }
    bool operator==(const SandBoxTarget &arThat) const { return hTarget == arThat.hTarget && eProcedure == arThat.eProcedure; }
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x0
    BGSSandbox::PROCEDURE eProcedure;  // 0x4
    int iBaseScore;  // 0x8
    unsigned int iFurnitureIndex;  // 0xc
    mutable int iCachedScore;  // 0x10
#ifdef BETAVERSION
    unsigned int bReserved : 1;  // 0x14
    unsigned int bPrevious : 1;  // 0x14
#endif
};

class SandboxFurnitureInfo {
public:
    SandboxFurnitureInfo();
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &GetPathRequest() { return spPathToRequest; }
    unsigned int GetCurrentEntryIndex() { return uiCurrentPathToEntryIndex; }
    unsigned int GetCurrentMarkerIndex() const { return uiCurrentPathToMarkerID; }
    unsigned int GetCurrentProcedureTargetIndex() { return uiCurrentProcedureTargetIndex; }
    void GetPathToData(InteractionUtils::EntryPoint &arEntryPoint, unsigned int &auiMarkerID) {
        arEntryPoint = CurrentPathToEntry;
        auiMarkerID = uiCurrentPathToMarkerID;
    }
    bool HasWalkingEnter() { return bHasWalkingEnter; }
    void SetPathToData(InteractionUtils::EntryPoint &arEntryPoint, unsigned int &auiMarkerID) {
        CurrentPathToEntry = arEntryPoint;
        uiCurrentPathToMarkerID = auiMarkerID;
    }
    void SetPathRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspNewPathRequest);
    void SetCurrentEntryIndex(unsigned int aiNewEntryIndex) { uiCurrentPathToEntryIndex = aiNewEntryIndex; }
    void SetCurrentProcedureTargetIndex(unsigned int auiNewTargetIndex) { uiCurrentProcedureTargetIndex = auiNewTargetIndex; }
    void SetHasWalkingEnter(bool bNew) { bHasWalkingEnter = bNew; }
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    unsigned int uiCurrentPathToEntryIndex;  // 0x0
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPathToRequest;  // 0x8
    InteractionUtils::EntryPoint CurrentPathToEntry;  // 0x10
    unsigned int uiCurrentPathToMarkerID;  // 0x40
    unsigned int uiCurrentProcedureTargetIndex;  // 0x44
    bool bHasWalkingEnter;  // 0x48
};

extern const BGSProcedureParamInfo kProcedureSandboxParamTypes[];

class BGSProcedureSandbox : public BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes> {
public:
    BGSProcedureSandbox() {}
    virtual ~BGSProcedureSandbox() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void InitActorAnimPose(BGSProcessContext & arContext) const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual bool GetSandbox() const { return true; }
    static void InitSDM();
};

class BGSProcedureSandboxExecState : public BGSTypedItem<BGSProcedureSandboxExecState, IProcedureTreeExecState> {
public:
    BGSProcedureSandboxExecState();
    virtual ~BGSProcedureSandboxExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext & arContext);
    virtual void RecycleChildren();
    void Process(BGSProcessContext & arContext);
    const IAIWorldLocation * GetSandBoxLocation() const;
protected:
    void ProcessHigh(BGSProcessContext & arContext);
    void ProcessLow(BGSProcessContext & arContext);
    bool QAllowEating() const { return uiBitFlag & 1; }
    bool QAllowSitting() const { return (uiBitFlag >> 4) & 1; }
    bool QAllowSleeping() const { return (uiBitFlag >> 1) & 1; }
    bool QAllowIdleMarkers() const { return (uiBitFlag >> 3) & 1; }
    bool QAllowOtherFurniture() const { return (uiBitFlag >> 6) & 1; }
    bool QAllowWandering() const { return (uiBitFlag >> 5) & 1; }
    bool QAllowConversation() const;
    void SetAllowEating(bool abVal) {
        if (abVal)
            uiBitFlag |= 1;
        else
            uiBitFlag &= ~1;
    }
    void SetAllowSleeping(bool abVal) {
        if (abVal)
            uiBitFlag |= 2;
        else
            uiBitFlag &= ~2;
    }
    void SetAllowConversation(bool);
    void SetAllowIdleMarkers(bool abVal) {
        if (abVal)
            uiBitFlag |= 8;
        else
            uiBitFlag &= ~8;
    }
    void SetAllowSitting(bool abVal) {
        if (abVal)
            uiBitFlag |= 0x10;
        else
            uiBitFlag &= ~0x10;
    }
    void SetAllowOtherFurniture(bool abVal) {
        if (abVal)
            uiBitFlag |= 0x40;
        else
            uiBitFlag &= ~0x40;
    }
    void SetAllowWandering(bool abVal) {
        if (abVal)
            uiBitFlag |= 0x20;
        else
            uiBitFlag &= ~0x20;
    }
    void SetProcedureAndTarget(BGSProcessContext & arContext, BGSSandbox::PROCEDURE aeProcedure, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    bool MoveToNextLocation(Actor & arActor);
    bool IsActivityFinished(bool * abJustEndedTodayOut);
    bool IsActivityActive() const;
    void SetUpNextActivity();
    bool UpdateIsActorAtLocation(Actor & arActor);
    bool ForgetTargetAndPickProcedure(BGSProcessContext & arContext, Actor & arActor);
    unsigned int PickProcedure(BGSProcessContext & arContext, Actor & arActor, bool abInitializingProcedure, unsigned int auiNextTargetIndex, bool abUseFurnitureInfo);
    unsigned int SelectNextProcedure(Actor & arActor) const;
    void PickIdleMarker();
    bool ShouldPickNewProcedure(Actor * apActor);
    BGSSandbox::PROCEDURE GetSandboxProcedure() const { return eProcedure; }
    BGSSandbox::ACTIVITY GetSandboxActivity() const { return eActivity; }
    float GetSandboxActivityStartTime() const { return fActivityStartHour; }
    float GetSandboxActivityDuration() const { return fActivityDuration; }
    bool QUseOwnedOnly() const { return bUseOwnedOnly; }
    bool IsSceneFiller() const;
    bool CanPerformActivity() const;
    void SetCannotPerformActivity();
    bool IsValidProcedure(BGSSandbox::PROCEDURE aeIdeal) const;
    static bool EvaluateReferenceforUse(TESObjectREFR * apRef, __int64 aiFilterData);
    float GetTimeDifference(float afOriginalHour, float afCurrentHour);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentTargetObject();
    unsigned char GetProcedureWeight(int) const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer, CustomActorPackageData * apCustomData);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer, CustomActorPackageData * apCustomData);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    static bool IsFurnitureNeededForProcedure(BGSSandbox::PROCEDURE aeProcedure);
    static bool IsTargetNeededForProcedure(BGSSandbox::PROCEDURE aeProcedure);
private:
    bool GenerateAndSubmitPathRequestToRandomFurniture(Actor * apActor);
    void ReleaseReservations();
    void ScanWorld(Actor & arActor, TESQuest * apQuest, bool abInitializingProcedure);
protected:
    static BGSSandbox::PROCEDURE ProceduresForActivities[4];
    BGSSandbox::STATE eState;  // 0x8
private:
    BSTArray<SandBoxTarget, BSTArrayHeapAllocator> PotentialTargets;  // 0x10
    BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator> PotentialFurnitures;  // 0x28
    const IAIWorldLocation * pLocation;  // 0x40
    const PackageTarget * pAllowedTargets;  // 0x48
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;  // 0x50
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spPathToFurnitureQueue;  // 0x58
    int iNumPendingPathRequests;  // 0x60
    unsigned int uiBitFlag;  // 0x64
    BGSSandbox::PROCEDURE eProcedure;  // 0x68
    IProcedureTreeExecState * pProcedureExecState;  // 0x70
    BGSPackageDataRef TargetWrapper;  // 0x78
    float fProcedureDuration;  // 0x98
    float fLastTimeChanged;  // 0x9c
    AITimeStamp NextTimeToChangeLocations;  // 0xa0
    AITimeStamp NextTimeToScanWorld;  // 0xa4
    AITimeStamp AtLocationLongEnough;  // 0xa8
    int iIdleMarkers;  // 0xac
    float HeightUp;  // 0xb0
    float HeightDown;  // 0xb4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentTargetObject;  // 0xb8
    unsigned char cCurrentTargetMarker;  // 0xbc
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPrevTargetObject;  // 0xc0
    unsigned int iActivityStartDay;  // 0xc4
    float fActivityStartHour;  // 0xc8
    float fActivityDuration;  // 0xcc
    float fEnergy;  // 0xd0
    float fMinWanderDist;  // 0xd4
    BGSSandbox::ACTIVITY eActivity;  // 0xd8
    unsigned char ucProcedureWeight[7];  // 0xdc
    bool bStarted;  // 0xe3
    bool bShouldPickNewProcedure;  // 0xe4
    bool bChair;  // 0xe5
    bool bBed;  // 0xe6
    bool bWanderPreferred;  // 0xe7
    bool bMightHaveNextLocation;  // 0xe8
    bool bReservationWasStolen;  // 0xe9
    bool bUseOwnedOnly;  // 0xea
    bool bSceneFiller;  // 0xeb
#ifdef BETAVERSION
    bool bSuspendWarningsForUnreachableTargets;  // 0xec
#endif
#ifdef BETAVERSION
public:
    void CreateDebugDrawing();
    void RenderSandBoxInfo(IDebugText *apDebugText, Actor *apActor);
    static void SetDebugDrawNode(NiNode *apNode);
    static void UpdateDebugDrawing();
    static void RemoveDebugDrawing();
#endif
};
