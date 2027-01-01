#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/movementmessage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/sharedenums.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSWorldLocation;
class BSPathingAvoidNode;
class BSPathingGoal;
class BSPathingLocation;
class BSPathingSolution;
class BSPathingStart;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class CombatAimController;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPath;
class CombatPathingGoalPolicyFollow;
class CombatPathingRequest;
class CombatPathingSolution;
class NiPoint3;
class NiPoint3A;
class TESObjectREFR;
template <class T, class U, class V> struct BSTTuple3;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
template <class T> class CombatFlagsT;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class CombatPathUtilities {
public:
    static CombatPath * CreatePath(Actor * apActor, const BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float> > & arDestination, BSScrapArray<float> & afRadius, CombatFlagsT<__int64> aParameters);
    static CombatPath * CreatePath(Actor * apActor, const BSScrapArray<BSTTuple<BGSWorldLocation, float> > & arDestination, BSScrapArray<float> & afRadius, CombatFlagsT<__int64> aParameters);
    static CombatPath * CreatePath(Actor * apActor, const BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float> > & arLocationArray, CombatFlagsT<__int64> aParameters);
    static CombatPath * CreatePath(Actor * apActor, const BSScrapArray<BSTTuple<BGSWorldLocation, float> > & arLocationArray, CombatFlagsT<__int64> aParameters);
    static CombatPath * CreatePath(Actor * apActor, Actor * arDestination, float afRadius, CombatFlagsT<__int64> aParameters);
    static CombatPath * CreatePath(Actor * apActor, TESObjectREFR * arDestination, float afRadius, CombatFlagsT<__int64> aParameters);
    static CombatPath * CreatePath(Actor * apActor, const BSPathingLocation & arDestination, float afRadius, CombatFlagsT<__int64> aParameters);
    static CombatPath * CreatePath(Actor * apActor, const BGSWorldLocation & arDestination, float afRadius, CombatFlagsT<__int64> aParameters);
    static CombatPath * CreatePath(Actor * apActor, const NiPoint3 & arDestination, float afRadius, CombatFlagsT<__int64> aParameters);
    static CombatPath * CreateFollowPath(Actor * apActor, Actor * apTarget, float afDistance, CombatFlagsT<__int64> aParameters);
    static CombatPath * CreateStraightPath(Actor * apActor, const NiPoint3 & arDestination, float afRadius, CombatFlagsT<__int64> aParameters);
    static CombatPath * CreateRotatePath(Actor * apActor, const NiPoint3 & arRotatePoint, CombatFlagsT<__int64> aParameters);
    static CombatPath * CreateAnimatedPath(Actor * apActor, const NiPoint3 & arDestination, CombatFlagsT<__int64> aParameters);
    static CombatPath * CreateOrbitPath(Actor * apActor, const BGSWorldLocation & arDestinationWorldLoc, float afOrbitRadius, CombatFlagsT<__int64> aParameters);
    static CombatPath * CreateLandingPath(Actor * apActor, const BGSWorldLocation & arDestinationWorldLoc, float afHeading, float afSearchRadius, LANDING_TYPE aeLandingType, CombatFlagsT<__int64> aParameters);
    static CombatPath * CreateLandingPath(Actor * apActor, TESObjectREFR * apLandingRef, LANDING_TYPE aeLandingType, CombatFlagsT<__int64> aParameters);
    static CombatPath * CreateHoverPath(Actor * apActor, const BSScrapArray<BSPathingGoal> & arDestinationArray, CombatFlagsT<__int64> aParameters);
    static CombatPath * CreateFlyingAttackPath(Actor * apActor, TESObjectREFR * apTarget, CombatFlagsT<__int64> aParameters);
    static BSPathingSolution * BuildStraightPath(const BSPathingLocation & apActor, const BSPathingLocation & arDestination);
    static BSPathingSolution * BuildStraightPath(Actor * apActor, const NiPoint3 & arDestination);
    static bool CalculateAlternatePathStartLocations(Actor * apActor, BSScrapArray<BSPathingStart> & arPathStartArray);
    static void StartFollowingPath(Actor * apActor, CombatPath * apPath);
    static unsigned int GetStartIndex(const CombatPath * apPath);
    static unsigned int GetGoalIndex(const CombatPath * apPath);
    static CombatPath * GetChildPath(const CombatPath * apPath);
    static CombatPath::SPEED GetCurrentSpeed(Actor * apActor);
    static CombatPath::SPEED GetDesiredSpeed(Actor * apActor);
    static CombatPath::SPEED GetSpeed(float afNormalizedSpeed);
    static BSPathingAvoidNode CreateActorAvoidNode(const Actor & arActor, float afAvoidNodeCost);
    static float CalculateFollowDistance(const Actor & arActor, const Actor & arTarget, float afDistance);
    static bool GetCurrentPath(Actor & arActor, CombatPathingSolution & arPath);
    static bool CheckLocationNearPath(const CombatPathingSolution & arPath, BSPathingLocation & arLocation, float afDistance, NiPoint3 & arClosestLocation);
    static bool CheckLocationNearPath(const CombatPathingSolution & arPath, BSPathingLocation & arLocation, float afDistance);
    static bool CheckLocationNearPath(const CombatPathingSolution & arPath, const BSPathingLocation & arLocation, float afDistance, NiPoint3 & arClosestLocation);
    static bool CheckLocationNearPath(const CombatPathingSolution & arPath, const BSPathingLocation & arLocation, float afDistance);
protected:
    static bool CheckUseCoveredPath(Actor * apActor, CombatFlagsT<__int64> aParameters);
    static bool CheckUseSharedPath(Actor * apActor, CombatFlagsT<__int64> aParameters);
};

class CombatPathingSolution {
public:
    struct Segment {
        Segment(const NiPoint3 & arStart, const NiPoint3 & arEnd, unsigned int auiIndex, float afPosition);
        NiPoint3 Start;  // 0x0
        NiPoint3 End;  // 0xc
        unsigned int uiIndex;  // 0x18
        float fPosition;  // 0x1c
    };
    CombatPathingSolution(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspPath, float afPosition);
    CombatPathingSolution();
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & QPath() const { return spPath; }
    float QPosition() const { return fPosition; }
    bool QValid() const;
    void Clear();
    bool CalculateLocation(float afPosition, NiPoint3A & arLocation) const;
    NiPoint3 FindClosestPoint(const CombatPathingSolution::Segment & arSegment, const NiPoint3 & arLocation) const;
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x0
    float fPosition;  // 0x8
};

class CombatApproachTargetPathController : public CombatPathController {
public:
    enum FLAGS {
        SLOWDOWN = 1,
        CHECK_LOS,
    };
    CombatApproachTargetPathController(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTarget, float afInnerRadius, float afOuterRadius, CombatPath::SPEED aeSpeed, CombatFlagsT<int> aFlags);
    CombatApproachTargetPathController();
    virtual void Update(CombatPath * apPath);
    bool QFlag(int aFlags) const;
    bool QFlags(int) const;
    void SetFlag(int aFlags, bool abValue);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatApproachTargetPathController");
        return uiclassType;
    }
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x18
    float fInnerRadius;  // 0x1c
    float fOuterRadius;  // 0x20
    float fPathingDistance;  // 0x24
    CombatPath::SPEED eSpeed;  // 0x28
    AITimer UpdateTimer;  // 0x2c
    CombatFlagsT<int> Flags;  // 0x34
};

class CombatFollowTargetPathController : public CombatPathController {
public:
    enum FLAGS {
        LEADER = 1,
        MATCHING_AIM,
        MATCHING_STANCE = 4,
    };
    CombatFollowTargetPathController(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahTarget, float afDistance, CombatFlagsT<int> aFlags);
    CombatFollowTargetPathController();
    bool QFlag(int aFlags) const;
    bool QFlags(int) const;
    void SetFlag(int aFlags, bool abValue);
    virtual void Start(CombatPath * apPath);
    virtual void Update(CombatPath * apPath);
    virtual void Shutdown(CombatPath * apPath);
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatFollowTargetPathController");
        return uiclassType;
    }
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x18
    float fDistance;  // 0x1c
    AITimer UpdateTimer;  // 0x20
    NiPointer<CombatAimController> spAimController;  // 0x28
    CombatFlagsT<int> Flags;  // 0x30
};

class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public:
    CombatPathingGoalPolicyRetreat(const NiPoint3 & arLocation, float afMinDistance);
    CombatPathingGoalPolicyRetreat();
    bool IsGoal(const CombatNavmeshSearchNode & arNode);
    float GetHeuristic(const CombatNavmeshSearchNode & arNode);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyRetreat");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    NiPoint3 Location;  // 0x8
    float fMinDistance;  // 0x14
};

class CombatPathingGoalPolicyFollow : public CombatPathingGoalPolicyStandard {
public:
    typedef CombatPathingGoalPolicyFollow RepathPolicy;
    typedef BSTTuple3<unsigned int, float, NiPoint3> GoalLocation;
    CombatPathingGoalPolicyFollow(Actor & arTarget, float afDistance);
    CombatPathingGoalPolicyFollow();
    void operator=(const CombatPathingGoalPolicyFollow & arPolicy);
    void Update(CombatPathingRequest *);
    void Setup(CombatNavmeshSearch * apSearch);
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode & arNode);
    bool GetGoalLocation(NiPoint3 & arGoalLocation) const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFollow");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x28
    float fTargetAimHeading;  // 0x2c
    float fTargetRadius;  // 0x30
    float fDistance;  // 0x34
    BSTArray<BSTTuple3<unsigned int, float, NiPoint3>, BSTArrayHeapAllocator> GoalLocationArray;  // 0x38
    unsigned int uiDesiredGoalIndex;  // 0x50
    unsigned int uiCurrentGoalIndex;  // 0x54
    CombatPathingSolution TargetPath;  // 0x58
};

class CombatPathingTweener : public CombatObject {
public:
    CombatPathingTweener(Actor * apActor, const NiPoint3 & arTargetLocation, float afTargetAngle, float afStartTime, float afEndTime);
    CombatPathingTweener();
    void Update();
    bool QFinished() const;
    virtual void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathingTweener");
        return uiclassType;
    }
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x10
    NiPoint3 TargetLocation;  // 0x14
    float fTargetAngle;  // 0x20
    float fStartTime;  // 0x24
    float fEndTime;  // 0x28
    float fCurrentTime;  // 0x2c
};

class CombatPathMovementMessage : public MovementMessage {
public:
    virtual void ProcessMessage(Actor *) const = 0;
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
    virtual unsigned int GetMessageType() const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathMovementMessage");
        return uiclassType;
    }
};

template <class T>
class CombatPathMovementMessageEvent : public CombatPathMovementMessage {
    // TODO ProcessMessage: DEPENDENT ProcessMessage(Actor *)
    // TODO GetType: DEPENDENT GetType()
    // TODO GetClassType: DEPENDENT GetClassType()
};
