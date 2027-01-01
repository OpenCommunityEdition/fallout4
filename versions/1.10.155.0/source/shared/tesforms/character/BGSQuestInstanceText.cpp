#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsquestinstancetext.h"
#include "shared/tesforms/character/bgsquestinstancetext.local.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/tesglobal.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\Character\\BGSQuestInstanceText.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;

BGSQuestInstanceText::BGSQuestInstanceText() : uiID(0), usJournalStage(0), ucJournalStageItem(0) {}

BGSQuestInstanceText::BGSQuestInstanceText(unsigned int auiID) : uiID(auiID), usJournalStage(0), ucJournalStageItem(0) {}

BGSQuestInstanceText::~BGSQuestInstanceText() {}

QuestInstanceDataCollectFunc::QuestInstanceDataCollectFunc(const TESQuest *apQuest, unsigned int auiID) : pQuest(apQuest),
                                                           uiInstanceID(auiID), pData(0) {}

BSContainer::ForEachResult QuestInstanceDataCollectFunc::operator()(const BGSBaseAlias *apAlias) {
    if (apAlias && apAlias->QStoreName()) {
        AutoMemContext memContext(MC_GAME_QUESTS, true, __FILE__, __LINE__);
        if (!pData)
            pData = new BGSQuestInstanceText(uiInstanceID);
        pData->AddAlias(apAlias, pQuest);
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult QuestInstanceDataCollectFunc::operator()(const TESGlobal *apAlias) {
    if (apAlias) {
        AutoMemContext memContext(MC_GAME_QUESTS, true, BS_FILE, 83);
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

void BGSQuestInstanceText::AddAlias(const BGSBaseAlias *apAlias, const TESQuest *apQuest) {
    AutoMemContext tempMemContext(MC_GAME_QUESTS, false, __FILE__, __LINE__);
    StringData data;
    data.uiAliasID = apAlias->QID();
    data.uiFullNameFormID = GetFullNameFormIDForAlias(apAlias, apQuest);
    if (data.uiFullNameFormID) {
        StringDataA.Add(data);
    } else if (!apAlias->QOptional())
        apAlias->QName().QString();
}

void BGSQuestInstanceText::AddGlobal(const TESGlobal *apGlobal) {
    AutoMemContext tempMemContext(MC_GAME_QUESTS, true, "..\\Shared\\TESForms\\Character\\BGSQuestInstanceText.cpp", 198);
    if (apGlobal) {
        GlobalValueData data;
        data.pGlobal = apGlobal;
        data.fValue = apGlobal->GetValue();
        ValueDataA.Add(data);
    }
}

QuestInstanceTextFindFunc::QuestInstanceTextFindFunc(unsigned int auiAliasID) : uiAliasID(auiAliasID), pForm(0) {}

BSContainer::ForEachResult QuestInstanceTextFindFunc::operator()(const BGSQuestInstanceText::StringData &arData) {
    BSContainer::ForEachResult result = BSContainer::Continue;
    if (arData.uiAliasID == uiAliasID) {
        pForm = TESForm::GetFormByNumericID(arData.uiFullNameFormID);
        result = BSContainer::Stop;
    }
    return result;
}

TESForm *BGSQuestInstanceText::GetFormForAlias(unsigned int auiAliasID) const {
    QuestInstanceTextFindFunc textfinder(auiAliasID);
    StringDataA.ForEach(textfinder);
    return textfinder.pForm;
}

QuestInstanceValueFindFunc::QuestInstanceValueFindFunc(const TESGlobal *apGlobal, bool abGetValue) : pGlobal(apGlobal), fValue(0.0f),
                                                       bGetValue(abGetValue), bFound(false) {}

BSContainer::ForEachResult QuestInstanceValueFindFunc::operator()(BGSQuestInstanceText::GlobalValueData &arData) {
    BSContainer::ForEachResult result = BSContainer::Continue;
    if (arData.pGlobal == pGlobal) {
        if (bGetValue)
            fValue = arData.fValue;
        else
            arData.fValue = pGlobal->GetValue();
        bFound = true;
        result = BSContainer::Stop;
    }
    return result;
}

BSContainer::ForEachResult QuestInstanceValueFindFunc::operator()(const BGSQuestInstanceText::GlobalValueData &arData) {
    BSASSERT(343, bGetValue, "Cannot set a value in constant instance data.");
    BSContainer::ForEachResult result = BSContainer::Continue;
    if (arData.pGlobal == pGlobal) {
        fValue = arData.fValue;
        bFound = true;
        result = BSContainer::Stop;
    }
    return result;
}

bool BGSQuestInstanceText::GetValueForGlobal(const TESGlobal *apGlobal, float &arOutValue) const {
    QuestInstanceValueFindFunc valuefinder(apGlobal, true);
    ValueDataA.ForEach(valuefinder);
    arOutValue = valuefinder.fValue;
    return valuefinder.bFound;
}

bool BGSQuestInstanceText::UpdateValueForGlobal(const TESGlobal *apGlobal) {
    bool found = false;
    for (GlobalValueData &it : ValueDataA) {
        if (it.pGlobal == apGlobal) {
            it.fValue = apGlobal->GetValue();
            found = true;
            break;
        }
    }
    return found;
}

namespace {

BSFixedString AliasTag("Alias");
BSFixedString GlobalTag("Global");
BSFixedString RelationshipTag("Relationship");
BSFixedString PlayerLabel("Player");
BSFixedString CurrentNameSubTag("CurrentName");

}  // namespace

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
