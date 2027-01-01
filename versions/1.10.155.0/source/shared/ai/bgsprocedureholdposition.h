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

extern const BGSProcedureParamInfo kProcedureHoldPositionParamTypes[];

class BGSProcedureHoldPosition : public BGSProcedureTyped<BGSProcedureBase, kProcedureHoldPositionParamTypes> {
public:
    BGSProcedureHoldPosition() {}
    virtual ~BGSProcedureHoldPosition() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual bool GetMentalOnly() const { return true; }
    virtual bool GetCombatProcedure() const { return true; }
    static void InitSDM();
};

class BGSProcedureHoldPositionExecState : public BGSTypedItem<BGSProcedureHoldPositionExecState, IProcedureTreeExecState> {
public:
    BGSProcedureHoldPositionExecState() : pHoldLocation(0), pHoldPreferredLocation(0), pHoldUntilEngagedLocation(0) {}
    virtual ~BGSProcedureHoldPositionExecState();
    virtual const IAIWorldLocation *GetHoldPositionLocation() const { return pHoldLocation; }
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
