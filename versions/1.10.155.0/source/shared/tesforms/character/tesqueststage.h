#pragma once
#include "bscore/bstarray.h"
#include "shared/ai/tescondition.h"
#include "shared/misc/bgslocalizedstring.h"

class BSTArrayHeapAllocator;
class TESFile;
class TESForm;
class TESQuest;
class TESQuestStage;
class TESQuestStageItem;
class TESTopic;
struct QUEST_STAGE_DATA;

struct QUEST_STAGE_DATA {
    enum FLAGS {
        DONE = 1,
        START_UP,
        SHUT_DOWN = 4,
        KEEP_INSTANCE = 8,
    };
    bool QFlag(QUEST_STAGE_DATA::FLAGS aeFlag) const;
    void SetFlag(QUEST_STAGE_DATA::FLAGS aeFlag, bool abVal);
    QUEST_STAGE_DATA();
    unsigned short usIndex;  // 0x0
    unsigned char ucFlags;  // 0x2
};

class TESQuestStage {
public:
    TESQuestStage();
    ~TESQuestStage();
    void AddStageItem(TESQuestStageItem * apItem);
    TESQuestStageItem * GetStageItemAt(unsigned int auiItemNumber) const;
    TESQuestStageItem * GetStageItem(unsigned char acIndex) const;
    void Load(TESFile * apFile);
    void InitItem(TESForm * apOwner);
    void ClearStageItemList();
    void RemoveStageItem(TESQuestStageItem * apItem);
    bool HasJournalEntry() const;
    void SetDone(bool abDone);
    bool SetDone(TESQuest * apQuest, bool abAllItems);
    bool GetDone() const;
    bool GetStartUpStage() const;
    bool GetShutDownStage() const;
    bool GetKeepInstance() const;
    void SetIndex(unsigned short);
    unsigned short GetIndex() const;
protected:
    QUEST_STAGE_DATA * GetData();
public:
    static const unsigned short usInvalidStageIndexC;
private:
    BSTArray<TESQuestStageItem *, BSTArrayHeapAllocator> ListStageItemsA;  // 0x0
    QUEST_STAGE_DATA m_Data;  // 0x18
};

class TESQuestStageItem {
public:
    TESQuestStageItem();
    ~TESQuestStageItem();
    bool Load(TESFile * apFile);
    void LoadLogEntry(TESFile & arFile);
    void InitItem(TESForm * apOwner, TESQuestStage * apItem);
    TESCondition * GetConditions();
    void SetConditions(TESCondition * apCond);
    bool GetEndQuest() const;
    void SetEndQuest(bool);
    bool GetFailQuest() const;
    void SetFailQuest(bool);
    void ErrorCheckResults(TESTopic *);
    void SetNextQuest(TESQuest * apNextQuest);
    TESQuest * GetNextQuest() const;
    void SetHasLogEntry(bool abHasLogEntry);
    bool QHasLogEntry() const;
    const char * GetLogEntry(const TESQuest * apOwnerQuest) const;
    TESQuest * GetOwner() const;
    void Resolve(bool abAlwaysPass);
    void SetIndex(unsigned char aucIndex);
    unsigned char GetIndex() const;
protected:
    unsigned char & GetData();
private:
    TESCondition objConditions;  // 0x0
    TESQuest * m_pNextQuest;  // 0x8
    BGSLocalizedStringDL LogEntry;  // 0x10
    unsigned char m_Data;  // 0x14
    unsigned char ucIndex;  // 0x15
    bool m_bHasLogEntry;  // 0x16
    TESQuest * m_pOwner;  // 0x18
    TESQuestStage * pOwningStage;  // 0x20
};
