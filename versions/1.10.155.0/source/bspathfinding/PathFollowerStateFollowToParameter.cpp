#include "bsmain/xinisetting.h"
#include "bspathfinding/ipathfollowerstate.h"
#include "bspathfinding/pathfollowerstatefollowtoparameter.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

extern const float DEG_15;

namespace {

const float MaxAngleDifferenceBetweenMomentumAndPathTangentToTweenOutSC = DEG_15;
SettingT<INISettingCollection> fDistFromPathForFollowingRadiusMultSC("fDistFromPathForFollowingRadiusMult:Pathfinding", 4.0f);
SettingT<INISettingCollection> bPathFollowerTweenBackToPathCenter("bPathFollowerTweenBackToPathCenter:Pathfinding", true);

}  // namespace

void PathFollowerStateFollowPathToParameter::Init() {
    bActorVectorToPathContributing = false;
}

bool PathFollowerStateFollowPathToParameter::ComputeCurrentMovementDirection(const PathFollowerStateUpdateData &arData,
                                                                             NiPoint3A &arRetDirection) {
    bool bResult = false;
    return ComputeCurrentMovementDirection(arData, bResult, arRetDirection);
}

bool PathFollowerStateFollowPathToParameter::ComputePotentialMovementDirection(const PathFollowerStateUpdateData &arData,
                                                                               NiPoint3A &arRetDirection) const {
    bool bActorVectorToPathContributing2 = bActorVectorToPathContributing;
    return ComputeCurrentMovementDirection(arData, bActorVectorToPathContributing2, arRetDirection);
}
