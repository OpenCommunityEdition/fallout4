#pragma once
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureWaitExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IProcedureTreeExecState;

extern const BGSProcedureParamInfo kProcedureWaitParamTypes[];

class BGSProcedureWait : public BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes> {
public:
    BGSProcedureWait() {}
    virtual ~BGSProcedureWait() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual bool GetMentalOnly() const { return true; }
#ifdef BETAVERSION
    virtual void RenderDebugInfo(BGSProcedureTreeDebugInfoContext & arDebugInfoContext) const;
#endif
    static void InitSDM();
};

class BGSProcedureWaitExecState : public BGSTypedItem<BGSProcedureWaitExecState, IProcedureTreeExecState> {
public:
    BGSProcedureWaitExecState() : fDelayTimer(-1.0f) {}
    virtual ~BGSProcedureWaitExecState();
    virtual void RecycleChildren();
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
protected:
    float fDelayTimer;  // 0x8
};
