#pragma once
#include "bspathfinding/bspathingfacetarget.h"
#include "bspathfinding/ipathfollowerstate.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class MovementPlannerAgentReturnDataSmallDelta;
struct ICheckEndReachedFunctorMapper;
struct MovementTweenerAgentOutputData;
struct PathFollowerStateUpdateData;

class PathFollowerStateTurnToAngle : public IPathFollowerState {
public:
    PathFollowerStateTurnToAngle();
    virtual ~PathFollowerStateTurnToAngle();
    void Init(const BSPathingFaceTarget & arFaceTarget);
    virtual IPathFollowerState::PATH_FOLLOWER_STATE_RESULT Update(const PathFollowerStateUpdateData &, MovementPlannerAgentReturnDataSmallDelta &, MovementTweenerAgentOutputData &);
    virtual void SaveGame(BSPathingStreamWrite &, const ICheckEndReachedFunctorMapper &) const;
    virtual void LoadGame(BSPathingStreamRead &, const ICheckEndReachedFunctorMapper &);
private:
    BSPathingFaceTarget FaceTarget;  // 0x8
};
