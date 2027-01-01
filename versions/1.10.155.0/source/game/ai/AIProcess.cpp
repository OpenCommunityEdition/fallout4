#include "bscore/bscoretypes.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstimer.h"
#include "bsmain/bshandlerefobject.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/setting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorpackage.h"
#include "game/ai/actorpackagedata.h"
#include "game/ai/aiprocess.h"
#include "game/ai/aiprocess.local.h"
#include "game/ai/aiprocesspriv.h"
#include "game/ai/aitimer.h"
#include "game/ai/cachedvalues.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/playercharacter.h"
#include "game/ai/procedure.h"
#include "game/gameenums.h"
#include "game/misc/calendar.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedefs.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> iSecondsToSleepPerUpdate;
extern PROCEDURE *Procedure_Action[52];
extern const char *pVoiceStateTextA[7];

AIProcess::AIProcess() : pMiddleLow(0), pMiddleHigh(0), pHigh(0), fHourLastProcessed(-1.0f), fTimeAdjustmentsMade(0.0f),
    iDateLastProcessed(0), pCachedValues(0), iNumberItemsActivate(0), pAcquireObject(0), pSavedAcquireObject(0),
    fEssentialDownTimer(0.0f), fDeathTime(0.0f), fTrackedDamage(0.0f), pItemBeingUsed(0), pTargetFormList(0), CurrentSpeakingTopicID(0),
    ucLowProcessFlags(0), ucProcessLevel(3), bSkippedTimeStampForPathing(false), bIgnoringCombat(false), bEndAlarmOnActor(false),
    bEscortingPlayer(false), bUpdateEditorDeadModel(false), bEditorDeadActive(false), InitializingPosition(false) {
    CurrentPackage.NullOut();
}

void AIProcess::ComputeLastTimeProcessed() {
    float fValue = fCurrentGameHour;
    fTimeAdjustmentsMade = 0.0f;
    fHourLastProcessed = fValue;
    unsigned int uiValue = cCurrentGameDay;
    SetLastDateProcessed(Calendar::PackDate(eCurrentGameMonth, uiValue, iCurrentGameYear));
}

void AIProcess::SetLastTimeProcessed(float afTime, bool aAffectMovement) {
    if (aAffectMovement) {
        fTimeAdjustmentsMade = 0.0f;
        fHourLastProcessed = afTime;
    } else {
        float delta = afTime - fHourLastProcessed;
        fHourLastProcessed = afTime;
        fTimeAdjustmentsMade = delta + fTimeAdjustmentsMade;
    }
}

int AIProcess::GetProcessedDay() const {
    return Calendar::UnpackDay(iDateLastProcessed);
}

int AIProcess::GetProcessedMonth() const {
    return Calendar::UnpackMonth(iDateLastProcessed);
}

int AIProcess::GetProcessedYear() const {
    return Calendar::UnpackYear(iDateLastProcessed);
}

TESObjectREFR *AIProcess::SetLocationForPackage(Actor *apActor, bool abSecondLoc) {
    TESPackage *ppack = CurrentPackage.GetTESPackage();
    if (ppack) {
        TESObjectREFR *presult = GetLocationForPackage(apActor, ppack, abSecondLoc);
        if (!abSecondLoc) {
            unsigned int handle;
            if (presult && !presult->QRefCount()) {
                handle = BSUntypedPointerHandle<21, 5>::hNull;
            } else {
                BSPointerHandle<TESObjectREFR> resolved = BSPointerHandleManagerInterface<TESObjectREFR,
                    HandleManager>::CreateHandle(presult);
                handle = resolved;
            }
            hGenericLocation = handle;
            return presult;
        } else {
            unsigned int uiValue;
            if (presult && !presult->QRefCount()) {
                uiValue = BSUntypedPointerHandle<21, 5>::hNull;
            } else {
                BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(presult);
                uiValue = hRef;
            }
            hGenericSecondLocation = uiValue;
            return presult;
        }
    }
    return 0;
}

namespace {

BSContainer::ForEachResult EvaluateInventoryFunctor::operator()(const BGSInventoryItem &arItem) {
    if (!arItem.IsEquipped(0) && rResults.ePackageObjectType != POTYPE_NONE)
        TESPackage::FormMatchesPackageObjectType(arItem.QObject(), rResults.ePackageObjectType);
    return static_cast<BSContainer::ForEachResult>(!bShouldAdd);
}

bool EvaluateInventoryFunctor::QShouldAdd() const {
    return bShouldAdd;
}

}  // namespace

void AIProcess::SetPackageEvaluateHour(int aiHour) {
    if (pMiddleLow)
        pMiddleLow->iHourPackageEvaluated = aiHour;
}

int AIProcess::GetPackageEvaluateHour() const {
    return pMiddleLow ? pMiddleLow->iHourPackageEvaluated : 0;
}

bool AIProcess::GetIgnoringCombat() const {
    return bIgnoringCombat;
}

void AIProcess::SetIgnoringCombat(bool abIgnore) {
    bIgnoringCombat = abIgnore;
}

void AIProcess::ModEssentialDownTimer() {
    fEssentialDownTimer -= appTimer.QDeltaSeconds();
}

float AIProcess::GetEssentialDownTimer() const {
    return fEssentialDownTimer;
}

void AIProcess::SetEssentialDownTimer(float afvalue) {
    fEssentialDownTimer = afvalue;
}

void AIProcess::SetCurrentActionComplete(bool abValue) {
    if (abValue)
        ucLowProcessFlags |= 2;
    else
        ucLowProcessFlags &= ~0x2;
}

bool AIProcess::GetCurrentActionComplete() const {
    return (ucLowProcessFlags >> 1 & 1) != 0;
}

BSPointerHandle<TESObjectREFR> AIProcess::GetIdleTarget() {
    return hIdleTarget;
}

void AIProcess::SetFollowTarget(BSPointerHandle<TESObjectREFR> ahRef) {
    hFollowTarget = ahRef;
}

bool AIProcess::IsEscortingPlayer() {
    return bEscortingPlayer;
}

void AIProcess::SetEscortingPlayer(bool abVal) {
    bEscortingPlayer = abVal;
}

bool AIProcess::QUpdateEditorDeadActorModel() const {
    return bUpdateEditorDeadModel;
}

void AIProcess::SetUpdateEditorDeadActorModel(bool abVal) {
    bUpdateEditorDeadModel = abVal;
}

bool AIProcess::QEditorDeadActorActive() const {
    return bEditorDeadActive;
}

void AIProcess::SetEditorDeadActorActive(bool abVal) {
    bEditorDeadActive = abVal;
}

void AIProcess::SetTarget(Actor *apActor, BSPointerHandle<TESObjectREFR> ahRef) {
    if (pMiddleHigh) {
        BSPointerHandle<TESObjectREFR> handle = ahRef;
        SetTarget_MiddleHigh(apActor, *reinterpret_cast<BSPointerHandle<TESObjectREFR> *>(&handle));
    } else {
        hTarget = ahRef;
    }
}

void AIProcess::SetIdleTarget(BSPointerHandle<TESObjectREFR> ahRef) {
    hIdleTarget = ahRef;
}

TESTopic *AIProcess::GetSpeakingTopic() const {
    return static_cast<TESTopic *>(CurrentSpeakingTopicID ? TESForm::GetFormByNumericID(CurrentSpeakingTopicID) : 0);
}

void AIProcess::SetSpeakingTopic(TESTopic *apTopic) {
    if (!apTopic)
        CurrentSpeakingTopicID = 0;
    else
        CurrentSpeakingTopicID = apTopic->GetFormID();
}

void AIProcess::ClearTarget() {
    if (pMiddleHigh)
        ClearTarget_MiddleHigh();
    else
        hTarget = BSUntypedPointerHandle<21, 5>::hNull;
}

int AIProcess::GetNumberOfItemsActivated() const {
    return iNumberItemsActivate;
}

void AIProcess::SetNumberOfItemsActivated(int aiNumber) {
    iNumberItemsActivate = aiNumber;
}

bool AIProcess::GetLockedLocation() const {
    return ucLowProcessFlags >> 7 != 0;
}

void AIProcess::SetLockedLocation(bool abValue) {
    if (abValue)
        ucLowProcessFlags |= 0x80;
    else
        ucLowProcessFlags &= ~0x80;
}

bool AIProcess::GetIsAggressor() const {
    return (ucLowProcessFlags >> 2 & 1) != 0;
}

void AIProcess::SetIsAggressor(bool abFlag) {
    if (abFlag)
        ucLowProcessFlags |= 4;
    else
        ucLowProcessFlags &= ~0x4;
}

void AIProcess::SetItemBeingUsed(TESBoundObject *apobject) {
    pItemBeingUsed = apobject;
}

bool AIProcess::CheckCombatDelayTimer() const {
    float base = AITimer::QTimer();
    float diff = base - fCombatDelayTimer.QStartTime();
    return diff >= fCombatDelayTimer.QTargetTime();
}

bool AIProcess::IsPackageDone(Actor *) const {
    const TESPackage *ppack = GetRunOncePackage();
    if (!ppack)
        ppack = CurrentPackage.GetTESPackage();
    bool bResult = false;
    if (ppack) {
        PACKAGE_PROCEDURE_TYPE row = ppack->GetProcedureType();
        int col;
        if (GetRunOncePackage())
            col = GetRunOnceProcedureIndex();
        else
            col = CurrentPackage.GetCurrentProcedureIndex();
        if (Procedure_Action[row][col] == PROCEDURE_DONE)
            bResult = true;
    } else {
        bResult = true;
    }
    return bResult;
}

void AIProcess::SetCurrentPackage(TESPackage *apNewPackage, Actor *apMob) {
    TESObjectREFR *ptarget = 0;
    if (apNewPackage)
        ptarget = apNewPackage->ComputeInitialTarget(apMob);
    CurrentPackage.InitFromPackage(apNewPackage, ptarget, *apMob);
    apMob->QExtra().RemovePackageStartLocation();
    SetSandboxLocation(0);
    if (apMob->QCombatController())
        apMob->QCombatController()->UpdatePackageData(apNewPackage);
}

void AIProcess::ClearCurrentPackage(Actor &arActor) {
    CurrentPackage.Clear(arActor);
}

void AIProcess::SetCurrentProcedureIndex(int aiNewIndex) {
    CurrentPackage.SetCurrentProcedureIndex(aiNewIndex);
}

int AIProcess::GetCurrentProcedureIndex() const {
    return CurrentPackage.GetCurrentProcedureIndex();
}

void AIProcess::AddToCurrentProcedureIndex(int aiOffset) {
    CurrentPackage.AddToCurrentProcedureIndex(aiOffset);
}

void AIProcess::SetPackageIdleDone(bool abFlag) {
    if (abFlag)
        ucLowProcessFlags |= 0x40;
    else
        ucLowProcessFlags &= ~0x40;
}

ActorPackageData *AIProcess::GetInstanceDataThatIsRunning() {
    if (GetRunOncePackage())
        return GetRunOncePackageInstanceData();
    return CurrentPackage.GetInstanceData();
}

TESPackage *AIProcess::GetPackageThatIsRunning() {
    TESPackage *ppack = GetRunOncePackage();
    if (!ppack)
        ppack = CurrentPackage.GetTESPackage();
    return ppack;
}

int AIProcess::GetProcedureIndexRunning() const {
    if (GetRunOncePackage())
        return const_cast<AIProcess *>(this)->GetRunOnceProcedureIndex();
    return CurrentPackage.GetCurrentProcedureIndex();
}

void AIProcess::ProcessFollow(Actor *apActor, bool abFlag, int aeMovemode, bool abPursuit) {
    if (pHigh) {
        ProcessFollow_High(apActor, abFlag, aeMovemode, abPursuit);
        return;
    }
    if (pMiddleHigh) {
        ProcessFollow_MiddleHigh(apActor, abFlag, aeMovemode);
        return;
    }
    ProcessFollow_Low(apActor);
}

void AIProcess::ProcessPursue(Actor *apActor, int aeMoveMode) {
    if (pMiddleHigh)
        ProcessPursue_MiddleHigh(apActor, aeMoveMode);
    else
        ProcessPursue_Low(apActor, aeMoveMode);
}

void AIProcess::ProcessFlee(Actor *apActor) {
    if (pHigh) {
        ProcessFlee_High(apActor);
        return;
    }
    if (pMiddleHigh) {
        ProcessFlee_MiddleHigh(apActor);
        return;
    }
    bool r = GetCurrentPackage()->IsActorAtLocation(apActor, false, -1.0f, false);
    if (r)
        apActor->EndInterruptPackage(false);
}

void AIProcess::ProcessTravel(Actor *apActor, bool abNewpackage, bool abIterateindex, int aeMoveMode, bool abSecondLoc) {
    if (pHigh) {
        ProcessTravel_High(apActor, abNewpackage, abIterateindex, aeMoveMode, abSecondLoc);
    } else if (pMiddleHigh)
        ProcessTravel_MiddleHigh(apActor, abNewpackage, abIterateindex, aeMoveMode);
}

bool AIProcess::GetPackageIdleDone() const {
    return (ucLowProcessFlags >> 6 & 1) != 0;
}

bool AIProcess::GetAlert() const {
    return (ucLowProcessFlags >> 3 & 1) != 0;
}

void AIProcess::SetAlert(bool abFlag) {
    if (abFlag)
        ucLowProcessFlags |= 8;
    else
        ucLowProcessFlags &= ~0x8;
}

namespace AIProcessPriv {

AddIfHelper::AddIfHelper(EvaluateForAcquire_Results &arResults,
                         BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) : rResults(arResults), hRef(ahRef) {}

}  // namespace AIProcessPriv

bool AIProcess::EnterCombat_Low(Actor *apActor, Actor *apTarget, Actor *apAlly) {
    return apActor->StartCombat(apTarget, apAlly);
}

bool AIProcess::IsAFollower() const {
    return (ucLowProcessFlags >> 4 & 1) != 0;
}

void AIProcess::SetFollower(bool abFlag) {
    if (abFlag)
        ucLowProcessFlags |= 0x10;
    else
        ucLowProcessFlags &= ~0x10;
}

bool AIProcess::IsTargetActivated() const {
    return (ucLowProcessFlags & 1) != 0;
}

void AIProcess::SetTargetActivated(bool abFlag) {
    if (abFlag)
        ucLowProcessFlags |= 1;
    else
        ucLowProcessFlags &= ~0x1;
}

void AIProcess::SetGenericLocation(TESObjectREFR *apLoc) {
    AIProcess *pAIProcess = this;
    if (apLoc && !apLoc->QRefCount()) {
        pAIProcess->hGenericLocation = BSUntypedPointerHandle<21, 5>::hNull;
    } else {
        BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apLoc);
        pAIProcess->hGenericLocation = hRef;
    }
}

void AIProcess::SetSecondGenericLocation(TESObjectREFR *apLoc) {
    AIProcess *pAIProcess = this;
    if (apLoc && !apLoc->QRefCount()) {
        pAIProcess->hGenericSecondLocation = BSUntypedPointerHandle<21, 5>::hNull;
    } else {
        BSPointerHandle<TESObjectREFR> hRef = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apLoc);
        pAIProcess->hGenericSecondLocation = hRef;
    }
}

bool AIProcess::IsPackageDoneOnce() const {
    return (ucLowProcessFlags >> 5 & 1) != 0;
}

void AIProcess::SetPackageDoneOnce(bool abFlag) {
    if (abFlag)
        ucLowProcessFlags |= 0x20;
    else
        ucLowProcessFlags &= ~0x20;
}

float AIProcess::GetDeathTime() const {
    return fDeathTime;
}

void AIProcess::SetDeathTime(float afDeathTime) {
    fDeathTime = afDeathTime;
}

void AIProcess::ClearCachedActorValues() {
    if (pCachedValues)
        pCachedValues->ClearCachedActorValues();
}

namespace {

bool SearchEquippedItemsFunctor::operator()(const EquippedItem &arItem, const BGSEquipSlot *arCheckItem) const {
    return arItem.QEquipSlot()->CheckForSlotConflict(arCheckItem);
}

bool SearchEquippedItemsFunctor::operator()(const EquippedItem &arItem, const EquippedItem &arCheckItem) const {
    return arItem.QItem().QObject() == arCheckItem.QItem().QObject() &&
        (!arCheckItem.QEquipSlot() || arItem.QEquipSlot()->CheckForSlotConflict(arCheckItem.QEquipSlot()));
}

}  // namespace

const char *AIProcess::GetVoiceStateText(VOICE_STATE aeState) {
    return pVoiceStateTextA[aeState];
}

void AIProcess::SetEndAlarm(bool abFlag) {
    bEndAlarmOnActor = abFlag;
}

bool AIProcess::GetEndAlarm() const {
    return bEndAlarmOnActor;
}

float AIProcess::GetTimeDelta() const {
    TESGlobal *ptimescale = static_cast<TESGlobal *>(TESForm::GetFormByNumericID(58));
    float ftimedelta = Calendar::QInstance().GetHour();
    if (ftimedelta < fHourLastProcessed)
        ftimedelta += 24.0f;
    return 3600.0f / ptimescale->GetValue() * (ftimedelta - fHourLastProcessed);
}

void AIProcess::SortObjectListByType() {
    BSSimpleList<ObjectstoAcquire *> *pFirst = &ObjectList;
    if (!pFirst)
        return;
    int iCount = 0;
    for (void *node = pFirst; node; node = static_cast<AIProcess *>(node)->pMiddleHigh) {
        if (static_cast<AIProcess *>(node)->pMiddleLow)
            ++iCount;
    }
    bool bSwappedItems = true;
    if (!iCount)
        return;
    void *current = pFirst;
    do {
        if (!bSwappedItems)
            break;
        bSwappedItems = false;
        void *scan = current;
        if (current) {
            do {
                MiddleLowProcessData *currentItem = static_cast<AIProcess *>(current)->pMiddleLow;
                MiddleLowProcessData *scanItem = static_cast<AIProcess *>(scan)->pMiddleLow;
                if (currentItem[8].iHourPackageEvaluated > scanItem[8].iHourPackageEvaluated) {
                    static_cast<AIProcess *>(current)->pMiddleLow = scanItem;
                    bSwappedItems = true;
                    static_cast<AIProcess *>(scan)->pMiddleLow = currentItem;
                }
                scan = static_cast<AIProcess *>(scan)->pMiddleHigh;
            } while (scan);
            current = static_cast<AIProcess *>(current)->pMiddleHigh;
        }
        --iCount;
    } while (iCount);
}

BuildMultiTargetObjectListFunctor::BuildMultiTargetObjectListFunctor(BSSimpleList<ObjectstoAcquire *> &arObjectsToAcquireList,
                                                                     PACKAGE_OBJECT_TYPE aeType,
                                                                     BSPointerHandle<TESObjectREFR,
                                                                     BSUntypedPointerHandle<21, 5> > ahRef) :
                                                                     rObjectsToAcquireList(arObjectsToAcquireList), eType(aeType),
                                                                     hRef(ahRef) {}

void AIProcess::Update(Actor *apActor) {
    if (apActor) {
        AIProcess *rcx_ptr = this;
        if (rcx_ptr->pHigh) {
            UpdateHigh(apActor);
        } else if (rcx_ptr->pMiddleHigh) {
            UpdateMiddleHigh(apActor);
        } else if (rcx_ptr->pMiddleLow)
            UpdateMiddleLow(apActor);
        else
            UpdateLow(apActor);
    }
}

void AIProcess::Update(Actor *apActor, float afTimeDelta) {
    if (!apActor)
        return;
    if (pHigh) {
        UpdateHigh(apActor, afTimeDelta);
        return;
    }
    if (pMiddleHigh) {
        UpdateMiddleHigh(apActor, afTimeDelta);
        return;
    }
    if (afTimeDelta > iSecondsToSleepPerUpdate.uValue.i)
        UpdateMissedPackages(apActor, true);
    apActor->Process(0.0f);
}

void AIProcess::ProcessLand_Low(Actor *apActor) {
    AddToProcedureIndexRunning(apActor, 1);
}

void AIProcess::ProcessAvoidArea_Low(Actor *apActor) {
    AddToProcedureIndexRunning(apActor, 1);
}

unsigned int AIProcess::GetPackedDate() {
    return Calendar::PackDate(eCurrentGameMonth, cCurrentGameDay, iCurrentGameYear);
}
