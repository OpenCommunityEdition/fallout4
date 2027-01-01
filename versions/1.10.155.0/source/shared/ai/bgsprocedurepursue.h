#pragma once
#include "shared/ai/bgsprocedure.h"

class BGSProcedureBase;
class BGSProcessContext;
class BGSVisitProceduresInitActorLocation;
class IProcedureTreeExecState;

extern const BGSProcedureParamInfo kProcedurePursueParamTypes[];

class BGSProcedurePursue : public BGSProcedureTyped<BGSProcedureBase, kProcedurePursueParamTypes> {
public:
    virtual unsigned int GetNumParamsExpected() const;
    virtual IProcedureTreeExecState * CreateExecState() const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual void Process(BGSProcessContext & arContext) const;
    static void InitSDM();
};
