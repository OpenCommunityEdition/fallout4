#pragma once
#include "game/ai/aitimer.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedureHeadtrackExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IProcedureTreeExecState;

extern const BGSProcedureParamInfo kProcedureHeadtrackParamTypes[];

class BGSProcedureHeadtrack : public BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes> {
public:
    BGSProcedureHeadtrack() {}
    virtual ~BGSProcedureHeadtrack() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual bool GetMentalOnly() const { return true; }
    static void InitSDM();
};

class BGSProcedureHeadtrackExecState : public BGSTypedItem<BGSProcedureHeadtrackExecState, IProcedureTreeExecState> {
public:
    BGSProcedureHeadtrackExecState();
    virtual ~BGSProcedureHeadtrackExecState();
    virtual void RecycleChildren();
    virtual void CleanUp(BGSProcedureCleanUpContext & arCleanUpContext);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
private:
    AITimeStamp TimeToPickNewTarget;  // 0x8
    bool bInitialized;  // 0xc
};
