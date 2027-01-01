#include <float.h>
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsprocedurefollow.h"
#include "shared/ai/bgsprocedurefollow.local.h"

SettingT<INISettingCollection> bUseTargetNotFollowingPathBehaviorS("bUseTargetNotFollowingPathBehavior:AI", true);

SettingT<INISettingCollection> bEndOfPathTracksTargetWhenTargetNotFollowingPathS("bEndOfPathTracksTargetWhenTargetNotFollowingPath:AI",
    false);

SettingT<INISettingCollection> fMaxSpeedPercentageReachedToMakeNewPathS("fMaxSpeedPercentageReachedToMakeNewPath:Pathfinding", 0.1f);
SettingT<INISettingCollection> fPathDistanceOnNewPathToCheckSpeedS("fDistanceToCheck:Pathfinding", 100.0f);
SettingT<INISettingCollection> fDistanceToStopMultiplierToBuildNewPathS("fDistanceToStopMultiplierToBuildNewPath:Pathfinding", 1.2f);
SettingT<INISettingCollection> fDefaultTimeAheadToCalculateGoalS("fDefaultTimeAheadToCalculateGoal:Pathfinding", 2.0f);
SettingT<INISettingCollection> fMinTimeToStartMovingS("fMinTimeToStartMoving:Pathfinding", 0.25f);
SettingT<INISettingCollection> fMaxTimeToStartMovingS("fMaxTimeToStartMoving:Pathfinding", 1.0f);
SettingT<INISettingCollection> fPrecentageMinRadiusToGetFollowersToS("fPrecentageMinRadiusToGetFollowersTo:Pathfinding", 0.9f);

SettingT<INISettingCollection> fPercentageOfRadiusToStartPathingIntoRequestS("fPercentageOfRadiusToStartPathingIntoRequest:Pathfinding",
    0.8f);

SettingT<INISettingCollection> uFollowingCompanionFailsBeforeWarpAttempt("uFollowingCompanionFailsBeforeWarpAttempt", 20u);
SettingT<INISettingCollection> fFollowingCompanionFailsAtDistanceRatio("fFollowingCompanionFailsAtDistanceRatio", 2.0f);
SettingT<INISettingCollection> fFollowingCompanionPreferredWarpDistance("fFollowingCompanionPreferredWarpDistance", 400.0f);

unsigned int BGSProcedureFollow::GetNumParamsExpected() const {
    return 6;
}

unsigned int BGSProcedureFollowTo::GetNumParamsExpected() const {
    return 7;
}

namespace {

EnterIntoCombatToProtectLeaderFunctor::EnterIntoCombatToProtectLeaderFunctor(Actor *apActor, AIProcess *apProc) : pActor(apActor),
                                                                             pProc(apProc), bEntered(false) {}

}  // namespace

void BGSProcedureFollowExecState::SetTargetNotFollowingPath(bool aTargetNotFollowingPath) {
    bool old = TargetNotFollowingPath;
    if (old != aTargetNotFollowingPath && old) {
        ClearTargetNotFollowingPathData();
        fDelayUntilMove = FLT_MAX;
        TargetNotFollowingPath = aTargetNotFollowingPath;
        return;
    }
    TargetNotFollowingPath = aTargetNotFollowingPath;
}
