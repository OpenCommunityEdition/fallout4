#pragma once
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingRequest;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
class IPathFollowerState;
class MovementPlannerAgentReturnDataSmallDelta;
struct ICheckEndReachedFunctor;
struct ICheckEndReachedFunctorMapper;
struct IMovementState;
struct MovementTweenerAgentOutputData;
struct PathFollowerStateUpdateData;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class IPathFollowerState {
public:
    enum PATH_FOLLOWER_STATE_RESULT {
        PATH_FOLLOWER_STATE_RESULT_CONTINUE,
        PATH_FOLLOWER_STATE_RESULT_DONE,
    };
    virtual ~IPathFollowerState();
    virtual IPathFollowerState::PATH_FOLLOWER_STATE_RESULT Update(const PathFollowerStateUpdateData &, MovementPlannerAgentReturnDataSmallDelta &, MovementTweenerAgentOutputData &) = 0;
    virtual void SaveGame(BSPathingStreamWrite &, const ICheckEndReachedFunctorMapper &) const = 0;
    virtual void LoadGame(BSPathingStreamRead &, const ICheckEndReachedFunctorMapper &) = 0;
private:
    IPathFollowerState(const IPathFollowerState &);
public:
    IPathFollowerState();
private:
    IPathFollowerState & operator=(const IPathFollowerState &);
};

struct PathFollowerStateUpdateData {
private:
    PathFollowerStateUpdateData(const PathFollowerStateUpdateData &);
public:
    PathFollowerStateUpdateData(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspPath, const IMovementState & arMovementState, IMovementControllerRegisterInterface * apRegisterInterface, const NiPoint3A & arCurrentPointOnPath, float afCurrentParameter, float afDistanceToGoal, float afTimeDelta);
private:
    PathFollowerStateUpdateData & operator=(const PathFollowerStateUpdateData &);
public:
    NiPoint3A CurrentLocation;  // 0x0
    NiPoint3A CurrentEuler;  // 0x10
    const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x20
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x28
    const IMovementState & rMovementState;  // 0x30
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x38
    const NiPoint3A & rCurrentPointOnPath;  // 0x40
    const float fCurrentParameter;  // 0x48
    const float fDistanceToGoal;  // 0x4c
    const float fTimeDelta;  // 0x50
};

struct ICheckEndReachedFunctor {
    virtual ~ICheckEndReachedFunctor();
    virtual bool IsEndReached(const PathFollowerStateUpdateData &) const = 0;
    virtual void SaveGame(BSPathingStreamWrite &) const;
    virtual void LoadGame(BSPathingStreamRead &);
private:
    ICheckEndReachedFunctor(const ICheckEndReachedFunctor &);
public:
    ICheckEndReachedFunctor();
private:
    ICheckEndReachedFunctor & operator=(const ICheckEndReachedFunctor &);
};

struct ICheckEndReachedFunctorMapper {
    virtual ~ICheckEndReachedFunctorMapper();
    virtual unsigned int GetCheckEndReachedFunctorIndex(const ICheckEndReachedFunctor *) const = 0;
    virtual const ICheckEndReachedFunctor * GetCheckEndReachedFunctorFromIndex(unsigned int) const = 0;
private:
    ICheckEndReachedFunctorMapper(const ICheckEndReachedFunctorMapper &);
public:
    ICheckEndReachedFunctorMapper() {}
private:
    ICheckEndReachedFunctorMapper & operator=(const ICheckEndReachedFunctorMapper &);
};
