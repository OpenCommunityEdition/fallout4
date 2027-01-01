#pragma once
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureLockUnlockExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSVisitProceduresInitActorLocation;
class CustomActorPackageData;
class IAIWorldLocation;
class IProcedureTreeExecState;

extern const BGSProcedureParamInfo kProcedureLockParamTypes[];

class BGSProcedureLock : public BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes> {
public:
    BGSProcedureLock() {}
    virtual ~BGSProcedureLock() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual bool GetMentalOnly() const { return true; }
    virtual IProcedureTreeExecState * CreateExecState() const;
    static void InitSDM();
};

extern const BGSProcedureParamInfo kProcedureUnlockParamTypes[];

class BGSProcedureUnlock : public BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes> {
public:
    BGSProcedureUnlock() {}
    virtual ~BGSProcedureUnlock() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual bool GetMentalOnly() const { return true; }
    virtual IProcedureTreeExecState * CreateExecState() const;
    static void InitSDM();
};

class BGSProcedureLockUnlockExecState : public BGSTypedItem<BGSProcedureLockUnlockExecState, IProcedureTreeExecState> {
public:
    BGSProcedureLockUnlockExecState();
    virtual ~BGSProcedureLockUnlockExecState();
    virtual void RecycleChildren();
    void InitExecState(BGSProcessContext &);
    void Process(BGSProcessContext & arContext);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    void ProcessHigh(BGSProcessContext &);
    void ProcessMiddleHigh(BGSProcessContext &);
    void ProcessLow(BGSProcessContext &);
    const IAIWorldLocation * pLocation;  // 0x8
    bool bLock;  // 0x10
    bool bDone;  // 0x11
    bool bWarnBeforeLocking;  // 0x12
};
