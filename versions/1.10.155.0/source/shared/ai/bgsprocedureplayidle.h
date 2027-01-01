#pragma once
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedurePlayIdleExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSVisitProceduresInitActorLocation;
class CustomActorPackageData;
class IProcedureTreeExecState;
class TESIdleForm;
class TESObjectREFR;
struct TESPickNewIdleEvent;
template <class T> class BSTEventSource;
template <int T, int U> class BSUntypedPointerHandle;

extern const BGSProcedureParamInfo kProcedurePlayIdleParamTypes[];

class BGSProcedurePlayIdle : public BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes> {
public:
    BGSProcedurePlayIdle() {}
    virtual ~BGSProcedurePlayIdle() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual void Process(BGSProcessContext & arContext) const;
    static void InitSDM();
protected:
    void ProcessHigh(BGSProcessContext & arContext) const;
};

class BGSProcedurePlayIdleExecState : public BGSTypedItem<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>, public BSTEventSink<TESPickNewIdleEvent> {
public:
    BGSProcedurePlayIdleExecState();
    virtual ~BGSProcedurePlayIdleExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext & arContext);
    virtual void RecycleChildren();
    virtual BSEventNotifyControl ProcessEvent(const TESPickNewIdleEvent &, BSTEventSource<TESPickNewIdleEvent> *);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
protected:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;  // 0x10
    const TESIdleForm * pCurrentIdle;  // 0x18
    unsigned int uiIdlesPlayed;  // 0x20
};
