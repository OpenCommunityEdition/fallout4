#pragma once
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class BGSListForm;
class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedureGuardExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAIWorldLocation;
class IProcedureTreeExecState;
class PackageTarget;

extern const BGSProcedureParamInfo kProcedureGuardParamTypes[];

class BGSProcedureGuard : public BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes> {
public:
    BGSProcedureGuard() {}
    virtual ~BGSProcedureGuard() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual IProcedureTreeExecState * CreateExecState() const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual bool GetMentalOnly() const { return true; }
    virtual bool CheckGuardWarnTargets(BGSProcessContext & arContext, BGSListForm & arFormList) const;
    static void InitSDM();
protected:
    void ProcessHigh(BGSProcessContext & arContext) const;
    void ProcessLow(BGSProcessContext & arContext) const;
};

extern const BGSProcedureParamInfo kProcedureGuardAreaParamTypes[];

class BGSProcedureGuardArea : public BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes> {
public:
    BGSProcedureGuardArea() {}
    virtual ~BGSProcedureGuardArea() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual IProcedureTreeExecState * CreateExecState() const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual bool GetMentalOnly() const { return true; }
    virtual bool CheckGuardWarnTargets(BGSProcessContext & arContext, BGSListForm & arFormList) const;
    static void InitSDM();
protected:
    void ProcessHigh(BGSProcessContext & arContext) const;
    void ProcessLow(BGSProcessContext & arContext) const;
};

class BGSProcedureGuardExecState : public BGSTypedItem<BGSProcedureGuardExecState, IProcedureTreeExecState> {
public:
    BGSProcedureGuardExecState();
    void ProcessHigh(BGSProcessContext & arContext) const;
    virtual ~BGSProcedureGuardExecState();
    virtual void RecycleChildren();
    virtual void CleanUp(BGSProcedureCleanUpContext & arContext);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    const IAIWorldLocation *QWarnOnlyArea() const { return pWarnOnlyArea; }
    const IAIWorldLocation *QWarnAndAttackArea() const { return pWarnAndAttackArea; }
    const IAIWorldLocation *QAttackImmediatelyArea() const { return pAttackImmediatelyArea; }
    const IAIWorldLocation * QWarnFromLocation() const;
    bool QHasSuspicions() const;
    bool CheckGuardWarnTargets(BGSProcessContext & arContext, BGSListForm & arFormList) const;
protected:
    const IAIWorldLocation * pWarnOnlyArea;  // 0x8
    const IAIWorldLocation * pWarnAndAttackArea;  // 0x10
    const IAIWorldLocation * pAttackImmediatelyArea;  // 0x18
    const IAIWorldLocation * pWarnFromLoc;  // 0x20
    PackageTarget * pSuspiciousOf;  // 0x28
};
