#pragma once
#include "bscore/bstarray.h"

class BGSBaseAlias;
class BGSLoadFormBuffer;
class BGSQuestInstanceText;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class TESForm;
class TESGlobal;
class TESObjectREFR;
class TESQuest;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

class BGSQuestInstanceText {
public:
    struct StringData {
        StringData();
        unsigned int uiAliasID;  // 0x0
        unsigned int uiFullNameFormID;  // 0x4
    };
    struct GlobalValueData {
        GlobalValueData();
        const TESGlobal * pGlobal;  // 0x0
        float fValue;  // 0x8
    };
    BGSQuestInstanceText(unsigned int auiID);
    BGSQuestInstanceText();
    ~BGSQuestInstanceText();
    unsigned int QID() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    static BGSQuestInstanceText * CreateInstanceData(const TESQuest * apQuest, unsigned int auiInstanceID);
    void AddAlias(const BGSBaseAlias * apAlias, const TESQuest * apQuest);
    void AddGlobal(const TESGlobal * apGlobal);
    static unsigned int GetFullNameFormIDForAlias(const BGSBaseAlias * apAlias, const TESQuest * apQuest);
    static unsigned int GetFullNameFormIDForRef(const TESObjectREFR & arRef);
    TESForm * GetFormForAlias(unsigned int auiAliasID) const;
    bool GetValueForGlobal(const TESGlobal * apGlobal, float & arOutValue) const;
    bool UpdateValueForGlobal(const TESGlobal * apGlobal);
    void UpdateValueForAlias(const BGSBaseAlias * apAlias, const TESQuest * apQuest);
    void SetJournalText(unsigned short ausStage, unsigned char aucStageItem);
    void GetJournalText(const TESQuest * apQuest, BSStringT<char, -1, DynamicMemoryManagementPol> & arOutText) const;
    static void ParseString(BSStringT<char, -1, DynamicMemoryManagementPol> & aInOutText, const TESQuest * apQuest, unsigned int auiInstanceID);
private:
    unsigned int uiID;  // 0x0
    BSTArray<BGSQuestInstanceText::StringData, BSTArrayHeapAllocator> StringDataA;  // 0x8
    BSTArray<BGSQuestInstanceText::GlobalValueData, BSTArrayHeapAllocator> ValueDataA;  // 0x20
    unsigned short usJournalStage;  // 0x38
    unsigned char ucJournalStageItem;  // 0x3a
};
