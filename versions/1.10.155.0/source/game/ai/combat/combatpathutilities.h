#pragma once
#include <limits.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/movementmessage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aitimer.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatcontroller.h"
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
class CombatAimController;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPath;
class CombatPathingGoalPolicyFollow;
class CombatPathingRequest;
class CombatPathingSolution;
class NiPoint3A;
class TESObjectREFR;
template <class T> class CombatFlagsT;

class CombatPathUtilities {
public:
    static CombatPath *CreatePath(Actor *apActor, const BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,
                                  5> >, float> > &arDestination, BSScrapArray<float> &afRadius, CombatFlagsT<__int64> aParameters);
    static CombatPath *CreatePath(Actor *apActor, const BSScrapArray<BSTTuple<BGSWorldLocation, float> > &arDestination,
                                  BSScrapArray<float> &afRadius, CombatFlagsT<__int64> aParameters);
    static CombatPath *CreatePath(Actor *apActor, const BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,
                                  5> >, float> > &arLocationArray, CombatFlagsT<__int64> aParameters);
    static CombatPath *CreatePath(Actor *apActor, const BSScrapArray<BSTTuple<BGSWorldLocation, float> > &arLocationArray,
                                  CombatFlagsT<__int64> aParameters);
    static CombatPath *CreatePath(Actor *apActor, Actor *arDestination, float afRadius, CombatFlagsT<__int64> aParameters);
    static CombatPath *CreatePath(Actor *apActor, TESObjectREFR *arDestination, float afRadius, CombatFlagsT<__int64> aParameters);
    static CombatPath *CreatePath(Actor *apActor, const BSPathingLocation &arDestination, float afRadius,
                                  CombatFlagsT<__int64> aParameters);
    static CombatPath *CreatePath(Actor *apActor, const BGSWorldLocation &arDestination, float afRadius, CombatFlagsT<__int64> aParameters);
    static CombatPath *CreatePath(Actor *apActor, const NiPoint3 &arDestination, float afRadius, CombatFlagsT<__int64> aParameters);
    static CombatPath *CreateFollowPath(Actor *apActor, Actor *apTarget, float afDistance, CombatFlagsT<__int64> aParameters);
    static CombatPath *CreateStraightPath(Actor *apActor, const NiPoint3 &arDestination, float afRadius, CombatFlagsT<__int64> aParameters);
    static CombatPath *CreateRotatePath(Actor *apActor, const NiPoint3 &arRotatePoint, CombatFlagsT<__int64> aParameters);
    static CombatPath *CreateAnimatedPath(Actor *apActor, const NiPoint3 &arDestination, CombatFlagsT<__int64> aParameters);
    static CombatPath *CreateOrbitPath(Actor *apActor, const BGSWorldLocation &arDestinationWorldLoc, float afOrbitRadius,
                                       CombatFlagsT<__int64> aParameters);
    static CombatPath *CreateLandingPath(Actor *apActor, const BGSWorldLocation &arDestinationWorldLoc, float afHeading,
                                         float afSearchRadius, LANDING_TYPE aeLandingType, CombatFlagsT<__int64> aParameters);
    static CombatPath *CreateLandingPath(Actor *apActor, TESObjectREFR *apLandingRef, LANDING_TYPE aeLandingType,
                                         CombatFlagsT<__int64> aParameters);
    static CombatPath *CreateHoverPath(Actor *apActor, const BSScrapArray<BSPathingGoal> &arDestinationArray,
                                       CombatFlagsT<__int64> aParameters);
    static CombatPath *CreateFlyingAttackPath(Actor *apActor, TESObjectREFR *apTarget, CombatFlagsT<__int64> aParameters);

    // A path for a goal policy, which looks for its destination itself when there is none.
    template <class GoalPolicy>
    static CombatPath *CreateGenericPath(Actor *apActor, const GoalPolicy &arGoalPolicy, CombatFlagsT<__int64> aParameters) {
        return CreateGenericPath(apActor, arGoalPolicy, CombatPathingSearchPolicyStandard(), aParameters);
    }

    template <class GoalPolicy, class SearchPolicy>
    static CombatPath *CreateGenericPath(Actor *apActor, const GoalPolicy &arGoalPolicy, const SearchPolicy &arSearchPolicy,
                                         CombatFlagsT<__int64> aParameters) {
        return CreateCombatPath<CombatPathRequestGeneric<GoalPolicy, SearchPolicy>, CombatPathDestinationNone>(
            apActor, CombatPathRequestGeneric<GoalPolicy, SearchPolicy>(arGoalPolicy, arSearchPolicy),
            CombatPathDestinationNone(), aParameters);
    }

    template <class GoalPolicy, class SearchPolicy, class Destination>
    static CombatPath *CreateGenericPath(Actor *apActor, const GoalPolicy &arGoalPolicy, const SearchPolicy &arSearchPolicy,
                                         const Destination &arDestination, CombatFlagsT<__int64> aParameters);

    template <class Request, class Destination>
    static CombatPath *CreateCustomPath(Actor *apActor, const Request &arRequest, const Destination &arDestination,
                                        CombatFlagsT<__int64> aParameters) {
        return CreateCombatPath<Request, Destination>(apActor, arRequest, arDestination, aParameters);
    }

    static BSPathingSolution *BuildStraightPath(const BSPathingLocation &apActor, const BSPathingLocation &arDestination);
    static BSPathingSolution *BuildStraightPath(Actor *apActor, const NiPoint3 &arDestination);
    static bool CalculateAlternatePathStartLocations(Actor *apActor, BSScrapArray<BSPathingStart> &arPathStartArray);
    static void StartFollowingPath(Actor *apActor, CombatPath *apPath);
    static unsigned int GetStartIndex(const CombatPath *apPath);
    static unsigned int GetGoalIndex(const CombatPath *apPath);
    static CombatPath *GetChildPath(const CombatPath *apPath);
    static CombatPath::SPEED GetCurrentSpeed(Actor *apActor);
    static CombatPath::SPEED GetDesiredSpeed(Actor *apActor);
    static CombatPath::SPEED GetSpeed(float afNormalizedSpeed);
    static BSPathingAvoidNode CreateActorAvoidNode(const Actor &arActor, float afAvoidNodeCost);
    static float CalculateFollowDistance(const Actor &arActor, const Actor &arTarget, float afDistance);
    static bool GetCurrentPath(Actor &arActor, CombatPathingSolution &arPath);
    static bool CheckLocationNearPath(const CombatPathingSolution &arPath, BSPathingLocation &arLocation, float afDistance,
                                      NiPoint3 &arClosestLocation);
    static bool CheckLocationNearPath(const CombatPathingSolution &arPath, BSPathingLocation &arLocation, float afDistance);
    static bool CheckLocationNearPath(const CombatPathingSolution &arPath, const BSPathingLocation &arLocation, float afDistance) {
        NiPoint3 closestLocation;
        BSPathingLocation location(arLocation);
        return CheckLocationNearPath(arPath, location, afDistance, closestLocation);
    }
    static bool CheckLocationNearPath(const CombatPathingSolution &arPath, const BSPathingLocation &arLocation, float afDistance,
                                      NiPoint3 &arClosestLocation) {
        BSPathingLocation location(arLocation);
        return CheckLocationNearPath(arPath, location, afDistance, arClosestLocation);
    }
protected:
    static bool CheckUseCoveredPath(Actor *apActor, CombatFlagsT<__int64> aParameters);
    static bool CheckUseSharedPath(Actor *apActor, CombatFlagsT<__int64> aParameters);

    template <class Request, class Destination>
    static CombatPath *CreateCombatPath(Actor *apActor, const Request &arRequest, CombatFlagsT<__int64> aParameters);
    template <class Request, class Destination>
    static CombatPath *CreateCombatPath(Actor *apActor, const Destination &arDestination, CombatFlagsT<__int64> aParameters);
    template <class Request, class Destination>
    static CombatPath *CreateCombatPath(Actor *apActor, const Request &arRequest, const Destination &arDestination,
                                        CombatFlagsT<__int64> aParameters);
};

class CombatPathingSolution {
public:
    struct Segment {
        Segment(const NiPoint3 &arStart, const NiPoint3 &arEnd, unsigned int auiIndex, float afPosition)
            : Start(arStart), End(arEnd), uiIndex(auiIndex), fPosition(afPosition) {}
        NiPoint3 Start;
        NiPoint3 End;
        unsigned int uiIndex;
        float fPosition;
    };
    CombatPathingSolution() : fPosition(0.0f) {}
    CombatPathingSolution(const BSTSmartPointer<BSPathingSolution> &arspPath, float afPosition) : spPath(arspPath), fPosition(afPosition) {}
    const BSTSmartPointer<BSPathingSolution> &QPath() const { return spPath; }
    float QPosition() const { return fPosition; }
    bool QValid() const { return spPath && spPath->GetNodeCount() >= 2; }
    void Clear() {
        spPath = 0;
        fPosition = 0.0f;
    }
    bool CalculateLocation(float afPosition, NiPoint3A &arLocation) const;
    NiPoint3 FindClosestPoint(const CombatPathingSolution::Segment &arSegment, const NiPoint3 &arLocation) const;
    // The parts of the path between two nodes, from the current position on.
    template <class Functor> BSContainer::ForEachResult ForEachPathSegment(const Functor &arFunctor) const;

    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    BSTSmartPointer<BSPathingSolution> spPath;
    float fPosition;
};

class CombatApproachTargetPathController : public CombatPathController {
public:
    enum FLAGS {
        SLOWDOWN = 1,
        CHECK_LOS,
    };
    CombatApproachTargetPathController() : Flags(0) {}
    CombatApproachTargetPathController(BSPointerHandle<Actor> ahTarget, float afInnerRadius, float afOuterRadius, CombatPath::SPEED aeSpeed,
                                       CombatFlagsT<int> aFlags)
        : hTarget(ahTarget), fInnerRadius(afInnerRadius), fOuterRadius(afOuterRadius), fPathingDistance(FLT_MAX), eSpeed(aeSpeed),
          Flags(aFlags) {}
    virtual void Update(CombatPath *apPath);
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText &arDebugText) const;
#endif
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatApproachTargetPathController");
        return uiclassType;
    }
protected:
    BSPointerHandle<Actor> hTarget;
    float fInnerRadius;
    float fOuterRadius;
    float fPathingDistance;
    CombatPath::SPEED eSpeed;
    AITimer UpdateTimer;
    CombatFlagsT<int> Flags;
};

class CombatFollowTargetPathController : public CombatPathController {
public:
    enum FLAGS {
        LEADER = 1,
        MATCHING_AIM,
        MATCHING_STANCE = 4,
    };
    CombatFollowTargetPathController(BSPointerHandle<Actor> ahTarget, float afDistance, CombatFlagsT<int> aFlags);
    CombatFollowTargetPathController();
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
    virtual void Start(CombatPath *apPath);
    virtual void Update(CombatPath *apPath);
    virtual void Shutdown(CombatPath *apPath);
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatDebugText &arDebugText) const;
#endif
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatFollowTargetPathController");
        return uiclassType;
    }
protected:
    BSPointerHandle<Actor> hTarget;
    float fDistance;
    AITimer UpdateTimer;
    NiPointer<CombatAimController> spAimController;
    CombatFlagsT<int> Flags;
};

class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public:
    CombatPathingGoalPolicyRetreat() : Location(NiPoint3::ZERO), fMinDistance(0.0f) {}
    CombatPathingGoalPolicyRetreat(const NiPoint3 &arLocation, float afMinDistance) : Location(arLocation), fMinDistance(afMinDistance) {}
    bool IsGoal(const CombatNavmeshSearchNode &arNode);
    float GetHeuristic(const CombatNavmeshSearchNode &arNode);
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyRetreat");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    NiPoint3 Location;
    float fMinDistance;
};

class CombatPathingGoalPolicyFollow : public CombatPathingGoalPolicyStandard {
public:
    typedef CombatPathingGoalPolicyFollow RepathPolicy;
    typedef BSTTuple3<unsigned int, float, NiPoint3> GoalLocation;
    CombatPathingGoalPolicyFollow(Actor &arTarget, float afDistance);
    CombatPathingGoalPolicyFollow()
        : fTargetAimHeading(0.0f), fTargetRadius(0.0f), fDistance(0.0f), uiDesiredGoalIndex(UINT_MAX), uiCurrentGoalIndex(UINT_MAX) {}
    void operator=(const CombatPathingGoalPolicyFollow &arPolicy);
    void Update(CombatPathingRequest *);
    void Setup(CombatNavmeshSearch *apSearch);
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode &arNode);
    bool GetGoalLocation(NiPoint3 &arGoalLocation) const {
        arGoalLocation = GoalLocationArray[uiCurrentGoalIndex].Third;
        return true;
    }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = GenerateClassType("CombatPathingGoalPolicyFollow");
        return uiclassType;
    }
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
protected:
    BSPointerHandle<Actor> hTarget;
    float fTargetAimHeading;
    float fTargetRadius;
    float fDistance;
    BSTArray<BSTTuple3<unsigned int, float, NiPoint3>> GoalLocationArray;
    unsigned int uiDesiredGoalIndex;
    unsigned int uiCurrentGoalIndex;
    CombatPathingSolution TargetPath;
};

class CombatPathingTweener : public CombatObject {
public:
    CombatPathingTweener(Actor *apActor, const NiPoint3 &arTargetLocation, float afTargetAngle, float afStartTime, float afEndTime);
    CombatPathingTweener() {}
    void Update();
    bool QFinished() const { return fCurrentTime >= fEndTime; }
    virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathingTweener");
        return uiclassType;
    }
protected:
    BSPointerHandle<Actor> hActor;
    NiPoint3 TargetLocation;
    float fTargetAngle;
    float fStartTime;
    float fEndTime;
    float fCurrentTime;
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

// Sends the event T(Actor *) to the combat controller when the movement comes to the message.
template <class T>
class CombatPathMovementMessageEvent : public CombatPathMovementMessage {
public:
    virtual void ProcessMessage(Actor *apActor) const {
        CombatController *pcombatController = apActor->QCombatController();
        if (pcombatController)
            pcombatController->Notify(T(apActor));
    }
    virtual unsigned int GetType() const { return GetClassType(); }
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatPathMovementMessageEvent") ^ T::GetClassType();
        return uiclassType;
    }
};

#include "game/ai/combat/combatpathutilities.inl"
