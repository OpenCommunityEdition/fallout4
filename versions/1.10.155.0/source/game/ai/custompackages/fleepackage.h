#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/package.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSPathingAvoidNodeArray;
class BSTArrayHeapAllocator;
class TESObjectCELL;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

class FleePackage : public TESPackage {
public:
    FleePackage(TESObjectREFR * apActor, TESObjectCELL * pcell, TESObjectREFR * apRef);
    virtual ~FleePackage();
    NiPoint3 CalculateFleePointInterior(Actor * apActor, TESObjectREFR * aptarget, bool abusedoor);
    NiPoint3 CalculateFleePointExterior(Actor * apActor, TESObjectREFR * aptarget, bool abusedoor);
    bool FindTeleportDoor(Actor * apActor, TESObjectREFR * apThreat);
    float GetFleeTimer() { return fFleeTimer; }
    void ModFleeTimer(float aftime) { fFleeTimer = aftime + fFleeTimer; }
    bool GetFleeSucceeded() { return bFleeSucceeded; }
    void SetFleeSucceeded(bool abflag) { bFleeSucceeded = abflag; }
    void UpdateAvoidedRefList(Actor & arActor);
    bool IsFleeListEmpty() { return AvoidRefsA.QSize() == 0; }
    bool ShouldShutDown();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetClosestAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void AddAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void RemoveAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void FindGuardFriend(Actor * apActor);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRefFleeTo() { return hRefFleeTo; }
    void SetRefFleeTo(TESObjectREFR * apRef);
    void SetCombatMode(bool abCombatMode) { bCombatMode = abCombatMode; }
    bool GetCombatMode() const { return bCombatMode; }
    static bool EvaluateReferenceforTeleportDoor(TESObjectREFR * apRef, __int64 aiFilterData);
    static bool EvaluateReferenceforGuardorFriend(TESObjectREFR * apRef, __int64 aiFilterData);
    void SetKnowsTarget(bool abflag) { bknowstarget = abflag; }
    bool GetKnowsTarget() { return bknowstarget; }
    bool GetUseHorse();
    void SetUseHorse(bool);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTeleportDoor() { return hTeleportDoor; }
    void SetTeleportDoor(TESObjectREFR * apdoor);
    void SetCalculatePoint(bool abflag) { bEvaluatePoint = abflag; }
    bool GetCalculatePoint() { return bEvaluatePoint; }
    BSPathingAvoidNodeArray * CreateAvoidNodeArray();
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> AvoidRefsA;  // 0xc8
    NiPoint3 pFleePoint;  // 0xe0
    float fFleeTimer;  // 0xec
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTeleportDoor;  // 0xf0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefFleeTo;  // 0xf4
    bool bEvaluatePoint;  // 0xf8
    bool bCombatMode;  // 0xf9
    bool bFleeSucceeded;  // 0xfa
    bool bknowstarget;  // 0xfb
    bool busehorse;  // 0xfc
};
