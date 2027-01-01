#pragma once
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedureFlightGrabExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BGSVisitProceduresInitActorLocation;
class CustomActorPackageData;
class IProcedureTreeExecState;
class PathingRequest;
class TESObjectREFR;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

extern const BGSProcedureParamInfo kProcedureFlightGrabParamTypes[];

class BGSProcedureFlightGrab : public BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes> {
public:
    BGSProcedureFlightGrab() {}
    virtual ~BGSProcedureFlightGrab() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitActorLocation(BGSProcessContext & arContext, BGSVisitProceduresInitActorLocation & arVisitor) const;
    virtual void InitActorAnimPose(BGSProcessContext & arContext) const;
    virtual void Process(BGSProcessContext & arContext) const;
    static void InitSDM();
protected:
    void UpdateExecState(BGSProcessContext & arContext) const;
    void ProcessHigh(BGSProcessContext & arContext) const;
    void ProcessLow(BGSProcessContext & arContext) const;
};

class BGSProcedureFlightGrabExecState : public BGSTypedItem<BGSProcedureFlightGrabExecState, IProcedureTreeExecState> {
public:
    BGSProcedureFlightGrabExecState();
    virtual ~BGSProcedureFlightGrabExecState();
    virtual void RecycleChildren();
    virtual void CleanUp(BGSProcedureCleanUpContext & arContext);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
protected:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x8
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;  // 0x10
    bool bInitInFlight;  // 0x18
    bool bGrabStarted;  // 0x19
};
