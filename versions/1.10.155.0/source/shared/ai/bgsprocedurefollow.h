#pragma once
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/bgsprocedurecompanionutils.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#endif

class Actor;
class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedureFollowExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSVisitProceduresInitActorLocation;
class BSActorPathingMessageQueue;
class BSPathingSolution;
class CustomActorPackageData;
class IAIWorldLocation;
class IProcedureTreeExecState;
class PathingRequest;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

extern const BGSProcedureParamInfo kProcedureFollowParamTypes[];

class BGSProcedureFollow : public BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes> {
public:
    BGSProcedureFollow() {}
    virtual ~BGSProcedureFollow() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual IProcedureTreeExecState * CreateExecState() const;
    virtual bool ValidateExecState(const IProcedureTreeExecState & arState) const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void InitActorAnimPose(BGSProcessContext & arContext) const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual bool GetCanSucceed() const { return false; }
    virtual bool GetAllowPreferredSpeed() const { return false; }
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFollowTarget(BGSProcessContext & arContext) const;
    virtual bool GetWarningToLeave(BGSProcessContext & arContext) const;
    static void InitSDM();
};

extern const BGSProcedureParamInfo kProcedureFollowToParamTypes[];

class BGSProcedureFollowTo : public BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes> {
public:
    BGSProcedureFollowTo() : bProtectLeader(false) {}
    virtual ~BGSProcedureFollowTo() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual IProcedureTreeExecState * CreateExecState() const;
    virtual bool ValidateExecState(const IProcedureTreeExecState & arState) const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetFollowTarget(BGSProcessContext & arContext) const;
    void SetProtectLeader(bool abProtectLeader) { bProtectLeader = abProtectLeader; }
    static void InitSDM();
private:
    bool bProtectLeader;  // 0x38
};

class BGSProcedureFollowExecState : public BGSTypedItem<BGSProcedureFollowExecState, IProcedureTreeExecState> {
public:
    BGSProcedureFollowExecState();
    virtual ~BGSProcedureFollowExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext & arContext);
    virtual void RecycleChildren();
    void Process(BGSProcessContext & arContext, bool abRideHorse);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    void ProcessHigh(BGSProcessContext & arContext, bool abRideHorse);
    void ProcessLow(BGSProcessContext & arContext, bool abRideHorse);
    void FixRadii();
    void SetTargetNotFollowingPath(bool aTargetNotFollowingPath);
    void ClearTargetNotFollowingPathData();
    bool ValidateTargetNotFollowingPathRequest(BGSProcessContext & arContext, const bool aRideHorseC, const Actor * apTarget, const float aMinRadiusSqr) const;
    void UseTargetNotFollowingPathRequest(const Actor & arActorC);
    void CheckForPlayerFollowerWarping(const Actor & arActor, const Actor & arTarget);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x8
    const IAIWorldLocation * pEndWhenFollowerAtLocation;  // 0x10
    const IAIWorldLocation * pEndWhenLeaderAtLocation;  // 0x18
    const IAIWorldLocation * pEndWhenLeaderLeavesLocation;  // 0x20
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x28
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spTargetNotFollowingPathBuildingQueue;  // 0x30
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spTargetNotFollowingPathRequest;  // 0x38
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spTargetNotFollowingPathNextPath;  // 0x40
    CompanionWarpUtil WarpUtil;  // 0x48
#ifdef BETAVERSION
    NiPointer<NiNode> spTargetNotFollowingPathDebugGeometry;  // 0x58
#endif
    float SpliceParameter;  // 0x54
    float fPursueTimer;  // 0x58
    float fFollowRadiusMin;  // 0x5c
    float fFollowRadiusMax;  // 0x60
    float fDelayUntilMove;  // 0x64
    bool bNeedLOS;  // 0x68
    bool bAccompany;  // 0x69
    bool bOnlyNeedLOS;  // 0x6a
    bool bWarnToLeave;  // 0x6b
    bool bProtectLeader;  // 0x6c
    bool TargetNotFollowingPath;  // 0x6d
#ifdef BETAVERSION
protected:
    void CreateRequestDebugGeometry();
    void CreateNextPathDebugGeometry();
    void ClearDebugGeometry();
#endif
};
