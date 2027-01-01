#include <float.h>
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathmanager.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/bgsprocedurecompanionutils.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/ai/bgsprocedurefollow.h"
#include "shared/ai/bgsprocedurefollow.local.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<INISettingCollection> fFollowingCompanionFailsAtDistanceRatio;
extern SettingT<INISettingCollection> uFollowingCompanionFailsBeforeWarpAttempt;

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

bool BGSProcedureFollow::ValidateExecState(const IProcedureTreeExecState &arState) const {
    return arState.QType() == BGSTypedItem<BGSProcedureFollowExecState, IProcedureTreeExecState>::QTypeS();
}

bool BGSProcedureFollowTo::ValidateExecState(const IProcedureTreeExecState &arState) const {
    return arState.QType() == BGSTypedItem<BGSProcedureFollowExecState, IProcedureTreeExecState>::QTypeS();
}

namespace {

EnterIntoCombatToProtectLeaderFunctor::EnterIntoCombatToProtectLeaderFunctor(Actor *apActor, AIProcess *apProc) : pActor(apActor),
                                                                             pProc(apProc), bEntered(false) {}

}  // namespace

BGSProcedureFollowExecState::BGSProcedureFollowExecState() : pEndWhenFollowerAtLocation(0), pEndWhenLeaderAtLocation(0),
                                                         pEndWhenLeaderLeavesLocation(0), SpliceParameter(-FLT_MAX), fPursueTimer(0.0f),
                                                         fFollowRadiusMin(128.0f), fFollowRadiusMax(256.0f), fDelayUntilMove(FLT_MAX),
                                                         bNeedLOS(false), bAccompany(false), bOnlyNeedLOS(false), bWarnToLeave(false),
                                                         bProtectLeader(false), TargetNotFollowingPath(false) {
    WarpUtil.Initialize(uFollowingCompanionFailsBeforeWarpAttempt.UInt(), fFollowingCompanionFailsAtDistanceRatio.Float(), 150, true);
}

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

void BGSProcedureFollowExecState::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    if (!apLoadGameBuffer->GetLoadingPackageFromExtraData()) {
        Actor *pactor = apLoadGameBuffer->GetActor();
        if (pactor && pactor->GetCurrentAIProcess()) {
            BSPointerHandle<TESObjectREFR> target = hTarget;
            pactor->GetCurrentAIProcess()->SetFollowTarget(target);
        }
    }
    WarpUtil.Initialize(uFollowingCompanionFailsBeforeWarpAttempt.uValue.i, fFollowingCompanionFailsAtDistanceRatio.uValue.f, 150, true);
    if (pEndWhenFollowerAtLocation)
        const_cast<IAIWorldLocation *>(pEndWhenFollowerAtLocation)->InitLoadGame(apLoadGameBuffer);
    if (pEndWhenLeaderAtLocation)
        const_cast<IAIWorldLocation *>(pEndWhenLeaderAtLocation)->InitLoadGame(apLoadGameBuffer);
    if (pEndWhenLeaderLeavesLocation)
        const_cast<IAIWorldLocation *>(pEndWhenLeaderLeavesLocation)->InitLoadGame(apLoadGameBuffer);
}
