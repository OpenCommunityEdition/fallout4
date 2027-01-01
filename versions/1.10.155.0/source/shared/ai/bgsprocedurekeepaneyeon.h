#pragma once
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class Actor;
class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureKeepAnEyeOnExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAIWorldLocation;
class IProcedureTreeExecState;

extern const BGSProcedureParamInfo kProcedureKeepAnEyeOnParamTypes[];

class BGSProcedureKeepAnEyeOn : public BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes> {
public:
    BGSProcedureKeepAnEyeOn() {}
    virtual ~BGSProcedureKeepAnEyeOn() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual bool GetMentalOnly() const { return true; }
    static void InitSDM();
private:
    void ProcessHigh(BGSProcessContext & arContext) const;
    void ProcessLow(BGSProcessContext &) const;
    bool ConsiderPursuingActor(Actor * apTarget, BGSProcessContext & arContext) const;
};

class BGSProcedureKeepAnEyeOnExecState : public BGSTypedItem<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState> {
public:
    BGSProcedureKeepAnEyeOnExecState() : pObservationLoc(0), pEndPursuitLoc(0) {}
    virtual ~BGSProcedureKeepAnEyeOnExecState();
    virtual void RecycleChildren();
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    const IAIWorldLocation * pObservationLoc;  // 0x8
    const IAIWorldLocation * pEndPursuitLoc;  // 0x10
};
