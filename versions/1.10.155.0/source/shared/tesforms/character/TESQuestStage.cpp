#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/fileio/tesfile.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "shared/tesforms/character/tesqueststage.local.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

namespace TESObjectREFR_Events { void SendQuestStageItemDone(unsigned int, unsigned short, unsigned char); }

namespace {

StageItemFinishedCallback::StageItemFinishedCallback() {}

StageItemFinishedCallback::StageItemFinishedCallback(unsigned int auiQuestFormID, unsigned short ausStageID, unsigned char aucItemID) :
                                                     uiQuestFormID(auiQuestFormID), usStageID(ausStageID), ucItemID(aucItemID) {}

void StageItemFinishedCallback::operator()() {
    TESObjectREFR_Events::SendQuestStageItemDone(uiQuestFormID, usStageID, ucItemID);
}

const BSFixedString &StageItemFinishedCallback::GetType() const {
    return sCallbackTypeC;
}

}  // namespace

TESQuestStageItem *TESQuestStage::GetStageItemAt(unsigned int auiItemNumber) const {
    if (ListStageItemsA.QSize() > auiItemNumber)
        return ListStageItemsA[auiItemNumber];
    return 0;
}

namespace {

QUEST_STAGE_DATA_OLD::QUEST_STAGE_DATA_OLD() : ucIndex(0), ucFlags(0) {}

}  // namespace

TESQuestStageItem::~TESQuestStageItem() {}

void TESQuestStageItem::LoadLogEntry(TESFile &arFile) {
    LogEntry.LoadChunk(arFile);
}
