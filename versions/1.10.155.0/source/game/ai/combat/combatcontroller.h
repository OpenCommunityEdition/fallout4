#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathingsolution.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatevent.h"
#include "game/gameenums.h"
#include "game/misc/taskqueueinterface.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/enums.h"

class AITimeStamp;
class Actor;
class ActorStance;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSWorldLocation;
class BSFixedString;
class BSGeometryConstructor;
class BSPathingSolution;
class BSTArrayHeapAllocator;
class CombatAimController;
class CombatArea;
class CombatBehaviorController;
class CombatBehaviorTree;
class CombatBlackboard;
class CombatController;
class CombatDebugText;
class CombatGroup;
class CombatInventory;
class CombatObject;
class CombatPath;
class CombatPathStartedEvent;
class CombatPathStateChangeEvent;
class CombatPathingRequest;
class CombatState;
class CombatTargetSelector;
class CombatViewController;
class EffectItem;
class IAIWorldLocation;
class NiPoint3;
class Projectile;
class TESBoundObject;
class TESCombatStyle;
class TESForm;
class TESObjectREFR;
class TESObjectWEAP;
class TESPackage;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class CombatFlagsT;
template <class T> class CombatHandlePtrProxy;
template <int T, int U> class BSUntypedPointerHandle;

class CombatController : public CombatEventSource {
public:
    CombatController(Actor * apAttacker, CombatGroup * apCombatGroup);
    ~CombatController();
    bool CheckShouldUpdate();
    void Update();
    void UpdateLow();
    void ChangeProcessLevel(PROCESS_TYPE aeOldLevel, PROCESS_TYPE aeNewLevel);
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget); }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QAttackerHandle() const { return hAttacker; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QTargetHandle() const { return hTarget; }
    void TakeHit(Actor *, EffectItem *);
    void AttackedBy(Actor * apAttacker);
    void Disarmed(Actor * apOpponent);
    void FiredProjectile(Projectile * apProjectile);
    void ReloadingWeapon(TESObjectWEAP * apWeapon, bool abForced);
    void PerformedMeleeAttack(Actor * apTarget);
    void DamagedTarget(Actor *, float) {}
    void DamagedByAttacker(Actor * apAttacker, float afDamage);
    void ActivatedReference(TESObjectREFR * apRef, TESBoundObject * apObject, int aiCount, bool abActivatedScriptOnly);
    void TargetChanged();
    static bool ToggleCombatAI() { return bProcessCombat = !bProcessCombat; }
    static void DisplayCombatDebugText(CombatDebugText & arDebugText, Actor * apAttacker);
    void DisplayAttackerDebugText(const CombatDebugText & arDebugText) const;
    void DisplayDebugText(CombatDebugText & arDebugText);
    void DisplayBehaviorDebugText(CombatDebugText & arDebugText);
    void AddTarget(Actor * apTarget);
    void RemoveTarget(Actor * apActor);
    bool IsActoraCombatTarget(Actor * apActor) const;
    bool CheckValidTarget(TESObjectREFR & arRef) const;
    void FirstUpdate();
    bool IsFighting() const;
    bool IsFleeing() const;
    bool IsSearching() const;
    bool ShouldStopCombat();
    CombatState * GetCombatState() const { return pCombatState; }
    CombatGroup * GetCombatGroup() const { return pCombatGroup; }
    CombatInventory * QCombatInventory() const { return pCombatInventory; }
    CombatBlackboard * QCombatBlackboard() const { return pCombatBlackboard; }
    CombatBehaviorController * QCombatBehaviorController() const { return pBehaviorController; }
    void SetCombatGroup(CombatGroup * apGroup) { pCombatGroup = apGroup; }
    void SetTarget(Actor * apTarget);
    bool QTargetChanged() const { return hTarget != hLastTarget; }
    bool CanChangeTarget() const;
    void UpdateTarget();
    void AddTargetSelector(CombatTargetSelector * apTargetSelector);
    void RemoveTargetSelector(CombatTargetSelector * apTargetSelector);
    void SetDefaultTargetSelector(CombatTargetSelector * apTargetSelector);
    TESCombatStyle * GetCurrentCombatStyle() { return pCurrentCombatStyle; }
    void UpdateCurrentCombatStyle();
    void UpdatePackageData(TESPackage * apCurrentPackage);
    COMBAT_STANCE QStance() const { return eCurrentStance; }
    COMBAT_STANCE QDesiredStance() const { return eDesiredStance; }
    bool ChangeStance(COMBAT_STANCE aeStance);
    void ForceStance(COMBAT_STANCE aeStance);
    void ClearStance();
    bool UpdateStance();
    void ProcessEvent(const CombatPathStartedEvent & arEvent);
    void ProcessEvent(const CombatPathStateChangeEvent & arEvent);
    void SetInventoryDirty(bool abValue);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void InitLoadGame(BGSLoadFormBuffer *);
    void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void ForceStopCombat() { bStopCombat = true; }
    void PauseCombat();
    void UnPauseCombat();
    bool QPaused() const { return bPaused; }
    void ShutdownCombat();
    bool QInactive() const { return bInactive; }
    void SetInactive(bool abValue);
    bool QActive() const { return !bInactive && !bPaused; }
    AITimeStamp QCombatStartTimeStamp() const { return UpdateTimer.QStartTime(); }
    void AddAimController(CombatAimController * apAimController);
    void RemoveAimController(CombatAimController * apAimController);
    bool GetAimLocation(unsigned int auiOwnerID, NiPoint3 & arAimLocation) const;
    bool GetAimLocation(NiPoint3 & arAimLocation) const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetAimTarget(unsigned int auiOwnerID) const;
    CombatAimController * QActiveAimController() const { return pActiveAimController; }
    CombatAimController * QCurrentAimController() const { return pCurrentAimController; }
    bool CheckAim(const ActorStance & arStance, const NiPoint3 & arLocation, const NiPoint3 & arTargetLocation) const;
    bool CheckAim(const NiPoint3 & arStance, const NiPoint3 & arLocation) const;
    bool CheckAim(const ActorStance & arStance, const NiPoint3 & arLocation) const;
    bool CheckAim(const NiPoint3 & arLocation) const;
    bool CheckLOS(const ActorStance & arStance, const NiPoint3 & arLocation, const NiPoint3 & arTargetLocation) const;
    bool CheckLOS(const ActorStance & arStance, const NiPoint3 & arLocation) const;
    CombatViewController * QActiveViewController() const { return pActiveViewController; }
    void AddViewController(CombatViewController * apViewController);
    void RemoveViewController(CombatViewController * apViewController);
    bool GetViewLocation(NiPoint3 & arViewLocation) const;
    CombatArea * QActiveCombatArea() const { return pActiveCombatArea; }
    bool CheckCombatArea(Actor * apActor) const;
    void ForceUpdateCombatArea();
    void StartHoldPosition(TESPackage * apPackage, const IAIWorldLocation * apHoldLocation, const IAIWorldLocation * apHoldPreferredLocation, const IAIWorldLocation * apHoldUntilEngagedLocation);
    void StopHoldPosition(TESPackage * apPackage);
    void AddDebugCombatArea(TESObjectREFR * apRef, const BGSWorldLocation & arWorldLocation, float afRadius);
    void RemoveDebugCombatArea();

    template <class T>
    void NotifyGroupMembers(const T &arEvent, Actor *apIgnoreMember) {
        CombatAutoUnlockSpinlock unlock(QLock());
        pCombatGroup->NotifyMembers(arEvent, apIgnoreMember);
    }

    // Tells the sinks now if nobody else holds the lock, or later from the task queue.
    template <class T>
    void QueueNotify(const T &arEvent) {
        if (IsEventRegistered<T>()) {
            if (QLock().TryLock()) {
                Notify(arEvent);
                QLock().Unlock();
            } else {
                TaskQueueInterface::GetInstance()->QueueCombatEvent(QAttackerHandle(), new CombatQueuedEventT<T>(arEvent));
            }
        }
    }

    void AddCombatObject(CombatObject * apObject);
    void RemoveCombatObject(CombatObject * apObject);
    bool CheckMovement(const BSPathingSolution & arPath) const;
    bool CheckMovement(const BGSWorldLocation & arLocation, float afRadius) const;
    bool CheckMovement(const NiPoint3 & arLocation, float afRadius) const;
    bool CheckLocation(const NiPoint3 & arLocation, float afTime, CombatFlagsT<int> aFlags) const;
    bool CheckStraightPath(NiPoint3 & arLocation, float afSpeed, float afMinDistance, CombatFlagsT<int> aFlags) const;
    bool CheckTargetReachable(float afRadius) const;
    bool IsTargetReachable(float afRadius) const;
    bool SetupPath(CombatPath * apPath) const;
    bool SetupPathingRequest(CombatPathingRequest * apRequest) const;
    bool ChooseBestMovementDirection(const NiPoint3 & arDirection1, const NiPoint3 & arDirection2, float afDirectionWeight) const;
    void CacheActorHandles();
    void UnCacheActorHandles();
    void UpdateCachedTarget(Actor * apTarget);
    float QLowMovementDelta() const { return fLowMovementDelta; }
    void SetLowMovementDelta(float afValue) { fLowMovementDelta = afValue; }
    const CombatBehaviorTree * GetBehaviorTree(const BSFixedString & arTreeName) const;
    void SetBehaviorTree(const BSFixedString & arTreeName, const CombatBehaviorTree * apTree);
    void ClearBehaviorTree(const BSFixedString & arTreeName);
    void CreateDebugGeometry(BSGeometryConstructor & arConstructor);
protected:
    void StartBehaviorController();
    void UpdateAimControllers();
    void UpdateActiveAimController();
    void UpdateAimLocation();
    void UpdateViewControllers();
    void UpdateActiveViewController();
    void UpdateCombatArea();
    void UpdateActiveCombatArea();
    void AddCombatArea(CombatArea * apCombatArea);
    void RemoveCombatArea(unsigned int auiIndex);
    void RemoveCombatArea(TESForm * apOwner, unsigned int auiCombatAreaType);
    static bool bProcessCombat;
    CombatGroup * pCombatGroup;  // 0x40
    CombatState * pCombatState;  // 0x48
    CombatInventory * pCombatInventory;  // 0x50
    CombatBlackboard * pCombatBlackboard;  // 0x58
    CombatBehaviorController * pBehaviorController;  // 0x60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;  // 0x68
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x6c
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastTarget;  // 0x70
    COMBAT_STANCE eCurrentStance;  // 0x74
    COMBAT_STANCE eDesiredStance;  // 0x78
    TESCombatStyle * pCurrentCombatStyle;  // 0x80
    AITimer UpdateTimer;  // 0x88
    float fLowMovementDelta;  // 0x90
    BSTArray<CombatAimController *, BSTArrayHeapAllocator> AimControllerArray;  // 0x98
    CombatAimController * pActiveAimController;  // 0xb0
    CombatAimController * pCurrentAimController;  // 0xb8
    BSTArray<CombatViewController *, BSTArrayHeapAllocator> ViewControllerArray;  // 0xc0
    CombatViewController * pActiveViewController;  // 0xd8
    BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;  // 0xe0
    CombatArea * pActiveCombatArea;  // 0xf8
    BSTArray<CombatTargetSelector *, BSTArrayHeapAllocator> TargetSelectorArray;  // 0x100
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;  // 0x118
    CombatTargetSelector * pActiveTargetSelector;  // 0x120
    BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;  // 0x128
    BSTHashMap<BSFixedString, const CombatBehaviorTree *, BSTDefaultScatterTable> BehaviorTreeMap;  // 0x140
    unsigned int uiCacheCount;  // 0x170
    NiPointer<Actor> spCachedAttacker;  // 0x178
    NiPointer<Actor> spCachedTarget;  // 0x180
    bool bFirstUpdate;  // 0x188
    bool bStopCombat;  // 0x189
    bool bStoppingCombat;  // 0x18a
    bool bPaused;  // 0x18b
    bool bInactive;  // 0x18c
};

struct AutoCacheCombatActorHandles {
    AutoCacheCombatActorHandles(CombatController * apCombatController) :
        pCombatController(apCombatController) {
        apCombatController->CacheActorHandles();
    }
    ~AutoCacheCombatActorHandles() { pCombatController->UnCacheActorHandles(); }
    CombatController * pCombatController;  // 0x0
};
