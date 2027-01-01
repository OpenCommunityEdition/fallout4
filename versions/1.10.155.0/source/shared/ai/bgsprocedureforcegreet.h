#pragma once
#include "shared/ai/bgsprocedure.h"

class BGSProcedureBase;
class BGSProcessContext;
class BGSVisitProceduresInitActorLocation;
class IProcedureTreeExecState;

extern const BGSProcedureParamInfo kProcedureForceGreetParamTypes[];

class BGSProcedureForceGreet : public BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes> {
public:
    BGSProcedureForceGreet() {}
    virtual ~BGSProcedureForceGreet() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual IProcedureTreeExecState * CreateExecState() const;
    virtual bool ValidateExecState(const IProcedureTreeExecState & arState) const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual bool IsForceGreet() const { return true; }
    static void InitSDM();
};
