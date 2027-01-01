#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/ipathfolloweraction.h"
#include "bspathfinding/ipathfollowerstate.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessagejump.h"
#include "bssystem/bstsmartpointer.h"

namespace {

SettingT<INISettingCollection> fDropDownLedgeMaxXYJumpDistance("fDropDownLedgeMaxXYJumpDistance:Pathfinding", 150.0f);

}  // namespace

MovementMessageJump::MovementMessageJump() : fJumpHeight(0.0f) {}

MovementMessageJump::MovementMessageJump(float afJumpHeight) : fJumpHeight(afJumpHeight) {}

MovementMessageJump::MovementMessageJump(float afJumpHeight, bool abClampJumpDistance) : fJumpHeight(afJumpHeight),
                                         ClampJumpDistance(abClampJumpDistance) {}

MovementMessageJump::~MovementMessageJump() {}

IPathFollowerAction *MovementMessageJump::GetPathFollowerActionInterface() {
    if (this)
        return this;
    return 0;
}

bool MovementMessageJump::Prepare(const PathFollowerStateUpdateData &arUpdateData, PathFollowerActionPrepareData &arOutPrepareData) {
    arOutPrepareData.fSpeedAtNode = arUpdateData.rMovementState.DenormalizeSpeed(arUpdateData.spRequest->QDefaultParameters()->GetMaxSpeed());
    return true;
}
