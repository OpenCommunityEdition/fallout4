#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "shared/tesforms/character/bgsquestinstancetext.h"

class BGSBaseAlias;
class BGSQuestInstanceText;
class TESForm;
class TESGlobal;
class TESQuest;
template <class T, int U> class DynamicMemoryManagementPol;

struct QuestInstanceDataCollectFunc {
private:
    QuestInstanceDataCollectFunc();
public:
    QuestInstanceDataCollectFunc(const TESQuest *apQuest, unsigned int auiID);
    BSContainer::ForEachResult operator()(const TESGlobal *apAlias);
    BSContainer::ForEachResult operator()(const BGSBaseAlias *apAlias);
    const TESQuest *pQuest;
    unsigned int uiInstanceID;
    BGSQuestInstanceText *pData;
};

struct QuestInstanceTextItemFindFunc {
private:
    QuestInstanceTextItemFindFunc();
public:
    QuestInstanceTextItemFindFunc(unsigned int auiAliasID);
    BSContainer::ForEachResult operator()(BGSQuestInstanceText::StringData &arData);
    unsigned int uiAliasID;
    BGSQuestInstanceText::StringData *pFound;
};

struct QuestInstanceTextFindFunc {
private:
    QuestInstanceTextFindFunc();
public:
    QuestInstanceTextFindFunc(unsigned int auiAliasID);
    BSContainer::ForEachResult operator()(const BGSQuestInstanceText::StringData &arData);
    unsigned int uiAliasID;
    TESForm *pForm;
};

struct QuestInstanceValueFindFunc {
private:
    QuestInstanceValueFindFunc();
public:
    QuestInstanceValueFindFunc(const TESGlobal *apGlobal, bool abGetValue);
    BSContainer::ForEachResult operator()(const BGSQuestInstanceText::GlobalValueData &arData);
    BSContainer::ForEachResult operator()(BGSQuestInstanceText::GlobalValueData &arData);
    const TESGlobal *pGlobal;
    float fValue;
    bool bGetValue;
    bool bFound;
};

struct InstanceDataParserFunc {
    InstanceDataParserFunc(const TESQuest *apQuest, unsigned int auiInstanceID);
    const char *GetAliasText(const char *apSubTag, const char *apLabel);
    const char *GetGlobalText(const char *apSubTag, const char *apLabel);
    const char *GetRelationshipText(const char *apSubTag, const char *apLabel);
    const char *operator()(const char *apTag, const char *apSubTag, const char *apLabel);
    const TESQuest *pQuest;
    const BGSQuestInstanceText *pTextData;
    BSStringT<char, -1, DynamicMemoryManagementPol> ValueString;
};
