#pragma once
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedureUseIdleMarkerExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSVisitProceduresInitActorLocation;
class CustomActorPackageData;
class IProcedureTreeExecState;
class PathingRequest;
class TESIdleForm;
class TESObjectREFR;
struct TESPickNewIdleEvent;
template <class T> class BSTEventSource;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

extern const BGSProcedureParamInfo kProcedureUseIdleMarkerParamTypes[];

class BGSProcedureUseIdleMarker : public BGSProcedureTyped<BGSProcedureBase, kProcedureUseIdleMarkerParamTypes> {
public:
    BGSProcedureUseIdleMarker() {}
    virtual ~BGSProcedureUseIdleMarker() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitExecState(BGSProcessContext & arContext) const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual void Process(BGSProcessContext & arContext) const;
    static void InitSDM();
};

class BGSProcedureUseIdleMarkerExecState : public BGSTypedItem<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState>, public BSTEventSink<TESPickNewIdleEvent> {
public:
    BGSProcedureUseIdleMarkerExecState();
    void Init(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, bool abSkipMovement);
    virtual ~BGSProcedureUseIdleMarkerExecState();
    void Process(BGSProcessContext & arContext);
    virtual void CleanUp(BGSProcedureCleanUpContext & arContext);
    virtual void RecycleChildren();
    virtual BSEventNotifyControl ProcessEvent(const TESPickNewIdleEvent &, BSTEventSource<TESPickNewIdleEvent> *);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
protected:
    void ProcessHigh(BGSProcessContext & arContext);
    void ProcessLow(BGSProcessContext & arContext);
    void StartMoving(BGSProcessContext & arContext);
    void UpdateMovingToTarget(BGSProcessContext & arContext);
    void UpdateAtTarget(BGSProcessContext & arContext);
    bool bNewPackage;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActorRef;  // 0x14
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x18
    TESIdleForm * pCurrentIdle;  // 0x20
    int iPackageIdleNumber;  // 0x28
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;  // 0x30
    AITimeStamp AllowIdleTimer;  // 0x38
    int PathingFailedCounter;  // 0x3c
    bool bSkipMovement;  // 0x40
};
