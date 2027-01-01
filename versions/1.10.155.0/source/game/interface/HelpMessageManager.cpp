#include <float.h>
#include "bscore/bstevent.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/helpmessagemanager.h"
#include "game/interface/menus/gamemenubase.h"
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

BSEventNotifyControl HelpMessageManager::ProcessEvent(const ControlsRemappedEvent &arControlsRemappedEvent,
                                                      BSTEventSource<ControlsRemappedEvent> *apTEventSource) {
    QueueRefreshDescriptions = true;
    return Continue;
}
