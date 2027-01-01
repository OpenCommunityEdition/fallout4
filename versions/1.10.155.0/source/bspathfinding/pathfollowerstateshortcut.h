#pragma once
#include "bshavok/bhkcollisionquery.h"
#include "bspathfinding/ipathfollowerstate.h"
#include "havok/source/common/base/types/hkrefptr.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class MovementPlannerAgentReturnDataSmallDelta;
class NiPoint3;
class hknpSphereShape;
struct ICheckEndReachedFunctorMapper;
struct MovementTweenerAgentOutputData;
struct PathFollowerStateUpdateData;

class PathFollowerStateShortcut : public IPathFollowerState {
public:
    enum TraceResult {
        TR_TraceInvalid = -1,
        TR_TracePending,
        TR_TracePassed,
        TR_TraceFailed,
    };
    PathFollowerStateShortcut();
    virtual ~PathFollowerStateShortcut();
    void Init(const PathFollowerStateUpdateData & arData);
    virtual IPathFollowerState::PATH_FOLLOWER_STATE_RESULT Update(const PathFollowerStateUpdateData &, MovementPlannerAgentReturnDataSmallDelta &, MovementTweenerAgentOutputData &);
    virtual void SaveGame(BSPathingStreamWrite &, const ICheckEndReachedFunctorMapper &) const;
    virtual void LoadGame(BSPathingStreamRead &, const ICheckEndReachedFunctorMapper &);
    bool UpdateCanShortcut(const PathFollowerStateUpdateData & arData);
private:
    void SubmitTrace(const NiPoint3 & arOrigin, const NiPoint3 & arTarget, const float afRadius, const unsigned int auiCollisionFilter);
    PathFollowerStateShortcut::TraceResult CheckTraceResults();
    bool GetTraceTarget(const unsigned int auiNodeIndex, const PathFollowerStateUpdateData & arData, NiPoint3 & arTarget);
    bhkCollisionQueryResultHandle hCastResult;  // 0x8
    hkRefPtr<hknpSphereShape> spCastShape;  // 0x10
    float fNextTraceTime;  // 0x18
    unsigned int uiCurrentPathNodeIndex;  // 0x1c
    unsigned int uiCurrentTraceNodeIndex;  // 0x20
    bool bCanShortcut;  // 0x24
};
