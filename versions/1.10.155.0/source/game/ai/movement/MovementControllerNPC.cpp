#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementmotiondrivencontrol.h"
#include "bspathfinding/imovementqueryanimdeltas.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementcontrollerai.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessageplayidle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/movement/imovementdirectcontrol.h"
#include "game/ai/movement/imovementplannerdirectcontrol.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/ai/movement/movementcontrollernpc.local.h"
#include "game/ai/movement/movementcontrollernpcsetdescriptions.h"
#include "game/ai/movement/movementhandleragentdirectcontrol.h"
#include "game/ai/movement/movementplanneragentdirectcontrol.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesform.h"

extern MEM_CONTEXT etMemContextS;
namespace FixedStrings { extern BSFixedString strSyncForwardState; }
namespace FixedStrings { extern BSFixedString strSyncLocomotionState; }

const BSFixedString IMovementDirectControl::TypeString("IMovementDirectControl");
const BSFixedString IMovementPlannerDirectControl::TypeString("IMovementPlannerDirectControl");

MovementControllerNPC::MovementControllerNPC(Actor *apControlledActor) : MovementControllerAI(apControlledActor ? apControlledActor->GetFormID() : 0) {
    pActor = apControlledActor;
    eMovementType = MT_AI_LAND;
    eQueuedChange = QMTC_NONE;
    bFlying = false;
    bControlsDriven = false;
    bDirectControl = false;
    bPlannerDirectControl = false;
    bSetLoaded = false;
    bFullSetLoaded = false;
    bStaticPath = false;
    bCurrentlyInSmallDeltaUpdate = false;
}

void MovementControllerNPC::SetAnimationDrivenAllowRotation() {
    AutoMemContext tempMemContext(MC_NM_MOVEMENT, false, __FILE__, __LINE__);
    if (bFullSetLoaded) {
        if (bCurrentlyInSmallDeltaUpdate) {
            eQueuedChange = QMTC_ANIMATION_DRIVEN_ALLOW_ROTATION;
        } else if (bControlsDriven) {
            DoSetAnimationDrivenAllowControlsRotation();
        } else if (bDirectControl)
            DoSetAnimationDrivenAllowDirectControlRotation();
        else
            DoSetAnimationDrivenAllowPlannerRotation();
    }
}

bool MovementControllerNPC::GetMotionDriven() const {
    MovementControllerNPC::MOVEMENT_TYPE t = eMovementType;
    if (t == MT_CONTROLS || t == MT_AI_LAND || t == MT_AI_FLIGHT || t == MT_DIRECT_CONTROL || t == MT_PLANNER_CONTROL
        || t == MT_AI_LAND_LOW || t == MT_AI_FLIGHT_LOW || t == MT_AI_STATIC_PATH || t == MT_CONTROLS_WITH_TWEENER)
        return true;
    return false;
}

bool MovementControllerNPC::GetAnimationDriven() const {
    switch (eMovementType) {
    case MT_ANIMATION:
    case MT_AI_LAND_ROT_PLUS_ANIMATION:
    case MT_CONTROLS_ROT_PLUS_ANIMATION:
    case MT_DIRECT_CONTROL_ROT_PLUS_ANIMATION:
        return true;
    }
    return false;
}

bool MovementControllerNPC::GetAllowRotation() const {
    MovementControllerNPC::MOVEMENT_TYPE edx = eMovementType;
    if (!(edx - 4 & 0xFFFFFFFA)) {
        if (edx != MT_PLANNER_CONTROL)
            return true;
    }
    return false;
}

bool MovementControllerNPC::GetGraphDriven() const {
    if (pActor && pActor->IsGraphDriven())
        return true;
    return false;
}

bool MovementControllerNPC::GetAnimationDrivenMotionFeedbackAllowed() const {
    return GetMotionDriven() || (pActor && !pActor->GetFreezeGraphLocomotionChannel());
}

void MovementControllerNPC::SetFlying(bool abFlying) {
    AutoMemContext memContext(MC_NM_MOVEMENT, true, __FILE__, __LINE__);
    if (abFlying != bFlying) {
        bFlying = abFlying;
        if (GetMotionDriven())
            SetMotionDriven();
    }
}

void MovementControllerNPC::DoSetControlsDriven(bool abControlsDriven) {
    if (abControlsDriven != bControlsDriven) {
        FlushIdle();
        bControlsDriven = abControlsDriven;
        if (GetMotionDriven())
            SetMotionDriven();
        else
            SetAnimationDriven();
    }
}

void MovementControllerNPC::SetAIDriven() {
    AutoMemContext memContext(MC_NM_MOVEMENT, true, __FILE__, __LINE__);
    if (bControlsDriven) {
        FlushIdle();
        bControlsDriven = false;
        if (GetMotionDriven())
            SetMotionDriven();
        else
            SetAnimationDriven();
    }
}

void MovementControllerNPC::DoSetMotionDrivenLand() {
    ActiveSetForMotionDrivenActorDescription *pActiveSetForMotionDrivenActorDescription = &ActiveSetForMotionDrivenActorDescription::QInstance();
    unsigned __int64 uiValue = ActivateSet(*pActiveSetForMotionDrivenActorDescription);
    if (!uiValue)
        return;
    eMovementType = MT_AI_LAND;
}

void MovementControllerNPC::DoSetMotionDrivenFlight() {
    ActiveSetForMotionDrivenFlightActorDescription *pActiveSetForMotionDrivenFlightActorDescription = &ActiveSetForMotionDrivenFlightActorDescription::QInstance();
    unsigned __int64 uiValue = ActivateSet(*pActiveSetForMotionDrivenFlightActorDescription);
    if (!uiValue)
        return;
    eMovementType = MT_AI_FLIGHT;
}

void MovementControllerNPC::DoSetNodeFollowing() {
    if (ActivateSet(ActiveSetForNodeFollowingActorDescription::QInstance()))
        eMovementType = MT_NODE_FOLLOWING;
}

void MovementControllerNPC::DoSetDirectControl() {
    ActiveSetForDirectControlActorDescription *pActiveSetForDirectControlActorDescription = &ActiveSetForDirectControlActorDescription::QInstance();
    unsigned __int64 uiValue = ActivateSet(*pActiveSetForDirectControlActorDescription);
    if (!uiValue)
        return;
    eMovementType = MT_DIRECT_CONTROL;
}

void MovementControllerNPC::DoSetPlannerDirectControl() {
    ActiveSetForPlannerDirectControlActorDescription *pActiveSetForPlannerDirectControlActorDescription = &ActiveSetForPlannerDirectControlActorDescription::QInstance();
    unsigned __int64 uiValue = ActivateSet(*pActiveSetForPlannerDirectControlActorDescription);
    if (!uiValue)
        return;
    eMovementType = MT_PLANNER_CONTROL;
}

void MovementControllerNPC::DoSetMotionDrivenLandLow() {
    ActiveSetForMotionDrivenLandLowActorDescription *pActiveSetForMotionDrivenLandLowActorDescription = &ActiveSetForMotionDrivenLandLowActorDescription::QInstance();
    unsigned __int64 uiValue = ActivateSet(*pActiveSetForMotionDrivenLandLowActorDescription);
    if (!uiValue)
        return;
    eMovementType = MT_AI_LAND_LOW;
}

void MovementControllerNPC::DoSetMotionDrivenFlightLow() {
    ActiveSetForMotionDrivenFlightLowActorDescription *pActiveSetForMotionDrivenFlightLowActorDescription = &ActiveSetForMotionDrivenFlightLowActorDescription::QInstance();
    unsigned __int64 uiValue = ActivateSet(*pActiveSetForMotionDrivenFlightLowActorDescription);
    if (!uiValue)
        return;
    eMovementType = MT_AI_FLIGHT_LOW;
}

void MovementControllerNPC::DoSetStaticPathing() {
    if (ActivateSet(ActiveSetForStaticPathDescription::QInstance()))
        eMovementType = MT_AI_STATIC_PATH;
}

void MovementControllerNPC::ForceCurrentMovementType(MovementControllerNPC::MOVEMENT_TYPE aeType) {
    bSetLoaded = false;
    bFullSetLoaded = false;
    switch (aeType) {
    case MT_ANIMATION:
    case MT_CONTROLS:
    case MT_AI_LAND:
    case MT_AI_FLIGHT:
    case MT_AI_LAND_ROT_PLUS_ANIMATION:
    case MT_CONTROLS_ROT_PLUS_ANIMATION:
    case MT_NODE_FOLLOWING:
    case MT_AI_STATIC_PATH:
    case MT_UNUSED_1:
    case MT_UNUSED_2:
    case MT_CONTROLS_WITH_TWEENER:
        OnMoveToHigh();
        break;
    case MT_AI_LAND_LOW:
    case MT_AI_FLIGHT_LOW:
        OnMoveToNotHigh();
        break;
    }
    switch (aeType) {
    case MT_ANIMATION:
        DoSetAnimationDriven();
        break;
    case MT_CONTROLS:
        DoSetMotionDrivenControls();
        break;
    case MT_AI_LAND:
        DoSetMotionDrivenLand();
        break;
    case MT_AI_FLIGHT:
        DoSetMotionDrivenFlight();
        break;
    case MT_AI_LAND_ROT_PLUS_ANIMATION:
        DoSetAnimationDrivenAllowPlannerRotation();
        break;
    case MT_CONTROLS_ROT_PLUS_ANIMATION:
        DoSetAnimationDrivenAllowControlsRotation();
        break;
    case MT_NODE_FOLLOWING:
        DoSetNodeFollowing();
        break;
    case MT_AI_LAND_LOW:
        DoSetMotionDrivenLandLow();
        break;
    case MT_AI_FLIGHT_LOW:
        DoSetMotionDrivenFlightLow();
        break;
    case MT_AI_STATIC_PATH:
        DoSetStaticPathing();
        break;
    case MT_CONTROLS_WITH_TWEENER:
        DoSetMotionDrivenControlsWithTweener();
        break;
    }
}

bool MovementControllerNPC::IsPlayingPathingInterruptibleIdle() const {
    Actor *format = pActor;
    return format && format->IsPlayingPathingInterruptibleIdle();
}

bool MovementControllerNPC::GetAIDriven() const {
    return !bControlsDriven;
}

bool MovementControllerNPC::GetControlsDriven() const {
    return bControlsDriven;
}

bool MovementControllerNPC::GetChannelNameForEnum(IMovementSelectIdle::SYNC_CHANNEL aeChannel, BSFixedString &arOutChannelName) const {
    switch (aeChannel) {
    case IMovementSelectIdle::SYNC_DIRECTION:
        arOutChannelName = FixedStrings::strSyncForwardState;
        return true;
    case IMovementSelectIdle::SYNC_IDLE_LOCOMOTION:
        arOutChannelName = FixedStrings::strSyncLocomotionState;
        return true;
    }
    return false;
}

namespace {

LoadAgent::LoadAgent(MovementControllerAI &arController) : rController(arController) {}

SaveAgent::SaveAgent(BSPathingStreamWrite &arWriteBuffer) : rWriteBuffer(arWriteBuffer) {}

LoadArbiter::LoadArbiter(MovementControllerAI &arController) : rController(arController) {}

SaveArbiter::SaveArbiter(BSPathingStreamWrite &arWriteBuffer) : rWriteBuffer(arWriteBuffer) {}

}  // namespace

void MovementControllerNPC::SetMovementDirection(const NiPoint3 &arDirectionEuler) {
    SetDirectControl();
    BSTSmartPointer<MovementAgent> spdirectControl;
    if (GetMovementAgent(MovementHandlerAgentDirectControl::QClassAgentType(), spdirectControl))
        static_cast<MovementHandlerAgentDirectControl *>(spdirectControl.GetPtr())->SetMovementDirection(arDirectionEuler);
}

void MovementControllerNPC::SetMovementSpeed(float afSpeedMult) {
    SetDirectControl();
    BSTSmartPointer<MovementAgent> spdirectControl;
    if (GetMovementAgent(MovementHandlerAgentDirectControl::QClassAgentType(), spdirectControl))
        static_cast<MovementHandlerAgentDirectControl *>(spdirectControl.GetPtr())->SetMovementSpeed(afSpeedMult);
}

void MovementControllerNPC::SetMovementRotationSpeed(const NiPoint3 &arRotationSpeedMult) {
    SetDirectControl();
    BSTSmartPointer<MovementAgent> spdirectControl;
    if (GetMovementAgent(MovementHandlerAgentDirectControl::QClassAgentType(), spdirectControl))
        static_cast<MovementHandlerAgentDirectControl *>(spdirectControl.GetPtr())->SetRotationSpeed(arRotationSpeedMult);
}

void MovementControllerNPC::RampToMovementDirection(const NiPoint3 &arDirectionEuler, float afTime) {
    SetDirectControl();
    BSTSmartPointer<MovementAgent> spdirectControl;
    if (GetMovementAgent(MovementHandlerAgentDirectControl::QClassAgentType(), spdirectControl))
        static_cast<MovementHandlerAgentDirectControl *>(spdirectControl.GetPtr())->RampToMovementDirection(arDirectionEuler, afTime);
}

void MovementControllerNPC::RampToMovementSpeed(float afSpeedMult, float afTime) {
    SetDirectControl();
    BSTSmartPointer<MovementAgent> spdirectControl;
    if (GetMovementAgent(MovementHandlerAgentDirectControl::QClassAgentType(), spdirectControl))
        static_cast<MovementHandlerAgentDirectControl *>(spdirectControl.GetPtr())->RampToMovementSpeed(afSpeedMult, afTime);
}

void MovementControllerNPC::RampToRotationSpeed(const NiPoint3 &arRotationSpeedMult, float afTime) {
    SetDirectControl();
    BSTSmartPointer<MovementAgent> spdirectControl;
    if (GetMovementAgent(MovementHandlerAgentDirectControl::QClassAgentType(), spdirectControl))
        static_cast<MovementHandlerAgentDirectControl *>(spdirectControl.GetPtr())->RampToRotationSpeed(arRotationSpeedMult, afTime);
}

void MovementControllerNPC::SetTargetDirection(const NiPoint3 &arDirectionEuler) {
    SetPlannerDirectControl();
    BSTSmartPointer<MovementAgent> spplannerDirectControl;
    if (GetMovementAgent(MovementPlannerAgentDirectControl::QClassAgentType(), spplannerDirectControl))
        static_cast<MovementPlannerAgentDirectControl *>(spplannerDirectControl.GetPtr())->SetTargetDirection(arDirectionEuler);
}

void MovementControllerNPC::SetTargetSpeed(float afSpeedMult) {
    SetPlannerDirectControl();
    BSTSmartPointer<MovementAgent> spplannerDirectControl;
    if (GetMovementAgent(MovementPlannerAgentDirectControl::QClassAgentType(), spplannerDirectControl))
        static_cast<MovementPlannerAgentDirectControl *>(spplannerDirectControl.GetPtr())->SetTargetSpeed(afSpeedMult);
}

void MovementControllerNPC::SetStaticPathingState(bool abStaticPath) {
    if (bStaticPath != abStaticPath) {
        bStaticPath = abStaticPath;
        if (GetMotionDriven())
            SetMotionDriven();
        else if (GetAnimationDriven()) {
            if (GetAllowRotation())
                SetAnimationDrivenAllowRotation();
            else
                SetAnimationDriven();
        }
    }
}

void MovementControllerNPC::ResetCurrentMovementType() {
    if (GetMotionDriven())
        SetMotionDriven();
    else if (GetAnimationDriven()) {
        if (GetAllowRotation())
            SetAnimationDrivenAllowRotation();
        else
            SetAnimationDriven();
    }
}

void MovementControllerNPC::PreUpdateSmallDelta() {
    bCurrentlyInSmallDeltaUpdate = true;
}

void MovementControllerNPC::PostUpdateSmallDelta() {
    bCurrentlyInSmallDeltaUpdate = false;
    switch (eQueuedChange) {
    case QMTC_NONE:
        eQueuedChange = QMTC_NONE;
        break;
    case QMTC_MOTION_DRIVEN:
        SetMotionDriven();
        eQueuedChange = QMTC_NONE;
        break;
    case QMTC_ANIMATION_DRIVEN:
        SetAnimationDriven();
        eQueuedChange = QMTC_NONE;
        break;
    case QMTC_ANIMATION_DRIVEN_ALLOW_ROTATION:
        SetAnimationDrivenAllowRotation();
        eQueuedChange = QMTC_NONE;
        break;
    default:
        eQueuedChange = QMTC_NONE;
        break;
    }
}

OptWarpToMessage::OptWarpToMessage() : Angle(NiPoint3::ZERO), uiMessageCount(0) {}

OptWarpToMessage::OptWarpToMessage(const BSPathingLocation &arLocation, const NiPoint3 &arAngle, unsigned int auiMessageCount) :
                                   Location(arLocation), Angle(arAngle), uiMessageCount(auiMessageCount) {}

void MovementControllerNPC::PostWarpToMessage(const BSPathingLocation &arLocation, const NiPoint3 &arEulerAngles) {
    BSAutoLock<BSSpinLock> autoLock(MessageLock);
    WarpToMessagesA.Add<BSPathingLocation const &, NiPoint3 const &, unsigned int>(arLocation, arEulerAngles, spMessagesA.QSize());
}

void MovementControllerNPC::SendMessageA(const MovementMessage &arMessage) {
    BSAutoLock<BSSpinLock> autoLock(MessageLock);
    if (pActor)
        pActor->ProcessMessage(arMessage);
}

BSContainer::ForEachResult MovementControllerNPC::ProcessMessage(const MovementMessage &arMessage) {
    return pActor->ProcessMessage(arMessage);
}

bool MovementControllerNPC::GetLastAnimDeltas(NiPoint3 &arOutDelta, NiPoint3 &arOutRotationDelta) const {
    return GetGraphMovementDelta(arOutDelta) && GetGraphRotationDelta(arOutRotationDelta);
}

bool MovementControllerNPC::GetGraphRotationDelta(NiPoint3 &arOutRotationDelta) const {
    arOutRotationDelta = NiPoint3::ZERO;
    AIProcess *pprocess = pActor->GetCurrentAIProcess();
    bool bret = pprocess ? true : false;
    if (bret)
        arOutRotationDelta = pprocess->QAnimationGraphAngleMod();
    return bret;
}
