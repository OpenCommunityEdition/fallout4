#pragma once
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureFindExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSVisitProceduresInitActorLocation;
class CustomActorPackageData;
class IAIWorldLocation;
class IProcedureTreeExecState;
class TESObjectREFR;

extern const BGSProcedureParamInfo kProcedureFindParamTypes[];

class BGSProcedureFind : public BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes> {
public:
    BGSProcedureFind() {}
    virtual ~BGSProcedureFind() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual void InitActorAnimPose(BGSProcessContext & arContext) const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual bool GetMentalOnly() const { return true; }
    static void InitSDM();
    static bool EvaluateReferenceforFind(TESObjectREFR * apCandidateRef, __int64 aiFilterData);
};

class BGSProcedureFindExecState : public BGSTypedItem<BGSProcedureFindExecState, IProcedureTreeExecState> {
public:
    BGSProcedureFindExecState() : pLocation(0), fRepeatSearchDelay(0.0f), bInitializing(true) {}
    virtual ~BGSProcedureFindExecState();
    virtual void RecycleChildren();
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    const IAIWorldLocation * pLocation;  // 0x8
    float fRepeatSearchDelay;  // 0x10
    bool bInitializing;  // 0x14
};
