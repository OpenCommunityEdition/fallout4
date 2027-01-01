#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"

class BGSBaseAlias;
class BGSLoadFormBuffer;
class BGSQuestInstanceText;
class BGSSaveFormBuffer;
class TESForm;
class TESGlobal;
class TESObjectREFR;
class TESQuest;

class BGSQuestInstanceText {
public:
    struct StringData {
        StringData() : uiAliasID(0), uiFullNameFormID(0) {}
        unsigned int uiAliasID;
        unsigned int uiFullNameFormID;
    };
    struct GlobalValueData {
        GlobalValueData() : pGlobal(0), fValue(0.0f) {}
        const TESGlobal *pGlobal;
        float fValue;
    };
    BGSQuestInstanceText(unsigned int auiID);
    BGSQuestInstanceText();
    ~BGSQuestInstanceText();
    unsigned int QID() const { return uiID; }
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    static BGSQuestInstanceText *CreateInstanceData(const TESQuest *apQuest, unsigned int auiInstanceID);
    void AddAlias(const BGSBaseAlias *apAlias, const TESQuest *apQuest);
    void AddGlobal(const TESGlobal *apGlobal);
    static unsigned int GetFullNameFormIDForAlias(const BGSBaseAlias *apAlias, const TESQuest *apQuest);
    static unsigned int GetFullNameFormIDForRef(const TESObjectREFR &arRef);
    TESForm *GetFormForAlias(unsigned int auiAliasID) const;
    bool GetValueForGlobal(const TESGlobal *apGlobal, float &arOutValue) const;
    bool UpdateValueForGlobal(const TESGlobal *apGlobal);
    void UpdateValueForAlias(const BGSBaseAlias *apAlias, const TESQuest *apQuest);
    void SetJournalText(unsigned short ausStage, unsigned char aucStageItem);
    void GetJournalText(const TESQuest *apQuest, BSString &arOutText) const;
    static void ParseString(BSString &aInOutText, const TESQuest *apQuest, unsigned int auiInstanceID);
private:
    unsigned int uiID;
    BSTArray<BGSQuestInstanceText::StringData> StringDataA;
    BSTArray<BGSQuestInstanceText::GlobalValueData> ValueDataA;
    unsigned short usJournalStage;
    unsigned char ucJournalStageItem;
};
