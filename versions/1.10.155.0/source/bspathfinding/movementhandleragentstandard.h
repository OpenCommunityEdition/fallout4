#pragma once
#include "bspathfinding/imovementhandleragent.h"
#include "bspathfinding/imovementtweeneragent.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementlargedelta.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSFixedString;
class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
class MovementVector;
class NiPoint3;
struct IPipelineStageInterface;
struct MovementHandlerAgentUpdateDataLargeDelta;
struct MovementHandlerAgentUpdateDataSmallDelta;
struct MovementHandlerOutputDataSmallDelta;
struct MovementHandlerUpdateDataSmallDelta;
struct MovementTweenerAgentOutputData;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementHandlerAgentStandard : public MovementAgent, public IMovementHandlerAgent, public IMovementTweenerAgent {
public:
    enum STATE {
        SMOOTHING,
        SMOOTHING_TURN_IN_PLACE_UNUSED,
        PLAYING_ANIM,
        WAITING_FOR_ANIM,
        SMOOTHING_LOOKING_TO_ACTION_OR_GOAL,
        SMOOTHING_WAITING_FOR_STOP,
        SMOOTHING_RETURNING_FROM_ANIMATION,
        SMOOTHING_TURN_IN_PLACE_RETURNING_FROM_ANIMATION_UNUSED,
        PLAYING_OTHER_ANIM,
        STATE_COUNT,
    };
    struct StateData {
        StateData() :
            TweenedRotationDelta(NiPoint3::ZERO), TweenedDelta(NiPoint3::ZERO), LastFrameMomentumVectorRotationVelocity(NiPoint3::ZERO),
            eState(static_cast<STATE>(0)), bLastFrameNonAnimatedNoSpeedRotateTowardsDesired(false) {}
        MovementLargeDelta::IdleSelectionData IdleEnums;  // 0x0
        NiPoint3A TweenedRotationDelta;  // 0x10
        NiPoint3A TweenedDelta;  // 0x20
        NiPoint3A LastFrameMomentumVectorRotationVelocity;  // 0x30
        MovementHandlerAgentStandard::STATE eState;  // 0x40
        bool bLastFrameNonAnimatedNoSpeedRotateTowardsDesired;  // 0x44
    };
    MovementHandlerAgentStandard();
    virtual ~MovementHandlerAgentStandard();
    virtual IPipelineStageInterface * GetPipelineStageInterface(const BSFixedString & arStage);
    virtual const BSFixedString & GetAgentType() const;
    static const BSFixedString & QClassAgentType();
    virtual unsigned char GetAgentSaveType() const;
    static unsigned char QClassAgentSaveType();
    virtual const BSFixedString & GetHandlerAgentType() const;
    virtual const BSFixedString & GetTweenerAgentType() const;
    virtual void RegisterWithController(IMovementControllerRegisterInterface & arRegisterInterface);
    virtual void UnregisterWithController();
    virtual void Init(BSPathingStreamRead & arInitStream);
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta & arUpdateData);
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta &);
    virtual void Update(const MovementHandlerOutputDataSmallDelta &, MovementTweenerAgentOutputData &);
    virtual void SaveGame(BSPathingStreamWrite & arStream) const;
    virtual void LoadGame(BSPathingStreamRead & arStream);
    MovementHandlerAgentStandard::STATE QStateEnum() const { return State.eState; }
private:
    bool SelectIdleForMovementParameters(const MovementHandlerUpdateDataSmallDelta & arUpdateDataC, const NiPoint3 & arLastFrameMovementVectorC, const NiPoint3 & arLastFrameRotationSpeedC, const NiPoint3 & arDesiredOrientationDeltaC, const NiPoint3 & arDesiredMovementAngleC, const float & afDesiredSpeedC, const bool abRequestQuickTurnC, MovementLargeDelta::IdleSelectionData & arCalculatedIdleEnum);
    void UpdateCurrentState(const MovementHandlerAgentUpdateDataSmallDelta & arUpdateDataC, const float afCurrentRequestedSpeedC, const float afCurrentAnimationSpeedC, const float aMaxSpeedOnPathC, const bool abMotionDrivenC, const bool abAllowRotationC, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & aspRequestC);
    void UpdateLastFrameMovementDataBasedOnRequestedAnimation(float & arLastFrameMovementSpeed, NiPoint3A & arLastFrameMovementAngle, NiPoint3A & arLastFrameAngularVelocity) const;
    void PerformVectorDampening(const bool abCanStrafeSidewaysC, const bool abCanStrafeBackwardsC, const bool abCanMoveVerticalC, const MovementHandlerUpdateDataSmallDelta & arUpdateData, const NiPoint3A & arLastFrameMovement_WSC, const NiPoint3A & arLastFrameOrientation_WSC, const float & arLastFrameSpeedC, const NiPoint3A & arLastFrameMomentumVectorRotationVelocityC, const NiPoint3A & arLastFrameAngularVelocity, const NiPoint3A & arDesiredMovement_WSC, const NiPoint3A & arDesiredOrientation_WSC, const float & arDesiredSpeedC, MovementVector & arOutMovementVector_WS, NiPoint3A & arOutOrientation_WS);
    MovementHandlerAgentStandard::StateData State;  // 0x30
    IMovementControllerRegisterInterface * pRegisterInterface;  // 0x80
};
