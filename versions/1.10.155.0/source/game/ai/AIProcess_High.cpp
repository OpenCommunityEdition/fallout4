#include <float.h>
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aiprocess_high.local.h"
#include "game/ai/aiprocesspriv.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/gameenums.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/facegen/bsfacegenanimationdata.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/tesshout.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace EyeTrackingService { extern const unsigned int uiInvalidEyeHandleC; }
namespace { extern SettingT<INISettingCollection> fSpecialIdlePickTime; }
namespace { extern float fSpecialIdleTime; }
namespace { void OnNewHeadTrackTarget(HighProcessData &, MiddleHighProcessData &, Actor *, BSFaceGenAnimationData *); }

SettingT<INISettingCollection> fMotionFeedbackMinSpeedDelta("fMotionFeedbackMinSpeedDelta:Animation", 25.0f);
SettingT<INISettingCollection> fMotionFeedbackMinAngleDelta("fMotionFeedbackMinAngleDelta:Animation", 20.0f);
SettingT<INISettingCollection> fMotionFeedbackMinSpeed("fMotionFeedbackMinSpeed:Animation", 5.0f);
SettingT<INISettingCollection> fMotionFeedbackMinTime("fMotionFeedbackMinTime:Animation", 0.5f);
SettingT<INISettingCollection> bAllowQueuedEventsSentS("bAllowQueuedEventsSent:Animation", true);
SettingT<INISettingCollection> fINIDetectDoorsForPathingTime("fINIDetectDoorsForPathingTime:Pathing", 0.5f);
SettingT<INISettingCollection> fDeathForceCleared("fDeathForceCleared:Combat", 1.0f);
SettingT<INISettingCollection> fActivateDoorFailedTimer("fActivateDoorFailedTimer:Pathing", 5.0f);
SettingT<INISettingCollection> fFlightLandingSearchStartDist("fFlightLandingSearchStartDist:Pathfinding", 0.0f);
SettingT<INISettingCollection> iFlightLandingSearchMaxAttempts("iFlightLandingSearchMaxAttempts:Pathfinding", 5);

namespace {

SettingT<INISettingCollection> fSpecialIdlePickTime("fSpecialIdlePickTime:Animation", 250.0f);

void ResetSpecialIdleTimer() {
    fSpecialIdleTime = fSpecialIdlePickTime.Float();
}

AvoidAreaStruct::AvoidAreaStruct() : fTimeExpire(FLT_MAX), pRefObj(0), pNext(0) {}

void ReanimateData::Invalidate() {
    hCaster = BSUntypedPointerHandle<21, 5>::hNull;
    pReanimateSpell = 0;
}

void ResetHeadTrackOffsetTimer(HighProcessData &arData) {
    arData.fHeadTrackTargetOffsetTimer = 0.0f;
}

void ClearHeadTrackTarget(HighProcessData &arData, MiddleHighProcessData &arMHData, Actor *apForActor, AIProcess::HEAD_TRACK_TYPE aeType, BSFaceGenAnimationData *apFaceAnimData) {
    arData.HeadTrackingTargets[aeType] = BSUntypedPointerHandle<21, 5>::hNull;
    arData.HeadTrackingTargetFlags[aeType] = false;
    OnNewHeadTrackTarget(arData, arMHData, apForActor, apFaceAnimData);
}

}  // namespace

void AIProcess::SetPickNewIdle(bool abNew) {
    if (pHigh) {
        pHigh->bPickNewIdle = abNew;
        if (abNew &&pHigh)
            pHigh->bpCapLineFired = true;
    }
}

bool AIProcess::IsDoingSayTo() const {
    return pHigh != 0 && pHigh->bIsDoingSayTo;
}

void AIProcess::ResetSearchTimer() {
    if (pHigh)
        pHigh->fEvaluateAcquireTimer = 0.0f;
}

bool AIProcess::IsSpokenListEmpty() const {
    return !pHigh || pHigh->LastSpokenToArray.QSize() == 0;
}

float AIProcess::GetLastSpokenToTimer() const {
    if (pHigh)
        return pHigh->fClearTalkToListTimer;
    return 0.0f;
}

void AIProcess::SetLastSpokenToTimer(float aFloat) {
    if (pHigh)
        pHigh->fClearTalkToListTimer = aFloat;
}

void AIProcess::SetSubtitleItem(const BSFixedStringCS &arSubtitleItem) {
    if (pHigh)
        pHigh->strVoiceSubtitle = arSubtitleItem;
}

namespace {

int FindSortedActorKnowledgeFunctor::operator()(unsigned int aiTargetID, const BSTTuple<unsigned int, NiPointer<ActorKnowledge> > &arData) const {
    if (aiTargetID > arData.First)
        return 1;
    return aiTargetID < arData.First ? -1 : 0;
}

AttractData::AttractData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, const BGSKeyword *apKeyword) : hRef(ahRef), pKeyword(apKeyword) {}

}  // namespace

bool AIProcess::StartShout(TESShout *apShout, TESShout::VariationID aeVariation) {
    if (pHigh && apShout && pHigh->eVoiceState == VOICE_NONE && static_cast<unsigned int>(aeVariation) <= 2) {
        pHigh->pCurrentShout = apShout;
        pHigh->eCurrentShoutVariation = aeVariation;
        pHigh->fVoiceTimeElapsed = 0.0f;
        pHigh->eVoiceState = VOICE_REQUEST;
        return true;
    }
    return false;
}

bool AIProcess::GetStopShoutAudioManually() const {
    return pHigh != 0 && pHigh->bStopShoutAudioManually;
}

void AIProcess::SetStopShoutAudioManually(bool abVal) {
    if (pHigh)
        pHigh->bStopShoutAudioManually = abVal;
}

void AIProcess::SetLastTurn(char acLastTurn) {
    if (pHigh)
        pHigh->cLastTurn = acLastTurn;
}

unsigned int AIProcess::QEyeTrackingHandle() const {
    if (pHigh)
        return pHigh->uiEyeTrackHandle;
    return EyeTrackingService::uiInvalidEyeHandleC;
}
