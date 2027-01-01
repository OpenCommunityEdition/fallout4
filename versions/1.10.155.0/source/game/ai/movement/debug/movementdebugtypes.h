#pragma once
#include "bssystem/bsfixedstring.h"
#include "bscore/bstarray.h"
#include "bspathfinding/movementmodifiers.h"
#include "bspathfinding/movementtweenerdata.h"
#include "bspathfinding/movementtypes.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSPathingRequest;
class BSPathingSolution;
class BSTArrayHeapAllocator;
class IMovementParameters;
class MovementNode;
class MovementNodeQueue;
class MovementPlannerAgentReturnDataSmallDelta;
class MovementVector;
class NiPoint3;
struct MovementHandlerOutputDataSmallDelta;
struct MovementHandlerUpdateDataSmallDelta;
struct MovementPlannerPredictedNodes;
struct MovementTweenerAgentOutputData;
struct MovementUpdateDataSmallDelta;
struct MovementUpdateStoredData;
struct SmallDeltaHandlerOutputData;
struct SmallDeltaHandlerUpdateData;
struct SmallDeltaPlannerOutputData;
struct SmallDeltaTweenerAgentOutputData;

struct SmallDeltaPlannerOutputData {
    SmallDeltaPlannerOutputData(const MovementPlannerAgentReturnDataSmallDelta &arData);
    SmallDeltaPlannerOutputData(const SmallDeltaPlannerOutputData &arData);
    SmallDeltaPlannerOutputData();
    SmallDeltaPlannerOutputData &operator=(const MovementPlannerAgentReturnDataSmallDelta &arData);
    SmallDeltaPlannerOutputData &operator=(const SmallDeltaPlannerOutputData &arData);
    WeightedModifier<MovementVector> Translation;
    WeightedModifier<NiPoint3> Angle;
    WeightedModifier<BSTSmartPointer<IMovementParameters> > spParameters;
};

struct SmallDeltaHandlerUpdateData {
    SmallDeltaHandlerUpdateData(const MovementHandlerUpdateDataSmallDelta &arData);
    SmallDeltaHandlerUpdateData(const SmallDeltaHandlerUpdateData &arData);
    SmallDeltaHandlerUpdateData();
    SmallDeltaHandlerUpdateData &operator=(const MovementHandlerUpdateDataSmallDelta &arData);
    SmallDeltaHandlerUpdateData &operator=(const SmallDeltaHandlerUpdateData &arData);
    MovementVector Translation;
    NiPoint3 Angle;
    float fTimeDelta;
    float fMaxAcceleration;
    float fMaxDeceleration;
    float fMaxRotationSpeed;
    float fPredictedGoalPathingDistance;
    float fPredictedGoalSpeedAtGoal;
    float fDistanceUntilAction;
    float fRequestedSpeedAtAction;
    bool bValidGoalData;
    bool bPredictedGoalSoftGoalRadius;
    bool bValidActionData;
};

struct SmallDeltaHandlerOutputData {
    SmallDeltaHandlerOutputData(const MovementHandlerOutputDataSmallDelta &arData);
    SmallDeltaHandlerOutputData(const SmallDeltaHandlerOutputData &arData);
    SmallDeltaHandlerOutputData();
    SmallDeltaHandlerOutputData &operator=(const MovementHandlerOutputDataSmallDelta &arData);
    SmallDeltaHandlerOutputData &operator=(const SmallDeltaHandlerOutputData &arData);
    NiPoint3 MovementRotation;
    float fMovementSpeed;
    NiPoint3 RotationSpeed;
};

struct MovementPlannerPredictedNodes {
    MovementPlannerPredictedNodes(const MovementNodeQueue &);
    MovementPlannerPredictedNodes(const MovementPlannerPredictedNodes &);
    MovementPlannerPredictedNodes();
    const MovementPlannerPredictedNodes &operator=(const MovementNodeQueue &);
    const MovementPlannerPredictedNodes &operator=(const MovementPlannerPredictedNodes &);
    BSTArray<BSTSmartPointer<MovementNode> > spNodesA;
};

struct MovementUpdateStoredData {
    MovementUpdateStoredData(const MovementUpdateDataSmallDelta &);
    MovementUpdateStoredData(const MovementUpdateStoredData &);
    MovementUpdateStoredData();
    const MovementUpdateStoredData &operator=(const MovementUpdateDataSmallDelta &arUpdateData);
    const MovementUpdateStoredData &operator=(const MovementUpdateStoredData &arUpdateData);
    SmallDeltaHandlerUpdateData HandlerUpdateData;
    SmallDeltaHandlerOutputData HandlerOutputData;
    MovementTweenerOutputData TweenerOutputData;
};

struct PathingRequestData {
    enum STATE {
        INVALID = -1,
        BUILDING,
        SUCCESS,
        FAILED,
    };
    PathingRequestData();
    void Clear();
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
    PathingRequestData::STATE eState;
};

struct SmallDeltaTweenerAgentOutputData {
    SmallDeltaTweenerAgentOutputData(const MovementTweenerAgentOutputData &arGameData);
    SmallDeltaTweenerAgentOutputData(const SmallDeltaTweenerAgentOutputData &arGameData);
    SmallDeltaTweenerAgentOutputData();
    SmallDeltaTweenerAgentOutputData &operator=(const MovementTweenerAgentOutputData &arGameData);
    SmallDeltaTweenerAgentOutputData &operator=(const SmallDeltaTweenerAgentOutputData &arGameData);
    NiPoint3 Velocity;
    NiPoint3 RotationSpeed;
};

// The names of the viewers for movement data.
namespace MovementDebugViewers {

extern const BSFixedString NPCControllerStateType;
extern const BSFixedString PathManagerStateType;
extern const BSFixedString PathManagerViewerType;
extern const BSFixedString PlannerViewerType;
extern const BSFixedString PathFollowerViewerType;
extern const BSFixedString PathFollowerFlightViewerType;
extern const BSFixedString StaticAvoiderViewerType;
extern const BSFixedString ActorAvoiderViewerType;
extern const BSFixedString PathManagerAgentOutputType;
extern const BSFixedString PlannerAgentOutputType;
extern const BSFixedString HandlerAgentOutputType;
extern const BSFixedString TweenerAgentOutputType;
extern const BSFixedString NodeQueueViewerType;
extern const BSFixedString PathingRequestType;
extern const BSFixedString PathingRequestInfoType;
extern const BSFixedString MaxSpeedViewerType;
extern const BSFixedString PathBuilderMessagesType;
extern const BSFixedString PlayerControlsType;
extern const BSFixedString PathingRequestArrayType;
extern const BSFixedString SprintActionAgentOutputType;
extern const BSFixedString PathingSolutionType;

}  // namespace MovementDebugViewers
