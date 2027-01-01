#pragma once
#include "bssystem/bsfixedstring.h"
#include "bscore/bstarray.h"
#include "bspathfinding/movementplanneragentreturndata.h"
#include "bspathfinding/movementhandlerupdatedata.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "bspathfinding/movementmodifiers.h"
#include "bspathfinding/movementtweenerdata.h"
#include "bspathfinding/movementtypes.h"
#include "bspathfinding/movementupdatedata.h"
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
    SmallDeltaPlannerOutputData() {}
    SmallDeltaPlannerOutputData(const SmallDeltaPlannerOutputData &arData)
        : Translation(arData.Translation), Angle(arData.Angle), spParameters(arData.spParameters) {}
    SmallDeltaPlannerOutputData &operator=(const SmallDeltaPlannerOutputData &arData) {
        Translation = arData.Translation;
        Angle = arData.Angle;
        spParameters = arData.spParameters;
        return *this;
    }
    SmallDeltaPlannerOutputData(const MovementPlannerAgentReturnDataSmallDelta &arGameData)
        : Translation(arGameData.Translation), Angle(arGameData.Angle), spParameters(arGameData.spParameters) {}
    SmallDeltaPlannerOutputData &operator=(const MovementPlannerAgentReturnDataSmallDelta &arGameData) {
        Translation = arGameData.Translation;
        Angle = arGameData.Angle;
        spParameters = arGameData.spParameters;
        return *this;
    }
    WeightedModifier<MovementVector> Translation;
    WeightedModifier<NiPoint3> Angle;
    WeightedModifier<BSTSmartPointer<IMovementParameters> > spParameters;
};

struct SmallDeltaHandlerUpdateData {
    SmallDeltaHandlerUpdateData()
        : Angle(NiPoint3::ZERO), fTimeDelta(0.0f), fMaxAcceleration(0.0f), fMaxDeceleration(0.0f), fMaxRotationSpeed(0.0f),
          fPredictedGoalPathingDistance(0.0f), fPredictedGoalSpeedAtGoal(0.0f), fDistanceUntilAction(0.0f),
          fRequestedSpeedAtAction(0.0f), bValidGoalData(false), bPredictedGoalSoftGoalRadius(false), bValidActionData(false) {}
    SmallDeltaHandlerUpdateData(const SmallDeltaHandlerUpdateData &arData)
        : Translation(arData.Translation), Angle(arData.Angle), fTimeDelta(arData.fTimeDelta), fMaxAcceleration(arData.fMaxAcceleration),
          fMaxDeceleration(arData.fMaxDeceleration), fMaxRotationSpeed(arData.fMaxRotationSpeed),
          fPredictedGoalPathingDistance(arData.fPredictedGoalPathingDistance),
          fPredictedGoalSpeedAtGoal(arData.fPredictedGoalSpeedAtGoal), fDistanceUntilAction(arData.fDistanceUntilAction),
          fRequestedSpeedAtAction(arData.fRequestedSpeedAtAction), bValidGoalData(arData.bValidGoalData),
          bPredictedGoalSoftGoalRadius(arData.bPredictedGoalSoftGoalRadius), bValidActionData(arData.bValidActionData) {}
    SmallDeltaHandlerUpdateData &operator=(const SmallDeltaHandlerUpdateData &arData) {
        Translation = arData.Translation;
        Angle = arData.Angle;
        fTimeDelta = arData.fTimeDelta;
        fMaxAcceleration = arData.fMaxAcceleration;
        fMaxDeceleration = arData.fMaxDeceleration;
        fMaxRotationSpeed = arData.fMaxRotationSpeed;
        fPredictedGoalPathingDistance = arData.fPredictedGoalPathingDistance;
        fPredictedGoalSpeedAtGoal = arData.fPredictedGoalSpeedAtGoal;
        fDistanceUntilAction = arData.fDistanceUntilAction;
        fRequestedSpeedAtAction = arData.fRequestedSpeedAtAction;
        bValidGoalData = arData.bValidGoalData;
        bPredictedGoalSoftGoalRadius = arData.bPredictedGoalSoftGoalRadius;
        bValidActionData = arData.bValidActionData;
        return *this;
    }
    SmallDeltaHandlerUpdateData(const MovementHandlerUpdateDataSmallDelta &arGameData)
        : Translation(arGameData.Translation), Angle(arGameData.Angle), fTimeDelta(arGameData.fTimeDelta),
          fMaxAcceleration(arGameData.fMaxAcceleration), fMaxDeceleration(arGameData.fMaxDeceleration),
          fMaxRotationSpeed(arGameData.MaxRotationSpeed.z), fPredictedGoalPathingDistance(arGameData.fPredictedGoalPathingDistance),
          fPredictedGoalSpeedAtGoal(arGameData.fPredictedGoalSpeedAtGoal), fDistanceUntilAction(arGameData.fDistanceUntilAction),
          fRequestedSpeedAtAction(arGameData.fRequestedSpeedAtAction), bValidGoalData(arGameData.bValidGoalData),
          bPredictedGoalSoftGoalRadius(arGameData.bPredictedGoalSoftGoalRadius), bValidActionData(arGameData.bValidActionData) {}
    SmallDeltaHandlerUpdateData &operator=(const MovementHandlerUpdateDataSmallDelta &arGameData) {
        Translation = arGameData.Translation;
        Angle = arGameData.Angle;
        fTimeDelta = arGameData.fTimeDelta;
        fMaxAcceleration = arGameData.fMaxAcceleration;
        fMaxDeceleration = arGameData.fMaxDeceleration;
        fMaxRotationSpeed = arGameData.MaxRotationSpeed.z;
        fPredictedGoalPathingDistance = arGameData.fPredictedGoalPathingDistance;
        fPredictedGoalSpeedAtGoal = arGameData.fPredictedGoalSpeedAtGoal;
        fDistanceUntilAction = arGameData.fDistanceUntilAction;
        fRequestedSpeedAtAction = arGameData.fRequestedSpeedAtAction;
        bValidGoalData = arGameData.bValidGoalData;
        bPredictedGoalSoftGoalRadius = arGameData.bPredictedGoalSoftGoalRadius;
        bValidActionData = arGameData.bValidActionData;
        return *this;
    }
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
    SmallDeltaHandlerOutputData()
        : MovementRotation(NiPoint3::ZERO), fMovementSpeed(0.0f), RotationSpeed(NiPoint3::ZERO) {}
    SmallDeltaHandlerOutputData(const SmallDeltaHandlerOutputData &arData)
        : MovementRotation(arData.MovementRotation), fMovementSpeed(arData.fMovementSpeed), RotationSpeed(arData.RotationSpeed) {}
    SmallDeltaHandlerOutputData &operator=(const SmallDeltaHandlerOutputData &arData) {
        MovementRotation = arData.MovementRotation;
        fMovementSpeed = arData.fMovementSpeed;
        RotationSpeed = arData.RotationSpeed;
        return *this;
    }
    SmallDeltaHandlerOutputData(const MovementHandlerOutputDataSmallDelta &arGameData)
        : MovementRotation(arGameData.MovementRotation), fMovementSpeed(arGameData.fMovementSpeed),
          RotationSpeed(arGameData.RotationSpeed) {}
    SmallDeltaHandlerOutputData &operator=(const MovementHandlerOutputDataSmallDelta &arGameData) {
        MovementRotation = arGameData.MovementRotation;
        fMovementSpeed = arGameData.fMovementSpeed;
        RotationSpeed = arGameData.RotationSpeed;
        return *this;
    }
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
    MovementUpdateStoredData() {}
    const MovementUpdateStoredData &operator=(const MovementUpdateDataSmallDelta &arUpdateData) {
        HandlerUpdateData = arUpdateData.QHandlerUpdateData();
        HandlerOutputData = arUpdateData.QHandlerOutputData();
        TweenerOutputData = arUpdateData.QTweenerOutputData();
        return *this;
    }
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
    PathingRequestData() : eState(INVALID) {}
    void Clear();
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
    PathingRequestData::STATE eState;
};

struct SmallDeltaTweenerAgentOutputData {
    SmallDeltaTweenerAgentOutputData()
        : Velocity(NiPoint3::ZERO), RotationSpeed(NiPoint3::ZERO) {}
    SmallDeltaTweenerAgentOutputData(const SmallDeltaTweenerAgentOutputData &arData)
        : Velocity(arData.Velocity), RotationSpeed(arData.RotationSpeed) {}
    SmallDeltaTweenerAgentOutputData &operator=(const SmallDeltaTweenerAgentOutputData &arData) {
        Velocity = arData.Velocity;
        RotationSpeed = arData.RotationSpeed;
        return *this;
    }
    SmallDeltaTweenerAgentOutputData(const MovementTweenerAgentOutputData &arGameData);
    SmallDeltaTweenerAgentOutputData &operator=(const MovementTweenerAgentOutputData &arGameData);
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
