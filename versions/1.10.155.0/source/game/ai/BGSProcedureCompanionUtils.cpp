#include <float.h>
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/bgsprocedurecompanionutils.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<INISettingCollection> bUseCompanionWarping;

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

bool CompanionWarpUtil::ProcessPathFailureWarpRequest(const Actor &aWarpSubject, const Actor &aWarpToTarget,
                                                      NiPoint3A &aDistanceBehindTarget, bool aCheckLOS) {
    ++FailCount;
    if (FailCount >= FailThreshold && bUseCompanionWarping.Bool())
        return ProcessWarpRequestInternal(aWarpSubject, aWarpToTarget, aDistanceBehindTarget, aCheckLOS);
    return false;
}

bool CompanionWarpUtil::CheckIsOutOfLos(const Actor &aLOSTarget) {
    return CheckSphereOutOfLos(aLOSTarget.GetLocationOnReference(), aLOSTarget.GetRadius());
}
