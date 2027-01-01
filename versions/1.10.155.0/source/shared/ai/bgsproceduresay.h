#pragma once
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureSayExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IProcedureTreeExecState;

extern const BGSProcedureParamInfo kProcedureSayParamTypes[];

class BGSProcedureSay : public BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes> {
public:
    BGSProcedureSay() {}
    virtual ~BGSProcedureSay() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual bool GetMentalOnly() const { return true; }
    static void InitSDM();
};

class BGSProcedureSayExecState : public BGSTypedItem<BGSProcedureSayExecState, IProcedureTreeExecState> {
public:
    BGSProcedureSayExecState() : bBeganSpeaking(false) {}
    virtual ~BGSProcedureSayExecState();
    virtual void RecycleChildren();
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
private:
    bool bBeganSpeaking;  // 0x8
};
