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

class BGSProcedureSay : public BGSProcedureTyped<BGSProcedureBase, &kProcedureSayParamTypes> {
public:
    BGSProcedureSay();
    virtual ~BGSProcedureSay();
    virtual unsigned int GetNumParamsExpected() const;
    virtual void Process(BGSProcessContext & arContext) const;
    virtual bool GetMentalOnly() const;
    static void InitSDM();
};

class BGSProcedureSayExecState : public BGSTypedItem<BGSProcedureSayExecState, IProcedureTreeExecState> {
public:
    BGSProcedureSayExecState();
    virtual ~BGSProcedureSayExecState();
    virtual void RecycleChildren();
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
private:
    bool bBeganSpeaking;  // 0x8
};
