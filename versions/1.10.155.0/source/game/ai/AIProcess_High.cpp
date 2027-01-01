#include <float.h>
#include <intrin.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/animationstancedata.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bsresponse.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoremath.h"
#include "bscore/bsrandom.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstimer.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bscore/memorymanager.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkragdollpenetrationutil.h"
#include "bshavok/bhkworld.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "bspathfinding/movementlargedelta.h"
#include "bspathfinding/movementtweenerdata.h"
#include "bspathfinding/movementupdatedata.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actordef.h"
#include "game/ai/actorpackage.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aiprocess_high.local.h"
#include "game/ai/aiprocesspriv.h"
#include "game/ai/aitimer.h"
#include "game/ai/cachedvalues.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectiondefs.h"
#include "game/ai/detection/detectionstate.h"
#include "game/ai/playercharacter.h"
#include "game/dialogue/dialogueitem.h"
#include "game/gameenums.h"
#include "game/misc/calendar.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibillboardnode.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/ai/iaiworldlocation.h"
#include "shared/ai/package.h"
#include "shared/extradata/extradatalist.h"
#include "shared/facegen/bsfacegenanimationdata.h"
#include "shared/facegen/bsfacegenninode.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/bgsanimationsequencer.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/lipsynchanim.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/misc/xgamesetting.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/gameplay/tesshout.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bsanimation/bsanimationgraphevent.h"
#include "bscore/bstevent.h"
#endif

namespace { extern BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > hNullLipHandleC; }
namespace PendingHeadTrackQueue { bool CheckPendingAndUpdateTarget(MiddleHighProcessData *apData, const NiPoint3 &arTargetLocation); }
namespace PendingHeadTrackQueue { void DoLookAt(MiddleHighProcessData *apData, Actor *apActor, const NiPoint3 &arTarget); }
namespace PendingHeadTrackQueue { void RemovePending(MiddleHighProcessData *apData); }
extern SettingT<GameSettingCollection> fAItalktoNPCtimer;
namespace { bool LoadInitialSubgraphsHelper(const Actor &arActorC, const BSAnimationGraphManager &arAnimationGraphManagerC, const IO_TASK_PRIORITY &arePriorityC, MiddleHighProcessData &arMiddleHigh); }
namespace MiddleHighUtil { void ClearReservation(AIProcess &arProcess, MiddleHighProcessData &arData); }
namespace { void SetHeadTrackTargetUtil(HighProcessData &arData, MiddleHighProcessData &arMHData, Actor *apForActor, AIProcess::HEAD_TRACK_TYPE aeType, TESObjectREFR *apRef, BSFaceGenAnimationData *apFaceAnimData); }
namespace { void SetHeadTrackTargetActorsOnly(HighProcessData &arData, MiddleHighProcessData &arMHData, Actor *apForActor, AIProcess::HEAD_TRACK_TYPE aeType, TESObjectREFR *apRef, BSFaceGenAnimationData *apFaceAnimData); }
namespace { void ClearHeadTrackTarget_OptionalDefaultHold(HighProcessData &arData, MiddleHighProcessData &arMHData, Actor *apForActor, AIProcess::HEAD_TRACK_TYPE aeType, bool abHoldDefault, BSFaceGenAnimationData *apFaceAnimData); }
extern SettingT<GameSettingCollection> fAIHoldDefaultHeadTrackTimer;
namespace EyeTrackingService { extern const unsigned int uiInvalidEyeHandleC; }
namespace EyeTrackingService { void RemoveEyeTarget(unsigned int &auiHandleC, NiPoint2 *apCurrentUV); }
namespace { void SetupEyeTrackingTarget(HighProcessData &arData, const Actor *apActor, NiAVObject *apTarget, BSFaceGenAnimationData *apFaceAnimData); }
extern SettingT<INISettingCollection> fDeathForceCleared;
namespace BGSAnimationSystemUtils { bool IsAnimationSubGraphLoaded(const Actor &arActorC, const BSTSmallArray<SubgraphHandle, 2> &arSubGraphHandleAC, const IO_TASK_PRIORITY &arePriorityC); }
namespace { void OnNewHeadTrackTarget(HighProcessData &arData, MiddleHighProcessData &arMHData, Actor *apActor, BSFaceGenAnimationData *apFaceAnimData); }
namespace AIProcessUtils { namespace GreetingIdleChatterTicket { extern BSTAtomicValue<unsigned int> NumQueriesAllowed; } }
namespace AIProcessUtils { namespace GreetingIdleChatterTicket { extern bool bDeniedAnyRequests; } }
namespace AIProcessUtils { namespace GreetingIdleChatterTicket { extern bool bGrantingTickets; } }
extern SettingT<GameSettingCollection> fBumpReactionSmallWaitTimer;
namespace { ActorKnowledge *GetActorKnowledge_Util(HighProcessData &arData, Actor *apTarget); }
namespace { bool HandleDetection(ActorKnowledge *apKnowledge); }
namespace { bool CheckAggroRadius(Actor *apOwner, Actor *apTarget); }
namespace { bool CheckShouldAggro(Actor *apOwner, Actor *apTarget); }
namespace { bool CheckShouldArrest(Actor *apOwner, Actor *apTarget); }
namespace { bool CheckShouldAvoid(Actor *apOwner, Actor *apTarget); }
namespace { bool CheckShouldCallTrespassAlarm(Actor *apOwner, Actor *apTarget); }
namespace { bool CheckShouldHelp(Actor *apOwner, Actor *apTarget); }
namespace { bool CheckShouldReactToDeadBody(Actor *apOwner, Actor *apTarget); }
namespace { bool CheckShouldSpectate(Actor *apOwner, Actor *apTarget); }
namespace { bool CheckShouldWarnToLeave(Actor *apOwner, Actor *apTarget); }
extern SettingT<GameSettingCollection> fActorTeleportFadeSeconds;
extern SettingT<GameSettingCollection> fPlayerTeleportFadeSeconds;
extern SettingT<GameSettingCollection> fSummonedCreatureFadeOutSeconds;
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
NiPoint2 PlayerEyeSwapUV = NiPoint2::ZERO;

void ResetSpecialIdleTimer() {
    fSpecialIdleTime = fSpecialIdlePickTime.Float();
}

AvoidAreaStruct::AvoidAreaStruct() : fTimeExpire(FLT_MAX), pRefObj(0), pNext(0) {}

void LoadGame_DetectionEvent(DetectionEvent &arEvt, BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&arEvt.iActionValue, 4);
    apLoadGameBuffer->LoadData(&arEvt.Location, 12);
    arEvt.fTimeStamp.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(arEvt.hRef);
}

}  // namespace

DETECTION_PRIORITY StandardDetectionListener::DetectionUpdated(ActorKnowledge *apKnowledge) {
    DetectionState *object = apKnowledge->QDetectionState();
    DETECTION_PRIORITY enewPriority = DETECTION_PRIORITY_NORMAL;
    if (object) {
        object->IncRefCount();
        short iValue = object->QDetectionLevels().QSoundDetectionLevel();
        if (object->QDetectionLevels().QVisualDetectionLevel() > iValue)
            iValue = object->QDetectionLevels().QVisualDetectionLevel();
        if (iValue >= 0) {
            if (!HandleDetection(apKnowledge))
                enewPriority = DETECTION_PRIORITY_NONE;
        }
        object->DecRefCount();
    }
    return enewPriority;
}

namespace {

void ReanimateData::Invalidate() {
    hCaster = BSUntypedPointerHandle<21, 5>::hNull;
    pReanimateSpell = 0;
}

NiPoint3 ComputeRandomPoint(const NiPoint3 &aStartPoint, float afMaxRadius, float afMinRadius, bool bRandZ) {
    NiPoint3 kPoint;
    float fnumber = RandomFloat0To1();
    float fRandy = RandomFloat0To1();
    float fRandx = 0.0f;
    if (bRandZ)
        fRandx = RandomFloat0To1();
    kPoint.x = fnumber;
    kPoint.y = fRandy;
    kPoint.z = fRandx;
    kPoint.Unitize();
    float fRandomRadius = RandomFloat0To1() * (afMinRadius + afMaxRadius);
    if (fRandomRadius < afMinRadius)
        fRandomRadius = afMinRadius;
    float sz = fRandomRadius * kPoint.z + aStartPoint.z;
    float sx = fRandomRadius * kPoint.x + aStartPoint.x;
    float sy = fRandomRadius * kPoint.y + aStartPoint.y;
    kPoint.z = sz;
    kPoint.x = sx;
    kPoint.y = sy;
    return kPoint;
}

}  // namespace

namespace AIProcessUtils {

void ClearWanderStarted() {
    bWanderStarted = false;
}

}  // namespace AIProcessUtils

QueuedDialogueType::QueuedDialogueType() {
    eType = DT_PLAYERDIALOGUE;
    eSubtype = DST_PLAYERDIALOGUE_CUSTOM;
    pTopic = 0;
    pInfo = 0;
    pTarget = 0;
}

namespace {

void LoadGame_QueuedDialogType(QueuedDialogueType &arData, BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(&arData, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&arData.eSubtype, 4, 4);
    apLoadGameBuffer->LoadFormID(arData.pTopic);
    apLoadGameBuffer->LoadFormID(arData.pInfo);
    apLoadGameBuffer->LoadFormID(arData.pTarget);
}

void SaveGame_QueuedDialogType(const QueuedDialogueType &arData, BGSSaveFormBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveDataEndian(&arData, 4, 4, 0);
    apSaveGameBuffer->SaveDataEndian(&arData.eSubtype, 4, 4, 0);
    TESTopic *pTopic = arData.pTopic;
    apSaveGameBuffer->SaveFormID(pTopic, 0);
    TESTopicInfo *pTopicInfo = arData.pInfo;
    apSaveGameBuffer->SaveFormID(pTopicInfo, 0);
    TESObjectREFR *pObjectREFR = arData.pTarget;
    apSaveGameBuffer->SaveFormID(pObjectREFR, 0);
}

const BSFixedString strLookupHead("Head");

void ResetHeadTrackOffsetTimer(HighProcessData &arData) {
    arData.fHeadTrackTargetOffsetTimer = 0.0f;
}

void SetHeadTrackTargetUtil(HighProcessData &arData, MiddleHighProcessData &arMHData, Actor *apForActor,
    AIProcess::HEAD_TRACK_TYPE aeType, TESObjectREFR *apRef, BSFaceGenAnimationData *apFaceAnimData) {
    arData.HeadTrackingTargets[aeType] = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apRef);
    arData.HeadTrackingTargetFlags[aeType] = apRef != 0;
    if (apRef)
        OnNewHeadTrackTarget(arData, arMHData, apForActor, apFaceAnimData);
}

void ClearHeadTrackTarget(HighProcessData &arData, MiddleHighProcessData &arMHData, Actor *apForActor, AIProcess::HEAD_TRACK_TYPE aeType,
                          BSFaceGenAnimationData *apFaceAnimData) {
    arData.HeadTrackingTargets[aeType] = BSUntypedPointerHandle<21, 5>::hNull;
    arData.HeadTrackingTargetFlags[aeType] = false;
    OnNewHeadTrackTarget(arData, arMHData, apForActor, apFaceAnimData);
}

HandlePlayerPerspectiveSwitchForEyeTracking PlayerPerspectiveHandler;

}  // namespace

namespace AIProcessUtils {

void UpdateGreetingIdleChatterTickets() {
    GreetingIdleChatterTicket::bGrantingTickets = !GreetingIdleChatterTicket::bDeniedAnyRequests;
    GreetingIdleChatterTicket::NumQueriesAllowed.Set(0);
    GreetingIdleChatterTicket::bDeniedAnyRequests = false;
}

}  // namespace AIProcessUtils

BSTSmallArray<IDLE_REPLAY_DELAY, 1> *AIProcess::GetReplayDelayArray() {
    return pHigh ? &pHigh->replayDelayA : 0;
}

float AIProcess::GetHitReactionTimer() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fHitReactionTimer;
    return 0.0f;
}

void AIProcess::SetHitReactionTimer(float afTime) {
    if (pHigh)
        pHigh->fHitReactionTimer = afTime;
}

void AIProcess::SetPickNewIdle(bool abNew) {
    if (pHigh) {
        pHigh->bPickNewIdle = abNew;
        if (abNew && pHigh)
            pHigh->bpCapLineFired = true;
    }
}

bool AIProcess::GetPickNewIdle() const {
    return pHigh ? pHigh->bPickNewIdle : false;
}

void AIProcess::ToggleDonotInterruptAnimation() {
    HighProcessData *data = pHigh;
    if (data)
        data->bDonotInterruptAnimation = !data->bDonotInterruptAnimation;
}

bool AIProcess::GetDonotInterruptAnimation() const {
    return pHigh ? pHigh->bDonotInterruptAnimation : false;
}

bool AIProcess::IsQueueDialogueInterrupt() const {
    return pHigh ? pHigh->bDialogueInterruptQueued : false;
}

void AIProcess::QueueDialogueInterrupt(bool abQueued) {
    if (pHigh)
        pHigh->bDialogueInterruptQueued = abQueued;
}

#ifdef BETAVERSION
const char *AIProcess::GetDebugLastIdleEventPlayed() const {
    return pHigh && pHigh->pDebugLastAnimEventPlayed ? pHigh->pDebugLastAnimEventPlayed->QString() : 0;
}

const char *AIProcess::GetDebugLastIdleFilePlayed() const {
    return pHigh && pHigh->pDebugLastAnimFilePlayed ? pHigh->pDebugLastAnimFilePlayed->QString() : 0;
}
#endif

void AIProcess::SetReturnFaceTimer(float afDelay) {
    if (pHigh)
        pHigh->fHoldFaceTimer = afDelay;
}

float AIProcess::GetReturnFaceTimer() {
    HighProcessData *values = pHigh;
    if (values)
        return values->fHoldFaceTimer;
    return 0.0f;
}

void AIProcess::SetTryTalkTimer(float afDelay) {
    if (pHigh)
        pHigh->fTryTalkIdleTimer = afDelay;
}

float AIProcess::GetTryTalkTimer() {
    return pHigh ? pHigh->fTryTalkIdleTimer : -1.0f;
}

void AIProcess::SetTryTalkAmount(unsigned short auiAmount) {
    if (pHigh)
        pHigh->uiTryTalk = auiAmount;
}

unsigned short AIProcess::GetTryTalkAmount() {
    unsigned short uiValue = 0;
    if (pHigh)
        uiValue = pHigh->uiTryTalk;
    return uiValue;
}

void AIProcess::SetSkipVoiceEndIdleStop(bool abValue) {
    if (pHigh)
        pHigh->bSkipVoiceEndIdleStop = abValue;
}

bool AIProcess::GetSkipVoiceEndIdleStop() const {
    return pHigh ? pHigh->bSkipVoiceEndIdleStop : false;
}

void AIProcess::SetLastCrippledValue(const ActorValueInfo *apActorValue) {
    if (pHigh)
        pHigh->pLastCrippleValue = apActorValue;
}

const ActorValueInfo *AIProcess::GetLastCrippledValue() const {
    return pHigh ? pHigh->pLastCrippleValue : 0;
}

const IAIWorldLocation *AIProcess::GetSandboxLocation() const {
    HighProcessData *object = pHigh;
    if (object)
        return object->pSandBoxLocation;
    return reinterpret_cast<const IAIWorldLocation *>(object);
}

void AIProcess::SetSandboxLocation(const IAIWorldLocation *apLocation) {
    if (pHigh)
        pHigh->pSandBoxLocation = apLocation;
}

void AIProcess::SetLastSeenLocation(const NiPoint3 &loc) {
    HighProcessData *pHighProcessData = pHigh;
    if (pHighProcessData) {
        float fValue = loc.x;
        MiddleHighProcessData *pMiddleHighProcessData = pMiddleHigh;
        pMiddleHighProcessData->lastSeenPosition.x = fValue;
        float fOtherValue = loc.y;
        pMiddleHighProcessData->lastSeenPosition.y = fOtherValue;
        float fNewValue = loc.z;
        pMiddleHighProcessData->lastSeenPosition.z = fNewValue;
    }
}

const NiPoint3 *AIProcess::GetLastSeenLocation() const {
    if (pHigh)
        return &pMiddleHigh->lastSeenPosition;
    return 0;
}

bool AIProcess::IsDoingSayTo() const {
    return pHigh != 0 && pHigh->bIsDoingSayTo;
}

void AIProcess::SetDoingSayTo(bool abFlag) {
    if (pHigh)
        pHigh->bIsDoingSayTo = abFlag;
}

BSPointerHandle<Actor> AIProcess::GetDialogTarget() const {
    return pHigh ? pHigh->hDialogTarget : BSUntypedPointerHandle<>::hNull;
}

void AIProcess::ClearDialogTarget() {
    HighProcessData *rdx = pHigh;
    if (rdx)
        rdx->hDialogTarget = BSUntypedPointerHandle<21, 5>::hNull;
}

float AIProcess::GetSocialTalkTimer() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fCheckToTalkTimer;
    return 0.0f;
}

void AIProcess::SetSocialTalkTimer(float afTime) {
    if (pHigh)
        pHigh->fCheckToTalkTimer = afTime;
}

bool AIProcess::GetDetectAlert() const {
    HighProcessData *values = pHigh;
    if (values && values->bWeaponAlertDrawn)
        return true;
    return false;
}

void AIProcess::SetDetectAlert(bool abflag) {
    if (pHigh)
        pHigh->bWeaponAlertDrawn = abflag;
}

void AIProcess::SetFistsDrawn(bool abFistsDrawn) {
    if (pHigh)
        pHigh->bFistsDrawn = abFistsDrawn;
}

void AIProcess::ResetSearchTimer() {
    if (pHigh)
        pHigh->fEvaluateAcquireTimer = 0.0f;
}

void AIProcess::ResetSearchChatterTimer() {
    if (pHigh)
        pHigh->fIdleChatterTimer = FLT_MAX;
}

DetectionEvent *AIProcess::GetActorsDetectionEvent() {
    HighProcessData *data = pHigh;
    return data ? data->pActorsGeneratedDetectionEvent : 0;
}

void AIProcess::RemoveDetectionEvent() {
    HighProcessData *rax = pHigh;
    if (!rax)
        return;
    void *rbx = rax->pActorsGeneratedDetectionEvent;
    if (!rbx)
        return;
    rax->pActorsGeneratedDetectionEvent = 0;
    delete rbx;
}

void AIProcess::ResetDelayTimer() {
    if (pHigh)
        pHigh->fDelayTimer = 0.0f;
}

void AIProcess::ResetTalkTimer() {
    HighProcessData *target = pHigh;
    if (target)
        target->fTalkTimer = fAItalktoNPCtimer.uValue.f;
}

bool AIProcess::GetPlayerActivated() {
    return pHigh ? pHigh->bPlayerActivated : false;
}

bool AIProcess::LoadInitialSubGraphs(const Actor &arActorC, const BSAnimationGraphManager &arAnimationGraphManagerC) {
    if (pMiddleHigh) {
        IO_TASK_PRIORITY epriority = tes->GetCellPriority(arActorC.GetParentCell(), 0);
        MiddleHighProcessData *pMiddleHighProcessData = pMiddleHigh;
        IO_TASK_PRIORITY kLocal = epriority;
        bool bresult = LoadInitialSubgraphsHelper(arActorC, arAnimationGraphManagerC, kLocal, *pMiddleHighProcessData);
        return bresult;
    }
    return false;
}

namespace {

bool IsSubgraphFinishedLoading(const Actor &arActorC, const BSTSmallArray<SubgraphHandle, 2> &arLoadingSubgraphC) {
    IO_TASK_PRIORITY epriority = tes->GetCellPriority(arActorC.GetParentCell(), 0);
    if (arLoadingSubgraphC.QSize() && BGSAnimationSystemUtils::IsAnimationSubGraphLoaded(arActorC, arLoadingSubgraphC, epriority))
        return true;
    return false;
}

}  // namespace

bool AIProcess::IsInstantInteractionInProgress() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values && values->bQueuedInstantInteractionAnimation)
        return true;
    return false;
}

bool AIProcess::CurrentlyLoadingDefaultSet() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values && values->RequestedDefaultSubGraphID.QSize())
        return true;
    return false;
}

bool AIProcess::CurrentlyLoadingWeaponSet() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values && values->RequestedWeaponSubGraphID.QSize())
        return true;
    return false;
}

bool AIProcess::QueueItemEquip() {
    HighProcessData *sub = pHigh;
    bool breturnVal = sub ? true : false;
    if (breturnVal)
        sub->bItemEquipQueued = true;
    return breturnVal;
}

bool AIProcess::IsItemEquipQueued() const {
    HighProcessData *values = pHigh;
    if (values && values->bItemEquipQueued)
        return true;
    return false;
}

void AIProcess::ClearItemEquipQueued() {
    if (pHigh)
        pHigh->bItemEquipQueued = false;
}

void AIProcess::SetProcessingForceEquip(bool abProcessingC) {
    if (pHigh)
        pHigh->bProcessingForceEquip = abProcessingC;
}

bool AIProcess::IsProcessingForceEquip() const {
    HighProcessData *values = pHigh;
    if (values && values->bProcessingForceEquip)
        return true;
    return false;
}

void AIProcess::SetDoingCommand(bool bDoingCommand) {
    if (pHigh)
        pHigh->bDoingCommand = bDoingCommand;
}

bool AIProcess::IsDoingCommand() const {
    HighProcessData *values = pHigh;
    if (values && values->bDoingCommand)
        return true;
    return false;
}

bool AIProcess::IsPCapLineFired() const {
    return pHigh ? pHigh->bpCapLineFired : false;
}

void AIProcess::SetPCapLineFired(bool abLineFired) {
    if (pHigh)
        pHigh->bpCapLineFired = abLineFired;
}

bool AIProcess::IsPCapLineFailed() const {
    return pHigh ? pHigh->bpCapLineFailed : false;
}

void AIProcess::SetPCapLineFailed(bool abFailed) {
    if (pHigh)
        pHigh->bpCapLineFailed = abFailed;
}

bool AIProcess::IsPlayingPCap() const {
    return pHigh ? pHigh->bpCapLinePlaying : false;
}

void AIProcess::SetPlayingPCap(bool abPlaying) {
    if (pHigh)
        pHigh->bpCapLinePlaying = abPlaying;
}

void AIProcess::QueueAnimationAction(const DEFAULT_OBJECT &arAction) {
    HighProcessData *pHighProcessData = pHigh;
    if (pHighProcessData) {
        BSTArray<DEFAULT_OBJECT, BSTSmallArrayHeapAllocator<8> > *adjusted_ptr = &pHighProcessData->QueuedActionA;
        adjusted_ptr->Add(arAction);
    }
}

void AIProcess::QueueAnimationGraphAdjustments(const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment,
    BSTObjectArenaScrapAlloc, 16> &arAdjustmentAC) {
    if (pHigh)
        arAdjustmentAC.AppendTo(pHigh->QueuedAdjustmentA);
}

void AIProcess::GetLastQueuedAnimationGraphAdjustments(BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment,
    BSTObjectArenaScrapAlloc, 16> &arAdjustmentsA) {
    HighProcessData *pHighProcessData = pHigh;
    if (pHighProcessData) {
        BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment> *adjusted_ptr = &pHighProcessData->LastQueuedAdjustmentA;
        adjusted_ptr->CopyTo(arAdjustmentsA);
    }
}

void AIProcess::SetHelloTimer(float afTimer) {
    if (pHigh)
        pHigh->fHelloTimer = afTimer;
}

float AIProcess::GetHelloTimer() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fHelloTimer;
    return 0.0f;
}

void AIProcess::ModHelloTimer(float afTimer) {
    HighProcessData *target = pHigh;
    if (target) {
        float *offset_ptr = &target->fHelloTimer;
        *offset_ptr += afTimer;
    }
}

void AIProcess::SetAwarePlayerTimer(float afTimer) {
    if (pHigh)
        pHigh->fAwarePlayerTimer = afTimer;
}

float AIProcess::GetAwarePlayerTimer() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fAwarePlayerTimer;
    return 0.0f;
}

void AIProcess::ModAwarePlayerTimer(float afTimer) {
    HighProcessData *pHighProcessData = pHigh;
    if (pHighProcessData) {
        float fValue = pHighProcessData->fAwarePlayerTimer;
        pHighProcessData->fAwarePlayerTimer = afTimer + fValue;
    }
}

bool AIProcess::ComputeCanRespondToDialogueFromNPC(Actor *apActor, Actor *) {
    if (pHigh) {
        if (!GetCommandingActor()) {
            HighProcessData *pHighProcessData = pHigh;
            if (pHighProcessData) {
                if (pHighProcessData->bGreetingFlag)
                    return false;
            }
            if (apActor->ShouldSkipFallOutBehavior(FALLOUT_BEHAVIORS_RANDOM_CONVERSATIONS))
                return false;
            TESPackage *pPackage = CurrentPackage.GetTESPackage();
            if (pPackage) {
                if (pPackage->IsInterruptPackage())
                    return false;
            }
            return true;
        }
    }
    return false;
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

bool AIProcess::IsActorInsideAmbushArea(Actor *apActor, Actor *apTarget) {
    if (pHigh) {
        TESPackage *pPack = GetPackageThatIsRunning();
        if (!pPack)
            return false;
        if (pPack->IsActorAtSecondLocation(apTarget, apActor, false, -1.0f, false))
            return true;
    }
    return false;
}

void AIProcess::ClearGreetingInfoData() {
    if (pHigh) {
        pHigh->pGreetTopic = 0;
        ClearSubtitleItem();
    }
}

void AIProcess::QueuePlayerActivation(bool abForceGreet, TESTopicInfo *apTopicInfo) {
    HighProcessData *pTarget = pHigh;
    if (!pTarget)
        return;
    if (apTopicInfo)
        pTarget->uiActivateTopicID = apTopicInfo->GetFormID();
    pHigh->bForceGreeting = abForceGreet;
    pHigh->bQueuedActivation = true;
}

bool AIProcess::QPlayerActivationQueued() const {
    return pHigh ? pHigh->bQueuedActivation : false;
}

void AIProcess::SetupNewPackage() {
    MiddleHighProcessData *pMiddleHighProcessData = pMiddleHigh;
    pItemBeingUsed = 0;
    if (pMiddleHighProcessData) {
        pMiddleHighProcessData->iAnimActionSuccess = 2;
        HighProcessData *pHighProcessData = pHigh;
        if (pHighProcessData)
            pHighProcessData->bContinuingPackageforPC = false;
        SetCurrentActionComplete(false);
        SetTargetActivated(false);
        SetPackageIdleDone(false);
        SetPackageDoneOnce(false);
        BSUntypedPointerHandle<> outputValue = BSUntypedPointerHandle<21, 5>::hNull;
        SetFollowTarget(*reinterpret_cast<BSPointerHandle<TESObjectREFR> *>(&outputValue));
        SetEscortingPlayer(false);
        ClearTarget();
        ClearAcquireList();
        MiddleHighUtil::ClearReservation(*this, *pMiddleHigh);
        pMiddleHigh->pCurrentIdle = 0;
    }
    HighProcessData *pOtherHighProcessData = pHigh;
    if (pOtherHighProcessData) {
        pOtherHighProcessData->bActivateAnim = false;
        pHigh->fScriptPackageEndTime = 0.0f;
        pHigh->fUseItemTimer = 0.0f;
        pHigh->bStop = false;
        pHigh->fEvaluateAcquireTimer = 0.0f;
        pHigh->bWeaponAlertDrawn = false;
        pHigh->bFistsDrawn = false;
        pHigh->bProcedureDoesEquip = false;
    }
}

const BSFixedStringCS &AIProcess::GetSubtitleItem() const {
    HighProcessData *pHighProcessData = pHigh;
    if (pHighProcessData)
        return pHighProcessData->strVoiceSubtitle;
    return BSFixedStringCS::QEmptyString();
}

void AIProcess::SetSubtitleItem(const BSFixedStringCS &arSubtitleItem) {
    if (pHigh)
        pHigh->strVoiceSubtitle = arSubtitleItem;
}

void AIProcess::ClearSubtitleItem() {
    if (pHigh) {
        pHigh->strVoiceSubtitle = BSFixedStringCS::QEmptyString();
        return;
    }
}

bool AIProcess::IsAvoidAreaInAvoidPathingList(const TESObjectREFR *apRef) const {
    bool bfound = false;
    if (pHigh) {
        for (AvoidAreaStruct *parea = pHigh->pAvoidAreas; parea && !bfound; parea = parea->pNext)
            bfound = parea->pRefObj == apRef;
    }
    return bfound;
}

void AIProcess::SetAvoidWaitTimer(float aftime) {
    if (pHigh)
        pHigh->fAvoidWaitTimer = aftime;
}

float AIProcess::GetHeadTrackChangeTimer() const {
    return pHigh ? pHigh->fHeadTrackTargetTimer : 1.0f;
}

void AIProcess::SetHeadTrackChangeTimer(float afTimer) {
    HighProcessData *target = pHigh;
    if (target)
        target->fHeadTrackTargetTimer = afTimer;
}

float AIProcess::GetActivationHeight() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fActivationHeight;
    return 0.0f;
}

void AIProcess::SetActivationHeight(float afHeight) {
    if (pHigh)
        pHigh->fActivationHeight = afHeight;
}

void AIProcess::ClearLastHeadTrackTarget() {
    HighProcessData *rdx = pHigh;
    if (rdx)
        rdx->hLastTarget = BSUntypedPointerHandle<21, 5>::hNull;
}

void AIProcess::SetAnimationActiveFlag(bool abflag) {
    if (pHigh)
        pHigh->bActivateAnim = abflag;
}

void AIProcess::AddDynamicIdleCRCImpl(unsigned int auiCRC) {
    HighProcessData *data = pHigh;
    if (data) {
        data->uiCRCA[2] = data->uiCRCA[1];
        data = pHigh;
        data->uiCRCA[1] = data->uiCRCA[0];
        pHigh->uiCRCA[0] = auiCRC;
    }
}

void AIProcess::CleanUpGreetingInfo() {
    if (pHigh) {
        DialogueItem *pDialogueItem = pHigh->pGreetTopic;
        delete pDialogueItem;
        pHigh->pGreetTopic = 0;
        pHigh->hDialogTarget = 0;
        pHigh->bStop = false;
        pHigh->bGreetingFlag = false;
        pHigh->fTryTalkIdleTimer = -1.0f;
        pHigh->uiTryTalk = 0;
    }
}

void AIProcess::QueueDeathDialogue(Actor *apActor) {
    HighProcessData *pHighProcessData = pHigh;
    if (pHighProcessData && apActor && !pHighProcessData->bSpeakingDeathLine) {
        PlayerCharacter *v = pPlayer;
        QueueDialogueToSay(apActor, DT_COMBAT, DST_COMBAT_DEATH, 0, v);
        pHigh->bSpeakingDeathLine = true;
    }
}

void AIProcess::ClearDeathDialogue() {
    if (pHigh)
        pHigh->bSpeakingDeathLine = false;
}

bool AIProcess::GetGreetingsQueued() const {
    HighProcessData *values = pHigh;
    if (values && values->QueueofGreetingsArray.QSize())
        return true;
    return false;
}

DialogueItem *AIProcess::GetGreetingInfo() {
    HighProcessData *node = pHigh;
    if (!node)
        return 0;
    DialogueItem *pitem = node->pGreetTopic;
    if (!pitem || pitem->GetTopic())
        return pitem;
    CleanUpGreetingInfo();
    return 0;
}

void AIProcess::SkipRestofGreeting() {
    HighProcessData *rax_val = pHigh;
    if (rax_val) {
        DialogueItem *rax_final = static_cast<DialogueItem *>(rax_val->pGreetTopic);
        if (rax_final)
            rax_final->SetEndResponse(true);
    }
}

bool AIProcess::GetSkippingRestofGreeting() const {
    if (pHigh) {
        if (pHigh->pGreetTopic)
            return pHigh->pGreetTopic->QEndResponse();
    }
    return false;
}

void AIProcess::SetCommandState(bool abFlag, bool abWorkshopMode, Actor *apActor) {
    if (!pHigh)
        return;
    pHigh->bInCommandState = abFlag;
    if (!abFlag) {
        abWorkshopMode = false;
        if (pHigh->bInWorkShopCommandState) {
            if (pHigh) {
                pHigh->pCommandPackage = 0;
                if (pHigh)
                    pHigh->bDoingCommand = false;
            }
            if (pHigh)
                pHigh->eCommandType = COMMAND_NONE;
            if (pHigh) {
                pHigh->pCommandPackage = 0;
                if (pHigh)
                    pHigh->bDoingCommand = false;
            }
            apActor->EvaluatePackage(true, false);
        }
    }
    pHigh->bInWorkShopCommandState = abWorkshopMode;
}

bool AIProcess::GetCommandState() const {
    HighProcessData *values = pHigh;
    if (values && values->bInCommandState)
        return true;
    return false;
}

bool AIProcess::GetCommandWorkShopState() const {
    HighProcessData *values = pHigh;
    if (values && values->bInWorkShopCommandState)
        return true;
    return false;
}

TESPackage *AIProcess::GetCommandPackage() const {
    HighProcessData *target = pHigh;
    return target ? target->pCommandPackage : 0;
}

void AIProcess::SetCommandPackage(TESPackage *apPack) {
    HighProcessData *process = pHigh;
    if (!process)
        return;
    process->pCommandPackage = apPack;
    process = pHigh;
    if (!apPack) {
        if (process)
            process->bDoingCommand = false;
    } else if (process)
        process->bDoingCommand = true;
}

COMMAND_TYPE AIProcess::QCommandType() {
    return pHigh ? pHigh->eCommandType : COMMAND_NONE;
}

void AIProcess::SetCommandType(COMMAND_TYPE aeType) {
    if (pHigh)
        pHigh->eCommandType = aeType;
}

TESForm *AIProcess::GetCurrentRetrieveTarget() const {
    return pHigh ? pHigh->pRetrieveTarget : 0;
}

void AIProcess::SetQueuedDialogueTarget(BSPointerHandle<Actor> ahActor) {
    if (pHigh)
        pHigh->hQueuedDialogueTarget = ahActor;
}

bool AIProcess::QTalkingtoPC() const {
    HighProcessData *values = pHigh;
    if (values && values->bDialoguewithPlayer)
        return true;
    return false;
}

void AIProcess::SetTalkingtoPC(bool abTalking) {
    if (pHigh)
        pHigh->bDialoguewithPlayer = abTalking;
}

void AIProcess::SetBreathTimer(float afTimer) {
    if (pHigh)
        pHigh->fBreathTimer = afTimer;
}

float AIProcess::GetBreathTimer() const {
    return pHigh ? pHigh->fBreathTimer : 20.0f;
}

bool AIProcess::GetGreetingFlag() const {
    HighProcessData *values = pHigh;
    if (values && values->bGreetingFlag)
        return true;
    return false;
}

void AIProcess::SetGreetingFlag(bool abFlag) {
    if (pHigh)
        pHigh->bGreetingFlag = abFlag;
}

float AIProcess::GetSoundDelay() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fSoundDelay;
    return 0.0f;
}

void AIProcess::SetSoundDelay(float afDelay) {
    if (pHigh)
        pHigh->fSoundDelay = afDelay;
}

void AIProcess::SetIdleTimer(float aftime) {
    if (pHigh)
        pHigh->fIdleTimer = aftime;
}

void AIProcess::CallforHelp(Actor *apActor, Crime *apCrime) {
    if (apCrime)
        TaskQueueInterface::GetInstance()->QueueCallForHelp(apActor, apCrime);
}

void AIProcess::SetStaggerDirection(float afStaggerDirection) {
    if (pHigh)
        pHigh->fStaggerDirection = afStaggerDirection;
}

float AIProcess::GetStaggerDirection() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fStaggerDirection;
    return 0.0f;
}

void AIProcess::SetStaggerMagnitude(float afStaggerMagnitude) {
    if (pHigh)
        pHigh->fStaggerMagnitude = afStaggerMagnitude;
}

float AIProcess::GetStaggerMagnitude() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fStaggerMagnitude;
    return 0.0f;
}

void AIProcess::SetEvalTimer(float afTime) {
    if (pHigh)
        pHigh->fPackageEvalTimer = afTime;
}

float AIProcess::GetProcedureEvalTimer() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fProcedureEvalTimer;
    return 0.0f;
}

void AIProcess::SetProcedureEvalTimer(float afTime) {
    if (pHigh)
        pHigh->fProcedureEvalTimer = afTime;
}

void AIProcess::DelayPackAndProcEval(float afMinTime) {
    HighProcessData *node = pHigh;
    if (node) {
        float fpackEvalTimer = node->fPackageEvalTimer;
        float fprocEvalTimer = node->fProcedureEvalTimer;
        if (fpackEvalTimer <= afMinTime)
            fpackEvalTimer = afMinTime;
        pHigh->fPackageEvalTimer = fpackEvalTimer;
        if (fprocEvalTimer <= afMinTime)
            fprocEvalTimer = afMinTime;
        pHigh->fProcedureEvalTimer = fprocEvalTimer;
    }
}

void AIProcess::FinishDying(Actor *apActor) {
    if (pHigh) {
        bool bactive = bhkWorld::IsActive(apActor->TESObjectREFR::Get3D(), true, false);
        if (bactive) {
            float ftime = fHourLastProcessed;
            float fdif = Calendar::QInstance().GetHour();
            float fcurrent;
            if (fdif < ftime)
                fcurrent = ftime + 23.0f - fdif;
            else
                fcurrent = fdif - ftime;
            float threshold = Calendar::QInstance().GetTimeScale() * 0.0005f;
            bool skip = threshold > fcurrent;
            bool *pskip = &skip;
            if (*pskip)
                return;
        }
        apActor->DoDeathStuff();
        apActor->DetachHavok(0);
        apActor->SetHavokDeath(true);
        apActor->QExtra().SetRagDollData(apActor);
    }
}

const BSResource::RHandleType<BSResource::Entry<LipSynchAnim *, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,
    BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<LipSynchAnimDB::DBTraits> > &AIProcess::GetLipAnimHandle() const {
    return *(pHigh ? &pHigh->hLipSynchAnim : &hNullLipHandleC);
}

void AIProcess::SetLipAnim(const BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,
    BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<LipSynchAnimDB::DBTraits> > &arhLipSynchAnim) {
    HighProcessData *obj = pHigh;
    if (obj) {
        obj->hLipSynchAnim = arhLipSynchAnim;
        HighProcessData *pHighProcessData = pHigh;
        pHighProcessData->fLipTime = 0.0f;
    }
}

void AIProcess::SetPlantedExplosive(bool abFlag) {
    if (pHigh)
        pHigh->bPlantedExplosive = abFlag;
}

bool AIProcess::GetPlantedExplosive() const {
    HighProcessData *values = pHigh;
    if (values && values->bPlantedExplosive)
        return true;
    return false;
}

bool AIProcess::GetIsDualCasting() const {
    HighProcessData *values = pHigh;
    if (values && values->bDualCasting)
        return true;
    return false;
}

void AIProcess::SetDualCasting(bool abVal) {
    if (pHigh)
        pHigh->bDualCasting = abVal;
}

const NiPoint3 &AIProcess::GetLocationOffsetByWaterLevel(const Actor &arActor) {
    HighProcessData *pHighProcessData = pHigh;
    if (pHighProcessData) {
        arActor.OffsetLocationByWaterLevel(pHighProcessData->LocationOffsetByWaterPoint);
        return pHigh->LocationOffsetByWaterPoint;
    }
    return arActor.GetLocationOnReference();
}

void AIProcess::SetSoundOutPutModel(BGSSoundOutput *apModel) {
    if (pHigh)
        pHigh->pOutputModel = apModel;
}

BGSSoundOutput *AIProcess::GetSoundOutPutModel() const {
    return pHigh ? pHigh->pOutputModel : 0;
}

bool AIProcess::GetAutomaticFireAtLeastOnce() const {
    HighProcessData *values = pHigh;
    if (values && values->bAutomaticFireAtLeastOne)
        return true;
    return false;
}

void AIProcess::SetAutomaticFireAtLeastOnce(bool abVal) {
    if (pHigh)
        pHigh->bAutomaticFireAtLeastOne = abVal;
}

AIProcess::PendingActorHeadData::~PendingActorHeadData() {}

void AIProcess::PendingActorHeadData::DoOnTaskFinished() {
    TaskQueueInterface::GetInstance()->QueueActorHeadPostLoad(this);
}

bool AIProcess::QFaceGenLoadPending() const {
    return pHigh ? pHigh->bFaceGenLoadPending : false;
}

BSPointerHandle<TESObjectREFR> AIProcess::GetLastGreeted() const {
    return pHigh ? pHigh->hGreetActor : BSUntypedPointerHandle<>::hNull;
}

void AIProcess::SetLastGreeted(BSPointerHandle<TESObjectREFR> ahRef) {
    if (pHigh)
        pHigh->hGreetActor = ahRef;
}

const BSSoundHandle &AIProcess::GetSoundHandle(ACTOR_SOUND_HANDLE aeType) const {
    if (pHigh)
        return pHigh->SoundHandle[aeType];
    return BSSoundHandle::NullHandle;
}

void AIProcess::StopSoundHandle(ACTOR_SOUND_HANDLE aeType) {
    if (pHigh) {
        if (pHigh->SoundHandle[aeType].IsValid()) {
            if (pHigh->SoundHandle[aeType].IsPlaying())
                pHigh->SoundHandle[aeType].Stop();
            pHigh->SoundHandle[aeType].Release(true);
            pHigh->SoundHandle[aeType] = BSSoundHandle::NullHandle;
        }
    }
}

bool AIProcess::GetMovementStopped() const {
    HighProcessData *values = pHigh;
    if (values && values->bStop)
        return true;
    return false;
}

void AIProcess::ClearMovementStopped() {
    if (pHigh)
        pHigh->bStop = false;
}

BSPointerHandle<TESObjectREFR> AIProcess::GetDoorActivated() const {
    HighProcessData *member = pHigh;
    return BSPointerHandle<TESObjectREFR>(member ? member->hLastExtDoorActivated : BSUntypedPointerHandle<21, 5>::hNull);
}

float AIProcess::GetDetectionModifier() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fDetectionModifier;
    return 0.0f;
}

void AIProcess::ForceDetectionUpdate() {
    if (pHigh)
        pHigh->UpdateDetectionTimer.ForceTrigger();
}

float AIProcess::GetGreetingTimer() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fGreetingTimer;
    return 0.0f;
}

void AIProcess::SetGreetingTimer(float afTimer) {
    if (pHigh)
        pHigh->fGreetingTimer = afTimer;
}

float AIProcess::GetDyingTimer() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fDyingTimer;
    return 0.0f;
}

void AIProcess::SetDyingTimer(float afTimer) {
    if (pHigh)
        pHigh->fDyingTimer = afTimer;
}

TESTopicInfo *AIProcess::GetLastGreeting() const {
    return pHigh ? pHigh->pLastGreeting : 0;
}

void AIProcess::SetLastGreeting(TESTopicInfo *apInfo) {
    if (pHigh)
        pHigh->pLastGreeting = apInfo;
}

TESTopicInfo *AIProcess::GetNextGreeting() const {
    return pHigh ? pHigh->pNextGreeting : 0;
}

void AIProcess::SetNextGreeting(TESTopicInfo *apInfo) {
    if (pHigh)
        pHigh->pNextGreeting = apInfo;
}

float AIProcess::GetExclusiveTimer() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fExclusiveTimer;
    return 0.0f;
}

void AIProcess::SetExclusiveTimer(float afTimer) {
    if (pHigh)
        pHigh->fExclusiveTimer = afTimer;
}

bool AIProcess::ContinuingPackageforPC() const {
    HighProcessData *values = pHigh;
    if (values && values->bContinuingPackageforPC)
        return true;
    return false;
}

void AIProcess::SetContinuingPackage(bool abContinuing) {
    if (pHigh)
        pHigh->bContinuingPackageforPC = abContinuing;
}

void AIProcess::SetPackageEndTimerValue(float afTime) {
    if (pHigh)
        pHigh->fScriptPackageEndTime = afTime;
}

float AIProcess::GetPackageEndTimerValue() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fScriptPackageEndTime;
    return 0.0f;
}

bool AIProcess::GetStartedConversation() const {
    if (pHigh)
        return pHigh->bStartedDialogue;
    return false;
}

void AIProcess::SetStartedConversation(bool abStart) {
    if (pHigh)
        pHigh->bStartedDialogue = abStart;
}

float AIProcess::GetSceneHeadTrackTimer() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fSceneHeadTrackTimer;
    return 0.0f;
}

void AIProcess::SetSceneHeadTrackTimer(float afTime) {
    HighProcessData *pHighProcessData = pHigh;
    if (pHighProcessData)
        pHighProcessData->fSceneHeadTrackTimer = afTime;
}

float AIProcess::GetPCapVoiceFailsafeTimer() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fPCapVoiceFailsafeTimer;
    return 0.0f;
}

void AIProcess::SetPCapVoiceFailsafeTimer(float afTime) {
    if (pHigh)
        pHigh->fPCapVoiceFailsafeTimer = afTime;
}

int AIProcess::GetNumberGuardsArresting() const {
    return pHigh ? pHigh->iNumberGuardsPursuing : 0;
}

void AIProcess::ModNumberGuardsArresting(int ivalue) {
    if (pHigh)
        pHigh->iNumberGuardsPursuing += ivalue;
}

void AIProcess::SetNumberGuardsArresting(int ivalue) {
    if (pHigh)
        pHigh->iNumberGuardsPursuing = ivalue;
}

void AIProcess::SetArrested(bool abFlag) {
    if (pHigh)
        pHigh->bArrested = abFlag;
}

bool AIProcess::GetArrested() const {
    HighProcessData *values = pHigh;
    if (values && values->bArrested)
        return true;
    return false;
}

void AIProcess::SetBumped(BUMP_TYPE aeFlag) {
    if (pHigh)
        pHigh->eBumped = aeFlag;
}

BUMP_TYPE AIProcess::GetBumped() const {
    HighProcessData *data_ptr = pHigh;
    if (data_ptr) {
        HighProcessData *data = data_ptr;
        return data->eBumped;
    } else {
        return BUMP_TYPE_NONE;
    }
}

void AIProcess::FillBumpTimer() {
    if (pHigh)
        pHigh->fBumpReactionTimer.SetRemainingTime(fBumpReactionSmallWaitTimer.uValue.f);
}

AIProcess::FADE_STATE AIProcess::GetFadeState() const {
    return pHigh ? pHigh->eFadeState : FADE_NORMAL;
}

float AIProcess::GetElevatorFadeTimer() {
    HighProcessData *values = pHigh;
    if (values)
        return values->fElevatorFadeTimer;
    return 0.0f;
}

void AIProcess::SetElevatorFadeTimer(float afTime) {
    if (pHigh)
        pHigh->fElevatorFadeTimer = afTime;
}

bool AIProcess::DoesFadeProhibitAction() const {
    bool bresult = false;
    if (pHigh) {
        switch (pHigh->eFadeState) {
        case FADE_TELEPORT_IN:
        case FADE_TELEPORT_OUT:
        case FADE_OUT_DISABLE:
        case FADE_OUT_DELETE:
            bresult = true;
            break;
        }
    }
    return bresult;
}

float AIProcess::GetFadeAlpha() const {
    return pHigh ? pHigh->fFadeAlpha : 1.0f;
}

void AIProcess::FadeAndDelete(Actor *apActor) {
    HighProcessData *pHighProcessData = pHigh;
    if (pHighProcessData) {
        pHighProcessData->eFadeState = FADE_OUT_DELETE;
        pHighProcessData = pHigh;
        pHighProcessData->pTeleportFadeRef = 0;
        pHighProcessData = pHigh;
        if (!(0.0f < pHighProcessData->fFadeAlpha))
            pHighProcessData->fFadeAlpha = 1.0f;
        apActor->StopCombat();
        apActor->StopMoving(1.0f);
    }
}

void AIProcess::FadeAndDisable(Actor *apActor) {
    HighProcessData *pHighProcessData = pHigh;
    if (!pHighProcessData)
        return;
    HighProcessData *sub = pHighProcessData;
    sub->eFadeState = FADE_OUT_DISABLE;
    sub = pHigh;
    sub->pTeleportFadeRef = 0;
    sub = pHigh;
    if (!(0.0f < sub->fFadeAlpha))
        sub->fFadeAlpha = 1.0f;
    apActor->StopMoving(1.0f);
}

bool AIProcess::FadeUpdate(Actor *apActor, float afFadeDuration) {
    if (pHigh) {
        if (!pHigh->eFadeState) {
            if (pHigh->fFadeAlpha >= 1.0f) {
                if (pHigh->fMaxAlpha != 1.0f)
                    apActor->UpdateAlpha();
                return false;
            }
            pHigh->fFadeAlpha = 1.0f;
            apActor->UpdateAlpha();
            return false;
        }
        float alphaStep;
        if (afFadeDuration != 0.0f) {
            alphaStep = appTimer.QDeltaSeconds() / afFadeDuration;
        } else if (apActor == pPlayer) {
            alphaStep = appTimer.QDeltaSeconds() / fPlayerTeleportFadeSeconds.uValue.f;
        } else if (GetIsSummonedCreature() && pHigh->eFadeState == FADE_OUT_DELETE)
            alphaStep = appTimer.QDeltaSeconds() / fSummonedCreatureFadeOutSeconds.uValue.f;
        else
            alphaStep = appTimer.QDeltaSeconds() / fActorTeleportFadeSeconds.uValue.f;
        AIProcess::FADE_STATE fadeState = pHigh->eFadeState;
        if (fadeState == FADE_IN || fadeState == FADE_TELEPORT_IN) {
            pHigh->fFadeAlpha += alphaStep;
            if (pHigh->fFadeAlpha > 1.0f) {
                pHigh->fFadeAlpha = 1.0f;
                pHigh->eFadeState = FADE_NORMAL;
            }
        } else if (fadeState == FADE_OUT) {
            if (pHigh->fFadeAlpha > 0.0f) {
                pHigh->fFadeAlpha -= alphaStep;
                if (pHigh->fFadeAlpha < 0.0f) {
                    pHigh->fFadeAlpha = 0.0f;
                    pHigh->pTeleportFadeRef = 0;
                }
            }
        } else if (fadeState == FADE_TELEPORT_OUT) {
            if (apActor == pPlayer) {
                pHigh->fFadeAlpha = 1.0f;
                TESObjectREFR *ptempref = pHigh->pTeleportFadeRef;
                pHigh->pTeleportFadeRef = 0;
                if (ptempref)
                    ptempref->ActivateRef(apActor, 0, 1, false, false, false);
                pHigh->eFadeState = FADE_NORMAL;
                return true;
            }
            pHigh->fFadeAlpha -= alphaStep;
            if (pHigh->fFadeAlpha < 0.0f) {
                pHigh->fFadeAlpha = 0.0f;
                TESObjectREFR *reference = pHigh->pTeleportFadeRef;
                pHigh->pTeleportFadeRef = 0;
                if (reference) {
                    pHigh->hLastExtDoorActivated = BSUntypedPointerHandle<21, 5>::hNull;
                    apActor->ClearMovementBlockedPackage();
                    reference->ActivateRef(apActor, 0, 1, false, false, false);
                }
                if (apActor != pPlayer && apActor->GetDesiredProcessLevel()) {
                    if (pHigh)
                        pHigh->eFadeState = FADE_NORMAL;
                    return true;
                }
                if (pHigh && pHigh->eFadeState != FADE_OUT_DISABLE && pHigh->eFadeState != FADE_OUT_DELETE) {
                    pHigh->eFadeState = FADE_TELEPORT_IN;
                    pHigh->pTeleportFadeRef = 0;
                    if (pHigh->fFadeAlpha >= 1.0f)
                        pHigh->fFadeAlpha = 0.0f;
                }
            }
        } else if (fadeState == FADE_OUT_DELETE) {
            pHigh->fFadeAlpha -= alphaStep;
            if (pHigh->fFadeAlpha < 0.0f && apActor->Get3D()) {
                pHigh->fFadeAlpha = 0.0f;
                apActor->Set3D(0, true);
                apActor->SetDelete(true);
                if (apActor->GetRefPersists())
                    apActor->SetWantsDelete(true);
            }
        } else if (fadeState == FADE_OUT_DISABLE) {
            pHigh->fFadeAlpha -= alphaStep;
            if (pHigh->fFadeAlpha < 0.0f) {
                pHigh->fFadeAlpha = 0.0f;
                Script::AddPendingDisabledReference(apActor, false);
            }
        }
        apActor->UpdateAlpha();
    }
    return DoesFadeProhibitAction();
}

void AIProcess::SkipFadeIn(Actor *apActor) {
    HighProcessData *pHighProcessData = pHigh;
    if (!pHighProcessData)
        return;
    unsigned int v = pHighProcessData->eFadeState;
    v -= 1;
    if (v & 0xFFFFFFFD)
        return;
    pHighProcessData->fFadeAlpha = 1.0f;
    HighProcessData *pOtherHighProcessData = pHigh;
    pOtherHighProcessData->eFadeState = FADE_NORMAL;
    apActor->UpdateAlpha();
}

void AIProcess::ForceFadeToNormal(Actor *apActor) {
    if (pHigh) {
        pHigh->fFadeAlpha = 1.0f;
        pHigh->eFadeState = FADE_NORMAL;
        apActor->UpdateAlpha();
    }
}

namespace {

BSSpinLock PendingLock;
PendingTrack PendingTrackStaticDataA[32];

}  // namespace

void AIProcess::ResetEyeTracking(Actor *apForActor) {
    if (pHigh) {
        unsigned int *id = &pHigh->uiEyeTrackHandle;
        if (*id != EyeTrackingService::uiInvalidEyeHandleC)
            EyeTrackingService::RemoveEyeTarget(*id, 0);
        BSFaceGenAnimationData *pFaceGenAnimationData = GetFaceAnimationData(*apForActor);
        SetupEyeTrackingTarget(*pHigh, apForActor, 0, pFaceGenAnimationData);
    }
}

void AIProcess::SetLookAt(Actor *apActor, const NiPoint3 &arTarget) {
    MiddleHighProcessData *pMiddleHighProcessData = pMiddleHigh;
    if (pMiddleHighProcessData) {
        if (!PendingHeadTrackQueue::CheckPendingAndUpdateTarget(pMiddleHighProcessData, arTarget)) {
            pMiddleHigh->bLookAt = true;
            PendingHeadTrackQueue::DoLookAt(pMiddleHigh, apActor, arTarget);
        }
    }
}

bool AIProcess::GetLookAt() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values && values->bLookAt)
        return true;
    return false;
}

const NiPoint3 &AIProcess::GetLookAtLocation() const {
    return *(pMiddleHigh ? &pMiddleHigh->LookAtLocation : &NiPoint3::ZERO);
}

void AIProcess::DisableLookAt(Actor &arActor) {
    if (pMiddleHigh) {
        pMiddleHigh->bLookAt = false;
        PendingHeadTrackQueue::RemovePending(pMiddleHigh);
        if (pMiddleHigh) {
            if (pMiddleHigh->bUsingPathingFaceTargetWhileTrackingOutOfRange && !arActor.IsInCombat())
                arActor.ClearLookAtTarget();
            pMiddleHigh->bUsingPathingFaceTargetWhileTrackingOutOfRange = false;
        }
    }
}

void AIProcess::SetHeadTrackPathingFaceTarget(Actor &arActor, const NiPoint3 &arTarget) {
    if (!pMiddleHigh)
        return;
    float fValue = 1.0f;
    arActor.SetLookAtTarget(arTarget, 1.1754944e-38f, fValue, fValue);
    pMiddleHigh->bUsingPathingFaceTargetWhileTrackingOutOfRange = true;
}

void AIProcess::ClearHeadTrackFaceTarget(Actor &arActor) {
    MiddleHighProcessData *pMiddleHighProcessData = pMiddleHigh;
    if (pMiddleHighProcessData) {
        if (pMiddleHighProcessData->bUsingPathingFaceTargetWhileTrackingOutOfRange) {
            if (!arActor.IsInCombat())
                arActor.ClearLookAtTarget();
        }
        pMiddleHigh->bUsingPathingFaceTargetWhileTrackingOutOfRange = false;
    }
}

bool AIProcess::IsHeadTrackPathingToFaceTarget() const {
    MiddleHighProcessData *values = pMiddleHigh;
    if (values && values->bUsingPathingFaceTargetWhileTrackingOutOfRange)
        return true;
    return false;
}

void AIProcess::SetDefaultHeadTrackTarget(Actor *apForActor, TESObjectREFR *apRef) {
    if (pHigh) {
        BSFaceGenAnimationData *pFaceGenAnimationData = GetFaceAnimationData(*apForActor);
        SetHeadTrackTargetUtil(*pHigh, *pMiddleHigh, apForActor, HEAD_TRACK_TYPE_DEFAULT, apRef, pFaceGenAnimationData);
    }
}

void AIProcess::SetActionHeadTrackTarget(Actor *apForActor, TESObjectREFR *apRef) {
    if (pHigh)
        SetHeadTrackTargetActorsOnly(*pHigh, *pMiddleHigh, apForActor, HEAD_TRACK_TYPE_ACTION, apRef, GetFaceAnimationData(*apForActor));
}

void AIProcess::SetScriptHeadTrackTarget(Actor *apForActor, TESObjectREFR *apRef) {
    HighProcessData *pHighProcessData = pHigh;
    if (!pHighProcessData)
        return;
    if (apForActor == apRef)
        return;
    ClearAllHeadTrackTargets(apForActor);
    BSFaceGenAnimationData *pFaceGenAnimationData = GetFaceAnimationData(*apForActor);
    MiddleHighProcessData *pMiddleHighProcessData = pMiddleHigh;
    HighProcessData *pOtherHighProcessData = pHigh;
    SetHeadTrackTargetUtil(*pOtherHighProcessData, *pMiddleHighProcessData, apForActor, HEAD_TRACK_TYPE_SCRIPT, apRef,
        pFaceGenAnimationData);
}

void AIProcess::SetCombatHeadTrackTarget(Actor *apForActor, TESObjectREFR *apRef) {
    if (pHigh)
        SetHeadTrackTargetUtil(*pHigh, *pMiddleHigh, apForActor, HEAD_TRACK_TYPE_COMBAT, apRef, GetFaceAnimationData(*apForActor));
}

void AIProcess::SetDialogHeadTrackTarget(Actor *apForActor, TESObjectREFR *apRef) {
    BSFaceGenAnimationData *object;
    if (pHigh) {
        object = GetFaceAnimationData(*apForActor);
        SetHeadTrackTargetUtil(*pHigh, *pMiddleHigh, apForActor, HEAD_TRACK_TYPE_DIALOG, apRef, object);
    }
}

void AIProcess::SetProcedureHeadTrackTarget(Actor *apForActor, TESObjectREFR *apRef) {
    BSFaceGenAnimationData *object;
    if (pHigh) {
        object = GetFaceAnimationData(*apForActor);
        SetHeadTrackTargetUtil(*pHigh, *pMiddleHigh, apForActor, HEAD_TRACK_TYPE_PROCEDURE, apRef, object);
    }
}

void AIProcess::ClearDefaultHeadTrackTarget(Actor *apForActor) {
    if (pHigh) {
        BSFaceGenAnimationData *rax = GetFaceAnimationData(*apForActor);
        BSUntypedPointerHandle<> r8d = BSUntypedPointerHandle<21, 5>::hNull;
        HighProcessData *rcx = pHigh;
        MiddleHighProcessData *rdx = pMiddleHigh;
        rcx->HeadTrackingTargets[0] = r8d;
        rcx->HeadTrackingTargetFlags[0] = false;
        OnNewHeadTrackTarget(*rcx, *rdx, apForActor, rax);
    }
}

void AIProcess::ClearActionHeadTrackTarget(Actor *apForActor, bool abHoldDefault) {
    BSFaceGenAnimationData *object;
    if (pHigh) {
        object = GetFaceAnimationData(*apForActor);
        ClearHeadTrackTarget_OptionalDefaultHold(*pHigh, *pMiddleHigh, apForActor, HEAD_TRACK_TYPE_ACTION, abHoldDefault, object);
    }
}

void AIProcess::ClearScriptHeadTrackTarget(Actor *apForActor) {
    if (!pHigh)
        return;
    BSFaceGenAnimationData *pFaceGenAnimationData = GetFaceAnimationData(*apForActor);
    BSUntypedPointerHandle<> hObject = BSUntypedPointerHandle<21, 5>::hNull;
    HighProcessData *pHighProcessData = pHigh;
    MiddleHighProcessData *pMiddleHighProcessData = pMiddleHigh;
    pHighProcessData->HeadTrackingTargets[4] = hObject;
    pHighProcessData->HeadTrackingTargetFlags[4] = false;
    OnNewHeadTrackTarget(*pHighProcessData, *pMiddleHighProcessData, apForActor, pFaceGenAnimationData);
    pHigh->fHeadTrackTargetTimer = 0.0f;
    if (!apForActor)
        return;
    apForActor->fUpdateTargetTimer = 0.0f;
}

void AIProcess::ClearCombatHeadTrackTarget(Actor *apForActor) {
    if (!pHigh)
        return;
    BSFaceGenAnimationData *pFaceGenAnimationData = GetFaceAnimationData(*apForActor);
    BSUntypedPointerHandle<> hObject = BSUntypedPointerHandle<21, 5>::hNull;
    HighProcessData *pHighProcessData = pHigh;
    MiddleHighProcessData *pMiddleHighProcessData = pMiddleHigh;
    pHighProcessData->HeadTrackingTargets[2] = hObject;
    pHighProcessData->HeadTrackingTargetFlags[2] = false;
    OnNewHeadTrackTarget(*pHighProcessData, *pMiddleHighProcessData, apForActor, pFaceGenAnimationData);
}

void AIProcess::ClearProcedureHeadTrackTarget(Actor *apForActor, bool abHoldDefault) {
    if (pHigh) {
        ClearHeadTrackTarget_OptionalDefaultHold(*pHigh, *pMiddleHigh, apForActor, HEAD_TRACK_TYPE_PROCEDURE, abHoldDefault,
            GetFaceAnimationData(*apForActor));
        if (abHoldDefault) {
            HighProcessData *pHighProcessData = pHigh;
            if ((pHighProcessData ? pHighProcessData->HeadTrackingTargets[0] : BSUntypedPointerHandle<21, 5>::hNull) && pHighProcessData)
                pHighProcessData->fHeadTrackTargetTimer = fAIHoldDefaultHeadTrackTimer.uValue.f;
        }
    }
}

bool AIProcess::CanSetDefaultHeadTrackTarget() const {
    HighProcessData *state = pHigh;
    if (!state)
        return false;
    bool bfound = false;
    for (unsigned int i = 5; i && !bfound; --i)
        bfound = state->HeadTrackingTargetFlags[i];
    if (!bfound && state->fHeadTrackTargetTimer < 0.0f)
        return true;
    return false;
}

bool AIProcess::CanSetCombatHeadTrackTarget() const {
    HighProcessData *data = pHigh;
    if (data) {
        if (!data->HeadTrackingTargetFlags[3])
            return true;
    }
    return false;
}

BSPointerHandle<TESObjectREFR> AIProcess::GetCurrentHeadTrackTarget(AIProcess::HEAD_TRACK_TYPE aType) const {
    return *(pHigh ? &pHigh->HeadTrackingTargets[aType] : &BSUntypedPointerHandle<>::hNull);
}

AIProcess::HEAD_TRACK_TYPE AIProcess::GetCurrentHeadTrackType() const {
    AIProcess::HEAD_TRACK_TYPE eValue = HEAD_TRACK_TYPE_DEFAULT;
    if (pHigh) {
        for (int i = 5; i > 0; --i) {
            if (pHigh->HeadTrackingTargetFlags[i]) {
                eValue = static_cast<AIProcess::HEAD_TRACK_TYPE>(i);
                break;
            }
        }
    }
    return eValue;
}

const char *AIProcess::GetCurrentHeadTrackTypeString() const {
    int iresult = 0;
    if (pHigh) {
        for (int i = 5; i > 0; --i) {
            if (pHigh->HeadTrackingTargetFlags[i]) {
                iresult = i;
                break;
            }
        }
    }
    switch (iresult) {
    case 0:
        return "DEFAULT";
    case 1:
        return "ACTION";
    case 2:
        return "COMBAT";
    case 3:
        return "DIALOG";
    case 4:
        return "SCRIPT";
    default:
        return "NONE";
    }
}

bool AIProcess::GetForceRotate() const {
    HighProcessData *values = pHigh;
    if (values && values->bForceRotate)
        return true;
    return false;
}

BSPointerHandle<TESObjectREFR> AIProcess::GetLastHeadTrackTarget() const {
    HighProcessData *owner = pHigh;
    return BSPointerHandle<TESObjectREFR>(owner ? owner->hLastTarget : BSUntypedPointerHandle<21, 5>::hNull);
}

float AIProcess::GetDeathForce() const {
    return pHigh ? pHigh->fDeathForce : 1.0f;
}

void AIProcess::SetDeathForce(float afDeathForce) {
    if (pHigh)
        pHigh->fDeathForce = afDeathForce;
}

void AIProcess::ClearDeathForce() {
    HighProcessData *target = pHigh;
    if (target)
        target->fDeathForce = fDeathForceCleared.uValue.f;
}

const NiPoint3 &AIProcess::GetDeathForceDirection() const {
    return *(pHigh ? &pHigh->DeathForceDirection : &NiPoint3::ZERO);
}

bool AIProcess::GetAllowDeathForce() const {
    HighProcessData *data_ptr = pHigh;
    if (data_ptr)
        return data_ptr->bAllowDeathForce;
    return true;
}

void AIProcess::SetAllowDeathForce(bool abAllowDeathForce) {
    if (pHigh)
        pHigh->bAllowDeathForce = abAllowDeathForce;
}

TESIdleForm *AIProcess::GetCurrentProcessIdle() const {
    return pHigh ? pHigh->pIdleToPlay : 0;
}

void AIProcess::SetCurrentProcessIdle(TESIdleForm *apIdle) {
    if (pHigh)
        pHigh->pIdleToPlay = apIdle;
}

void AIProcess::SetCurrentProcessIdleTarget(BSPointerHandle<TESObjectREFR> ahRef) {
    HighProcessData *r8_val = pHigh;
    if (r8_val)
        r8_val->hIdleTarget = ahRef;
}

float AIProcess::GetActorLightLevel() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fLightLevel;
    return 0.0f;
}

void AIProcess::SetActorLightLevel(float aflight) {
    if (pHigh)
        pHigh->fLightLevel = aflight;
}

void AIProcess::SetPathLookAtTarget(BSPointerHandle<TESObjectREFR> ahRef) {
    if (pHigh)
        pHigh->hPathLookAtTarget = ahRef;
}

void AIProcess::ClearPathLookTarget(BSPointerHandle<TESObjectREFR> ahRef) {
    HighProcessData *pHighProcessData = pHigh;
    if (!pHighProcessData)
        return;
    if (pHighProcessData->hPathLookAtTarget != ahRef)
        return;
    pHighProcessData->hPathLookAtTarget = BSUntypedPointerHandle<21, 5>::hNull;
}

BSPointerHandle<TESObjectREFR> AIProcess::GetPathLookAtTarget() const {
    return BSPointerHandle<TESObjectREFR>(pHigh ? pHigh->hPathLookAtTarget : BSUntypedPointerHandle<21, 5>::hNull);
}

namespace {

int FindSortedActorKnowledgeFunctor::operator()(unsigned int aiTargetID,
                                              const BSTTuple<unsigned int, NiPointer<ActorKnowledge> > &arData) const {
    if (aiTargetID > arData.First)
        return 1;
    return aiTargetID < arData.First ? -1 : 0;
}

bool CheckShouldListen(Actor *apOwner, Actor *apTarget) {
    bool breturn = false;
    if (CheckShouldSpectate(apOwner, apTarget)) {
        breturn = true;
    } else if (CheckAggroRadius(apOwner, apTarget)) {
        breturn = true;
    } else if (CheckShouldAggro(apOwner, apTarget)) {
        breturn = true;
    } else if (CheckShouldHelp(apOwner, apTarget)) {
        breturn = true;
    } else if (CheckShouldAvoid(apOwner, apTarget)) {
        breturn = true;
    } else if (CheckShouldWarnToLeave(apOwner, apTarget)) {
        breturn = true;
    } else if (CheckShouldCallTrespassAlarm(apOwner, apTarget)) {
        breturn = true;
    } else if (CheckShouldArrest(apOwner, apTarget)) {
        breturn = true;
    } else if (CheckShouldReactToDeadBody(apOwner, apTarget))
        breturn = true;
    return breturn;
}

}  // namespace

ActorKnowledge *AIProcess::GetActorKnowledge(Actor *apTarget) const {
    if (pHigh)
        return GetActorKnowledge_Util(*pHigh, apTarget);
    return 0;
}

namespace {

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

VOICE_STATE AIProcess::GetCurrentVoiceState() const {
    return pHigh ? pHigh->eVoiceState : VOICE_NONE;
}

void AIProcess::SetCurrentVoiceState(VOICE_STATE aeState) {
    if (pHigh)
        pHigh->eVoiceState = aeState;
}

TESShout *AIProcess::GetCurrentShout() const {
    return pHigh ? pHigh->pCurrentShout : 0;
}

TESShout::VariationID AIProcess::GetCurrentShoutVariation() const {
    HighProcessData *data_ptr = pHigh;
    if (data_ptr) {
        HighProcessData *data = data_ptr;
        return data->eCurrentShoutVariation;
    } else {
        return TESShout::SHOUT_VARIATION_NONE;
    }
}

void AIProcess::SetCurrentShoutVariation(TESShout::VariationID aeVariation) {
    if (pHigh)
        pHigh->eCurrentShoutVariation = aeVariation;
}

float AIProcess::GetVoiceTimeElapsed() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fVoiceTimeElapsed;
    return 0.0f;
}

void AIProcess::SetVoiceTimeElapsed(float afTime) {
    if (pHigh)
        pHigh->fVoiceTimeElapsed = afTime;
}

float AIProcess::GetVoiceRecoveryTime() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fVoiceRecoveryTime;
    return 0.0f;
}

void AIProcess::SetVoiceRecoveryTime(float afDelay) {
    if (pHigh)
        pHigh->fVoiceRecoveryTime = afDelay;
}

bool AIProcess::GetStopShoutAudioManually() const {
    return pHigh != 0 && pHigh->bStopShoutAudioManually;
}

void AIProcess::SetStopShoutAudioManually(bool abVal) {
    if (pHigh)
        pHigh->bStopShoutAudioManually = abVal;
}

const NiPointer<BGSAttackData> &AIProcess::GetAttackData() {
    return *(pHigh ? &pHigh->spAttackData : &BGSAttackData::QNull());
}

bool AIProcess::FindAttackData(Actor *apActor, const BSFixedString &arAttackEvent, NiPointer<BGSAttackData> &arspAttackData) {
    bool bresult = false;
    if (pHigh) {
        bresult = apActor->GetAttackDataMap()->FindAttackData(arAttackEvent, pHigh->spAttackData);
        arspAttackData = pHigh->spAttackData;
    }
    return bresult;
}

bool AIProcess::QAllowForceReadyWeapon() const {
    HighProcessData *values = pHigh;
    if (values && values->bAllowForceReadyWeapon)
        return true;
    return false;
}

void AIProcess::SetAllowForceReadyWeapon(bool abFlag) {
    if (pHigh)
        pHigh->bAllowForceReadyWeapon = abFlag;
}

void AIProcess::SetActivateReady(bool abFlag) {
    if (pHigh)
        pHigh->bActivateReady = abFlag;
}

bool AIProcess::QActivateReady() const {
    HighProcessData *values = pHigh;
    if (values && values->bActivateReady)
        return true;
    return false;
}

bool AIProcess::QProcedureDoesEquip() const {
    HighProcessData *values = pHigh;
    if (values && values->bProcedureDoesEquip)
        return true;
    return false;
}

void AIProcess::SetProcedureDoesEquip(bool abFlag) {
    if (pHigh)
        pHigh->bProcedureDoesEquip = abFlag;
}

bool AIProcess::GetDialogueQueueEmpty() const {
    if (!pHigh || pHigh->QueueofGreetingsArray.QEmpty())
        return true;
    return false;
}

PLAYER_ACTION AIProcess::GetPlayerActionReactionType() const {
    return pHigh ? pHigh->ePlayerActionReactionType : PLAYER_ACTION_NONE;
}

void AIProcess::SetPlayerActionReactionType(PLAYER_ACTION aeAction) {
    if (pHigh)
        pHigh->ePlayerActionReactionType = aeAction;
}

void AIProcess::SetLastBumpDirection(float afDirection) {
    if (pHigh)
        pHigh->fLastBumpDirection = afDirection;
}

float AIProcess::GetLastBumpDirection() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fLastBumpDirection;
    return 0.0f;
}

void AIProcess::QueueUpdateMovmentTypeCache(bool abShouldQueue) {
    if (pHigh)
        pHigh->bUpdateMovmentTypeCacheQueued = abShouldQueue;
}

bool AIProcess::ShouldPerformQueuedMovmentTypeCache() const {
    HighProcessData *values = pHigh;
    if (values && values->bUpdateMovmentTypeCacheQueued)
        return true;
    return false;
}

bool AIProcess::GetCachedMovementType(Movement::TypeData &arOutMovementType) const {
    HighProcessData *pHighProcessData = pHigh;
    if (pHighProcessData) {
        if (pHighProcessData->CurrentMovementType.TypeName.QLength()) {
            arOutMovementType = pHigh->CurrentMovementType;
            return true;
        }
    }
    return false;
}

Crime *AIProcess::GetCrimeReaction() {
    return pHigh ? pHigh->pCrimeToReactTo : 0;
}

bool AIProcess::GetFreezeGraphLocomotionChannel() const {
    HighProcessData *values = pHigh;
    if (values && values->bFreezeGraphLocomotionChannels)
        return true;
    return false;
}

void AIProcess::FreezeGraphLocomotionChannel(bool abFreeze) {
    if (pHigh)
        pHigh->bFreezeGraphLocomotionChannels = abFreeze;
}

bool AIProcess::GetFreezeGraphLocomotionEvents() const {
    HighProcessData *values = pHigh;
    if (values && values->bFreezeGraphLocomotionEvents)
        return true;
    return false;
}

void AIProcess::FreezeGraphLocomotionEvents(bool abFreeze) {
    if (pHigh)
        pHigh->bFreezeGraphLocomotionEvents = abFreeze;
}

void AIProcess::GetLastGraphMotionVariables(bool &arbIsAllowingRotation, bool &arbIsGraphDriven) const {
    HighProcessData *object = pHigh;
    arbIsAllowingRotation = object && object->bLastGraphAllowRotation;
    HighProcessData *pHighProcessData = pHigh;
    if (pHighProcessData && pHighProcessData->bLastGraphDriven)
        arbIsGraphDriven = true;
    else
        arbIsGraphDriven = false;
}

void AIProcess::SetLastGraphMotionVariables(bool abIsAllowingRotation, bool abIsGraphDriven) {
    HighProcessData *pHighProcessData = pHigh;
    if (pHighProcessData) {
        pHighProcessData->bLastGraphAllowRotation = abIsAllowingRotation;
        pHighProcessData = pHigh;
        pHighProcessData->bLastGraphDriven = abIsGraphDriven;
    }
}

float AIProcess::GetAbsorbTimer() const {
    HighProcessData *values = pHigh;
    if (values)
        return values->fAbsorbVisualTimer;
    return 0.0f;
}

void AIProcess::SetAbsorbTimer(float afValue) {
    HighProcessData *node = pHigh;
    if (node) {
        if (afValue <= 0.0f)
            afValue = 0.0f;
        node->fAbsorbVisualTimer = afValue;
    }
}

void AIProcess::SetFaceGenGeomHandle(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,
    BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSModelDB::DBTraits> > &arhFaceGenGeomHandle) {
    if (pHigh)
        pHigh->hFaceGenGeomHandle = arhFaceGenGeomHandle;
}

unsigned int AIProcess::QEventID() const {
    return pHigh ? pHigh->uiRandomEventID : -1;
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

bool AIProcess::GetAnimationGraphDelta(NiPoint3 &arAnimDelta, float &arfTimeDelta) const {
    if (pHigh) {
        HighProcessData *target = pHigh;
        arAnimDelta = target->nipAnimationDelta;
        arfTimeDelta = pHigh->fAnimationUpdateDeltaTime;
    }
    return pHigh != 0;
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

void AIProcess::ClearDesiredPathingData() {
    if (pHigh) {
        pHigh->PathingCurrentMovementSpeed = NiPoint3::ZERO;
        pHigh->PathingCurrentRotationSpeed = NiPoint3::ZERO;
        pHigh->PathingDesiredPosition = NiPoint3::ZERO;
        pHigh->PathingDesiredOrientation = NiPoint3::ZERO;
        pHigh->PathingDesiredMovementSpeed = NiPoint3::ZERO;
        pHigh->PathingDesiredRotationSpeed = NiPoint3::ZERO;
        pHigh->bPathingRequestQuickTurn = false;
    }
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

bool AIProcess::QPathingIdleSelectionEnums(MovementLargeDelta::IdleSelectionData &arOutIdleEnums) const {
    HighProcessData *sub = pHigh;
    bool bret = sub ? true : false;
    if (sub) {
        arOutIdleEnums.FromState = sub->PathingIdleSelectionEnums.FromState;
        arOutIdleEnums.ToState = sub->PathingIdleSelectionEnums.ToState;
    }
    return bret;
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

void AIProcess::MoveToMiddleHigh() {
    ucProcessLevel = 1;
    if (!pMiddleHigh) {
        if (!pMiddleLow)
            pMiddleLow = new MiddleLowProcessData;
        pMiddleHigh = new MiddleHighProcessData;
        if (!pCachedValues)
            pCachedValues = new CachedValues;
    } else if (pHigh) {
        delete pHigh;
        pHigh = 0;
    }
}

bool AIProcess::QAggroRadiusStarted() const {
    return pHigh ? pHigh->bStartingAggroRadius : false;
}

void AIProcess::SetAggroRadiusStarted(bool abFlag) {
    if (pHigh)
        pHigh->bStartingAggroRadius = abFlag;
}

#ifdef BETAVERSION
void AIProcess::Notify(const BSAnimationGraphEvent &arEvent) {
    HighProcessData *pHigh2 = pHigh;
    if (pHigh2)
        pHigh2->AnimationGraphEventSource.Notify(arEvent);
}

void AIProcess::RegisterGraphEventSink(BSTEventSink<BSAnimationGraphEvent> *apSink) {
    HighProcessData *pHigh2 = pHigh;
    if (pHigh2)
        pHigh2->AnimationGraphEventSource.RegisterSink(apSink);
}

void AIProcess::UnregisterGraphEventSink(BSTEventSink<BSAnimationGraphEvent> *apSink) {
    HighProcessData *pHigh2 = pHigh;
    if (pHigh2)
        pHigh2->AnimationGraphEventSource.UnregisterSink(apSink);
}

BSTEventSource<BSAnimationGraphEvent> *AIProcess::GetGraphEventSource() {
    return pHigh ? &pHigh->AnimationGraphEventSource : 0;
}
#endif

bool AIProcess::ProcessSleepOneHour_High(Actor *apActor) {
    TESPackage *pPack = GetPackageThatIsRunning();
    if (!pPack)
        return false;
    if (pPack->IsActorAtLocation(apActor, false, -1.0f, false) || apActor->GetSitSleepState() == SIT_SLEEP_IS_SLEEPING) {
        SetCurrentActionComplete(true);
        return false;
    }
    SetProcedureIndexRunning(0);
    return false;
}

bool AIProcess::ProcessEatOneHour_High(Actor *apActor) {
    TESPackage *pPack = GetPackageThatIsRunning();
    if (!pPack)
        return false;
    if (pPack->IsActorAtLocation(apActor, false, -1.0f, false) || apActor->GetSitSleepState() == SIT_SLEEP_IS_SITTING) {
        SetCurrentActionComplete(true);
        return false;
    }
    SetProcedureIndexRunning(0);
    return true;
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

bool AIProcess::GetMovementOutputData(ActorMovementData &arOutOutputData) const {
    bool bret = pHigh ? true : false;
    if (bret)
        arOutOutputData = pHigh->MovementOutput;
    return bret;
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
