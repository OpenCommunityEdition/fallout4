#pragma once
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedureHoldPositionExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAIWorldLocation;
class IProcedureTreeExecState;

class BGSProcedureHoldPosition : public BGSProcedureTyped<BGSProcedureBase, &kProcedureHoldPositionParamTypes> {
public:
    BGSProcedureHoldPosition();
    virtual ~BGSProcedureHoldPosition();
    virtual unsigned int GetNumParamsExpected() const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual bool GetMentalOnly() const;
    virtual bool GetCombatProcedure() const;
    static void InitSDM();
};

class BGSProcedureHoldPositionExecState : public BGSTypedItem<BGSProcedureHoldPositionExecState, IProcedureTreeExecState> {
public:
    BGSProcedureHoldPositionExecState();
    virtual ~BGSProcedureHoldPositionExecState();
    virtual const IAIWorldLocation * GetHoldPositionLocation() const;
    virtual void CleanUp(BGSProcedureCleanUpContext & arContext);
    virtual void RecycleChildren();
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    const IAIWorldLocation * pHoldLocation;  // 0x8
    const IAIWorldLocation * pHoldPreferredLocation;  // 0x10
    const IAIWorldLocation * pHoldUntilEngagedLocation;  // 0x18
};
