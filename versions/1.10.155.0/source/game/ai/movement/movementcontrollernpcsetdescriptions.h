#pragma once
#include "bscore/bstsingleton.h"
#include "bspathfinding/movementcontrollerdescription.h"

class ActiveSetForAnimationDrivenAllowControlsRotationActorDescription;
class ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription;
class ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription;
class ActiveSetForDirectControlActorDescription;
class ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription;
class ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription;
class ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription;
class ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription;
class ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription;
class ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription;
class ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription;
class ActiveSetForMotionDrivenActorDescription;
class ActiveSetForMotionDrivenControlsActorDescription;
class ActiveSetForMotionDrivenControlsWithTweenerActorDescription;
class ActiveSetForMotionDrivenFlightActorDescription;
class ActiveSetForMotionDrivenFlightLowActorDescription;
class ActiveSetForMotionDrivenLandLowActorDescription;
class ActiveSetForNodeFollowingActorDescription;
class ActiveSetForPlannerDirectControlActorDescription;
class ActiveSetForStaticPathDescription;
class LoadedSetForHighActorDescription;
class LoadedSetForHighActorWithFlightDescription;
class LoadedSetForLowActorDescription;
class LoadedSetForLowActorWithFlightDescription;
struct MovementControllerSetDescriptions;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class LoadedSetForHighActorDescription : public MovementControllerLoadedSetDescription, public BSTSingletonExplicit<LoadedSetForHighActorDescription> {
public:
    LoadedSetForHighActorDescription();
};

class LoadedSetForHighActorWithFlightDescription : public MovementControllerLoadedSetDescription, public BSTSingletonExplicit<LoadedSetForHighActorWithFlightDescription> {
public:
    LoadedSetForHighActorWithFlightDescription();
};

class LoadedSetForLowActorDescription : public MovementControllerLoadedSetDescription, public BSTSingletonExplicit<LoadedSetForLowActorDescription> {
public:
    LoadedSetForLowActorDescription();
};

class LoadedSetForLowActorWithFlightDescription : public MovementControllerLoadedSetDescription, public BSTSingletonExplicit<LoadedSetForLowActorWithFlightDescription> {
public:
    LoadedSetForLowActorWithFlightDescription();
};

class ActiveSetForMotionDrivenActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForMotionDrivenActorDescription> {
public:
    ActiveSetForMotionDrivenActorDescription();
private:
    char HandlerInitBuffer[256];  // 0x520
    char ActorAvoiderInitBuffer[8];  // 0x620
    char ActorStateInitBuffer[8];  // 0x628
    char PathFollowerInitBuffer[8];  // 0x630
    char SprintActionTriggerBuffer[8];  // 0x638
    char MovementHandlerStandardBuffer[8];  // 0x640
};

class ActiveSetForMotionDrivenFlightActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForMotionDrivenFlightActorDescription> {
public:
    ActiveSetForMotionDrivenFlightActorDescription();
private:
    char HandlerInitBuffer[256];  // 0x520
};

class ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription> {
public:
    ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription();
private:
    char HandlerInitBuffer[256];  // 0x520
    char ActorAvoiderInitBuffer[8];  // 0x620
    char ActorStateInitBuffer[8];  // 0x628
    char SprintActionTriggerBuffer[8];  // 0x630
    char TweenerInitBuffer[8];  // 0x638
};

class ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription> {
public:
    ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription();
private:
    char HandlerInitBuffer[256];  // 0x520
    char ActorAvoiderInitBuffer[8];  // 0x620
    char ActorStateInitBuffer[8];  // 0x628
    char SprintActionTriggerBuffer[8];  // 0x630
    char TweenerInitBuffer[8];  // 0x638
};

class ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription> {
public:
    ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription();
private:
    char HandlerInitBuffer[256];  // 0x520
    char ActorAvoiderInitBuffer[8];  // 0x620
    char ActorStateInitBuffer[8];  // 0x628
    char SprintActionTriggerBuffer[8];  // 0x630
};

class ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription> {
public:
    ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription();
private:
    char HandlerInitBuffer[256];  // 0x520
    char PlayerControlsInitBuffer[8];  // 0x620
};

class ActiveSetForNodeFollowingActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForNodeFollowingActorDescription> {
public:
    ActiveSetForNodeFollowingActorDescription();
private:
    char HandlerInitBuffer[256];  // 0x520
};

class ActiveSetForDirectControlActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForDirectControlActorDescription> {
public:
    ActiveSetForDirectControlActorDescription();
private:
    char HandlerInitBuffer[256];  // 0x520
};

class ActiveSetForPlannerDirectControlActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForPlannerDirectControlActorDescription> {
public:
    ActiveSetForPlannerDirectControlActorDescription();
private:
    char HandlerInitBuffer[256];  // 0x520
    char SprintActionTriggerBuffer[8];  // 0x620
    char MovementHandlerStandardBuffer[8];  // 0x628
};

class ActiveSetForMotionDrivenControlsActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForMotionDrivenControlsActorDescription> {
public:
    ActiveSetForMotionDrivenControlsActorDescription();
private:
    char HandlerInitBuffer[256];  // 0x520
    char PlayerControlsInitBuffer[8];  // 0x620
};

class ActiveSetForMotionDrivenControlsWithTweenerActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForMotionDrivenControlsWithTweenerActorDescription> {
public:
    ActiveSetForMotionDrivenControlsWithTweenerActorDescription();
private:
    char HandlerInitBuffer[256];  // 0x520
    char PlayerControlsInitBuffer[8];  // 0x620
};

class ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription> {
public:
    ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription();
private:
    char HandlerInitBuffer[256];  // 0x520
    char ActorAvoiderInitBuffer[8];  // 0x620
    char ActorStateInitBuffer[8];  // 0x628
    char PathFollowerInitBuffer[8];  // 0x630
    char SprintActionTriggerBuffer[8];  // 0x638
    char MovementHandlerStandardBuffer[8];  // 0x640
};

class ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription> {
public:
    ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription();
private:
    char HandlerInitBuffer[256];  // 0x520
    char ActorAvoiderInitBuffer[8];  // 0x620
    char ActorStateInitBuffer[8];  // 0x628
    char PathFollowerInitBuffer[8];  // 0x630
    char SprintActionTriggerBuffer[8];  // 0x638
    char MovementHandlerStandardBuffer[8];  // 0x640
};

class ActiveSetForAnimationDrivenAllowControlsRotationActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowControlsRotationActorDescription> {
public:
    ActiveSetForAnimationDrivenAllowControlsRotationActorDescription();
private:
    char HandlerInitBuffer[256];  // 0x520
    char PlayerControlsInitBuffer[8];  // 0x620
};

class ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription> {
public:
    ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription();
private:
    char HandlerInitBuffer[256];  // 0x520
    char PlayerControlsInitBuffer[8];  // 0x620
};

class ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription> {
public:
    ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription();
private:
    char HandlerInitBuffer[256];  // 0x520
};

class ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription> {
public:
    ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription();
private:
    char HandlerInitBuffer[256];  // 0x520
};

class ActiveSetForMotionDrivenLandLowActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForMotionDrivenLandLowActorDescription> {
public:
    ActiveSetForMotionDrivenLandLowActorDescription();
};

class ActiveSetForMotionDrivenFlightLowActorDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForMotionDrivenFlightLowActorDescription> {
public:
    ActiveSetForMotionDrivenFlightLowActorDescription();
};

class ActiveSetForStaticPathDescription : public MovementControllerActiveSetDescription, public BSTSingletonExplicit<ActiveSetForStaticPathDescription> {
public:
    ActiveSetForStaticPathDescription();
private:
    char HandlerInitBuffer[256];  // 0x520
    char PathFollowerInitBuffer[8];  // 0x620
    char MovementHandlerStandardBuffer[8];  // 0x628
};

struct MovementControllerSetDescriptions : public BSTSingletonSDM<MovementControllerSetDescriptions, BSTSingletonSDMOpStaticBuffer>, private LoadedSetForHighActorDescription, private LoadedSetForHighActorWithFlightDescription, private LoadedSetForLowActorDescription, private LoadedSetForLowActorWithFlightDescription, private ActiveSetForMotionDrivenActorDescription, private ActiveSetForMotionDrivenFlightActorDescription, private ActiveSetForGraphDrivenAnimationDrivenTargetPosAndVelTweenerActorDescription, private ActiveSetForGraphDrivenAnimationDrivenUpdateToFaceTargetDescription, private ActiveSetForGraphDrivenAnimationDrivenFixedDeltaTweenerActorDescription, private ActiveSetForGraphDrivenAnimationDrivenActorWithControlsDescription, private ActiveSetForNodeFollowingActorDescription, private ActiveSetForDirectControlActorDescription, private ActiveSetForPlannerDirectControlActorDescription, private ActiveSetForMotionDrivenControlsActorDescription, private ActiveSetForMotionDrivenControlsWithTweenerActorDescription, private ActiveSetForAnimationDrivenAllowPlannerRotationActorDescription, private ActiveSetForGraphDrivenAnimationDrivenAllowPlannerRotationActorDescription, private ActiveSetForAnimationDrivenAllowControlsRotationActorDescription, private ActiveSetForGraphDrivenAnimationDrivenAllowControlsRotationActorDescription, private ActiveSetForAnimationDrivenAllowDirectControlRotationActorDescription, private ActiveSetForGraphDrivenAnimationDrivenAllowDirectControlRotationActorDescription, private ActiveSetForMotionDrivenLandLowActorDescription, private ActiveSetForMotionDrivenFlightLowActorDescription, private ActiveSetForStaticPathDescription {
};
