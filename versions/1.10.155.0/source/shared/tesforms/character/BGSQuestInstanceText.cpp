#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsquestinstancetext.h"
#include "shared/tesforms/character/bgsquestinstancetext.local.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/tesglobal.h"

extern MEM_CONTEXT etMemContextS;

BGSQuestInstanceText::BGSQuestInstanceText() : uiID(0), usJournalStage(0), ucJournalStageItem(0) {}

BGSQuestInstanceText::BGSQuestInstanceText(unsigned int auiID) : uiID(auiID), usJournalStage(0), ucJournalStageItem(0) {}

BGSQuestInstanceText::~BGSQuestInstanceText() {}

QuestInstanceDataCollectFunc::QuestInstanceDataCollectFunc(const TESQuest *apQuest, unsigned int auiID) : pQuest(apQuest),
                                                           uiInstanceID(auiID), pData(0) {}

BSContainer::ForEachResult QuestInstanceDataCollectFunc::operator()(const TESGlobal *apAlias) {
    if (apAlias) {
        AutoMemContext memContext(MC_GAME_QUESTS, true, __FILE__, __LINE__);
        if (!pData)
            pData = new BGSQuestInstanceText(uiInstanceID);
        pData->AddGlobal(apAlias);
    }
    return BSContainer::Continue;
}

QuestInstanceTextItemFindFunc::QuestInstanceTextItemFindFunc(unsigned int auiAliasID) : uiAliasID(auiAliasID), pFound(0) {}

BSContainer::ForEachResult QuestInstanceTextItemFindFunc::operator()(BGSQuestInstanceText::StringData &arData) {
    if (arData.uiAliasID == uiAliasID) {
        pFound = &arData;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

QuestInstanceTextFindFunc::QuestInstanceTextFindFunc(unsigned int auiAliasID) : uiAliasID(auiAliasID), pForm(0) {}

BSContainer::ForEachResult QuestInstanceTextFindFunc::operator()(const BGSQuestInstanceText::StringData &arData) {
    if (arData.uiAliasID == uiAliasID) {
        pForm = TESForm::GetFormByNumericID(arData.uiFullNameFormID);
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

QuestInstanceValueFindFunc::QuestInstanceValueFindFunc(const TESGlobal *apGlobal, bool abGetValue) : pGlobal(apGlobal), fValue(0.0f),
                                                       bGetValue(abGetValue), bFound(false) {}

void BGSQuestInstanceText::SetJournalText(unsigned short ausStage, unsigned char aucStageItem) {
    usJournalStage = ausStage;
    ucJournalStageItem = aucStageItem;
}

void BGSQuestInstanceText::GetJournalText(const TESQuest *apQuest, BSStringT<char, -1, DynamicMemoryManagementPol> &arOutText) const {
    if (apQuest) {
        apQuest->GetJournalTextForStageItem(arOutText, usJournalStage, ucJournalStageItem);
        ParseString(arOutText, apQuest, uiID);
    }
}
