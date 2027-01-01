#pragma once
#include <float.h>
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatcontroller.h"
#include "bspathfinding/bspathinglosgridmap.h"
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
    CombatActor() : Flags(0) {}
    CombatActor(Actor *apActor) : fWeightedDPS(-1.0f), fCombatStrength(-1.0f), Flags(0) {
        hActor = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(apActor);
    }
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
    BSPointerHandle<Actor> QActor() const { return hActor; }
    float QWeightedDPS() const { return fWeightedDPS; }
    float QCombatStrength() const { return fCombatStrength; }
    void ClearCombatStrength();
    void MergeData(const CombatActor &arCombatActor);
    void SaveGame(BGSSaveGameBuffer *, const CombatGroup *) const;
    void LoadGame(BGSLoadGameBuffer *, CombatGroup *);
protected:
    BSPointerHandle<Actor> hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlagsT<int> Flags;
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
    CombatTarget(Actor *apActor);
    CombatTarget() {}
    const BGSWorldLocation &QLastKnownLocation() const { return LastKnownLocation; }
    const BGSWorldLocation &QLastDetectedLocation() const { return LastDetectedLocation; }
    const BGSWorldLocation &QLastSeenLocation() const { return LastSeenLocation; }
    const BGSWorldLocation &QLastAttackLocation() const { return LastAttackLocation; }
    const BGSWorldLocation &QLastDetectedEventLocation() const { return LastDetectedEventLocation; }
    AITimeStamp QLastKnownTimeStamp() const { return fLastKnownTimeStamp; }
    AITimeStamp QLastDetectedTimeStamp() const { return fLastDetectedTimeStamp; }
    const AITimeStamp &QLastSeenTimeStamp() const { return fLastSeenTimeStamp; }
    AITimeStamp QLastAttackTimeStamp() const { return fLastAttackTimeStamp; }
    AITimeStamp QLastDetectedEventTimeStamp() const { return fLastDetectedEventTimeStamp; }
    AITimeStamp QLastSuspectedTimeStamp() const {
        return BSMAX(static_cast<float>(fLastKnownTimeStamp), static_cast<float>(fLastAttackTimeStamp));
    }
    AITimeStamp QLostTimeStamp() const { return fLostTimeStamp; }
    unsigned short QAttackerCount() const { return usAttackerCount; }
    void SetLastKnownLocation(const BGSWorldLocation &arKnownLocation) {
        fLastKnownTimeStamp.Reset();
        LastKnownLocation = arKnownLocation;
        SetFlag(INVESTIGATED, false);
    }
    void SetLastDetectedLocation(const BGSWorldLocation &arDetectedLocation) {
        fLastDetectedTimeStamp.Reset();
        LastDetectedLocation = arDetectedLocation;
    }
    void SetLastSeenLocation(const BGSWorldLocation &arSeenLocation, const BGSWorldLocation &arVisibleLocation) {
        fLastSeenTimeStamp.Reset();
        LastSeenLocation = arSeenLocation;
        LastVisibleLocation = arVisibleLocation;
    }
    void SetLastAttackLocation(const BGSWorldLocation &arAttackLocation) {
        fLastAttackTimeStamp.Reset();
        LastAttackLocation = arAttackLocation;
        SetFlag(INVESTIGATED, false);
    }
    void SetLastDetectedEventLocation(const BGSWorldLocation &arDetectedEventLocation) {
        fLastDetectedEventTimeStamp.Reset();
        LastDetectedEventLocation = arDetectedEventLocation;
    }
    void MergeData(const CombatTarget &arCombatTarget);
    void SetSuspected(bool abValue);
    void SetLost(bool abValue);
    // A target that is lost or hides well is not detected, whatever its level.
    int GetDetectionLevel() const {
        short slevel = DetectionLevel.QVisualDetectionLevel();
        return slevel > 0 && (fStealthPoints > 0.0f || QFlag(LOST)) ? 0 : slevel;
    }
    bool QIdentified() const { return fLastDetectedTimeStamp != -FLT_MAX; }
    bool QHostile() const { return fLastAttackTimeStamp != -FLT_MAX; }
    bool QObserved() const { return QIdentified() || QHostile(); }
    void SetDetectingMember(BSPointerHandle<Actor> ahMember, bool abLOS, bool ab360LOS) {
        hDetectingMember = ahMember;
        SetFlag(LOS, abLOS);
        SetFlag(LOS_360, ab360LOS);
    }
    BSPointerHandle<Actor> QDetectingMember() const { return hDetectingMember; }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer, const CombatGroup *apGroup) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer, CombatGroup *apGroup);
protected:
    DetectionLevels DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    BSPointerHandle<Actor> hDetectingMember;
    unsigned short usAttackerCount;
};

class CombatMember : public CombatActor {
public:
    enum FLAGS {
        ACTIVE_CLUSTER = 0x10000,
    };
    CombatMember() {}
    CombatMember(Actor *apActor) : CombatActor(apActor) {}
    void MergeData(const CombatMember &arCombatMember);
    const CombatCluster *QCluster() const { return spCluster; }
    const CombatCluster *QActiveCluster() const { return QFlag(ACTIVE_CLUSTER) ? spCluster : 0; }
    void SetCluster(CombatCluster *apCluster, bool abActiveCluster) {
        spCluster = apCluster;
        SetFlag(ACTIVE_CLUSTER, spCluster && abActiveCluster);
    }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer, const CombatGroup *apGroup) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer, CombatGroup *apGroup);
protected:
    NiPointer<CombatCluster> spCluster;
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
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
    CombatSearchLocation(BSPointerHandle<Actor> ahActor, const BGSWorldLocation &arWorldLoc, TYPE aeType, float afRadius,
                         AITimeStamp afTimeStamp)
        : WorldLoc(arWorldLoc), hActor(ahActor), eType(aeType), fTimeStamp(afTimeStamp), fRadius(afRadius), Flags(0) {}
    CombatSearchLocation() : Flags(0) {}
    BSPointerHandle<Actor> QActor() const { return hActor; }
    CombatSearchLocation::TYPE QType() const { return eType; }
    float QRadius() const { return fRadius; }
    const BGSWorldLocation &QLocation() const { return WorldLoc; }
    AITimeStamp QTimeStamp() const { return fTimeStamp; }
    float GetBaseScore() const;
    float GetScore() const;
    float GetModifiedScore(const BGSWorldLocation &arMemberWorldLoc) const;
    CombatSearchLocation::PRIORITY GetBasePriority() const { return CalculatePriority(GetBaseScore()); }
    CombatSearchLocation::PRIORITY GetPriority() const { return CalculatePriority(GetScore()); }
    // The time of an investigated location is the end of time, and that of an invalid one its beginning.
    void SetInvestigated() { fTimeStamp = FLT_MAX; }
    bool QInvestigated() const { return fTimeStamp == FLT_MAX; }
    void SetInvalid() { fTimeStamp = -FLT_MAX; }
    bool QValid() const { return fTimeStamp > -FLT_MAX && fTimeStamp < FLT_MAX; }
    void DisplayDebugText(const CombatDebugText &arDebugText) const;
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    CombatSearchLocation::PRIORITY CalculatePriority(float afScore) const;
    BGSWorldLocation WorldLoc;
    BSPointerHandle<Actor> hActor;
    CombatSearchLocation::TYPE eType;
    AITimeStamp fTimeStamp;
    float fRadius;
    CombatFlagsT<int> Flags;
};

struct CombatSearchDoor {
    CombatSearchDoor(TESObjectREFR *apDoor, TESObjectREFR *apLinkedDoor);
    CombatSearchDoor();
    BSPointerHandle<TESObjectREFR> hDoor;
    BSPointerHandle<TESObjectREFR> hLinkedDoor;
    unsigned char ucFailedAttempts;
    bool bInvestigated;
    bool bReserved;
};

class CombatGroupDetectionListener : public DetectionListener {
public:
    virtual void ClearCombatGroup();
    CombatGroupDetectionListener(CombatGroup *apCombatGroup) : pCombatGroup(apCombatGroup) {}
    virtual DETECTION_PRIORITY DetectionUpdated(ActorKnowledge *apKnowledge);
protected:
    CombatGroup *pCombatGroup;
};

class CombatCluster : public CombatObject {
public:
    CombatCluster() : fHeading(FLT_MAX) {}
    void Update();
    void Clear();
    CombatCluster *Clone() const;
    bool CheckStraightLine(const NiPoint3 &arStart, NiPoint3 &arEnd) const;
    NiPoint3 GetPosition(const NiPoint3 &arLocation) const;
    const CombatMathUtilities::Box &QBox() const { return Box; }
    const NiPoint3 &QCenter() const { return Box.QCenter(); }
    float QHeading() const { return fHeading; }
    unsigned int QMemberCount() const { return MemberArray.QSize(); }
    void AddMember(BSPointerHandle<Actor> ahMember) { MemberArray.Add(ahMember); }

    template <class Functor>
    BSContainer::ForEachResult ForEachMember(const Functor &arFunctor) {
        return MemberArray.ForEach([&](BSPointerHandle<Actor> &arhMember) -> BSContainer::ForEachResult {
            CombatHandlePtr<Actor> spmember(arhMember);
            return spmember ? arFunctor(spmember) : BSContainer::Continue;
        });
    }

    static unsigned short GetShapeID();
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatCluster");
        return uiclassType;
    }
protected:
    BSTArray<BSPointerHandle<Actor>> MemberArray;
    CombatMathUtilities::Box Box;
    float fHeading;
};

class CombatGroup {
public:
    CombatGroup(unsigned int auiGroupID);
    ~CombatGroup();
    void Update();
    bool AddTarget(Actor *apActor);
    bool CopyTarget(const CombatTarget &arCombatTarget);
private:
    void RemoveTarget(unsigned int apActor);
public:
    void RemoveTarget(Actor *apActor);
    bool IsTarget(BSPointerHandle<Actor> apActor) const;
    bool IsTarget(Actor *apActor) const;
    bool CanAddTarget(Actor *apActor) const;
    bool CheckSplitGroupForTarget(Actor &arTarget);
    void CopyTargets(CombatGroup *apGroup);
    void FillTargetArray(BSTArray<BSPointerHandle<Actor>> *apActorArray) const;
    bool AddMember(Actor *apActor);
    bool CopyMember(const CombatMember &arCombatMember);
private:
    void RemoveMember(unsigned int apActor);
public:
    void RemoveMember(Actor *apActor);
    bool IsMember(BSPointerHandle<Actor> apActor) const;
    bool IsMember(Actor *apActor) const;
    bool CanAddMember(Actor *apActor) const;
    void FillMemberArray(BSTArray<BSPointerHandle<Actor>> *apActorArray) const;
    void StopCombat();
    void RemoveAllMembers();
    bool IsEmpty() const;
    bool IsLoaded() const;
    bool QInitialized() const { return uiInitializedMemberCount > 0; }
    float QDuration() const { return UpdateTimer.ElapsedTime(); }
    unsigned int GetMemberCount() const { return MemberArray.QSize(); }
    unsigned int GetTargetCount() const { return TargetArray.QSize(); }
    CombatBlackboard *QCombatBlackboard() const { return pCombatBlackboard; }
    void IncrementAttackerCount(Actor *apTarget);
    void DecrementAttackerCount(Actor *apTarget);
    static bool MergeGroups(CombatGroup *apCombatGroup1, CombatGroup *apCombatGroup2);
    static bool CanMergeGroups(CombatGroup *apCombatGroup1, CombatGroup *apCombatGroup2);
    CombatGroup *SplitGroup(const BSTObjectArena<BSTTuple<Actor *, CombatMember *>, BSTObjectArenaScrapAlloc, 32> &arCombatMemberArena);
    void DisplaySimpleDebugText(CombatDebugText &arDebugText) const;
    void DisplayDetailedDebugText(CombatDebugText &arDebugText) const;
    void DisplayGroupDebugText(CombatDebugText &arDebugText) const;
    void DisplaySimpleSearchDebugText(const CombatDebugText &arDebugText) const;
    void CreateDebugGeometry(BSGeometryConstructor &arConstructor) const;
    unsigned int GetCombatGroupNum() const { return uiGroupNum; }
    void SetCombatGroupNum(unsigned int auiGroupNum) { uiGroupNum = auiGroupNum; }
    unsigned int GetCombatGroupID() const { return uiGroupID; }
    void SetCombatGroupID(unsigned int auiGroupID) { uiGroupID = auiGroupID; }
    void GetGroupName(char *apName, unsigned int auiSize) const;
    const NiColorA &GetGroupColor() const;
    DETECTION_PRIORITY UpdateDetection(Actor *apMember, Actor *apTarget, const DetectionState *apDetectionState);
    int GetTargetDetectionLevel(Actor *apTarget) const;
    bool GetTargetDetectionData(Actor *apTarget, int &ariDetectionLevel, AITimeStamp &arfLastDetectedTimeStamp, bool &arbKnown,
                                bool &arbLost, bool &arbSuspected, bool &arbInvestigated, bool &arbConfirmed) const;
    bool GetTargetLost(Actor *apTarget) const;
    bool GetTargetKnown(Actor *apTarget) const;
    bool GetTargetSuspected(Actor *apTarget) const;
    bool GetTargetConfirmed(Actor &arTarget) const;
    float GetTargetLastKnownTime(Actor *apTarget) const;
    float GetTargetLastAttackTime(Actor *apTarget) const;
    float GetTargetLastSuspectedTime(Actor *apTarget) const;
    float GetTargetStealthPoints(Actor *apTarget) const;
    bool GetTargetIdentified(Actor *apTarget) const;
    bool GetTargetHostile(Actor *apTarget) const;
    bool GetTargetObserved(Actor *apTarget) const;
    AITimeStamp GetTargetLastDetectedTimeStamp(Actor *apTarget) const;
    bool GetTargetLastDetectedLocation(Actor *apTarget, BGSWorldLocation &arLastDetectedLocation, float afMaxTime) const;
    bool GetTargetLastKnownLocation(Actor *apTarget, BGSWorldLocation &arLastKnownLocation, float afMaxTime) const;
    bool GetTargetLastSeenLocation(unsigned int apTarget, BGSWorldLocation &arLastSeenLocation, float afMaxTime) const;
    bool GetTargetLastSeenLocation(Actor *apTarget, BGSWorldLocation &arLastSeenLocation, float afMaxTime) const;
    bool GetTargetLastVisibleLocation(Actor *apTarget, BGSWorldLocation &arLastVisibleLocation, float afMaxTime) const;
    bool GetTargetLastAttackLocation(Actor *apTarget, BGSWorldLocation &arLastAttackLocation, float afMaxTime) const;
    bool GetTargetLastSuspectedLocation(Actor *apTarget, BGSWorldLocation &arLastSuspectedLocation, float afMaxTime) const;
    bool GetTargetLastDetectedEventLocation(Actor &arTarget, BGSWorldLocation &arLastDetectedEventLocation, float afMaxTime) const;
    bool IsTargetLocationSuspected(Actor &arTarget) const;
    void BuildTargetLastSeenLocationArray(BSTArray<NiPoint3> &arLastSeenLocationArray, float afMaxTime, Actor *apIgnoreActor) const;
    int GetMaxTargetDetectionLevel() const;
    void NotifyMemberAttacked(Actor *apMember, Actor *apAttacker);
    void NotifyMemberKilled(Actor *apMember, Actor *apAttacker);
    BSPathingAvoidNodeArray *CreateMovementAvoidNodeArray(Actor *apActor, const NiPoint3 &arDestination, float afExtraRadius,
                                                          BSPathingAvoidNodeArray *apExistingAvoidNodeArray, Actor *apIgnoreActor) const;
    BSPathingAvoidNodeArray *CreateFlankingAvoidNodeArray(Actor *, const NiPoint3 &, float, BSPathingAvoidNodeArray *) const;
    Actor *FindTargetNearLocation(const BGSWorldLocation &arWorldLoc, float afRadius, bool abDetectedOnly) const;
    Actor *FindMemberNearLocation(const BGSWorldLocation &arWorldLoc, float afRadius, Actor *apIgnoreMember) const;
    bool FindMembersNearLocation(const BGSWorldLocation &arWorldLoc, float afRadius, BSScrapArray<BSTTuple<Actor *,
                                 float> > &arMemberArray, Actor *apIgnoreMember) const;
    Actor *FindMemberNearActor(Actor *apActor, float afRadius) const;
    Actor *FindClosestTargetToLocation(const BGSWorldLocation &arWorldLoc, Actor *apIgnoreTarget, bool abOnlyTargeted) const;
    Actor *FindClosestMemberToLocation(const BGSWorldLocation &arWorldLoc, Actor *apIgnoreMember, float afMaxDistance) const;
    Actor *FindRandomMember(Actor *apIgnoreMember) const;
    Actor *FindMemberFightingActor(Actor *apTarget, Actor *apIgnoreMember) const;
    Actor *FindMemberEngagingActor(Actor *apTarget, Actor *apIgnoreMember) const;
    bool CheckMemberTargetIntersection() const;
    float ComputeMemberBoundingSphere(NiPoint3 &arCenter) const;
    float ComputeTargetBoundingSphere(NiPoint3 &arCenter) const;
    float ComputeTotalBoundingSphere(NiPoint3 &arCenter) const;
    void ComputeMemberBoundingBox(NiPoint3 *apCorners, bool abAlreadyInitialized) const;
    void ComputeTargetBoundingBox(NiPoint3 *apCorners, bool abAlreadyInitialized) const;
    float ComputeMemberHealthPercentage() const;
    bool IsPointInMemberAimCone(const NiPoint3 &arPoint, float afFOV) const;
    bool IsPointInMemberViewCone(const NiPoint3 &arPoint, float afFOV) const;
    bool IsPointInMemberHeadingCone(const NiPoint3 &arPoint, float afFOV) const;
    const CombatCluster *GetMemberCluster(Actor &arMember) const;
    bool CheckTargetValid(Actor *apTarget) const;
    bool IsActorInCombatWithGroup(Actor &arActor);
    Actor *IsInCombatWithGuard() const;
    void ChangeGuardCombatToAlarm() const;
    bool IsFleeing() const;
    bool CanPerformCoordinatedBehavior() const { return GetMemberCount() > 1; }
    BSPointerHandle<Actor> GetTarget(unsigned int auiIndex) const { return TargetArray.GetAt(auiIndex).QActor(); }
    BSPointerHandle<Actor> GetMember(unsigned int auiIndex) const { return MemberArray.GetAt(auiIndex).QActor(); }
    const CombatTarget *QCombatTarget(unsigned int auiIndex) const { return &TargetArray.GetAt(auiIndex); }
    const CombatMember *QCombatMember(unsigned int auiIndex) const { return &MemberArray.GetAt(auiIndex); }
    const CombatTarget *GetCombatTargetForActor(BSPointerHandle<Actor> apActor) const;
    const CombatTarget *GetCombatTargetForActor(Actor *apActor) const;
    CombatTarget *GetCombatTargetForActor(BSPointerHandle<Actor> apActor);
    CombatTarget *GetCombatTargetForActor(Actor *apActor);
    const CombatTarget *GetCombatTarget(unsigned int auiIndex) const { return &TargetArray[auiIndex]; }
    CombatTarget *GetCombatTarget(unsigned int auiIndex) { return &TargetArray[auiIndex]; }
    const BSTSmartPointer<BSPathingLOSGridMap> &GetSearchLOSGridMap() const {
        return spPathingLOSGridMap;
    }
    void UpdateSearch();
    void UpdateSearchLocations();
    void StartSearch();
    void ComputeSearchArea();
    bool UpdateSearchArea();
    const BGSWorldLocation &GetSearchCenter() const { return SearchCenter; }
    void BuildSearchTeleportDoorArray();
    void ClearSearch();
    void SetSearchingMember(Actor *apMember);
    BSPointerHandle<Actor> GetSearchingMember() const;
    bool IsMemberSearching() const { return hSearchingMember != 0; }
    bool IsSearching() const { return uiSearchCount > 0; }
    bool FindSearchLocation(Actor *apMember, unsigned int auiMinPriority, CombatSearchLocation &arSearchLocation, float afMinTime,
                            float afMaxTime) const;
    void InvestigatedSearchLocation(const BGSWorldLocation &arLocation);
    void AddSearchLocation(Actor *apActor, const BGSWorldLocation &arLocation, CombatSearchLocation::TYPE aeType, float afRadius,
                           float afTime);
    TESObjectREFR *FindSearchDoor(Actor *apMember, float afMaxDistance) const;
    CombatSearchDoor *GetCombatSearchDoor(TESObjectREFR *apDoor);
    void AddSearchDoor(TESObjectREFR *apDoor);
    void InvestigatedSearchDoor(TESObjectREFR *apDoor);
    void FailedToInvestigateSearchDoor(TESObjectREFR *apDoor);
    void ReserveSearchDoor(TESObjectREFR *apDoor);
    void UnreserveSearchDoor(TESObjectREFR *apDoor);
    void UpdateClusters();
    bool GetCombatGroupIsAggressor() const;
    void UpdateCombatStrength();
    float GetMemberTotalHealth() {
        UpdateCombatStrength();
        return fMemberTotalHealth;
    }
    float GetMemberWeightedDPS() {
        UpdateCombatStrength();
        return fMemberWeightedDPS;
    }
    float GetMemberCombatStrength() {
        UpdateCombatStrength();
        return fMemberCombatStrength;
    }
    float GetTargetTotalHealth() {
        UpdateCombatStrength();
        return fTargetTotalHealth;
    }
    float GetTargetWeightedDPS() {
        UpdateCombatStrength();
        return fTargetWeightedDPS;
    }
    float GetTargetCombatStrength() {
        UpdateCombatStrength();
        return fTargetCombatStrength;
    }
    char GetCombatMusicState() const { return cCombatMusicState; }
    void SetCombatMusicState(char acCombatMusicState) { cCombatMusicState = acCombatMusicState; }
    bool ShouldPlayCombatMusic() const { return cCombatMusicState == 1; }
    const AITimer *GetCombatMusicUpdateTimer() const { return &CombatMusicUpdateTimer; }
    void ChangeMemberProcessLevel(Actor *apMember, PROCESS_TYPE aeOldLevel, PROCESS_TYPE aeNewLevel) const;
    template <class Event> void NotifyMembers(const Event &arEvent, Actor *apIgnoreMember) const;

    template <class Functor>
    BSContainer::ForEachResult ForEachCombatMember(const Functor &arFunctor) {
        return MemberArray.ForEach(arFunctor);
    }
    template <class Functor>
    BSContainer::ForEachResult ForEachCombatTarget(const Functor &arFunctor) {
        return TargetArray.ForEach(arFunctor);
    }
    template <class Functor>
    BSContainer::ForEachResult ForEachMember(const Functor &arFunctor, Actor *apIgnoreMember) const {
        return ForEachMemberT<const Functor>(arFunctor, apIgnoreMember);
    }
    template <class Functor>
    BSContainer::ForEachResult ForEachMember(Functor &arFunctor, Actor *apIgnoreMember) const {
        return ForEachMemberT<Functor>(arFunctor, apIgnoreMember);
    }
    template <class Functor>
    BSContainer::ForEachResult ForEachActiveMember(const Functor &arFunctor, Actor *apIgnoreMember) const {
        return ForEachActiveMemberT<const Functor>(arFunctor, apIgnoreMember);
    }
    template <class Functor>
    BSContainer::ForEachResult ForEachActiveMember(Functor &arFunctor, Actor *apIgnoreMember) const {
        return ForEachActiveMemberT<Functor>(arFunctor, apIgnoreMember);
    }
    template <class Functor>
    BSContainer::ForEachResult ForEachTarget(const Functor &arFunctor, Actor *apIgnoreTarget) const {
        return ForEachTargetT<const Functor>(arFunctor, apIgnoreTarget);
    }
    template <class Functor>
    BSContainer::ForEachResult ForEachTarget(Functor &arFunctor, Actor *apIgnoreTarget) const {
        return ForEachTargetT<Functor>(arFunctor, apIgnoreTarget);
    }
    template <class Functor>
    BSContainer::ForEachResult ForEachCluster(const Functor &arFunctor) const {
        return ClusterArray.ForEach(
            [&](const NiPointer<CombatCluster> &arspCluster) -> BSContainer::ForEachResult { return arFunctor(*arspCluster); });
    }
    template <class Functor>
    BSContainer::ForEachResult ForEachCombatMemberInCluster(const CombatCluster &arCluster, const Functor &arFunctor) {
        return ForEachCombatMember([&](CombatMember &arMember) -> BSContainer::ForEachResult {
            return arMember.QCluster() == &arCluster ? arFunctor(arMember) : BSContainer::Continue;
        });
    }
    template <class Functor> BSContainer::ForEachResult ForEachMemberT(Functor &arFunctor, Actor *apIgnoreMember) const;
    template <class Functor> BSContainer::ForEachResult ForEachActiveMemberT(Functor &arFunctor, Actor *apIgnoreMember) const;
    template <class Functor> BSContainer::ForEachResult ForEachTargetT(Functor &arFunctor, Actor *apIgnoreTarget) const;

    BSReadWriteLock &QLock() const { return Lock; }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    void FinishLoadGame(BGSLoadGameBuffer *);
private:
    void CalculateDetectionLevel(CombatTarget *apCombatTarget) const;
    void AddDetectionListenerForMember(Actor *apMember) const;
    void AddDetectionListenerForTarget(Actor *apTarget) const;
    BSTArray<CombatTarget> *GetTargetArray();
    BSTArray<CombatMember> *GetMemberArray();
    const CombatMember *GetCombatMemberForActor(BSPointerHandle<Actor> apActor) const;
    const CombatMember *GetCombatMemberForActor(Actor *apActor) const;
    CombatMember *GetCombatMemberForActor(BSPointerHandle<Actor> apActor);
    CombatMember *GetCombatMemberForActor(Actor *apActor);
    const CombatMember *GetCombatMember(unsigned int auiIndex) const { return &MemberArray[auiIndex]; }
    CombatMember *GetCombatMember(unsigned int auiIndex) { return &MemberArray[auiIndex]; }
    bool CheckRemoveCombatTarget(CombatTarget *apCombatTarget) const;
    bool IsTargetValid(Actor *apTarget) const;
    void UpdateCounts();
    void UpdateAttackerCounts();
    void UpdateTargets();
    void UpdateMembers();
    void UpdateStealthPoints();
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget> TargetArray;
    BSTArray<CombatMember> MemberArray;
    NiPointer<CombatGroupDetectionListener> spDetectionListener;
    BSTArray<NiPointer<CombatCluster>> ClusterArray;
    AITimer CombatStrengthTimer;
    AITimer UpdateTimer;
    AITimer CombatMusicUpdateTimer;
    AITimer StealthPointUpdateTimer;
    CombatBlackboard *pCombatBlackboard;
    float fMemberTotalHealth;
    float fMemberWeightedDPS;
    float fMemberCombatStrength;
    float fTargetTotalHealth;
    float fTargetWeightedDPS;
    float fTargetCombatStrength;
    unsigned int uiSearchCount;
    BSTSmartPointer<BSPathingLOSGridMap> spPathingLOSGridMap;
    AITimer SearchUpdateTimer;
    AITimer SearchAreaUpdateTimer;
    AITimeStamp fSearchStartedTimeStamp;
    BSPointerHandle<Actor> hSearchingMember;
    BGSWorldLocation SearchCenter;
    float fSearchRadius;
    BSTArray<CombatSearchLocation> SearchLocations;
    BSTArray<CombatSearchDoor> SearchTeleportDoors;
    unsigned int uiInitializedMemberCount;
    unsigned int uiFleeingMemberCount;
    unsigned int uiNonFleeingMemberCount;
    char cCombatMusicState;
    mutable BSReadWriteLock Lock;
};

template <class Event>
void CombatGroup::NotifyMembers(const Event &arEvent, Actor *apIgnoreMember) const {
    for (unsigned int i = 0; i < GetMemberCount(); ++i) {
        CombatHandlePtr<Actor> spmember(GetMember(i));
        if (spmember && spmember->QCombatController() && spmember != apIgnoreMember)
            spmember->QCombatController()->Notify(arEvent);
    }
}

template <class Functor>
BSContainer::ForEachResult CombatGroup::ForEachMemberT(Functor &arFunctor, Actor *apIgnoreMember) const {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    for (unsigned int i = 0; i < GetMemberCount() && eresult == BSContainer::Continue; ++i) {
        CombatHandlePtr<Actor> spmember(GetMember(i));
        if (spmember && spmember != apIgnoreMember)
            eresult = arFunctor(spmember);
    }
    return eresult;
}

template <class Functor>
BSContainer::ForEachResult CombatGroup::ForEachActiveMemberT(Functor &arFunctor, Actor *apIgnoreMember) const {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    for (unsigned int i = 0; i < GetMemberCount() && eresult == BSContainer::Continue; ++i) {
        CombatHandlePtr<Actor> spmember(GetMember(i));
        if (spmember && spmember->IsInActiveCombat() && !spmember->IsDead(false) && spmember != apIgnoreMember)
            eresult = arFunctor(spmember);
    }
    return eresult;
}

template <class Functor>
BSContainer::ForEachResult CombatGroup::ForEachTargetT(Functor &arFunctor, Actor *apIgnoreTarget) const {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    for (unsigned int i = 0; i < GetTargetCount() && eresult == BSContainer::Continue; ++i) {
        CombatHandlePtr<Actor> sptarget(GetTarget(i));
        if (sptarget && sptarget != apIgnoreTarget)
            eresult = arFunctor(sptarget);
    }
    return eresult;
}
