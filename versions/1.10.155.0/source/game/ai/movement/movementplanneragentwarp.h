#pragma once
#include "bscore/bsspinlock.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/imovementinterface.h"
#include "bspathfinding/imovementplanneragent.h"
#include "bssystem/bstsmartpointer.h"

class Actor;
class BSActorPathingMessageQueue;
class BSFixedString;
class BSPathingRequest;
class BSPathingSolution;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
class MovementPlannerAgentReturnDataSmallDelta;
struct MovementPlannerUpdateDataLargeDelta;
struct MovementPlannerUpdateDataSmallDelta;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

struct IMovementSetWarp : public IMovementInterface {
    virtual void OnPathFailed(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual void OnNewPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual void OnPathComplete(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual void OnCommandModeTravel() = 0;
    virtual void AllowPlayerDialogueWarping(bool) = 0;
    virtual void ResetStateToIdle() = 0;
    IMovementSetWarp() {}
    virtual ~IMovementSetWarp();
    static const BSFixedString & QClassType() { return TypeString; }
    static const BSFixedString TypeString;
};

class MovementPlannerAgentWarp : public MovementPlannerAgent, public IMovementSetWarp {
public:
    enum STATE {
        IDLE,
        COUNTING_FAILURES,
        WAITING_FOR_PATHS,
        WAITING_TO_WARP,
        PAUSED_WAITING_TO_WARP,
    };
    MovementPlannerAgentWarp();
    virtual ~MovementPlannerAgentWarp();
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual void Init(BSPathingStreamRead &);
    virtual void Kill();
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &, MovementPlannerAgentReturnDataSmallDelta &);
    virtual void UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta &);
    virtual void OnPathFailed(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspPath);
    virtual void OnNewPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    virtual void OnPathComplete(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequest);
    virtual void OnCommandModeTravel();
    virtual void AllowPlayerDialogueWarping(bool aValue) { ForceWarpBehavior = aValue; }
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
    virtual void ResetStateToIdle();
private:
    bool BuildBackwardRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspOutRequest, const BSPathingRequest & arPreviousRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> aspFailedPath);
    bool BuildForwardRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspOutRequest, const BSPathingRequest & arPreviousRequest);
    BSPathingLocation LastFailureLocation;  // 0x28
    BSPathingLocation WarpLocation;  // 0x58
    float fWarpTimer;  // 0x88
    Actor * pActor;  // 0x90
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spBackwardPathQueue;  // 0x98
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spForwardPathQueue;  // 0xa0
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0xa8
    MovementPlannerAgentWarp::STATE eState;  // 0xb0
    unsigned int uiPathFailureCount;  // 0xb4
    BSSpinLock Lock;  // 0xb8
    bool ForceWarpBehavior;  // 0xc0
    bool DisableWarping;  // 0xc1
};
