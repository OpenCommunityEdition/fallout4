#pragma once
#include "bsmain/bspointerhandle.h"
#include "shared/misc/enums.h"

class Actor;
class ActorPackage;
class BGSListForm;
class BGSPackageDataList;
class BGSProcedureCleanUpContext;
class BGSProcedureTreeDebugInfoContext;
class BGSProcessContext;
class BGSProcessParams;
class BGSVisitProceduresCheckGuardWarnTarget;
class IAITarget;
class IAIWorldLocation;
class IDebugText;
class IProcedure;
class IProcedureTreeExecState;
class IVisitProcedures;
class TESObjectREFR;
class TESQuest;
template <int T, int U> class BSUntypedPointerHandle;

class IVisitProcedures {
public:
    virtual ~IVisitProcedures() {}
    virtual void Visit(IProcedure *, BGSProcessContext &) const = 0;
};

class BGSVisitProceduresProcess : public IVisitProcedures {
public:
    BGSVisitProceduresProcess() : bMaintainSpeedThroughGoal(false) {}
    virtual void Visit(IProcedure * apProcedure, BGSProcessContext & arContext) const;
    bool QMaintainSpeedThroughGoal() { return bMaintainSpeedThroughGoal; }
private:
    bool bMaintainSpeedThroughGoal;  // 0x8
};

class BGSVisitProceduresInitActorLocation : public IVisitProcedures {
public:
    BGSVisitProceduresInitActorLocation(bool abLookingForSafePos)
        : pInitialLocation(0), pInitialTarget(0), bRandomizeLocationInInterior(false), bRandomizeLocationAtPerimeter(false),
          bPreferredTrisOnly(false), bLookingForSafePos(abLookingForSafePos), bAllowMovingToSafePos(true), bLocationFound(false) {}
    virtual ~BGSVisitProceduresInitActorLocation();
    virtual void Visit(IProcedure * apProcedure, BGSProcessContext & arContext) const;
    const IAIWorldLocation * QInitialLocation() const { return pInitialLocation; }
    const IAITarget * QInitialTarget() const { return pInitialTarget; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QInitialRef() const { return hInitialRef; }
    const bool QRandomizeLocation() const { return bRandomizeLocationInInterior; }
    const bool QRandomizeLocationAtPerimeter() const { return bRandomizeLocationAtPerimeter; }
    const bool QPreferredTrisOnly() const { return bPreferredTrisOnly; }
    const bool QLookingForSafePos() const { return bLookingForSafePos; }
    const bool QAllowMovingToSafePos() const { return bAllowMovingToSafePos; }
    void SetInitialLocation(const IAIWorldLocation * apLoc);
    void SetInitialTarget(const IAITarget * apTarg);
    void SetInitialRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void SetRandomizeLocation(bool abRandomize) { bRandomizeLocationInInterior = abRandomize; }
    void SetRandomizeLocationAtPerimeter(bool abRandomize) { bRandomizeLocationAtPerimeter = abRandomize; }
    void SetPreferredTrisOnly(bool abPreferredTrisOnly) { bPreferredTrisOnly = abPreferredTrisOnly; }
    void SetAllowMovingToSafePos(bool abAllowMovingToSafePos) { bAllowMovingToSafePos = abAllowMovingToSafePos; }
private:
    const IAIWorldLocation * pInitialLocation;  // 0x8
    const IAITarget * pInitialTarget;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hInitialRef;  // 0x18
    bool bRandomizeLocationInInterior;  // 0x1c
    bool bRandomizeLocationAtPerimeter;  // 0x1d
    bool bPreferredTrisOnly;  // 0x1e
    bool bLookingForSafePos;  // 0x1f
    bool bAllowMovingToSafePos;  // 0x20
    bool bLocationFound;  // 0x21
};

class BGSVisitProceduresInitActorAnimPose : public IVisitProcedures {
public:
    virtual void Visit(IProcedure * apProcedure, BGSProcessContext & arContext) const;
};

class BGSVisitProceduresCheckGuardWarnTarget : public IVisitProcedures {
    BGSVisitProceduresCheckGuardWarnTarget(const BGSVisitProceduresCheckGuardWarnTarget & arList);
public:
    BGSVisitProceduresCheckGuardWarnTarget(BGSListForm & arList);
    virtual void Visit(IProcedure * apProcedure, BGSProcessContext & arContext) const;
    const bool QResult() const { return bResult; }
private:
    BGSVisitProceduresCheckGuardWarnTarget & operator=(const BGSVisitProceduresCheckGuardWarnTarget &);
    BGSListForm & rFormList;  // 0x8
    bool bResult;  // 0x10
};

class BGSProcessParams {
public:
    BGSProcessParams(Actor & arProcessingActor, ActorPackage & arActorPackage, TESQuest * apQuest, BGSPackageDataList & aPackageData, bool abEvaluateConditions, IVisitProcedures & arVisitor, float afSeconds, bool abPackageDone, bool abLoadIntoFurniture);
    bool QEvaluateConditions() const { return bEvaluateConditions; }
    Actor & QActor() const { return rProcessingActor; }
    TESQuest * QQuest() const { return pQuest; }
    BGSPackageDataList & QPackageData() { return PackageData; }
    const BGSPackageDataList &QPackageData() const { return PackageData; }
    ActorPackage & QActorPackage() { return rActorPackage; }
    const ActorPackage &QActorPackage() const { return rActorPackage; }
    IVisitProcedures & QVisitor() const { return rVisitor; }
    float QSeconds() const { return fSeconds; }
    PROCESS_TYPE QProcessLevel() const { return eProcessLevel; }
    bool QProcedureControlsSpeedAtPathEnd() const { return bProcedureControlsSpeedAtPathEnd; }
    bool QLoadIntoFurniture() const { return bLoadIntoFurniture; }
    bool QIsPackageDone() const { return bPackageDone; }
    bool QContinueProcessing() const { return bContinueProcessing; }
    void SetPackageDone(bool abDone) { bPackageDone = abDone; }
    void SetContinueProcessing(bool abContinue) { bContinueProcessing = abContinue; }
    void SetProcedureControlsSpeedAtPathEnd() { bProcedureControlsSpeedAtPathEnd = true; }
private:
    BGSProcessParams & operator=(const BGSProcessParams &);
    Actor & rProcessingActor;  // 0x0
    TESQuest * pQuest;  // 0x8
    BGSPackageDataList & PackageData;  // 0x10
    ActorPackage & rActorPackage;  // 0x18
    IVisitProcedures & rVisitor;  // 0x20
    float fSeconds;  // 0x28
    PROCESS_TYPE eProcessLevel;  // 0x2c
    bool bPackageDone;  // 0x30
    bool bEvaluateConditions;  // 0x31
    bool bContinueProcessing;  // 0x32
    bool bProcedureControlsSpeedAtPathEnd;  // 0x33
    bool bLoadIntoFurniture;  // 0x34
};

class BGSProcessContext {
public:
    BGSProcessContext(BGSProcessContext &arParams, IProcedureTreeExecState &arExecState, bool abSuccessCompletesPackage)
        : rParams(arParams.rParams), rExecState(arExecState), bNodeDone(false), bNodeSucceeded(false),
          bSuccessCompletesPackage(abSuccessCompletesPackage) {}
    BGSProcessContext(BGSProcessParams &arParams, IProcedureTreeExecState &arExecState, bool abSuccessCompletesPackage)
        : rParams(arParams), rExecState(arExecState), bNodeDone(false), bNodeSucceeded(false),
          bSuccessCompletesPackage(abSuccessCompletesPackage) {}
    ~BGSProcessContext() {}
    bool QIsNodeDone() const { return bNodeDone; }
    bool QNodeSucceeded() const { return bNodeSucceeded; }
    bool QNodeFailed() const { return bNodeDone && !bNodeSucceeded; }
    bool GetSuccessCompletesPackage() const { return bSuccessCompletesPackage; }
    IProcedureTreeExecState & QExecState() const { return rExecState; }
    bool QEvaluateConditions() const { return rParams.QEvaluateConditions(); }
    bool QIsPackageDone() const { return rParams.QIsPackageDone(); }
    Actor &QActor() const { return rParams.QActor(); }
    TESQuest *QQuest() const { return rParams.QQuest(); }
    BGSPackageDataList &QPackageData() { return rParams.QPackageData(); }
    const BGSPackageDataList &QPackageData() const { return rParams.QPackageData(); }
    ActorPackage &QActorPackage() { return rParams.QActorPackage(); }
    const ActorPackage &QActorPackage() const { return rParams.QActorPackage(); }
    IVisitProcedures &QVisitor() const { return rParams.QVisitor(); }
    float QSeconds() const { return rParams.QSeconds(); }
    PROCESS_TYPE QProcessLevel() const { return rParams.QProcessLevel(); }
    bool QContinueProcessing() const;
    bool QProcedureControlsSpeedAtPathEnd() const { return rParams.QProcedureControlsSpeedAtPathEnd(); }
    bool QLoadIntoFurniture() const { return rParams.QLoadIntoFurniture(); }
    void SetNodeSucceeded();
    void SetNodeFailed();
    void SetPackageDone(bool abDone) { rParams.SetPackageDone(abDone); }
    void SetContinueProcessing(bool abContinue) { rParams.SetContinueProcessing(abContinue); }
    void SetProcedureControlsSpeedAtPathEnd() { rParams.SetProcedureControlsSpeedAtPathEnd(); }
private:
    BGSProcessContext & operator=(const BGSProcessContext &);
    BGSProcessParams & rParams;  // 0x0
    IProcedureTreeExecState & rExecState;  // 0x8
    bool bNodeDone;  // 0x10
    bool bNodeSucceeded;  // 0x11
    bool bSuccessCompletesPackage;  // 0x12
};

class BGSProcedureTreeDebugInfoContext {
public:
    BGSProcedureTreeDebugInfoContext(BGSProcedureTreeDebugInfoContext & arParentContext, IProcedureTreeExecState * apChildExecState) :
        rDebugActor(arParentContext.rDebugActor),
        rPackageData(arParentContext.rPackageData),
        rDebugText(arParentContext.rDebugText) {
        int iIndent2 = arParentContext.iIndent;
        pExecState = apChildExecState;
        iIndent = iIndent2 + 25;
    }
    BGSProcedureTreeDebugInfoContext(Actor & arActor, const BGSPackageDataList & arPackageData, IDebugText & arDebugText, IProcedureTreeExecState * apExecState) :
        rDebugActor(arActor),
        rPackageData(arPackageData),
        rDebugText(arDebugText),
        iIndent(20),
        pExecState(apExecState) {
    }
    ~BGSProcedureTreeDebugInfoContext() {}
    Actor &QActor() const { return rDebugActor; }
    const BGSPackageDataList &QPackageData() const { return rPackageData; }
    IDebugText &QDebugText() const { return rDebugText; }
    int QIndent() const { return iIndent; }
    IProcedureTreeExecState *QExecState() const { return pExecState; }
private:
    BGSProcedureTreeDebugInfoContext & operator=(const BGSProcedureTreeDebugInfoContext &);
    Actor & rDebugActor;  // 0x0
    const BGSPackageDataList & rPackageData;  // 0x8
    IDebugText & rDebugText;  // 0x10
    int iIndent;  // 0x18
    IProcedureTreeExecState * pExecState;  // 0x20
};

class BGSProcedureCleanUpContext {
    BGSProcedureCleanUpContext(const BGSProcedureCleanUpContext & arProcessContext);
public:
    BGSProcedureCleanUpContext(BGSProcessContext &arProcessContext)
        : rActor(arProcessContext.QActor()), rActorPackage(arProcessContext.QActorPackage()) {}
    BGSProcedureCleanUpContext(Actor &arActor, ActorPackage &arPackage) : rActor(arActor), rActorPackage(arPackage) {}
    ~BGSProcedureCleanUpContext() {}
    Actor & QActor() const { return rActor; }
    ActorPackage & QActorPackage() { return rActorPackage; }
private:
    BGSProcedureCleanUpContext & operator=(const BGSProcedureCleanUpContext &);
    Actor & rActor;  // 0x0
    ActorPackage & rActorPackage;  // 0x8
};

class BGSVisitProceduresGetSandboxExecState : public IVisitProcedures {
public:
    BGSVisitProceduresGetSandboxExecState() : pResult(0) {}
    virtual void Visit(IProcedure * apProcedure, BGSProcessContext & arContext) const;
    IProcedureTreeExecState *QResult() const { return pResult; }
private:
    IProcedureTreeExecState * pResult;  // 0x8
};
