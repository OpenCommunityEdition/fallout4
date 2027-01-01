#include "bsmain/xinisetting.h"
#include "bspathfinding/imovementtweeneragent.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementtweeneragentoutputdata.h"
#include "bspathfinding/movementtweenerarbiter.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

namespace {

SettingT<INISettingCollection> bUseTweenedAnimationsSC("bUseTweenedAnimations:Pathfinding", true);

}  // namespace

void MovementTweenerArbiter::ResetAccumulatedData() {
    State.AccumTranslation = NiPoint3::ZERO;
    State.AccumRotation = NiPoint3::ZERO;
}

void MovementTweenerArbiter::SetDataTracker(IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData> &arTracker) {
    pDataTracker = &arTracker;
}
