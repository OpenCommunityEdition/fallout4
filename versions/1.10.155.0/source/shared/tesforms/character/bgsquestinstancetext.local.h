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
    QuestInstanceDataCollectFunc(const TESQuest * apQuest, unsigned int auiID);
    BSContainer::ForEachResult operator()(const TESGlobal * apAlias);
    BSContainer::ForEachResult operator()(const BGSBaseAlias * apAlias);
    const TESQuest * pQuest;  // 0x0
    unsigned int uiInstanceID;  // 0x8
    BGSQuestInstanceText * pData;  // 0x10
};

struct QuestInstanceTextItemFindFunc {
private:
    QuestInstanceTextItemFindFunc();
public:
    QuestInstanceTextItemFindFunc(unsigned int auiAliasID);
    BSContainer::ForEachResult operator()(BGSQuestInstanceText::StringData & arData);
    unsigned int uiAliasID;  // 0x0
    BGSQuestInstanceText::StringData * pFound;  // 0x8
};

struct QuestInstanceTextFindFunc {
private:
    QuestInstanceTextFindFunc();
public:
    QuestInstanceTextFindFunc(unsigned int auiAliasID);
    BSContainer::ForEachResult operator()(const BGSQuestInstanceText::StringData & arData);
    unsigned int uiAliasID;  // 0x0
    TESForm * pForm;  // 0x8
};

struct QuestInstanceValueFindFunc {
private:
    QuestInstanceValueFindFunc();
public:
    QuestInstanceValueFindFunc(const TESGlobal * apGlobal, bool abGetValue);
    BSContainer::ForEachResult operator()(const BGSQuestInstanceText::GlobalValueData & arData);
    BSContainer::ForEachResult operator()(BGSQuestInstanceText::GlobalValueData & arData);
    const TESGlobal * pGlobal;  // 0x0
    float fValue;  // 0x8
    bool bGetValue;  // 0xc
    bool bFound;  // 0xd
};

struct InstanceDataParserFunc {
    InstanceDataParserFunc(const TESQuest * apQuest, unsigned int auiInstanceID);
    const char * GetAliasText(const char * apSubTag, const char * apLabel);
    const char * GetGlobalText(const char * apSubTag, const char * apLabel);
    const char * GetRelationshipText(const char * apSubTag, const char * apLabel);
    const char * operator()(const char * apTag, const char * apSubTag, const char * apLabel);
    const TESQuest * pQuest;  // 0x0
    const BGSQuestInstanceText * pTextData;  // 0x8
    BSStringT<char, -1, DynamicMemoryManagementPol> ValueString;  // 0x10
};
