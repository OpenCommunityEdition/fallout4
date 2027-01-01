#include "bscore/bstarray.h"
#include "game/dialogue/dialogueitem.h"
#include "game/dialogue/dialogueresponse.h"
#ifdef BETAVERSION
#include "bsmain/xinisetting.h"
#endif

namespace {

#ifdef BETAVERSION
SettingT<INISettingCollection> bWarnWhenSayingEmptyInfos("bWarnWhenSayingEmptyInfos:General", false);
#endif

}  // namespace

DialogueItem::DialogueItem() : pInfo(0), pTopic(0), pQuest(0), pSpeaker(0), CurrentResponse(0xFFFFFFFF), bEndResponse(false),
                           bCanSkip(false), bSubtitle(false) {}

bool DialogueItem::FirstResponse() {
    CurrentResponse = 0;
    return (lResponses.QSize() != 0 && lResponses[0]) ? true : false;
}

bool DialogueItem::HasNextResponse() const {
    return lResponses.QSize() != 0 && CurrentResponse < lResponses.QSize() - 1;
}

bool DialogueItem::NextResponse() {
    unsigned int index = CurrentResponse;
    unsigned int count = lResponses.QSize();
    bool bresult = index < count;
    if (bresult) {
        unsigned int next = index + 1;
        CurrentResponse = next;
        bresult = next < count;
    }
    return bresult;
}

DialogueResponse *DialogueItem::GetCurrentResponse() const {
    return CurrentResponse < lResponses.QSize() ? lResponses[CurrentResponse] : 0;
}

bool DialogueItem::QSpeakingFirstResponse() const {
    return (lResponses.QSize() != 0 && CurrentResponse == 0 && lResponses[0]) ? true : false;
}

void DialogueItem::SetCurrentResponse(DialogueResponse *apDialogueResponse) {
    if (apDialogueResponse) {
        unsigned int index = lResponses.QSize();
        int iValue = -1;
        unsigned int i = 0;
        for (; i < index && iValue == -1; ++i) {
            if (lResponses[i] == apDialogueResponse)
                iValue = i;
        }
        if (iValue != -1)
            CurrentResponse = iValue;
    } else {
        CurrentResponse = 0xFFFFFFFF;
    }
}

bool DialogueItem::QOnLastResponse() const {
    return lResponses.QSize() != 0 && CurrentResponse == lResponses.QSize() - 1;
}

short DialogueItem::GetDialogueResponseIndex(DialogueResponse *apDialogueResponse) const {
    int found = -1;
    for (unsigned int result = 0; result < lResponses.QSize(); ++result) {
        if (found != -1)
            break;
        if (lResponses[result] == apDialogueResponse)
            found = result;
    }
    return found == -1 ? 0 : found;
}

void DialogueItem::LogDialogueItem() {}
