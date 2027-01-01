#include "bscore/bscoretypes.h"
#include "shared/tesforms/character/bgsquestinstancetext.h"
#include "shared/tesforms/character/bgsquestinstancetext.local.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/tesglobal.h"

QuestInstanceDataCollectFunc::QuestInstanceDataCollectFunc(const TESQuest *apQuest, unsigned int auiID) : pQuest(apQuest), uiInstanceID(auiID), pData(0) {}

QuestInstanceTextItemFindFunc::QuestInstanceTextItemFindFunc(unsigned int auiAliasID) : uiAliasID(auiAliasID), pFound(0) {}

BSContainer::ForEachResult QuestInstanceTextItemFindFunc::operator()(BGSQuestInstanceText::StringData &arData) {
    if (arData.uiAliasID == uiAliasID) {
        pFound = &arData;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

QuestInstanceTextFindFunc::QuestInstanceTextFindFunc(unsigned int auiAliasID) : uiAliasID(auiAliasID), pForm(0) {}

QuestInstanceValueFindFunc::QuestInstanceValueFindFunc(const TESGlobal *apGlobal, bool abGetValue) : pGlobal(apGlobal), fValue(0.0f), bGetValue(abGetValue), bFound(false) {}
