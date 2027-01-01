#include <float.h>
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/bgsprocedurecompanionutils.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

NiPoint3A MakeRearOffsetVector(const Actor &aWarpToTarget, float aDistanceBehind);
extern SettingT<INISettingCollection> bUseCompanionWarping;
extern SettingT<INISettingCollection> fDistanceModForInteriorCompanionWarping;

SettingT<INISettingCollection> bUseCompanionWarping("bUseCompanionWarping:Pathfinding", true);
SettingT<INISettingCollection> bUsePathDerivedCompanionWarping("bUsePathDerivedCompanionWarping:Pathfinding", true);
SettingT<INISettingCollection> fMinPathDistanceForCompanionWarping("fMinPathDistanceForCompanionWarping:Pathfinding", 2000.0f);
SettingT<INISettingCollection> fMaxPathDistanceForCompanionWarping("fMaxPathDistanceForCompanionWarping:Pathfinding", 4000.0f);
SettingT<INISettingCollection> fCriticalPathDistanceForCompanionWarping("fCriticalPathDistanceForCompanionWarping:Pathfinding", 6000.0f);
SettingT<INISettingCollection> fDistanceModForInteriorCompanionWarping("fDistanceModForInteriorCompanionWarping:Pathfinding", 0.7f);
SettingT<INISettingCollection> fPercentOfPathToJumpForCompanionWarping("fPercentOfPathToJumpForCompanionWarping:Pathfinding", 0.7f);

CompanionWarpUtil::CompanionWarpUtil() : PathToStraightLineFailRatio(FLT_MAX), FailCount(0), FailThreshold(0), FramesToSkip(0),
                                     FramesToWaitAfterWarp(0) {}

void CompanionWarpUtil::Initialize(unsigned int aFailCountThreshold, float aPathToStraightLineRatio, unsigned int aFramesToWaitAfterWarp,
                                   bool aClearCount) {
    PathToStraightLineFailRatio = aPathToStraightLineRatio;
    FailThreshold = static_cast<unsigned short>(aFailCountThreshold);
    FramesToWaitAfterWarp = static_cast<unsigned short>(aFramesToWaitAfterWarp);
    if (aClearCount) {
        FramesToSkip = static_cast<unsigned short>(aFramesToWaitAfterWarp);
        FailCount = 0;
    }
}

void CompanionWarpUtil::ClearFailCount() {
    FailCount = 0;
    FramesToSkip = FramesToWaitAfterWarp;
}

bool CompanionWarpUtil::UpdateTrackerAndCheckIfReadyToRun() {
    unsigned short count = FramesToSkip;
    bool retValue = !count;
    if (count)
        FramesToSkip = count - 1;
    return retValue;
}

bool CompanionWarpUtil::ProcessPathFailureWarpRequest(const Actor &aWarpSubject, const Actor &aWarpToTarget,
    float aDistanceBehindTarget, bool aCheckLOS) {
    ++FailCount;
    if (FailCount >= FailThreshold && bUseCompanionWarping.uValue.b) {
        float optimalDistanceBehindTarget = aWarpToTarget.GetInterior() ? fDistanceModForInteriorCompanionWarping.uValue.f * aDistanceBehindTarget : aDistanceBehindTarget;
        NiPoint3A offsetVector = MakeRearOffsetVector(aWarpToTarget, optimalDistanceBehindTarget);
        return ProcessWarpRequestInternal(aWarpSubject, aWarpToTarget, offsetVector, aCheckLOS);
    }
    return false;
}

bool CompanionWarpUtil::ProcessPathFailureWarpRequest(const Actor &aWarpSubject, const Actor &aWarpToTarget,
                                                      NiPoint3A &aDistanceBehindTarget, bool aCheckLOS) {
    ++FailCount;
    if (FailCount >= FailThreshold && bUseCompanionWarping.Bool())
        return ProcessWarpRequestInternal(aWarpSubject, aWarpToTarget, aDistanceBehindTarget, aCheckLOS);
    return false;
}

bool CompanionWarpUtil::CheckTargetCellForFollowerWarping(const Actor &aWarpToSubject, const Actor &aWarpToTarget) {
    if (aWarpToTarget.QIsPlayer()) {
        if (!aWarpToSubject.IsInPlayerFollowerWarpRestrictedArea()) {
            TESWorldSpace *pworldspace = aWarpToTarget.GetWorldSpace();
            TESObjectCELL *pparentcell = aWarpToTarget.GetParentCell();
            bool ok = false;
            if (pworldspace) {
                if (pworldspace->PlayerFollowersCantWarpHere())
                    ok = true;
            }
            if (!ok) {
                if (!pparentcell)
                    return true;
                if (!pparentcell->PlayerFollowersCantWarpHere())
                    return true;
            }
            FailCount = 0;
            FramesToSkip = FramesToWaitAfterWarp;
            return false;
        }
    }
    return true;
}

bool CompanionWarpUtil::CheckIsOutOfLos(const Actor &aLOSTarget) {
    return CheckSphereOutOfLos(aLOSTarget.GetLocationOnReference(), aLOSTarget.GetRadius());
}
