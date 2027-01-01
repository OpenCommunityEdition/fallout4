#include <float.h>
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarray.h"
#include "bscore/bstimer.h"
#include "bscore/bsttuple.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "bspathfinding/movementtweenerdata.h"
#include "bspathfinding/movementupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aiprocess_high.local.h"
#include "game/ai/aiprocesspriv.h"
#include "game/ai/aitimer.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/gameenums.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/facegen/bsfacegenanimationdata.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/bgsanimationsequencer.h"
#include "shared/misc/handlemanager.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/gameplay/tesshout.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace EyeTrackingService { extern const unsigned int uiInvalidEyeHandleC; }
namespace { extern SettingT<INISettingCollection> fSpecialIdlePickTime; }
namespace { extern float fSpecialIdleTime; }
namespace { void OnNewHeadTrackTarget(HighProcessData &, MiddleHighProcessData &, Actor *, BSFaceGenAnimationData *); }
namespace { extern bool bWanderStarted; }
extern BSTimer appTimer;
namespace { void SetupEyeTrackingTarget(HighProcessData &, const Actor *, NiAVObject *, BSFaceGenAnimationData *); }
namespace { extern NiPoint2 PlayerEyeSwapUV; }
namespace EyeTrackingService { void RemoveEyeTarget(unsigned int &, NiPoint2 *); }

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

}  // namespace

namespace AIProcessUtils {

void ClearWanderStarted() {
    bWanderStarted = false;
}

}  // namespace AIProcessUtils

namespace {

void ResetHeadTrackOffsetTimer(HighProcessData &arData) {
    arData.fHeadTrackTargetOffsetTimer = 0.0f;
}

void ClearHeadTrackTarget(HighProcessData &arData, MiddleHighProcessData &arMHData, Actor *apForActor, AIProcess::HEAD_TRACK_TYPE aeType,
                          BSFaceGenAnimationData *apFaceAnimData) {
    arData.HeadTrackingTargets[aeType] = BSUntypedPointerHandle<21, 5>::hNull;
    arData.HeadTrackingTargetFlags[aeType] = false;
    OnNewHeadTrackTarget(arData, arMHData, apForActor, apFaceAnimData);
}

}  // namespace

void AIProcess::SetPickNewIdle(bool abNew) {
    if (pHigh) {
        pHigh->bPickNewIdle = abNew;
        if (abNew && pHigh)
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

int FindSortedActorKnowledgeFunctor::operator()(unsigned int aiTargetID,
                                              const BSTTuple<unsigned int, NiPointer<ActorKnowledge> > &arData) const {
    if (aiTargetID > arData.First)
        return 1;
    return aiTargetID < arData.First ? -1 : 0;
}

AttractData::AttractData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, const BGSKeyword *apKeyword) : hRef(ahRef),
                         pKeyword(apKeyword) {}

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

void AIProcess::SetDialogueTarget(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor) {
    if (pHigh)
        pHigh->hDialogTarget = hActor;
}

void AIProcess::InvalidateReanimateData() {
    HighProcessData *pHigh2 = pHigh;
    if (pHigh2) {
        pHigh2->MyReanimateData.hCaster = BSUntypedPointerHandle<21, 5>::hNull;
        pHigh2->MyReanimateData.pReanimateSpell = 0;
    }
}

MagicItem *AIProcess::GetReanimateSpell() const {
    if (pHigh)
        return pHigh->MyReanimateData.pReanimateSpell;
    return 0;
}

void AIProcess::SetReanimateData(Actor *apCaster, MagicItem *apSpell) {
    if (pHigh) {
        pHigh->MyReanimateData.hCaster = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apCaster);
        pHigh->MyReanimateData.pReanimateSpell = apSpell;
    }
}

char AIProcess::GetLastTurn() const {
    return pHigh ? pHigh->cLastTurn : 0;
}

void AIProcess::SetLastTurn(char acLastTurn) {
    if (pHigh)
        pHigh->cLastTurn = acLastTurn;
}

void AIProcess::SetFarGeometry(bool abFlags) {
    if (pHigh)
        pHigh->bFarGeometry = abFlags;
}

bool AIProcess::QFarGeometry() const {
    return pHigh && pHigh->bFarGeometry;
}

float AIProcess::GetActorHeight() const {
    if (pHigh)
        return pHigh->fCachedActorHeight;
    return -1.0f;
}

void AIProcess::SetActorHeight(float afHeight) {
    if (pHigh)
        pHigh->fCachedActorHeight = afHeight;
}

const NiPoint3 &AIProcess::QAnimationGraphAngleMod() const {
    if (pHigh)
        return pHigh->AnimationAngleMod;
    return NiPoint3::ZERO;
}

void AIProcess::SetAnimationGraphAngleMod(const NiPoint3 &arAnimAngleMod) {
    HighProcessData *pHigh2 = pHigh;
    if (pHigh2)
        pHigh2->AnimationAngleMod = arAnimAngleMod;
}

float AIProcess::QAnimationHeadingMod() const {
    if (pHigh)
        return pHigh->AnimationAngleMod.z;
    return 0.0f;
}

void AIProcess::SetAnimationHeadingMod(float afAnimationHeadingMod) {
    if (pHigh)
        pHigh->AnimationAngleMod.z = afAnimationHeadingMod;
}

float AIProcess::QAnimationPitchMod() const {
    if (pHigh)
        return pHigh->AnimationAngleMod.x;
    return 0.0f;
}

void AIProcess::SetAnimationPitchMod(float afAnimationPitchMod) {
    if (pHigh)
        pHigh->AnimationAngleMod.x = afAnimationPitchMod;
}

float AIProcess::QAnimationRollMod() const {
    if (pHigh)
        return pHigh->AnimationAngleMod.y;
    return 0.0f;
}

void AIProcess::SetAnimationRollMod(float afAnimationRollMod) {
    if (pHigh)
        pHigh->AnimationAngleMod.y = afAnimationRollMod;
}

void AIProcess::SetVoiceTimer(float afTime) {
    if (pHigh)
        pHigh->fVoiceTimer = afTime;
}

float AIProcess::GetVoiceTimer() const {
    if (pHigh)
        return pHigh->fVoiceTimer;
    return 0.0f;
}

void AIProcess::SetCachedMovementType(const Movement::TypeData &arMovementType) {
    if (pHigh)
        pHigh->CurrentMovementType = arMovementType;
}

BSReadWriteLock &AIProcess::QKnowledgeLock() {
    return pHigh->KnowledgeLock;
}

BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge> >, BSTArrayHeapAllocator> &AIProcess::QKnowledgeArray() {
    return pHigh->KnowledgeArray;
}

BGSAnimationSequencer *AIProcess::GetAnimationSequencer() {
    if (pHigh)
        return &pHigh->AnimSequencer;
    return 0;
}

void AIProcess::SetMaxAlpha(float afAlpha) {
    if (pHigh)
        pHigh->fMaxAlpha = afAlpha;
}

float AIProcess::QMaxAlpha() const {
    if (pHigh)
        return pHigh->fMaxAlpha;
    return 1.0f;
}

bool AIProcess::GetSkippedLastUpdate() const {
    return pHigh && pHigh->bSkippedUpdate;
}

void AIProcess::SetSkippedLastUpdate(bool abVal) {
    if (pHigh)
        pHigh->bSkippedUpdate = abVal;
}

const NiPoint3 &AIProcess::QPathingCurrentMovementSpeed() const {
    if (pHigh)
        return pHigh->PathingCurrentMovementSpeed;
    return NiPoint3::ZERO;
}

const NiPoint3 &AIProcess::QPathingCurrentRotationSpeed() const {
    if (pHigh)
        return pHigh->PathingCurrentRotationSpeed;
    return NiPoint3::ZERO;
}

const NiPoint3 &AIProcess::QPathingDesiredPosition() const {
    if (pHigh)
        return pHigh->PathingDesiredPosition;
    return NiPoint3::ZERO;
}

const NiPoint3 &AIProcess::QPathingDesiredOrientation() const {
    if (pHigh)
        return pHigh->PathingDesiredOrientation;
    return NiPoint3::ZERO;
}

const NiPoint3 &AIProcess::QPathingDesiredMovementSpeed() const {
    if (pHigh)
        return pHigh->PathingDesiredMovementSpeed;
    return NiPoint3::ZERO;
}

const NiPoint3 &AIProcess::QPathingDesiredRotationSpeed() const {
    if (pHigh)
        return pHigh->PathingDesiredRotationSpeed;
    return NiPoint3::ZERO;
}

bool AIProcess::GetPathingRequestedQuickTurn() const {
    return pHigh && pHigh->bPathingRequestQuickTurn;
}

void AIProcess::SetHeadTrackOffsetTimer(float afTime) {
    if (pHigh)
        pHigh->fHeadTrackTargetOffsetTimer = afTime;
}

float AIProcess::GetDetectionModifierTimer() const {
    if (pHigh)
        return pHigh->fDetectionModifierTimer;
    return 0.0f;
}

void AIProcess::ModDetectionModifierTimer() {
    if (pHigh)
        pHigh->fDetectionModifierTimer -= appTimer.QDeltaSeconds();
}

void AIProcess::SetAggroRadiusStarted(bool abFlag) {
    if (pHigh)
        pHigh->bStartingAggroRadius = abFlag;
}

void AIProcess::NotifyGunStateChanged() {
    if (pHigh)
        pHigh->GunState.fGunStateChangedTimeStamp = AITimer::QTimer();
}

unsigned char AIProcess::GetTracerCounter() const {
    if (pHigh)
        return pHigh->ucTracerCounter;
    return 0;
}

void AIProcess::SetTracerCounter(unsigned char aucCounter) {
    if (pHigh)
        pHigh->ucTracerCounter = aucCounter;
}

bool AIProcess::GetApproachingAutoTeleportDoor() const {
    return pHigh && pHigh->bApproachingAutoTeleportDoor;
}

void AIProcess::SetApproachingAutoTeleportDoor(bool abApproachingAutoTeleportDoor) {
    if (pHigh)
        pHigh->bApproachingAutoTeleportDoor = abApproachingAutoTeleportDoor;
}

void AIProcess::SetMovementOutputData(const ActorMovementData &arOutputData) {
    HighProcessData *pHigh2 = pHigh;
    if (pHigh2) {
        pHigh2->MovementOutput.HandlerData = arOutputData.HandlerData;
        pHigh2->MovementOutput.TweenerData = arOutputData.TweenerData;
    }
}

TESIdleForm *AIProcess::GetTalkIdle() const {
    if (pHigh)
        return pHigh->pTalkIdle;
    return 0;
}

void AIProcess::SetTalkIdle(TESIdleForm *apIdle) {
    if (pHigh) {
        delete pHigh->pTalkIdle;
        pHigh->pTalkIdle = apIdle;
    }
}

void AIProcess::SetEyeTrackingState(bool abEnable, Actor *apActor) {
    if (abEnable) {
        if (apActor && pHigh && pHigh->uiEyeTrackHandle == EyeTrackingService::uiInvalidEyeHandleC)
            SetupEyeTrackingTarget(*pHigh, apActor, 0, GetFaceAnimationData(*apActor));
    } else if (pHigh && pHigh->uiEyeTrackHandle != EyeTrackingService::uiInvalidEyeHandleC) {
        EyeTrackingService::RemoveEyeTarget(pHigh->uiEyeTrackHandle, &PlayerEyeSwapUV);
        pHigh->uiEyeTrackHandle = EyeTrackingService::uiInvalidEyeHandleC;
    }
}

unsigned int AIProcess::QEyeTrackingHandle() const {
    if (pHigh)
        return pHigh->uiEyeTrackHandle;
    return EyeTrackingService::uiInvalidEyeHandleC;
}

void AIProcess::UpdateHoldFaceTimer(Actor *apActor) {
    if (apActor && pHigh && pHigh->fHoldFaceTimer > 0.0f) {
        pHigh->fHoldFaceTimer -= appTimer.QDeltaSeconds();
        if (0.0f >= pHigh->fHoldFaceTimer) {
            apActor->SetFaceToArchetypeExpression();
            pHigh->fHoldFaceTimer = 0.0f;
        }
    }
}

void AIProcess::SetIdleChatterTimer(float afTimer) {
    if (pHigh)
        pHigh->fIdleChatterTimer = afTimer;
}

float AIProcess::GetIdleChatterTimer() const {
    if (pHigh)
        return pHigh->fIdleChatterTimer;
    return 0.0f;
}
