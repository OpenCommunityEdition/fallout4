#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/animation/bgsanimationsystemutils.local.h"
#include "shared/animation/animationsystemutils.h"
#include "shared/animation/animationsystemutils.local.h"

namespace {

SettingT<INISettingCollection> bApplyFootSyncVelocityChangeS("bApplyFootSyncVelocityChange:Animation", true);
SettingT<INISettingCollection> fMaxVelocityChangePercentS("fMaxVelocityAdjustPercent:Animation", 0.3f);

float ConvertToClipTime(const AnimationSystemUtils::UtilsClipData &arClipData, float afTime) {
    if (arClipData.fPlaybackSpeed > 0.0f)
        return arClipData.fPlaybackSpeed * afTime + arClipData.pClipData->QCropStartTime();
    return arClipData.fPlaybackSpeed * afTime + arClipData.pAnimData->QDuration() - arClipData.pClipData->QCropStartTime();
}

float ConvertFromClipTime(const AnimationSystemUtils::UtilsClipData &arClipData, float afTime) {
    if (arClipData.fPlaybackSpeed > 0.0f)
        return (afTime - arClipData.pClipData->QCropStartTime()) / arClipData.fPlaybackSpeed;
    return (afTime - arClipData.pAnimData->QDuration() + arClipData.pClipData->QCropStartTime()) / arClipData.fPlaybackSpeed;
}

}  // namespace

SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphPathAddition("strPlayerCharacterBehavior1stPGraphPathAddition:Animation",
    "_1stPerson\\");

SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphName("strPlayerCharacterBehavior1stPGraphName:Animation",
    "FirstPersonBase.hkx");

namespace {

WillEventChangeStateFunctor::WillEventChangeStateFunctor(const BSFixedString &arEventToCheck, bool &arbWillChangeState) :
                                                         rEventToCheck(arEventToCheck), rbWillChangeState(arbWillChangeState) {
    arbWillChangeState = false;
}

GetSyncInfoFunctor::GetSyncInfoFunctor(AnimationSystemUtils::ActiveSyncInfo &arSyncInfo) : SyncInfo(arSyncInfo) {}

GraphInTransitionFunctor::GraphInTransitionFunctor() : bInTransition(false) {}

bool SubBehaviorLoadedQueryFunctor::QLoaded() {
    return bLoaded;
}

SubBehaviorReleaseFunctor::SubBehaviorReleaseFunctor(BSTSmallArray<SubgraphHandle, 2> &arHandleContainer) :
                                                     rHandleContainer(arHandleContainer) {}

}  // namespace
