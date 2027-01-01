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

DialogueResponse *DialogueItem::GetCurrentResponse() const {
    return CurrentResponse < lResponses.QSize() ? lResponses[CurrentResponse] : 0;
}

bool DialogueItem::QSpeakingFirstResponse() const {
    return (lResponses.QSize() != 0 && CurrentResponse == 0 && lResponses[0]) ? true : false;
}

bool DialogueItem::QOnLastResponse() const {
    return lResponses.QSize() != 0 && CurrentResponse == lResponses.QSize() - 1;
}

void DialogueItem::LogDialogueItem() {}
