#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgstypeditem.h"

class Actor;
class BGSLoadFormBuffer;
class BGSProcedureBase;
class BGSProcedureCleanUpContext;
class BGSProcedureFleeExecState;
class BGSProcedureTravelExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BSPathingAvoidNodeArray;
class BSPathingRequest;
class BSTArrayHeapAllocator;
class CustomActorPackageData;
class IAIWorldLocation;
class IProcedureTreeExecState;
class TESObjectREFR;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

extern const BGSProcedureParamInfo kProcedureFleeParamTypes[];

class BGSProcedureFlee : public BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes> {
public:
    BGSProcedureFlee() {}
    virtual ~BGSProcedureFlee() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void Process(BGSProcessContext & arContext) const;
    static void InitSDM();
protected:
    void UpdateExecState(BGSProcessContext & arContext) const;
    void ProcessHigh(BGSProcessContext & arContext) const;
    void ProcessLow(BGSProcessContext & arContext) const;
};

class BGSProcedureFleeExecState : public BGSTypedItem<BGSProcedureFleeExecState, IProcedureTreeExecState> {
public:
    BGSProcedureFleeExecState();
    virtual ~BGSProcedureFleeExecState();
    void ProcessHigh(BGSProcessContext & arContext, bool abRideHorse);
    virtual void RecycleChildren();
    virtual void CleanUp(BGSProcedureCleanUpContext & arContext);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer, CustomActorPackageData * apCustomData);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer, CustomActorPackageData * apCustomData);
    virtual void InitLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    NiPoint3 CalculateFleePointInterior(Actor * apActor, TESObjectREFR * aptarget, bool abusedoor);
    NiPoint3 CalculateFleePointExterior(Actor * apActor, TESObjectREFR * aptarget, bool abusedoor);
    bool FindTeleportDoor(Actor * apActor, TESObjectREFR * apThreat);
    bool GetFleeSucceeded() { return bFleeSucceeded; }
    void SetFleeSucceeded(bool abflag) { bFleeSucceeded = abflag; }
    void UpdateAvoidedRefList(Actor &);
    bool IsFleeListEmpty();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetClosestAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QRefFleeTo() const { return hRefFleeTo; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QTeleportDoor() const { return hTeleportDoor; }
    void AddAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void RemoveAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void SetRefFleeTo(TESObjectREFR * apRef);
    void SetUseDynamicFleeLocation(bool);
    void SetTeleportDoor(TESObjectREFR * apdoor);
    BSPathingAvoidNodeArray * CreateAvoidNodeArray(const Actor & arActor);
    static bool EvaluateReferenceforTeleportDoor(TESObjectREFR * apRef, __int64 aiFilterData);
    static bool EvaluateReferenceforGuardorFriend(TESObjectREFR *, __int64);
    void StartFleeDialogue(BGSProcessContext & arContext);
    void BuildPath(BGSProcessContext & arContext, bool abRideHorse);
    const IAIWorldLocation * pLocation;  // 0x8
    BGSProcedureTravelExecState * pTravelExecState;  // 0x10
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x18
    NiPoint3 pFleePoint;  // 0x20
    float fFleeDist;  // 0x2c
    float fFleeDestinationRadius;  // 0x30
    float fAvoidNodeRadius;  // 0x34
    float fDialogueTimer;  // 0x38
    float fMaxDistRemaining;  // 0x3c
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> AvoidRefsA;  // 0x40
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTeleportDoor;  // 0x58
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefFleeTo;  // 0x5c
    bool bFleeSucceeded;  // 0x60
    bool bUseDynamicGoalLocation;  // 0x61
    bool bForgetDeadThreats;  // 0x62
    bool bQuiet;  // 0x63
    bool bFaceFleeTarget;  // 0x64
};
