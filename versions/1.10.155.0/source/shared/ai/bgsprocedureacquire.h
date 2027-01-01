#pragma once
#include "bsmain/bspointerhandle.h"
#include "shared/ai/bgspackagedataref.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class AITargetContext;
class BGSLoadFormBuffer;
class BGSProcedureAcquireExecState;
class BGSProcedureActivateExecState;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcessContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAITarget;
class IProcedureTreeExecState;
class TESBoundObject;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

extern const BGSProcedureParamInfo kProcedureAcquireParamTypes[];

class BGSProcedureAcquire : public BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes> {
public:
    BGSProcedureAcquire() {}
    virtual ~BGSProcedureAcquire() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    void UpdateExecState(BGSProcessContext &) const;
    virtual void Process(BGSProcessContext & arContext) const;
    static void InitSDM();
protected:
    void ProcessHigh(BGSProcessContext & arContext) const;
    void SubProcessActivate(BGSProcessContext & arContext) const;
    void SubProcessSneakAndActivate(BGSProcessContext & arContext) const;
    void SubProcedureComplete(BGSProcessContext & arContext, bool abAcquired) const;
};

class BGSProcedureAcquireExecState : public BGSTypedItem<BGSProcedureAcquireExecState, IProcedureTreeExecState> {
public:
    BGSProcedureAcquireExecState();
    virtual ~BGSProcedureAcquireExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext & arContext);
    virtual void RecycleChildren();
    bool SetTargetIfValid(IAITarget & arAcquireItem, AITargetContext & arTargContext, bool abAllowStealGround, bool abAllowPickpocket, bool abAllowKill);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer, CustomActorPackageData * apCustomData);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer, CustomActorPackageData * apCustomData);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
protected:
    unsigned int uiAcquireCount;  // 0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hAcquireRef;  // 0xc
    unsigned int uiAcquireType;  // 0x10
    TESBoundObject * pAcquireObject;  // 0x18
    BGSProcedureActivateExecState * pActivateExecState;  // 0x20
    BGSPackageDataRef TargetWrapper;  // 0x28
};
