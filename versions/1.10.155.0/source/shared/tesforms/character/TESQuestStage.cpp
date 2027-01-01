#include "bssystem/bstsmartpointer.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "shared/tesforms/character/tesqueststage.local.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

namespace {

StageItemFinishedCallback::StageItemFinishedCallback() {}

StageItemFinishedCallback::StageItemFinishedCallback(unsigned int auiQuestFormID, unsigned short ausStageID, unsigned char aucItemID) : uiQuestFormID(auiQuestFormID), usStageID(ausStageID), ucItemID(aucItemID) {}

QUEST_STAGE_DATA_OLD::QUEST_STAGE_DATA_OLD() : ucIndex(0), ucFlags(0) {}

}  // namespace

TESQuestStageItem::~TESQuestStageItem() {}
