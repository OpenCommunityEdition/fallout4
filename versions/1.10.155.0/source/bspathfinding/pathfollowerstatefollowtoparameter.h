#pragma once
#include "bspathfinding/ipathfollowerstate.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class MovementPlannerAgentReturnDataSmallDelta;
class PathIdleData;
struct ICheckEndReachedFunctor;
struct ICheckEndReachedFunctorMapper;
struct MovementTweenerAgentOutputData;
struct PathFollowerStateUpdateData;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class PathFollowerStateFollowPathToParameter : public IPathFollowerState {
public:
    PathFollowerStateFollowPathToParameter();
    virtual ~PathFollowerStateFollowPathToParameter();
    void Init();
    void Init(const PathFollowerStateUpdateData & arDataC, const BSTSmartPointer<PathIdleData, BSTSmartPointerIntrusiveRefCount> & aspAnimationAtEndParameterC, float afNextNodeSpeed, const bool abNormalizedSpeed, float afNextNodeParameter, const ICheckEndReachedFunctor & arCheckEndReachedFunctorC, const bool abPassedParameterIsGoalC);
    void Init(const PathFollowerStateUpdateData & arDataC, float afNextNodeSpeed, const bool abNormalizedSpeed, float afNextNodeParameter, const ICheckEndReachedFunctor & arCheckEndReachedFunctorC, const bool abPassedParameterIsGoalC);
    virtual IPathFollowerState::PATH_FOLLOWER_STATE_RESULT Update(const PathFollowerStateUpdateData & arData, MovementPlannerAgentReturnDataSmallDelta & arReturnPlannerData, MovementTweenerAgentOutputData & arReturnTweenerData);
    virtual void SaveGame(BSPathingStreamWrite & arStream, const ICheckEndReachedFunctorMapper & arFunctorMapper) const;
    virtual void LoadGame(BSPathingStreamRead & arStream, const ICheckEndReachedFunctorMapper & arFunctorMapper);
    void SetAnimationAtEndOnLoad(const BSTSmartPointer<PathIdleData, BSTSmartPointerIntrusiveRefCount> & aspAnimationAtEndDataC);
    static bool ComputeCurrentPathDirection(const BSPathingSolution & arPathC, const NiPoint3A & arDeltaToPathC, const float afActorRadiusC, const float afCurrentParameterC, const NiPoint3A & arCurrentPointOnPathC, NiPoint3A & arRetDirection);
    static bool ComputeCurrentPathDirection(const PathFollowerStateUpdateData & arDataC, NiPoint3A & arRetDirection);
private:
    static bool ComputeCurrentMovementDirection(const PathFollowerStateUpdateData & arData, bool & arbActorVectorToPathContributing, NiPoint3A & arRetDirection);
public:
    static bool ComputeCurrentMovementDirection(const PathFollowerStateUpdateData & arData, NiPoint3A & arRetDirection);
    bool ComputePotentialMovementDirection(const PathFollowerStateUpdateData & arData, NiPoint3A & arRetDirection) const;
private:
    NiPoint3A GoalPosition;  // 0x10
    const ICheckEndReachedFunctor * pEndReachedFunctor;  // 0x20
    BSTSmartPointer<PathIdleData, BSTSmartPointerIntrusiveRefCount> spAnimationAtEndParameter;  // 0x28
    float fNextNodeSpeed;  // 0x30
    float fNextNodeParameter;  // 0x34
    bool bActorVectorToPathContributing;  // 0x38
    bool bPassedParameterIsGoal;  // 0x39
    bool bNextNodeSpeedNormalized;  // 0x3a
#ifdef BETAVERSION
    bool bWarnedForUnableToSync;
#endif
};
