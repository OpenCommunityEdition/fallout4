#include "bscore/bscoremath.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/movementparameters.h"
#include "game/ai/actor.h"
#include "game/ai/movement/actormover.h"
#include "game/ai/movement/movementparametersfixed.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

extern SettingT<GameSettingCollection> fDefaultAngleTolerance;

SettingT<GameSettingCollection> fPathPointZDistanceAllowance("fPathPointZDistanceAllowance", 10.0f);
SettingT<GameSettingCollection> fPathPointTurningSpeed("fPathPointTurningSpeed", 10.0f);
SettingT<INISettingCollection> fINITurnSpeedScale("fAITurnSpeedScale:Pathfinding", 1.5f);
SettingT<INISettingCollection> fINICombatTurnSpeedScale("fAICombatTurnSpeedScale:Pathfinding", 2.5f);

namespace {

AutoRegisterSmartPtrDerivedPathingType<MovementParametersFixed, IMovementParameters, 64> autoRegisterMovementParametersFixed(MovementParametersFixed::GetClassType());

}  // namespace

ActorMover::ActorMover(Actor *apActor) {
    pActor = apActor;
}

ActorMover::~ActorMover() {}

bool ActorMover::SetGoal(TESObjectREFR *apReference, float afTargetRadius, BSPathingAvoidNodeArray *apAvoidNodes) {
    TESObjectCELL *node;
    bool flag;
    TESWorldSpace *item;
    node = apReference->GetParentCell();
    item = apReference->GetWorldSpace();
    flag = SetGoal(apReference->GetLocationOnReference(), node, item, afTargetRadius, apAvoidNodes);
    return flag;
}

bool ActorMover::SetGoalAndAngle(TESObjectREFR *apReference, float afTargetRadius, float afTargetAngleTolerance,
    BSPathingAvoidNodeArray *apAvoidNodes) {
    return SetGoalAndAngle(apReference->GetLocationOnReference(), apReference->GetParentCell(), apReference->GetWorldSpace(),
        apReference->GetAngleOnReference().z, afTargetRadius, afTargetAngleTolerance, apAvoidNodes);
}

void ActorMover::SetLookAtTarget(const NiPoint3 &arPoint, float afTolerance, float afNormalizedRotationSpeed,
    float afNormalizedRotationAcceleration) {
    if (afTolerance == 1.1754944e-38f) {
        if (pActor->GetVisualsRace())
            afTolerance = DEG_TO_RAD * pActor->GetVisualsRace()->QAngleTolerance();
        else
            afTolerance = fDefaultAngleTolerance.uValue.f;
    }
    SetLookAtTarget(arPoint, afTolerance, afTolerance, afNormalizedRotationSpeed, afNormalizedRotationAcceleration);
}

const Actor *ActorMover::GetActor() const {
    return pActor;
}
