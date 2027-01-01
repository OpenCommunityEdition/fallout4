#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class Actor;
class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedureStayAwayExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BSPathingAvoidNodeArray;
class BSPathingRequest;
class BSTArrayHeapAllocator;
class CustomActorPackageData;
class IProcedureTreeExecState;
class TESObjectREFR;
template <class T, class U> class BSPointerHandle;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

extern const BGSProcedureParamInfo kProcedureStayAwayParamTypes[];

class BGSProcedureStayAway : public BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes> {
public:
    BGSProcedureStayAway() {}
    virtual ~BGSProcedureStayAway() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual bool GetCanSucceed() const;
    virtual bool GetMentalOnly() const;
    virtual void Process(BGSProcessContext & arContext) const;
    static void InitSDM();
protected:
    void UpdateExecState(BGSProcessContext & arContext) const;
    void ProcessHigh(BGSProcessContext & arContext) const;
    void ProcessLow(BGSProcessContext &) const;
};

class BGSProcedureStayAwayExecState : public BGSTypedItem<BGSProcedureStayAwayExecState, IProcedureTreeExecState> {
public:
    BGSProcedureStayAwayExecState();
    virtual ~BGSProcedureStayAwayExecState();
    void ProcessHigh(BGSProcessContext & arContext);
    virtual void RecycleChildren();
    virtual void CleanUp(BGSProcedureCleanUpContext & arContext);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
protected:
    void UpdateAvoidedRefList(Actor &);
    bool IsAvoidListEmpty();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetClosestAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void AddAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void RemoveAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    BSPathingAvoidNodeArray * CreateAvoidNodeArray();
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x8
    float fStayAwayDist;  // 0x10
    float fDestinationRadius;  // 0x14
    float fAvoidNodeRadius;  // 0x18
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> AvoidRefsA;  // 0x20
    bool bQuiet;  // 0x38
    bool bFaceTarget;  // 0x39
};
