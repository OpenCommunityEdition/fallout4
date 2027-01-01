#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/aitimer.h"
#include "game/gameenums.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/enums.h"
#include "shared/tesforms/world/bgsworldlocation.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSWorldLocation;
class BSTArrayHeapAllocator;
class CombatController;
class CombatDebugText;
class CombatThreat;
class CombatUnreachableTarget;
class DetectionState;
class Projectile;
class TESBoundObject;
class TESObjectREFR;
class TESObjectWEAP;
class UnreachableLocation;
template <class T> class NiPointer;
template <int T, int U> class BSUntypedPointerHandle;

class UnreachableLocation {
public:
    UnreachableLocation(const BGSWorldLocation & aLocation, float afTimeStamp);
    UnreachableLocation();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    BGSWorldLocation Location;  // 0x0
    AITimeStamp fTimeStamp;  // 0x18
};

class CombatUnreachableTarget {
public:
    CombatUnreachableTarget(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTarget, const BGSWorldLocation &arTargetLocation, float afDistance)
        : hTarget(ahTarget), TargetLocation(arTargetLocation), fDistance(afDistance), fTimeStamp(AITimer::QTimer()) {}
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QTarget() const { return hTarget; }
    float QDistance() const { return fDistance; }
    const BGSWorldLocation & QTargetLocation() const { return TargetLocation; }
    AITimeStamp QTimeStamp() const { return fTimeStamp; }

    void SetLocation(const BGSWorldLocation &arTargetLocation, float afDistance) {
        TargetLocation = arTargetLocation;
        fDistance = afDistance;
    }

    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x0
    BGSWorldLocation TargetLocation;  // 0x8
    float fDistance;  // 0x20
    AITimeStamp fTimeStamp;  // 0x24
};

class CombatState {
public:
    CombatState(CombatController * apCombatController);
    ~CombatState();
    void ChangeProcessLevel(PROCESS_TYPE aeOldLevel, PROCESS_TYPE aeNewLevel);
    void DoInitialUpdate();
    void Update();
    void UpdateLow();
    void CheckReferences();
    void StartedRangedAttack();
    void FiredProjectile(Projectile *);
    void ReloadingWeapon(TESObjectWEAP *, bool);
    void PerformedMeleeAttack(Actor *);
    void DamagedByAttacker(Actor *, float);
    void PreActivateReference(TESObjectREFR * apRef);
    void ActivatedReference(TESObjectREFR *, TESBoundObject *, int, bool);
    void UsedCombatItem(TESBoundObject *);
    void Disarmed();
    void TargetChanged();
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
    bool QTargetDetected() const { return bTargetDetected; }
    bool QTargetLost() const { return bTargetLost; }
    bool QTargetKnown() const { return bTargetKnown; }
    bool QTargetSuspected() const { return bTargetSuspected; }
    bool QTargetInvestigated() const { return bTargetInvestigated; }
    bool QTargetConfirmed() const { return bTargetConfirmed; }
    bool QTargetUnknown() const { return bTargetLost && !bTargetSuspected; }
    bool QTargetLOS() const { return bTargetLOS; }
    bool QTarget360LOS() const { return bTarget360LOS; }
    bool QTargetObstructed() const { return bTargetObstructed; }
    ACTOR_LOS_LOCATION QTargetLOSLocation() const { return eTargetLOSLocation; }
    const NiPoint3 & QTargetLastSeenLocation() const { return TargetLastSeenLocation; }
    const NiPoint3 & QTargetLastVisibleLocation() const { return TargetLastVisibleLocation; }
    AITimeStamp QTargetLastSeenTimeStamp() const { return fTargetLastSeenTimeStamp; }
    AITimeStamp QTargetLastDetectedTimeStamp() const;
    AITimeStamp QTargetLastObstructedTimeStamp() const { return fTargetLastObstructedTimeStamp; }
    bool GetTargetLastSeenLocation(NiPoint3 & arLastSeenLocation) const;
    bool GetTargetLastVisibleLocation(NiPoint3 & arLastVisibleLocation) const;
    bool GetTargetLastDetectedLocation(NiPoint3 & arLastDetectedLocation) const;
    bool GetTargetLastKnownLocation(NiPoint3 & arLastKnownLocation) const;
    bool GetTargetLastSuspectedLocation(NiPoint3 & arLastSuspectedLocation) const;
    const NiPoint3 & GetTargetLocation() const;
    bool CheckTargetEngaged() const;
    bool CheckTargetRecentlySeen() const;
    float QTargetVisibility() const { return fTargetVisibility; }
    bool GetInitializing() { return bInitializing; }
    AITimeStamp GetLastAttackTimeStamp() { return fLastAttackTimeStamp; }
    AITimeStamp GetLastAttackedTimeStamp() { return fLastAttackedTimeStamp; }
    AITimeStamp GetLastDamagedTimeStamp() { return fLastDamagedTimeStamp; }
    AITimeStamp GetLastIncapacitatedTimeStamp() { return fLastIncapacitatedTimeStamp; }
    float GetThreatScore() { return fThreatScore; }
    const BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator> * QAnticipatedThreatArray() const { return &AnticipatedThreatArray; }
    float GetThreatRatio();
    CombatThreat * GetAnticipatedThreat(unsigned int auiThreatType) const;
    void UpdateAnticipatedThreats();
    void UpdateMissedThreats();
    void SetPathStartedTimeStamp(float afTime) { fPathStartedTimeStamp = afTime; }
    AITimeStamp QPathStartedTimeStamp() const { return fPathStartedTimeStamp; }
    bool CheckMovement(const BGSWorldLocation & arWorldLocation);
    void AddUnreachableLocation(const BGSWorldLocation & arWorldLocation);
    bool IsLocationUnreachable(const BGSWorldLocation & arWorldLocation, float afRadius);
    unsigned int QUnreachableLocationCount() const { return UnreachableLocations.QSize(); }
    const BGSWorldLocation & QUnreachableLocation(unsigned int auiIndex) const { return UnreachableLocations[auiIndex].Location; }
    unsigned char GetCurrentConfidence();
    float GetConfidenceModifier();
    bool BoostConfidence();
    void SetConfidence(unsigned char aucConfidence) {
        cCurrentConfidence = aucConfidence;
        cStartingConfidence = aucConfidence;
    }
    void UpdateThreatRatio();
    float GetContinuousDamageTaken() const;
    void SetFleeing(bool abFleeing) { bFleeing = abFleeing; }
    bool QFleeing() const { return bFleeing; }
    bool CheckShouldFlee() const;
    bool IsHiding() const;
    bool CheckShouldHide() const;
    void UpdateDetection(Actor * apTarget, const DetectionState * apDetectionState);
    bool IsTargetUnreachable(Actor *apTarget) const { return GetUnreachableTargetDistance(apTarget) > 0.0f; }
    const CombatUnreachableTarget * GetUnreachableTarget(Actor * apTarget) const;
    float GetUnreachableTargetDistance(Actor * apTarget) const;
    const BGSWorldLocation & GetUnreachableTargetLocation(Actor * apTarget) const;
    float GetUnreachableTargetTime(Actor * apTarget) const;
    unsigned int QUnreachableTargetCount() const { return UnreachableTargetArray.QSize(); }
    const CombatUnreachableTarget &QUnreachableTarget(unsigned int auiIndex) const { return UnreachableTargetArray.GetAt(auiIndex); }
    void RemoveUnreachableTarget(unsigned int auiIndex) { UnreachableTargetArray.Remove(auiIndex); }

    void AddUnreachableTarget(Actor *apTarget, const BGSWorldLocation &arTargetWorldLoc, float afDistance) {
        ModifyUnreachableTargetDistance(apTarget, arTargetWorldLoc, afDistance, true);
    }

    void AddUnreachableTarget(const BGSWorldLocation &arTargetWorldLoc, float afDistance) {
        ModifyUnreachableTargetDistance(0, arTargetWorldLoc, afDistance, true);
    }

    void SetUnreachableTarget(Actor *apTarget, const BGSWorldLocation &arTargetWorldLoc, float afDistance) {
        ModifyUnreachableTargetDistance(apTarget, arTargetWorldLoc, afDistance, false);
    }

    void ModifyUnreachableTargetDistance(Actor * apTarget, const BGSWorldLocation & arTargetWorldLoc, float afDistance, bool abMax);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator> UnreachableTargetArray;  // 0x0
    CombatController * pCombatController;  // 0x18
    bool bTargetDetected;  // 0x20
    bool bTargetLost;  // 0x21
    bool bTargetKnown;  // 0x22
    bool bTargetSuspected;  // 0x23
    bool bTargetInvestigated;  // 0x24
    bool bTargetConfirmed;  // 0x25
    bool bTargetLOS;  // 0x26
    bool bTarget360LOS;  // 0x27
    bool bTargetObstructed;  // 0x28
    ACTOR_LOS_LOCATION eTargetLOSLocation;  // 0x2c
    NiPoint3 TargetLastSeenLocation;  // 0x30
    NiPoint3 TargetLastVisibleLocation;  // 0x3c
    AITimeStamp fTargetLastSeenTimeStamp;  // 0x48
    AITimeStamp fTargetLastDetectedTimeStamp;  // 0x4c
    AITimeStamp fTargetLastObstructedTimeStamp;  // 0x50
    float fTargetVisibility;  // 0x54
    AITimeStamp fLastAttackTimeStamp;  // 0x58
    AITimeStamp fLastAttackedTimeStamp;  // 0x5c
    AITimeStamp fLastDamagedTimeStamp;  // 0x60
    AITimeStamp fLastIncapacitatedTimeStamp;  // 0x64
    AITimeStamp fPathStartedTimeStamp;  // 0x68
    bool bInitializing;  // 0x6c
    bool bFleeing;  // 0x6d
    unsigned char cStartingConfidence;  // 0x6e
    unsigned char cCurrentConfidence;  // 0x6f
    float fThreatRatio;  // 0x70
    float fConfidenceModifier;  // 0x74
    float fContinuousDamageTaken;  // 0x78
    float fThreatScore;  // 0x7c
    BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator> AnticipatedThreatArray;  // 0x80
    BSTArray<UnreachableLocation, BSTArrayHeapAllocator> UnreachableLocations;  // 0x98
    AITimer ThreatRatioUpdateTimer;  // 0xb0
    AITimer ThreatUpdateTimer;  // 0xb8
};
