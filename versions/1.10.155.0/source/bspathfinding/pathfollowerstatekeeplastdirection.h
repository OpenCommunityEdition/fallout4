#pragma once
#include "bspathfinding/ipathfollowerstate.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class MovementPlannerAgentReturnDataSmallDelta;
struct ICheckEndReachedFunctor;
struct ICheckEndReachedFunctorMapper;
struct MovementTweenerAgentOutputData;
struct PathFollowerStateUpdateData;

class PathFollowerStateKeepLastDirection : public IPathFollowerState {
public:
    PathFollowerStateKeepLastDirection();
    virtual ~PathFollowerStateKeepLastDirection();
    void Init(const NiPoint3A & arLastDirectionEuler);
    void Init(const NiPoint3A & arLastDirectionEuler, float afLastSpeed, const ICheckEndReachedFunctor & arCheckEndReachedFunctor);
    virtual IPathFollowerState::PATH_FOLLOWER_STATE_RESULT Update(const PathFollowerStateUpdateData &, MovementPlannerAgentReturnDataSmallDelta &, MovementTweenerAgentOutputData &);
    virtual void SaveGame(BSPathingStreamWrite & arStream, const ICheckEndReachedFunctorMapper & arFunctorMapper) const;
    virtual void LoadGame(BSPathingStreamRead & arStream, const ICheckEndReachedFunctorMapper & arFunctorMapper);
private:
    NiPoint3A LastDirectionEuler;  // 0x10
    float fLastSpeed;  // 0x20
    const ICheckEndReachedFunctor * pCheckEndReachedFunctor;  // 0x28
};
