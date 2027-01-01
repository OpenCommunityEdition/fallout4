#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/detection/detectiondefs.h"
#include "game/ai/detection/detectionlistener.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/enums.h"
#include "shared/tesforms/world/bgsworldlocation.h"

class Actor;
class ActorKnowledge;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSGeometryConstructor;
class BSPathingAvoidNodeArray;
class BSPathingLOSGridMap;
class BSTArrayHeapAllocator;
class CombatActor;
class CombatBlackboard;
class CombatCluster;
class CombatDebugText;
class CombatGroup;
class CombatGroupDetectionListener;
class CombatMember;
class CombatSearchLocation;
class CombatTarget;
class DetectionState;
class NiColorA;
class NiPoint3;
class TESObjectREFR;
struct BSTObjectArenaScrapAlloc;
struct CombatSearchDoor;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class CombatActor {
public:
    enum FLAGS {
        UPDATE_DPS = 1,
    };
    CombatActor(Actor * apActor);
    CombatActor();
    bool QFlag(int aFlags) const;
    bool QFlags(int) const;
    void SetFlag(int aFlags, bool abValue);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActor() const;
    float QWeightedDPS() const { return fWeightedDPS; }
    float QCombatStrength() const { return fCombatStrength; }
    void ClearCombatStrength();
    void MergeData(const CombatActor & arCombatActor);
    void SaveGame(BGSSaveGameBuffer *, const CombatGroup *) const;
    void LoadGame(BGSLoadGameBuffer *, CombatGroup *);
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
    float fWeightedDPS;  // 0x4
    float fCombatStrength;  // 0x8
    CombatFlagsT<int> Flags;  // 0xc
};

class CombatTarget : public CombatActor {
public:
    enum FLAGS {
        KNOWN = 0x10000,
        LOST = 0x20000,
        LOS = 0x40000,
        LOS_360 = 0x80000,
        SUSPECTED = 0x100000,
        CONFIRMED = 0x200000,
        INVESTIGATED = 0x400000,
    };
    CombatTarget(Actor * apActor);
    CombatTarget();
    const BGSWorldLocation & QLastKnownLocation() const { return LastKnownLocation; }
    const BGSWorldLocation & QLastDetectedLocation() const;
    const BGSWorldLocation & QLastSeenLocation() const;
    const BGSWorldLocation & QLastAttackLocation() const { return LastAttackLocation; }
    const BGSWorldLocation & QLastDetectedEventLocation() const { return LastDetectedEventLocation; }
    AITimeStamp QLastKnownTimeStamp() const;
    AITimeStamp QLastDetectedTimeStamp() const;
    AITimeStamp QLastSeenTimeStamp() const;
    AITimeStamp QLastAttackTimeStamp() const;
    AITimeStamp QLastDetectedEventTimeStamp() const;
    AITimeStamp QLastSuspectedTimeStamp() const;
    AITimeStamp QLostTimeStamp() const;
    unsigned short QAttackerCount() const { return usAttackerCount; }
    void SetLastKnownLocation(const BGSWorldLocation & arKnownLocation);
    void SetLastDetectedLocation(const BGSWorldLocation & arDetectedLocation);
    void SetLastSeenLocation(const BGSWorldLocation & arSeenLocation, const BGSWorldLocation & arVisibleLocation);
    void SetLastAttackLocation(const BGSWorldLocation & arAttackLocation);
    void SetLastDetectedEventLocation(const BGSWorldLocation & arDetectedEventLocation);
    void MergeData(const CombatTarget & arCombatTarget);
    void SetSuspected(bool abValue);
    void SetLost(bool abValue);
    int GetDetectionLevel() const;
    bool QIdentified() const;
    bool QHostile() const;
    bool QObserved() const;
    void SetDetectingMember(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahMember, bool abLOS, bool ab360LOS);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QDetectingMember() const;
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer, const CombatGroup * apGroup) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer, CombatGroup * apGroup);
protected:
    DetectionLevels DetectionLevel;  // 0x10
    float fStealthPoints;  // 0x14
    BGSWorldLocation LastKnownLocation;  // 0x18
    BGSWorldLocation LastDetectedLocation;  // 0x30
    BGSWorldLocation LastSeenLocation;  // 0x48
    BGSWorldLocation LastVisibleLocation;  // 0x60
    BGSWorldLocation LastAttackLocation;  // 0x78
    BGSWorldLocation LastDetectedEventLocation;  // 0x90
    AITimeStamp fLastSeenTimeStamp;  // 0xa8
    AITimeStamp fLastDetectedTimeStamp;  // 0xac
    AITimeStamp fLastKnownTimeStamp;  // 0xb0
    AITimeStamp fLastAttackTimeStamp;  // 0xb4
    AITimeStamp fLastDetectedEventTimeStamp;  // 0xb8
    AITimeStamp fSuspectedTimeStamp;  // 0xbc
    AITimeStamp fLostTimeStamp;  // 0xc0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hDetectingMember;  // 0xc4
    unsigned short usAttackerCount;  // 0xc8
};

class CombatMember : public CombatActor {
public:
    enum FLAGS {
        ACTIVE_CLUSTER = 0x10000,
    };
    CombatMember(Actor * apActor);
    CombatMember();
    void MergeData(const CombatMember & arCombatMember);
    const CombatCluster * QCluster() const;
    const CombatCluster * QActiveCluster() const;
    void SetCluster(CombatCluster * apCluster, bool abActiveCluster);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer, const CombatGroup * apGroup) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer, CombatGroup * apGroup);
protected:
    NiPointer<CombatCluster> spCluster;  // 0x10
};

class CombatSearchLocation {
public:
    enum TYPE {
        ALERT_TARGET,
        LOST_TARGET,
        DETECTION_EVENT,
        ATTACK_LOCATION,
        TYPE_COUNT,
    };
    enum PRIORITY {
        NONE,
        STANDARD,
        IMPORTANT,
        CRITICAL,
        PRIORITY_COUNT,
    };
    enum FLAGS {
        UNREACHABLE = 1,
    };
    bool QFlag(int aFlags) const;
    bool QFlags(int) const;
    void SetFlag(int aFlags, bool abValue);
    CombatSearchLocation(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, const BGSWorldLocation & arWorldLoc, CombatSearchLocation::TYPE aeType, float afRadius, AITimeStamp afTimeStamp);
    CombatSearchLocation();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActor() const;
    CombatSearchLocation::TYPE QType() const { return eType; }
    float QRadius() const { return fRadius; }
    const BGSWorldLocation & QLocation() const { return WorldLoc; }
    AITimeStamp QTimeStamp() const;
    float GetBaseScore() const;
    float GetScore() const;
    float GetModifiedScore(const BGSWorldLocation & arMemberWorldLoc) const;
    CombatSearchLocation::PRIORITY GetBasePriority() const;
    CombatSearchLocation::PRIORITY GetPriority() const;
    void SetInvestigated();
    bool QInvestigated() const;
    void SetInvalid();
    bool QValid() const;
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    CombatSearchLocation::PRIORITY CalculatePriority(float afScore) const;
    BGSWorldLocation WorldLoc;  // 0x0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x18
    CombatSearchLocation::TYPE eType;  // 0x1c
    AITimeStamp fTimeStamp;  // 0x20
    float fRadius;  // 0x24
    CombatFlagsT<int> Flags;  // 0x28
};

struct CombatSearchDoor {
    CombatSearchDoor(TESObjectREFR * apDoor, TESObjectREFR * apLinkedDoor);
    CombatSearchDoor();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDoor;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLinkedDoor;  // 0x4
    unsigned char ucFailedAttempts;  // 0x8
    bool bInvestigated;  // 0x9
    bool bReserved;  // 0xa
};

class CombatGroupDetectionListener : public DetectionListener {
public:
    virtual void ClearCombatGroup();
    CombatGroupDetectionListener(CombatGroup * apCombatGroup);
    virtual DETECTION_PRIORITY DetectionUpdated(ActorKnowledge * apKnowledge);
protected:
    CombatGroup * pCombatGroup;  // 0x10
};

class CombatCluster : public CombatObject {
public:
    CombatCluster();
    void Update();
    void Clear();
    CombatCluster * Clone() const;
    bool CheckStraightLine(const NiPoint3 & arStart, NiPoint3 & arEnd) const;
    NiPoint3 GetPosition(const NiPoint3 & arLocation) const;
    const CombatMathUtilities::Box & QBox() const { return Box; }
    const NiPoint3 & QCenter() const;
    float QHeading() const;
    unsigned int QMemberCount() const;
    void AddMember(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahMember);
    static unsigned short GetShapeID();
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatCluster");
        return uiclassType;
    }
protected:
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> MemberArray;  // 0x10
    CombatMathUtilities::Box Box;  // 0x30
    float fHeading;  // 0x90
};

class CombatGroup {
public:
    CombatGroup(unsigned int auiGroupID);
    ~CombatGroup();
    void Update();
    bool AddTarget(Actor * apActor);
    bool CopyTarget(const CombatTarget & arCombatTarget);
private:
    void RemoveTarget(unsigned int apActor);
public:
    void RemoveTarget(Actor * apActor);
    bool IsTarget(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > apActor) const;
    bool IsTarget(Actor * apActor) const;
    bool CanAddTarget(Actor * apActor) const;
    bool CheckSplitGroupForTarget(Actor & arTarget);
    void CopyTargets(CombatGroup * apGroup);
    void FillTargetArray(BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * apActorArray) const;
    bool AddMember(Actor * apActor);
    bool CopyMember(const CombatMember & arCombatMember);
private:
    void RemoveMember(unsigned int apActor);
public:
    void RemoveMember(Actor * apActor);
    bool IsMember(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > apActor) const;
    bool IsMember(Actor * apActor) const;
    bool CanAddMember(Actor * apActor) const;
    void FillMemberArray(BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> * apActorArray) const;
    void StopCombat();
    void RemoveAllMembers();
    bool IsEmpty() const;
    bool IsLoaded() const;
    bool QInitialized() const { return uiInitializedMemberCount > 0; }
    float QDuration() const;
    unsigned int GetMemberCount() const;
    unsigned int GetTargetCount() const;
    CombatBlackboard * QCombatBlackboard() const { return pCombatBlackboard; }
    void IncrementAttackerCount(Actor * apTarget);
    void DecrementAttackerCount(Actor * apTarget);
    static bool MergeGroups(CombatGroup * apCombatGroup1, CombatGroup * apCombatGroup2);
    static bool CanMergeGroups(CombatGroup * apCombatGroup1, CombatGroup * apCombatGroup2);
    CombatGroup * SplitGroup(const BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32> & arCombatMemberArena);
    void DisplaySimpleDebugText(CombatDebugText & arDebugText) const;
    void DisplayDetailedDebugText(CombatDebugText & arDebugText) const;
    void DisplayGroupDebugText(CombatDebugText & arDebugText) const;
    void DisplaySimpleSearchDebugText(const CombatDebugText & arDebugText) const;
    void CreateDebugGeometry(BSGeometryConstructor & arConstructor) const;
    unsigned int GetCombatGroupNum() const { return uiGroupNum; }
    void SetCombatGroupNum(unsigned int auiGroupNum) { uiGroupNum = auiGroupNum; }
    unsigned int GetCombatGroupID() const { return uiGroupID; }
    void SetCombatGroupID(unsigned int auiGroupID) { uiGroupID = auiGroupID; }
    void GetGroupName(char * apName, unsigned int auiSize) const;
    const NiColorA & GetGroupColor() const;
    DETECTION_PRIORITY UpdateDetection(Actor * apMember, Actor * apTarget, const DetectionState * apDetectionState);
    int GetTargetDetectionLevel(Actor * apTarget) const;
    bool GetTargetDetectionData(Actor * apTarget, int & ariDetectionLevel, AITimeStamp & arfLastDetectedTimeStamp, bool & arbKnown, bool & arbLost, bool & arbSuspected, bool & arbInvestigated, bool & arbConfirmed) const;
    bool GetTargetLost(Actor * apTarget) const;
    bool GetTargetKnown(Actor * apTarget) const;
    bool GetTargetSuspected(Actor * apTarget) const;
    bool GetTargetConfirmed(Actor & arTarget) const;
    float GetTargetLastKnownTime(Actor * apTarget) const;
    float GetTargetLastAttackTime(Actor * apTarget) const;
    float GetTargetLastSuspectedTime(Actor * apTarget) const;
    float GetTargetStealthPoints(Actor * apTarget) const;
    bool GetTargetIdentified(Actor * apTarget) const;
    bool GetTargetHostile(Actor * apTarget) const;
    bool GetTargetObserved(Actor * apTarget) const;
    AITimeStamp GetTargetLastDetectedTimeStamp(Actor * apTarget) const;
    bool GetTargetLastDetectedLocation(Actor * apTarget, BGSWorldLocation & arLastDetectedLocation, float afMaxTime) const;
    bool GetTargetLastKnownLocation(Actor * apTarget, BGSWorldLocation & arLastKnownLocation, float afMaxTime) const;
    bool GetTargetLastSeenLocation(unsigned int apTarget, BGSWorldLocation & arLastSeenLocation, float afMaxTime) const;
    bool GetTargetLastSeenLocation(Actor * apTarget, BGSWorldLocation & arLastSeenLocation, float afMaxTime) const;
    bool GetTargetLastVisibleLocation(Actor * apTarget, BGSWorldLocation & arLastVisibleLocation, float afMaxTime) const;
    bool GetTargetLastAttackLocation(Actor * apTarget, BGSWorldLocation & arLastAttackLocation, float afMaxTime) const;
    bool GetTargetLastSuspectedLocation(Actor * apTarget, BGSWorldLocation & arLastSuspectedLocation, float afMaxTime) const;
    bool GetTargetLastDetectedEventLocation(Actor & arTarget, BGSWorldLocation & arLastDetectedEventLocation, float afMaxTime) const;
    bool IsTargetLocationSuspected(Actor & arTarget) const;
    void BuildTargetLastSeenLocationArray(BSTArray<NiPoint3, BSTArrayHeapAllocator> & arLastSeenLocationArray, float afMaxTime, Actor * apIgnoreActor) const;
    int GetMaxTargetDetectionLevel() const;
    void NotifyMemberAttacked(Actor * apMember, Actor * apAttacker);
    void NotifyMemberKilled(Actor * apMember, Actor * apAttacker);
    BSPathingAvoidNodeArray * CreateMovementAvoidNodeArray(Actor * apActor, const NiPoint3 & arDestination, float afExtraRadius, BSPathingAvoidNodeArray * apExistingAvoidNodeArray, Actor * apIgnoreActor) const;
    BSPathingAvoidNodeArray * CreateFlankingAvoidNodeArray(Actor *, const NiPoint3 &, float, BSPathingAvoidNodeArray *) const;
    Actor * FindTargetNearLocation(const BGSWorldLocation & arWorldLoc, float afRadius, bool abDetectedOnly) const;
    Actor * FindMemberNearLocation(const BGSWorldLocation & arWorldLoc, float afRadius, Actor * apIgnoreMember) const;
    bool FindMembersNearLocation(const BGSWorldLocation & arWorldLoc, float afRadius, BSScrapArray<BSTTuple<Actor *, float> > & arMemberArray, Actor * apIgnoreMember) const;
    Actor * FindMemberNearActor(Actor * apActor, float afRadius) const;
    Actor * FindClosestTargetToLocation(const BGSWorldLocation & arWorldLoc, Actor * apIgnoreTarget, bool abOnlyTargeted) const;
    Actor * FindClosestMemberToLocation(const BGSWorldLocation & arWorldLoc, Actor * apIgnoreMember, float afMaxDistance) const;
    Actor * FindRandomMember(Actor * apIgnoreMember) const;
    Actor * FindMemberFightingActor(Actor * apTarget, Actor * apIgnoreMember) const;
    Actor * FindMemberEngagingActor(Actor * apTarget, Actor * apIgnoreMember) const;
    bool CheckMemberTargetIntersection() const;
    float ComputeMemberBoundingSphere(NiPoint3 & arCenter) const;
    float ComputeTargetBoundingSphere(NiPoint3 & arCenter) const;
    float ComputeTotalBoundingSphere(NiPoint3 & arCenter) const;
    void ComputeMemberBoundingBox(NiPoint3 * apCorners, bool abAlreadyInitialized) const;
    void ComputeTargetBoundingBox(NiPoint3 * apCorners, bool abAlreadyInitialized) const;
    float ComputeMemberHealthPercentage() const;
    bool IsPointInMemberAimCone(const NiPoint3 & arPoint, float afFOV) const;
    bool IsPointInMemberViewCone(const NiPoint3 & arPoint, float afFOV) const;
    bool IsPointInMemberHeadingCone(const NiPoint3 & arPoint, float afFOV) const;
    const CombatCluster * GetMemberCluster(Actor & arMember) const;
    bool CheckTargetValid(Actor * apTarget) const;
    bool IsActorInCombatWithGroup(Actor & arActor);
    Actor * IsInCombatWithGuard() const;
    void ChangeGuardCombatToAlarm() const;
    bool IsFleeing() const;
    bool CanPerformCoordinatedBehavior() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTarget(unsigned int auiIndex) const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMember(unsigned int auiIndex) const;
    const CombatTarget * QCombatTarget(unsigned int auiIndex) const;
    const CombatMember * QCombatMember(unsigned int) const;
    const CombatTarget * GetCombatTargetForActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > apActor) const;
    const CombatTarget * GetCombatTargetForActor(Actor * apActor) const;
    CombatTarget * GetCombatTargetForActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > apActor);
    CombatTarget * GetCombatTargetForActor(Actor * apActor);
    const CombatTarget * GetCombatTarget(unsigned int auiIndex) const;
    CombatTarget * GetCombatTarget(unsigned int auiIndex);
    const BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> & GetSearchLOSGridMap() const {
        return spPathingLOSGridMap;
    }
    void UpdateSearch();
    void UpdateSearchLocations();
    void StartSearch();
    void ComputeSearchArea();
    bool UpdateSearchArea();
    const BGSWorldLocation & GetSearchCenter() const { return SearchCenter; }
    void BuildSearchTeleportDoorArray();
    void ClearSearch();
    void SetSearchingMember(Actor * apMember);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetSearchingMember() const;
    bool IsMemberSearching() const;
    bool IsSearching() const { return uiSearchCount > 0; }
    bool FindSearchLocation(Actor * apMember, unsigned int auiMinPriority, CombatSearchLocation & arSearchLocation, float afMinTime, float afMaxTime) const;
    void InvestigatedSearchLocation(const BGSWorldLocation & arLocation);
    void AddSearchLocation(Actor * apActor, const BGSWorldLocation & arLocation, CombatSearchLocation::TYPE aeType, float afRadius, float afTime);
    TESObjectREFR * FindSearchDoor(Actor * apMember, float afMaxDistance) const;
    CombatSearchDoor * GetCombatSearchDoor(TESObjectREFR * apDoor);
    void AddSearchDoor(TESObjectREFR * apDoor);
    void InvestigatedSearchDoor(TESObjectREFR * apDoor);
    void FailedToInvestigateSearchDoor(TESObjectREFR * apDoor);
    void ReserveSearchDoor(TESObjectREFR * apDoor);
    void UnreserveSearchDoor(TESObjectREFR * apDoor);
    void UpdateClusters();
    bool GetCombatGroupIsAggressor() const;
    void UpdateCombatStrength();
    float GetMemberTotalHealth();
    float GetMemberWeightedDPS();
    float GetMemberCombatStrength();
    float GetTargetTotalHealth();
    float GetTargetWeightedDPS();
    float GetTargetCombatStrength();
    char GetCombatMusicState() const { return cCombatMusicState; }
    void SetCombatMusicState(char acCombatMusicState) { cCombatMusicState = acCombatMusicState; }
    bool ShouldPlayCombatMusic() const { return cCombatMusicState == 1; }
    const AITimer * GetCombatMusicUpdateTimer() const;
    void ChangeMemberProcessLevel(Actor * apMember, PROCESS_TYPE aeOldLevel, PROCESS_TYPE aeNewLevel) const;
    BSReadWriteLock & QLock() const { return Lock; }
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void FinishLoadGame(BGSLoadGameBuffer *);
private:
    void CalculateDetectionLevel(CombatTarget * apCombatTarget) const;
    void AddDetectionListenerForMember(Actor * apMember) const;
    void AddDetectionListenerForTarget(Actor * apTarget) const;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> * GetTargetArray();
    BSTArray<CombatMember, BSTArrayHeapAllocator> * GetMemberArray();
    const CombatMember * GetCombatMemberForActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > apActor) const;
    const CombatMember * GetCombatMemberForActor(Actor * apActor) const;
    CombatMember * GetCombatMemberForActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > apActor);
    CombatMember * GetCombatMemberForActor(Actor * apActor);
    const CombatMember * GetCombatMember(unsigned int auiIndex) const;
    CombatMember * GetCombatMember(unsigned int auiIndex);
    bool CheckRemoveCombatTarget(CombatTarget * apCombatTarget) const;
    bool IsTargetValid(Actor * apTarget) const;
    void UpdateCounts();
    void UpdateAttackerCounts();
    void UpdateTargets();
    void UpdateMembers();
    void UpdateStealthPoints();
    unsigned int uiGroupID;  // 0x0
    unsigned int uiGroupNum;  // 0x4
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;  // 0x8
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;  // 0x20
    NiPointer<CombatGroupDetectionListener> spDetectionListener;  // 0x38
    BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;  // 0x40
    AITimer CombatStrengthTimer;  // 0x58
    AITimer UpdateTimer;  // 0x60
    AITimer CombatMusicUpdateTimer;  // 0x68
    AITimer StealthPointUpdateTimer;  // 0x70
    CombatBlackboard * pCombatBlackboard;  // 0x78
    float fMemberTotalHealth;  // 0x80
    float fMemberWeightedDPS;  // 0x84
    float fMemberCombatStrength;  // 0x88
    float fTargetTotalHealth;  // 0x8c
    float fTargetWeightedDPS;  // 0x90
    float fTargetCombatStrength;  // 0x94
    unsigned int uiSearchCount;  // 0x98
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spPathingLOSGridMap;  // 0xa0
    AITimer SearchUpdateTimer;  // 0xa8
    AITimer SearchAreaUpdateTimer;  // 0xb0
    AITimeStamp fSearchStartedTimeStamp;  // 0xb8
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSearchingMember;  // 0xbc
    BGSWorldLocation SearchCenter;  // 0xc0
    float fSearchRadius;  // 0xd8
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;  // 0xe0
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;  // 0xf8
    unsigned int uiInitializedMemberCount;  // 0x110
    unsigned int uiFleeingMemberCount;  // 0x114
    unsigned int uiNonFleeingMemberCount;  // 0x118
    char cCombatMusicState;  // 0x11c
    mutable BSReadWriteLock Lock;  // 0x120
};
