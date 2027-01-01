#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/tesforms/character/tesquest.h"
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

const BSFixedString StageItemFinishedCallback::sCallbackTypeC("QuestStage");

}  // namespace

void TESQuestStage::AddStageItem(TESQuestStageItem *apItem) {
    ListStageItemsA.Add(apItem);
}

TESQuestStageItem *TESQuestStage::GetStageItemAt(unsigned int auiItemNumber) const {
    if (ListStageItemsA.QSize() > auiItemNumber)
        return ListStageItemsA[auiItemNumber];
    return 0;
}

namespace {

QUEST_STAGE_DATA_OLD::QUEST_STAGE_DATA_OLD() : ucIndex(0), ucFlags(0) {}

}  // namespace

TESQuestStageItem *TESQuestStage::GetStageItem(unsigned char acIndex) const {
    unsigned int iretIndex = Find(ListStageItemsA, acIndex, 0,
                                  [](const TESQuestStageItem *apItem, unsigned char acIndex) -> bool { return apItem->GetIndex() == acIndex; });
    return iretIndex != 0xFFFFFFFF ? ListStageItemsA[iretIndex] : nullptr;
}

void TESQuestStage::InitItem(TESForm *apOwner) {
    ForEachStageItem([this, apOwner](TESQuestStageItem *apItem) -> BSContainer::ForEachResult {
        apItem->InitItem(apOwner, this);
        return BSContainer::Continue;
    });
}

void TESQuestStage::ClearStageItemList() {
    ClearArray(ListStageItemsA, true);
}

bool TESQuestStage::HasJournalEntry() const {
    bool bfound = false;
    ForEachStageItem([&](const TESQuestStageItem *apItem) -> BSContainer::ForEachResult {
        if (apItem->QHasLogEntry()) {
            bfound = true;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    });
    return bfound;
}

bool TESQuestStage::SetDone(TESQuest *apQuest, bool abAllItems) {
    bool bretval = false;
    if (!GetDone() || (apQuest && apQuest->GetAllowRepeatStages())) {
        SetDone(true);
        const bool bspecial = GetStartUpStage() || GetShutDownStage();
        if (GetKeepInstance())
            apQuest->SetKeepInstance(true);
        ForEachStageItem([this, apQuest, bspecial, abAllItems](TESQuestStageItem *apItem) -> BSContainer::ForEachResult {
            if (bspecial)
                BGSStoryTeller::QInstance().AddWaitingStageForQuest(apQuest->GetFormID(), GetIndex(), apItem->GetIndex());
            apItem->Resolve(abAllItems);
            return BSContainer::Continue;
        });
        bretval = !ListStageItemsA.QEmpty();
    }
    return bretval;
}

TESQuestStageItem::~TESQuestStageItem() {}

void TESQuestStageItem::LoadLogEntry(TESFile &arFile) {
    LogEntry.LoadChunk(arFile);
}

void TESQuestStageItem::InitItem(TESForm *apOwner, TESQuestStage *apItem) {
    if (GetConditions())
        GetConditions()->InitItem(apOwner);
    BSASSERT(343, apOwner && apOwner->GetFormType() == QUST_ID, "Quest stage item is not owned by a quest");
    m_pOwner = static_cast<TESQuest *>(apOwner);
    pOwningStage = apItem;
    unsigned int tempint = *reinterpret_cast<unsigned int *>(&m_pNextQuest);
    if (tempint && apOwner) {
        TESForm::AddCompileIndex(tempint, apOwner->GetFile(-1));
        TESQuest *pnext = dynamic_cast<TESQuest *>(TESForm::GetFormByNumericID(tempint));
        if (!pnext)
            BSWARNING(WARN_FORMS, "Unable to find next quest (%08X) on quest stage.", tempint);
        SetNextQuest(pnext);
    }
}
