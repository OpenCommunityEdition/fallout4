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
    virtual ~IVisitProcedures();
    virtual void Visit(IProcedure *, BGSProcessContext &) const = 0;
};

class BGSVisitProceduresProcess : public IVisitProcedures {
public:
    BGSVisitProceduresProcess();
    virtual void Visit(IProcedure * apProcedure, BGSProcessContext & arContext) const;
    bool QMaintainSpeedThroughGoal();
private:
    bool bMaintainSpeedThroughGoal;  // 0x8
};

class BGSVisitProceduresInitActorLocation : public IVisitProcedures {
public:
    BGSVisitProceduresInitActorLocation(bool abLookingForSafePos);
    virtual ~BGSVisitProceduresInitActorLocation();
    virtual void Visit(IProcedure * apProcedure, BGSProcessContext & arContext) const;
    const IAIWorldLocation * QInitialLocation() const;
    const IAITarget * QInitialTarget() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QInitialRef() const;
    const bool QRandomizeLocation() const;
    const bool QRandomizeLocationAtPerimeter() const;
    const bool QPreferredTrisOnly() const;
    const bool QLookingForSafePos() const;
    const bool QAllowMovingToSafePos() const;
    void SetInitialLocation(const IAIWorldLocation * apLoc);
    void SetInitialTarget(const IAITarget * apTarg);
    void SetInitialRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void SetRandomizeLocation(bool abRandomize);
    void SetRandomizeLocationAtPerimeter(bool abRandomize);
    void SetPreferredTrisOnly(bool abPreferredTrisOnly);
    void SetAllowMovingToSafePos(bool abAllowMovingToSafePos);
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
    const bool QResult() const;
private:
    BGSVisitProceduresCheckGuardWarnTarget & operator=(const BGSVisitProceduresCheckGuardWarnTarget &);
    BGSListForm & rFormList;  // 0x8
    bool bResult;  // 0x10
};

class BGSProcessParams {
public:
    BGSProcessParams(Actor & arProcessingActor, ActorPackage & arActorPackage, TESQuest * apQuest, BGSPackageDataList & aPackageData, bool abEvaluateConditions, IVisitProcedures & arVisitor, float afSeconds, bool abPackageDone, bool abLoadIntoFurniture);
    bool QEvaluateConditions() const;
    Actor & QActor() const;
    TESQuest * QQuest() const;
    BGSPackageDataList & QPackageData();
    const BGSPackageDataList & QPackageData() const;
    ActorPackage & QActorPackage();
    const ActorPackage & QActorPackage() const;
    IVisitProcedures & QVisitor() const;
    float QSeconds() const;
    PROCESS_TYPE QProcessLevel() const;
    bool QProcedureControlsSpeedAtPathEnd() const;
    bool QLoadIntoFurniture() const;
    bool QIsPackageDone() const;
    bool QContinueProcessing() const;
    void SetPackageDone(bool abDone);
    void SetContinueProcessing(bool abContinue);
    void SetProcedureControlsSpeedAtPathEnd();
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
    BGSProcessContext(BGSProcessContext & arParams, IProcedureTreeExecState & arExecState, bool abSuccessCompletesPackage);
    BGSProcessContext(BGSProcessParams & arParams, IProcedureTreeExecState & arExecState, bool abSuccessCompletesPackage);
    ~BGSProcessContext();
    bool QIsNodeDone() const;
    bool QNodeSucceeded() const;
    bool QNodeFailed() const;
    bool GetSuccessCompletesPackage() const;
    IProcedureTreeExecState & QExecState() const;
    bool QEvaluateConditions() const;
    bool QIsPackageDone() const;
    Actor & QActor() const;
    TESQuest * QQuest() const;
    BGSPackageDataList & QPackageData();
    const BGSPackageDataList & QPackageData() const;
    ActorPackage & QActorPackage();
    const ActorPackage & QActorPackage() const;
    IVisitProcedures & QVisitor() const;
    float QSeconds() const;
    PROCESS_TYPE QProcessLevel() const;
    bool QContinueProcessing() const;
    bool QProcedureControlsSpeedAtPathEnd() const;
    bool QLoadIntoFurniture() const;
    void SetNodeSucceeded();
    void SetNodeFailed();
    void SetPackageDone(bool abDone);
    void SetContinueProcessing(bool abContinue);
    void SetProcedureControlsSpeedAtPathEnd();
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
    BGSProcedureTreeDebugInfoContext(BGSProcedureTreeDebugInfoContext & arParentContext, IProcedureTreeExecState * apChildExecState);
    BGSProcedureTreeDebugInfoContext(Actor & arActor, const BGSPackageDataList & arPackageData, IDebugText & arDebugText, IProcedureTreeExecState * apExecState);
    ~BGSProcedureTreeDebugInfoContext();
    Actor & QActor() const;
    const BGSPackageDataList & QPackageData() const;
    IDebugText & QDebugText() const;
    int QIndent() const;
    IProcedureTreeExecState * QExecState() const;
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
    BGSProcedureCleanUpContext(BGSProcessContext & arProcessContext);
    BGSProcedureCleanUpContext(Actor & arActor, ActorPackage & arPackage);
    ~BGSProcedureCleanUpContext();
    Actor & QActor() const;
    ActorPackage & QActorPackage();
private:
    BGSProcedureCleanUpContext & operator=(const BGSProcedureCleanUpContext &);
    Actor & rActor;  // 0x0
    ActorPackage & rActorPackage;  // 0x8
};

class BGSVisitProceduresGetSandboxExecState : public IVisitProcedures {
public:
    BGSVisitProceduresGetSandboxExecState();
    virtual void Visit(IProcedure * apProcedure, BGSProcessContext & arContext) const;
    IProcedureTreeExecState * QResult() const;
private:
    IProcedureTreeExecState * pResult;  // 0x8
};
