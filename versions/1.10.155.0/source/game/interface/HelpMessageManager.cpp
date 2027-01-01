#include <float.h>
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsdevices/bsinputevent.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/helpmessagemanager.h"
#include "game/interface/menus/gamemenubase.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgsmessage.h"

HelpMessageManager::Data::Data(const BGSMessage *apMsg, const BSFixedString &arEvent, float afDuration, float afInterval, int aiMaxTimes,
                               const BSFixedString &arContext, int aiGroup) : pMessageForm(apMsg), strEvent(arEvent),
                               strContext(arContext), fDuration(afDuration <= 0.0f ? FLT_MAX : afDuration), fInterval(afInterval),
                               fTimeElapsed(0.0f), uiShowingsLeft(aiMaxTimes > 0 ? aiMaxTimes : -1), uiMessageConversionFailures(0),
                               iGroup(aiGroup), bActive(true), bGenerateCompletionEvent(true) {
    if (pMessageForm)
        uiMessageConversionFailures = pMessageForm->GetConvertedDescription(strMsg);
}

void HelpMessageManager::Data::GetConvertedDescriptionFromMessageForm() {
    if (pMessageForm)
        uiMessageConversionFailures = pMessageForm->GetConvertedDescription(strMsg);
}

void HelpMessageManager::ResetHelpMessage(const BSFixedString &arEvent) {
    DeactivateMessageIndex(FindDataAndPreventCompletionEvent(arEvent));
}

void HelpMessageManager::DeactivateHelpMessage(const BGSMessage *apMessage) {
    DeactivateMessageIndex(FindDataAndPreventCompletionEvent(*reinterpret_cast<BGSMessage const *const *>(&apMessage)));
}

void HelpMessageManager::ClearHelpMessages() {
    BSAutoLock<BSSpinLock> autoLock(HelpMessageArrayLock);
    for (unsigned int i = 0; i < ActiveArray.QSize(); ++i) {
        if (ActiveArray[i].bActive) {
            ActiveArray[i].bGenerateCompletionEvent = false;
            DeactivateMessageIndex(i);
        }
    }
}

BSEventNotifyControl HelpMessageManager::ProcessEvent(const ControlsRemappedEvent &arControlsRemappedEvent,
                                                      BSTEventSource<ControlsRemappedEvent> *apTEventSource) {
    QueueRefreshDescriptions = true;
    return Continue;
}

void HelpMessageManager::ShowHelpMessage(unsigned int auiIndex) {
    BSAutoLock<BSSpinLock> autoLock(HelpMessageArrayLock);
    if (uiCurrentMessageIndex >= ActiveArray.QSize() && auiIndex < ActiveArray.QSize()) {
        HelpMessageManager::Data *pData = &ActiveArray[0];
        if (pData[auiIndex].IsInContext() && (iCurrentMessageGroup == 0 || iCurrentMessageGroup == pData[auiIndex].iGroup)) {
            --pData[auiIndex].uiShowingsLeft;
            pData[auiIndex].fTimeElapsed = 0.0f;
            uiCurrentMessageIndex = auiIndex;
        }
    }
}

void HelpMessageManager::EndCurrentShowing() {
    BSAutoLock<BSSpinLock> autoLock(HelpMessageArrayLock);
    if (uiCurrentMessageIndex < ActiveArray.QSize()) {
        if (ActiveArray[uiCurrentMessageIndex].uiShowingsLeft == 0)
            ActiveArray[uiCurrentMessageIndex].bActive = false;
        uiCurrentMessageIndex = 0xFFFFFFFF;
    }
}

void HelpMessageManager::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    BSAutoLock<BSSpinLock> autoLock(HelpMessageArrayLock);
    unsigned int uiLoadVariableSizedValue = apLoadGameBuffer->LoadVariableSizedValue();
    ActiveArray.SetSize(uiLoadVariableSizedValue);
    for (unsigned int i = 0; i < uiLoadVariableSizedValue; ++i)
        ActiveArray[i].LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&uiCurrentMessageIndex, 4, 4);
    if (apLoadGameBuffer->GetVersion() >= 5)
        apLoadGameBuffer->LoadDataEndian(&iCurrentMessageGroup, 4, 4);
    QueueRefreshDescriptions = true;
}

void HelpMessageManager::Data::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadStringA(strEvent);
    apLoadGameBuffer->LoadStringA(strMsg);
    apLoadGameBuffer->LoadData(&fDuration, 4);
    apLoadGameBuffer->LoadData(&fInterval, 4);
    apLoadGameBuffer->LoadData(&uiShowingsLeft, 4);
    apLoadGameBuffer->LoadData(&fTimeElapsed, 4);
    apLoadGameBuffer->LoadStringA(strContext);
    apLoadGameBuffer->LoadData(&iGroup, 4);
    apLoadGameBuffer->LoadFormID(pMessageForm);
    apLoadGameBuffer->LoadData(&bActive, 1);
    apLoadGameBuffer->LoadData(&bGenerateCompletionEvent, 1);
}

void HelpMessageManager::FinishLoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    BSAutoLock<BSSpinLock> autoLock(HelpMessageArrayLock);
    if (ActiveArray.QSize() != 0)
        BSInputEventQueue::QInstance().RestartTimeCount(*this);
}
