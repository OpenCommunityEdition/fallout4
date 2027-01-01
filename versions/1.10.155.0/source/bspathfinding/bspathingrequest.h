#pragma once
#include "bscore/bstarray.h"
#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bspathingrestrictions.h"
#include "bspathfinding/bspathingsearchparameters.h"
#include "bspathfinding/bspathingstart.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/movementactoravoidanceparameters.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"

class BSPathingAvoidNodeArray;
class BSPathingLocation;
class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSTArrayHeapAllocator;
class IDebugText;
class IPathBuilderTracker;
class NiPoint3;
struct BSPathSmootherRayCastParams;
struct BSPathingFaceTarget;
struct FindTriangleForLocationFilter;
struct MeanderSettingsData;
template <class T> class NiPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct MeanderSettingsData {
    enum MeanderType {
        MT_None,
        MT_StartLeft,
        MT_StartRight,
    };
    MeanderSettingsData() : eType(MT_None) {}
    MeanderSettingsData::MeanderType eType;  // 0x0
    NiPoint2 AmplitudeRange;  // 0x4
    NiPoint2 WavelengthRange;  // 0xc
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest * apDest) const;
    virtual void Write(BSPathingStreamWrite & arStream) const;
    virtual void Read(BSPathingStreamRead & arStream);
    virtual void CheckValid() const;
    virtual void PrintDebugText(IDebugText * apDebugText) const;
    virtual bool UpdateRequest();
private:
    BSPathingRequest(const BSPathingRequest &);
public:
    BSPathingRequest();
    static void InitSDM();
    static void KillSDM();
    static unsigned int GetClassType();
    bool QRequiresHavok() const { return SearchParameters.QFlag(BSPathingSearchParameters::REQUIRES_HAVOK); }
    void SetRequiresHavok(bool abRH) {
        if (abRH)
            SearchParameters.SetFlag(BSPathingSearchParameters::REQUIRES_HAVOK);
        else
            SearchParameters.ClearFlag(BSPathingSearchParameters::REQUIRES_HAVOK);
    }
    bool QProcessSynchronously() const { return SearchParameters.QFlag(BSPathingSearchParameters::PROCESS_SYNCHRONOUSLY); }
    void SetProcessSynchronously(bool aRH);
    bool QAllowUnattachedCell() const;
    void SetAllowUnattachedCell(bool aAllowUnattachedCell) {
        if (aAllowUnattachedCell)
            SearchParameters.SetFlag(BSPathingSearchParameters::ALLOW_UNATTACHED_CELL);
        else
            SearchParameters.ClearFlag(BSPathingSearchParameters::ALLOW_UNATTACHED_CELL);
    }
    bool QMustQueue() const { return SearchParameters.QFlag(BSPathingSearchParameters::MUST_QUEUE); }
    void SetMustQueue(bool abRH);
    void SetOrigin(const BSPathingLocation & arOrigin) { Start.SetLocation(arOrigin); }
    BSPathingLocation & GetOrigin() { return Start.QLocation(); }
    const BSPathingLocation & GetOrigin() const { return Start.QLocation(); }
    void ClearOriginTriangleData() { Start.QLocation().ClearTriangleData(); }
    bool ResolveOriginNavMeshInfo();
    bool ResolveOriginNavMeshInfo(FindTriangleForLocationFilter & arFilter) { return Start.QLocation().ResolveNavMeshInfo(arFilter); }
    bool ResolveOriginToClosestNavmeshAndTriangle();
    bool ResolveOriginToClosestNavmeshAndTriangle(FindTriangleForLocationFilter & arFilter) {
        return Start.QLocation().ResolveToClosestNavmeshAndTriangle(arFilter);
    }
    void SetDestination(const BSPathingLocation & aDestination) {
        unsigned char ucClientByte = Goal.QLocation().QClientByte();
        Goal.QLocation() = aDestination;
        Goal.QLocation().SetClientByte(ucClientByte);
    }
    void SetNoDestination();
    BSPathingLocation & GetDestination() { return Goal.QLocation(); }
    const BSPathingLocation & GetDestination() const { return Goal.QLocation(); }
    void ClearDestinationTriangleData() { Goal.QLocation().ClearTriangleData(); }
    bool ResolveDestinationNavMeshInfo();
    bool ResolveDestinationNavMeshInfo(FindTriangleForLocationFilter & arFilter) { return Goal.QLocation().ResolveNavMeshInfo(arFilter); }
    bool ResolveDestinationToClosestNavmeshAndTriangle();
    bool ResolveDestinationToClosestNavmeshAndTriangle(FindTriangleForLocationFilter & arFilter) {
        return Goal.QLocation().ResolveToClosestNavmeshAndTriangle(arFilter);
    }
    void SetActorRadius(float aRadius) { ActorAttributes.SetRadius(aRadius); }
    float GetActorRadius() const { return ActorAttributes.QRadius(); }
    void SetActorHeight(float aHeight) { ActorAttributes.SetHeight(aHeight); }
    float GetActorHeight() const { return ActorAttributes.QHeight(); }
    void SetActorFloatHeight(float afFloatHeight) { ActorAttributes.SetFloatHeight(afFloatHeight); }
    float GetActorFloatHeight() const { return ActorAttributes.QFloatHeight(); }
    void SetGoalZDelta(float aZDelta) { Goal.SetZDelta(aZDelta); }
    float GetGoalZDelta() const { return Goal.QZDelta(); }
    void SetTargetRadius(float afTargetRadius);
    float GetTargetRadius() const { return Goal.QGoalRadius(); }
    void SetCenterRadius(const NiPoint3 & arCenter, float afOriginRadius) {
        Restrictions.AreaRestrictions = BSPathingSearchAreaRestrictions(arCenter, afOriginRadius);
    }
    float GetCenterRadius() const {
        if (Restrictions.AreaRestrictions.fRadius == FLT_MAX)
            return 0.0f;
        return Restrictions.AreaRestrictions.fRadius;
    }
    const NiPoint3 & GetCenter() const { return Restrictions.AreaRestrictions.Center; }
    void SetActorLockData(const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> & aspLockData);
    const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> & GetActorLockData() const;
    void SetGoalAngleToFace(float afTargetAngle, float afTolerance);
    void SetGoalPointToFace(const NiPoint3 & arPoint, float afTolerance) { Goal.SetPointToFace(arPoint, afTolerance); }
    void SetGoalAngleTolerance(float afTolerance) { Goal.fTargetAngleTolerance = afTolerance; }
    void ClearGoalFaceTarget() { Goal.ClearFaceTarget(); }
    bool GetFaceTargetAtGoal() const { return (Goal.QLocation().QClientByte() & 0xC) != 0; }
    float GetGoalAngleToFace(float afOnFailureValue) const { return Goal.GetGoalAngleToFace(afOnFailureValue); }
    bool HasGoalAngleToFace() const { return (Goal.QLocation().QClientByte() & 0xC) == 4; }
    void SetNormalizedSpeedAtGoal(float afSpeed) { Goal.SetNormalizedSpeedAtGoal(afSpeed); }
    float QNormalizedSpeedAtGoal() const { return Goal.QNormalizedSpeedAtGoal(); }
    void SetStartsMoving(bool aStartsMoving) { Start.SetStartsMoving(aStartsMoving); }
    bool QStartsMoving() const { return ((Start.QLocation().QClientByte() >> 3) & 1) != 0; }
    NiPointer<BSPathingAvoidNodeArray> & GetAvoidNodeArray() { return Restrictions.spAvoidNodeArray; }
    const NiPointer<BSPathingAvoidNodeArray> & GetAvoidNodeArray() const { return Restrictions.spAvoidNodeArray; }
    void SetAvoidNodeArray(const NiPointer<BSPathingAvoidNodeArray> & aspAvoidNodeArray);
    void RemoveAvoidNodes(BSPathingAvoidNode::AVOID_NODE_TYPE aeType);
    unsigned char QTraversalFlags() const { return ActorAttributes.QTraversalFlags(); }
    void SetTraversalFlags(const unsigned char aucTraversalFlags);
    bool GetAllowIncompletePath() const { return SearchParameters.QFlag(BSPathingSearchParameters::ALLOW_INCOMPLETE_PATH); }
    void SetAllowIncompletePath(bool abAllow) {
        if (abAllow)
            SearchParameters.SetFlag(BSPathingSearchParameters::ALLOW_INCOMPLETE_PATH);
        else
            SearchParameters.ClearFlag(BSPathingSearchParameters::ALLOW_INCOMPLETE_PATH);
    }
    bool QUsePreferredPath() const;
    void SetUsePreferredPath(bool abUsePreferredPath);
    bool QAvoidPreferredPath() const { return SearchParameters.QFlag(BSPathingSearchParameters::AVOID_PREFERRED_PATH); }
    void SetAvoidPreferredPath(bool abAvoidPreferredPath) {
        if (abAvoidPreferredPath)
            SearchParameters.SetFlag(BSPathingSearchParameters::AVOID_PREFERRED_PATH);
        else
            SearchParameters.ClearFlag(BSPathingSearchParameters::AVOID_PREFERRED_PATH);
    }
    float GetPreferredTriangleCost() const;
    void SetPreferredTriangleCost(float aCost) { SearchParameters.fPreferredCostFactor = aCost; }
    bool GetSoftGoalRadius() const;
    void SetSoftGoalRadius(bool abUseSoft) {
        Goal.SetRadiusType(abUseSoft ? BSPathingGoal::GOAL_RADIUS_SOFT : BSPathingGoal::GOAL_RADIUS_HARD);
    }
    bool GetGoalHeightFixed() const;
    void SetGoalHeightFixed(bool abIsHeightFixed);
    bool QCantOpenDoors() const { return ActorAttributes.QLockHandlingType() == BSPathingActorAttributes::LOCK_HANDLING_CANT_OPEN; }
    void SetCantOpenDoors(bool abCantOpenDoors);
    bool GetCanWalk() const { return (ActorAttributes.QTraversalFlags() & BSPathingActorAttributes::CAN_WALK) != 0; }
    void SetCanWalk(bool);
    bool GetCanSwim() const { return ((ActorAttributes.QTraversalFlags() >> 1) & 1) != 0; }
    void SetCanSwim(bool abCanSwim) {
        if (abCanSwim)
            ActorAttributes.SetTraversalFlag(BSPathingActorAttributes::CAN_SWIM);
        else
            ActorAttributes.ClearTraversalFlag(BSPathingActorAttributes::CAN_SWIM);
    }
    bool GetCanFly() const { return ((ActorAttributes.QTraversalFlags() >> 2) & 1) != 0; }
    void SetCanFly(bool);
    bool GetCanFloat() const { return ((ActorAttributes.QTraversalFlags() >> 3) & 1) != 0; }
    void SetCanFloat(bool);
    bool GetCanJump() const { return ((ActorAttributes.QTraversalFlags() >> 5) & 1) != 0; }
    void SetCanJump(bool abCanJump) {
        if (abCanJump)
            ActorAttributes.SetTraversalFlag(BSPathingActorAttributes::CAN_JUMP);
        else
            ActorAttributes.ClearTraversalFlag(BSPathingActorAttributes::CAN_JUMP);
    }
    bool GetWaitIfPlayerWaits() const;
    void SetWaitIfPlayerWaits(bool abAbort);
    void SetInitialPathHeading(float afInitialPathHeading) {
        Start.SetTangent(afInitialPathHeading);
        Start.SetTangentType(BSPathingStart::START_TANGENT_SET);
    }
    void ClearInitialPathHeading() {
        Start.SetTangentType(BSPathingStart::START_TANGENT_NONE);
        Start.SetTangent(FLT_MAX);
    }
    bool GetFirstTangentUsesHeading() const { return (Start.QLocation().QClientByte() & 3) == 1; }
    float GetInitialPathHeading() const { return Start.QTangent(); }
    bool GetGoDirectIfPathingFails() const { return SearchParameters.QFlag(BSPathingSearchParameters::GO_DIRECT_IF_PATHING_FAILS); }
    void SetGoDirectIfPathingFails(bool);
    bool GetCanShortcut() const { return SearchParameters.QFlag(BSPathingSearchParameters::CAN_SHORTCUT); }
    void SetCanShortcut(bool);
    bool GetIgnoreSmoothingIfFails() const { return SearchParameters.QFlag(BSPathingSearchParameters::IGNORE_SMOOTHING_IF_FAILS); }
    void SetIgnoreSmoothingIfFails(bool abIgnoreSmoothingIfFails);
    bool GetResolveGoalToClosestValidLoc() const { return SearchParameters.QFlag(BSPathingSearchParameters::RESOLVE_GOAL_TO_CLOSEST); }
    void SetResolveGoalToClosestValidLoc(bool aResolveGoal) {
        if (aResolveGoal)
            SearchParameters.SetFlag(BSPathingSearchParameters::RESOLVE_GOAL_TO_CLOSEST);
        else
            SearchParameters.ClearFlag(BSPathingSearchParameters::RESOLVE_GOAL_TO_CLOSEST);
    }
    bool GetIgnoreLocks() const;
    void SetIgnoreLocks(bool abIgnoreLocks) {
        ActorAttributes.SetLockHandlingType(
            abIgnoreLocks ? BSPathingActorAttributes::LOCK_HANDLING_IGNORE : BSPathingActorAttributes::LOCK_HANDLING_USE_LOCK_DATA);
    }
    unsigned short GetRetryCount() const { return SearchParameters.uiRetryCount; }
    void SetRetryCount(unsigned short);
    bool GetFailIfGoalOccupied() const;
    void SetFailIfGoalOccupied(bool);
    void SetDefaultParameters(const BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> & aspParameters) {
        spDefaultParameters = aspParameters;
    }
    const BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> & QDefaultParameters() const {
        return spDefaultParameters;
    }
    void SetFaceTarget(const BSPathingFaceTarget & arNewFaceTarget) { Goal.SetFaceTarget(arNewFaceTarget); }
    MovementActorAvoidanceParameters & QActorAvoidanceParameters();
    const MovementActorAvoidanceParameters & QActorAvoidanceParameters() const;
    BSPathingActorAttributes & QActorAttributes() { return ActorAttributes; }
    const BSPathingActorAttributes & QActorAttributes() const { return ActorAttributes; }
    void SetActorAvoidanceParametersAllActors();
    void SetActorAvoidanceParametersNoActor();
    void SetActorAvoidanceParametersIgnoreOneActor(unsigned int aiActorID);
    static float GetDefaultRadius() { return fDefaultActorRadiusC; }
    static float GetDefaultHeight() { return 128.0f; }
    const BSPathingStart & QStart() const { return Start; }
    const BSPathingGoal & QGoal() const { return Goal; }
    void GetSmoothingParameters(BSPathSmootherRayCastParams & arOutParams) const;
    void SetTangentSmoothingFactor(float afNewFactor) { SearchParameters.fTangentSmoothingFactor = afNewFactor; }
    float GetTangentSmoothingFactor() const;
    void SetPathBuilderTracker(IPathBuilderTracker & arBuilderTracker);
    IPathBuilderTracker & GetPathBuilderTracker() const;
    bool IsValid() const;
    void SetDisableRepathing(bool abDisable) { ActorAttributes.SetDisableRepathing(abDisable); }
    bool QDisableRepathing() const { return ActorAttributes.QDisableRepathing(); }
    void SetStaticPathing(bool abIsStatic) { ActorAttributes.SetStaticPathing(abIsStatic); }
    bool QStaticPathing() const { return ActorAttributes.QStaticPathing(); }
    void SetSkipRepathRestrictions(bool abSkip) { ActorAttributes.SetSkipRepathRestrictions(abSkip); }
    bool QSkipRepathRestrictions() const { return ActorAttributes.QSkipRepathRestrictions(); }
    void SetAllowWarpOnConsecutiveFailure(bool abAllow) { ActorAttributes.SetAllowWarpOnConsecutiveFailure(abAllow); }
    bool QAllowWarpOnConsecutiveFailure() const { return ActorAttributes.QAllowWarpOnConsecutiveFailure(); }
    void SetPathAsLargeCreature(bool abLarge);
    bool GetLargeCreature() const;
    void AddOptionalStart(const BSPathingLocation & aLocation, bool abUseInitialHeading, float afInitialPathHeading, const bool aStartsMovingC);
    const BSTArray<BSPathingStart, BSTArrayHeapAllocator> & GetOptionalStartArray() const { return OptionalStartArray; }
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> & GetOptionalStartArray() { return OptionalStartArray; }
    void SetShouldMotionCorrectStartIdle(bool abNewState) { bShouldMotionCorrectStartIdle = abNewState; }
    bool QShouldMotionCorrectStartIdle() const { return bShouldMotionCorrectStartIdle; }
    void SetRequiresPathStartIdle(bool abNewState) { bRequiresPathStartIdle = abNewState; }
    bool QRequiresPathStartIdle() const { return bRequiresPathStartIdle; }
    void SetDisablePathEndIdle(bool abNewState) { bDisablePathEndIdle = abNewState; }
    bool QDisablePathEndIdle() const { return bDisablePathEndIdle; }
    void SetMeanderSettings(const MeanderSettingsData &);
    MeanderSettingsData & QMeanderSettings() { return MeanderSettings; }
private:
    BSPathingRequest & operator=(const BSPathingRequest &);
protected:
    static const float fDefaultActorRadiusC;
    static const float fDefaultActorHeightC;
    BSPathingStart Start;  // 0x10
    BSPathingGoal Goal;  // 0x48
    BSPathingRestrictions Restrictions;  // 0x98
    BSPathingSearchParameters SearchParameters;  // 0xb0
    BSPathingActorAttributes ActorAttributes;  // 0xc0
    MovementActorAvoidanceParameters ActorAvoidanceParameters;  // 0xe0
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spDefaultParameters;  // 0x100
    MeanderSettingsData MeanderSettings;  // 0x108
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;  // 0x120
    bool bShouldMotionCorrectStartIdle;  // 0x138
    bool bRequiresPathStartIdle;  // 0x139
    bool bDisablePathEndIdle;  // 0x13a
#ifdef BETAVERSION
private:
    IPathBuilderTracker *pBuilderTracker;
protected:
#endif
};
