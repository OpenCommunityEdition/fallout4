#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstsmallarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/animation/bgsanimationsystemutils.local.h"
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "shared/animation/animationsystemutils.h"
#include "shared/animation/animationsystemutils.local.h"

namespace AnimationSystemUtils { bool GetTimesForClipDataFromEvent(const BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipData, const BSFixedString &arEventName, float &arfTime, float &arfCurrentTime, bool abRelativeToCurrent); }
namespace AnimationSystemUtils { bool SumAnimationDataToTime(const BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipData, float afTime, NiPoint3 &arTranslate, NiQuaternion &arRotation); }
namespace AnimationSystemUtils { float GetAnimationEndTime(const BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipData); }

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

AnimationSystemUtils::UtilsClipData::UtilsClipData() {
    pClipData = 0;
    pAnimData = 0;
    fPlaybackSpeed = 0.0f;
    fMotionWeight = 0.0f;
    fCurrentTime = 0.0f;
}

AnimationSystemUtils::UtilsClipData::UtilsClipData(const ClipGeneratorData *apClipData, const BoundAnimationData *apAnimData) {
    pClipData = apClipData;
    pAnimData = apAnimData;
    fPlaybackSpeed = 1.0f;
    fMotionWeight = 1.0f;
    fCurrentTime = 0.0f;
}

AnimationSystemUtils::UtilsClipData::UtilsClipData(const ClipGeneratorData *apClipData, const BoundAnimationData *apAnimData,
    float afPlaybackSpeed, float afMotionWeight, float afCurrentTime) {
    pClipData = apClipData;
    pAnimData = apAnimData;
    fPlaybackSpeed = afPlaybackSpeed;
    fMotionWeight = afMotionWeight;
    fCurrentTime = afCurrentTime;
}

AnimationSystemUtils::UtilsClipData::~UtilsClipData() {
    MEM_CONTEXT eValue = etMemContextS;
    pClipData = 0;
    pAnimData = 0;
    etMemContextS = eValue;
}

namespace {

WillEventChangeStateFunctor::WillEventChangeStateFunctor(const BSFixedString &arEventToCheck, bool &arbWillChangeState) :
                                                         rEventToCheck(arEventToCheck), rbWillChangeState(arbWillChangeState) {
    arbWillChangeState = false;
}

}  // namespace

namespace AnimationSystemUtils {

bool GetEventTimeFromClipData(const BSScrapArray<UtilsClipData> &arClipData, const BSFixedString &arEventName,
    float &arfTime, bool abRelativeToCurrent) {
    float funused;
    return GetTimesForClipDataFromEvent(arClipData, arEventName, arfTime, funused, abRelativeToCurrent);
}

}  // namespace AnimationSystemUtils

namespace {

GetSyncInfoFunctor::GetSyncInfoFunctor(AnimationSystemUtils::ActiveSyncInfo &arSyncInfo) : SyncInfo(arSyncInfo) {}

}  // namespace

namespace AnimationSystemUtils {

bool ActivateGamebryoSequence(NiAVObject *apAVObject, const BSFixedString &arSequenceNameC) {
    NiControllerManager *pmanager = NiControllerManager::GetNiControllerManager(apAVObject);
    if (pmanager) {
        NiControllerSequence *pkSequence = pmanager->GetSequenceByName(arSequenceNameC);
        if (pkSequence) {
            if (pkSequence->Activate('\0', true, 1.0f, 0.0f, 0, false))
                return true;
        }
    }
    return false;
}

}  // namespace AnimationSystemUtils

namespace {

GraphInTransitionFunctor::GraphInTransitionFunctor() : bInTransition(false) {}

}  // namespace

BSContainer::ForEachResult AnimationSystemUtils::SyncFromTargetFunctor::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    if (aspGraph.GetPtr()) {
        aspGraph->SyncFromTarget();
        bSuccess = true;
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult AnimationSystemUtils::GetAnimCharacterFunctor::operator()(const BShkbAnimationGraph &arGraph) {
    hkbCharacter *member = &arGraph.QCharacter();
    pCharacterC = member;
    return static_cast<BSContainer::ForEachResult>(!member);
}

void AnimationSystemUtils::GetNameFunctor::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) const {
    if (aspGraph.GetPtr())
        rProjectName = aspGraph->GetProjectName();
}

namespace AnimationSystemUtils {

bool GetAnimationEndpoint(float afScale, const BSScrapArray<UtilsClipData> &arClipData, NiPoint3 &arEndPoint,
    NiQuaternion &arEndRotation, float &arfEndTime) {
    float measured = GetAnimationEndTime(arClipData);
    arfEndTime = measured;
    if (SumAnimationDataToTime(arClipData, measured, arEndPoint, arEndRotation)) {
        arEndPoint *= afScale;
        return true;
    }
    return false;
}

}  // namespace AnimationSystemUtils

namespace {

bool SubBehaviorLoadedQueryFunctor::QLoaded() {
    return bLoaded;
}

SubBehaviorReleaseFunctor::SubBehaviorReleaseFunctor(BSTSmallArray<SubgraphHandle, 2> &arHandleContainer) :
                                                     rHandleContainer(arHandleContainer) {}

}  // namespace
