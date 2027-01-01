#pragma once
#include "bspathfinding/idleselectionmovementdata.h"
#include "bspathfinding/ipathfollowerstate.h"
#include "bspathfinding/movementcorrection.h"
#include "bssystem/bstsmartpointer.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementPlayIdleResult;
class MovementPlannerAgentReturnDataSmallDelta;
class NiPoint3;
class PathIdleData;
struct ICheckEndReachedFunctorMapper;
struct MovementTweenerAgentOutputData;
struct PathFollowerStateUpdateData;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class PathIdleData : public BSIntrusiveRefCounted {
    PathIdleData(const PathIdleData &);
public:
    PathIdleData() : StrafingZAngle(0.0f), UsingGoalAngle(false), StrafingIdle(false) {}
    void Write(BSPathingStreamWrite & arStream) const;
    void Read(BSPathingStreamRead & arStream);
private:
    PathIdleData & operator=(const PathIdleData &);
public:
    MovementCorrection Correction;  // 0x4
    IdleResultMovementData IdleData;  // 0xa0
    float StrafingZAngle;  // 0x180
    bool UsingGoalAngle;  // 0x184
    bool StrafingIdle;  // 0x185
};

class PathFollowerStatePlayIdle : public IPathFollowerState {
public:
    enum STATE {
        STATE_IDLE,
        STATE_PLAYING,
        STATE_DONE,
        STATE_PLAYED,
        STATE_PLAYING_THIS_FRAME,
        STATE_PLAYED_WAITING_ONE_FRAME,
    };
    PathFollowerStatePlayIdle();
    virtual ~PathFollowerStatePlayIdle();
    void Init(const PathFollowerStateUpdateData & arData, const BSTSmartPointer<PathIdleData, BSTSmartPointerIntrusiveRefCount> & aspIdleData, const NiPoint3 & arGoalLocation, float afGoalRadius, const BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> & aspIdleResult);
    void Init(const PathFollowerStateUpdateData & arData, const BSTSmartPointer<PathIdleData, BSTSmartPointerIntrusiveRefCount> & aspIdleData, const BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> & aspIdleResult);
    void OnPlayIdleResult(const unsigned int, bool);
    virtual IPathFollowerState::PATH_FOLLOWER_STATE_RESULT Update(const PathFollowerStateUpdateData &, MovementPlannerAgentReturnDataSmallDelta &, MovementTweenerAgentOutputData &);
    virtual void SaveGame(BSPathingStreamWrite &, const ICheckEndReachedFunctorMapper &) const;
    virtual void LoadGame(BSPathingStreamRead &, const ICheckEndReachedFunctorMapper &);
private:
    BSTSmartPointer<PathIdleData, BSTSmartPointerIntrusiveRefCount> spIdleData;  // 0x8
    PathFollowerStatePlayIdle::STATE eState;  // 0x10
};
