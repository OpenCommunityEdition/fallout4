#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatanimation.h"
#include "game/ai/combat/combatbehaviorclosemovement.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviormisc.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combattargetmap.h"
#include "game/ai/combat/combattargetselector.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/bgsactiondata.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class CombatActorHitEvent;
class CombatBehaviorChargePast;
class CombatBehaviorContextChargingMovement;
class CombatBehaviorFlipDynamicObject;
class CombatBehaviorSideswipe;
class CombatBehaviorSprintAway;
class CombatBehaviorThread;
class CombatBehaviorWithdraw;
class CombatChargingSearchData;
class CombatDebugText;
class CombatDisableAimController;
class CombatMeleeAttackEvent;
class CombatNonSupportContactEvent;
class CombatPath;
class CombatTargetLocationSearch;
class CombatTargetLocationSearchResult;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

class CombatProblematicTargets {
public:
    class Target {
    public:
        Target(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget);
    private:
        void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
        void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x0
        AITimeStamp TimeStamp;  // 0x4
    };
    typedef BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator> CombatProblematicTargetArray;
    void Add(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, float afTimeout);
    bool QContains(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget) const;
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    BSTArray<CombatProblematicTargets::Target, BSTArrayHeapAllocator> Targets;  // 0x0
};

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement, public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>, public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent> {
protected:
    CombatBehaviorContextChargingMovement(CombatBehaviorContextChargingMovement &);
public:
    CombatBehaviorContextChargingMovement();
    ~CombatBehaviorContextChargingMovement();
    void Enter();
    void Update();
    void ProcessEvent(const CombatMeleeAttackEvent & arEvent);
    void ProcessEvent(const CombatActorHitEvent & arEvent);
    bool CheckMustSprint() const;
    float CalcAllowSprintChance() const;
    float CalcSideswipeChance() const;
    float CalcFlipDynamicObjectChance();
    float CalcAOEAttackChance() const;
    float CalcFlipVeryNearDynamicObjectChance();
    float CalcRelentChance(bool abCheckGoalTooCloseToTarget) const;
    bool CheckShouldFlipThrow(bool abVeryNear);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QDynamicObjectThatTargetIsNear() const { return hDynamicObjectThatTargetIsNear; }
    bool CheckDisengage() const;
    float CalcInitialStompRoarChance() const;
    float CalcChargePastRoarChance() const;
    float CalcTooLongWithoutHittingChance() const;
    float QTimeInCloseProximityToTarget() const { return fTimeInCloseProximityToTarget; }
    float QTimeNearTargetWithoutHitting() const { return fTimeNearTargetWithoutHitting; }
    void SetKeepTryingToFlipThrow(bool abVal) { bKeepTryingToFlipThrow = abVal; }
    void SetTimeUntilFlipAllowed(float afTime) { AllowFlipDynamicObject.SetRemainingTime(afTime); }
    void SetTimeUntilAOEAttackAllowed(float afTime) { AllowAOEAttack.SetRemainingTime(afTime); }
    void SetTimeUntilSideswipeAllowed(float afTime) { AllowSideswipe.SetRemainingTime(afTime); }
    void SetTimeUntilChargeRoarAllowed(float afTime) { AllowChargeRoar.SetRemainingTime(afTime); }
    void SetTimeUntilDisengageAllowed(float);
    bool QCanStartSideswipe() const;
    bool QCanSideswipe() const;
    void ClearFlipThrowObject() { hDynamicObjectThatTargetIsNear = BSUntypedPointerHandle<>::hNull; }
    void ResetTooLongWithoutHittingTimer();
    void ResetDisengageTimer();
    void SetChargeTargetLocation(CombatTargetLocation * apChargeTargetLocation);
    const NiPointer<CombatTargetLocation> & QChargeTargetLocation() const;
    void SetMoveTarget(Actor * apTarget);
    bool CheckMoveTarget() const;
    static CombatBehaviorContextChargingMovement *GetClass(CombatBehaviorThread *apThread) {
        return CombatBehaviorContext<CombatBehaviorContextChargingMovement>::GetClass(apThread);
    }
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void AddProblematicFlipThrowTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    bool IsFlipThrowTargetProblematic(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;
protected:
    NiPointer<CombatTargetLocation> spChargeTargetLocation;  // 0x18
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMoveTarget;  // 0x20
    NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;  // 0x28
    AITimeStamp AllowFlipDynamicObject;  // 0x30
    AITimeStamp AllowRecheckNearDynamicObject;  // 0x34
    AITimeStamp AllowAOEAttack;  // 0x38
    AITimeStamp AllowSideswipe;  // 0x3c
    AITimeStamp AllowChargeRoar;  // 0x40
    AITimeStamp AllowDisengage;  // 0x44
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDynamicObjectThatTargetIsNear;  // 0x48
    float fTimeInCloseProximityToTarget;  // 0x4c
    float fTimeNearTargetWithoutHitting;  // 0x50
    bool bKeepTryingToFlipThrow;  // 0x54
    CombatProblematicTargets ProblematicFlipThrowTargets;  // 0x58
};

class CombatBehaviorSideswipe : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>, public CombatBehaviorEventSink<CombatBehaviorSideswipe, const CombatNonSupportContactEvent> {
public:
    CombatBehaviorSideswipe();
    void Enter();
    void Update();
    void ProcessEvent(const CombatNonSupportContactEvent &);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
    bool QConsiderDirectPath() const;
protected:
    NiPointer<CombatPath> spPath;  // 0x8
    NiPointer<CombatDisableAimController> spAimController;  // 0x10
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;  // 0x18
    NiPointer<CombatTargetLocationSearchResult> spTargetLocationSearchResult;  // 0x20
    NiPointer<CombatChargingSearchData> spSearchData;  // 0x28
    unsigned int uiConsecutiveSideswipePathFailures;  // 0x30
};

class CombatBehaviorWithdraw : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>, public CombatBehaviorEventSink<CombatBehaviorWithdraw, const CombatNonSupportContactEvent> {
public:
    CombatBehaviorWithdraw(CombatPath::SPEED aeSpeed, CombatPath::SPEED aeGoalSpeed, bool abRelentMode = false)
        : eSpeed(aeSpeed), eGoalSpeed(aeGoalSpeed), bRelentMode(abRelentMode) {}
    CombatBehaviorWithdraw() : eSpeed(CombatPath::SPEED_RUN), eGoalSpeed(CombatPath::SPEED_RUN), bRelentMode(false) {}
    void Enter();
    void Update();
    void Initialize();
    void ProcessEvent(const CombatNonSupportContactEvent &);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
    bool QFaceTarget() const { return bRelentMode; }
    bool QFailImmediatelyIfAnimDriven() const { return bRelentMode == false; }
    bool QUseRelentDistance() const { return bRelentMode; }
protected:
    CombatPath::SPEED eSpeed;  // 0x4
    CombatPath::SPEED eGoalSpeed;  // 0x8
    NiPointer<CombatPath> spPath;  // 0x10
    NiPointer<CombatAimController> spAimController;  // 0x18
    NiPointer<CombatDisableActionController> spDisableActionController;  // 0x20
    bool bRelentMode;  // 0x28
};

class CombatBehaviorChargePast : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>, public CombatBehaviorEventSink<CombatBehaviorChargePast, const CombatNonSupportContactEvent> {
public:
    CombatBehaviorChargePast(bool abFront = false) : bSide(false), bFront(abFront), Sprint(true) {}
    void Enter();
    void Update();
    bool BuildPath();
    NiPoint3A CalculateDestination();
    void ProcessEvent(const CombatNonSupportContactEvent &);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPoint3A SavedTargetPos;  // 0x10
    NiPointer<CombatPath> spPath;  // 0x20
    NiPointer<CombatAimController> spAimController;  // 0x28
    bool bSide;  // 0x30
    bool bFront;  // 0x31
    bool Sprint;  // 0x32
};

class CombatBehaviorSprintAway : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>, public CombatBehaviorEventSink<CombatBehaviorSprintAway, const CombatNonSupportContactEvent> {
public:
    void Enter();
    void Update();
    void ProcessEvent(const CombatNonSupportContactEvent &);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x8
    NiPointer<CombatAimController> spAimController;  // 0x10
};

class CombatBehaviorAnimate : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement> {
public:
    CombatBehaviorAnimate(CombatAnimation::ANIM aeAnimation, ActionInput::Data aActionData, bool abTurnTowardTarget)
        : eAnimation(aeAnimation), ActionData(aActionData), bTurnTowardTarget(abTurnTowardTarget) {}
    CombatBehaviorAnimate() : eAnimation(CombatAnimation::INTIMIDATE), ActionData(0), bTurnTowardTarget(true) {}
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x0
    NiPointer<CombatDisableActionController> spDisableActionController;  // 0x8
    AITimer fAnimTimer;  // 0x10
    CombatAnimation::ANIM eAnimation;  // 0x18
    ActionInput::Data ActionData;  // 0x1c
    bool bTurnTowardTarget;  // 0x20
};

class CombatBehaviorAOEAttack : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement> {
public:
    CombatBehaviorAOEAttack() {}
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatDisableAimController> spAimController;  // 0x0
    NiPointer<CombatPath> spPath;  // 0x8
    AITimer fAOEAttackTimer;  // 0x10
};

class CombatBehaviorFlipDynamicObject : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>, public CombatBehaviorEventSink<CombatBehaviorFlipDynamicObject, const CombatNonSupportContactEvent> {
public:
    enum FLIP_STATE {
        FLIP_POP_UP,
        FLIP_THROW,
    };
    void Enter();
    void Update();
    void ProcessEvent(const CombatNonSupportContactEvent & arEvent);
    void FailAndWaitBeforeRetry(bool abQuick);
    bool CheckInProximityForFlip() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    NiPointer<CombatPath> spPath;  // 0x8
    NiPointer<CombatAimController> spAimController;  // 0x10
    AITimer fFlipTimer;  // 0x18
    AITimeStamp AllowRecheckPath;  // 0x20
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefToFlip;  // 0x24
    CombatBehaviorFlipDynamicObject::FLIP_STATE ePhase;  // 0x28
    NiPoint3A FlipPoint;  // 0x30
};
