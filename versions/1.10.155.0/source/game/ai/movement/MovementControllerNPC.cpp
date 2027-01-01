#include "bscore/bscoretypes.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementselectidle.h"
#include "bspathfinding/movementcontrollerai.h"
#include "bspathfinding/movementmessage.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/ai/movement/movementcontrollernpc.local.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

extern MEM_CONTEXT etMemContextS;
namespace FixedStrings { extern BSFixedString strSyncForwardState; }
namespace FixedStrings { extern BSFixedString strSyncLocomotionState; }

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

OptWarpToMessage::OptWarpToMessage() : Angle(NiPoint3::ZERO), uiMessageCount(0) {}

OptWarpToMessage::OptWarpToMessage(const BSPathingLocation &arLocation, const NiPoint3 &arAngle, unsigned int auiMessageCount) :
                                   Location(arLocation), Angle(arAngle), uiMessageCount(auiMessageCount) {}

BSContainer::ForEachResult MovementControllerNPC::ProcessMessage(const MovementMessage &arMessage) {
    return pActor->ProcessMessage(arMessage);
}
