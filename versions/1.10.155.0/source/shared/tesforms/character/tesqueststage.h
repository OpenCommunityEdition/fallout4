#pragma once
#include "bscore/bstarray.h"
#include "shared/ai/tescondition.h"
#include "shared/misc/bgslocalizedstring.h"
#ifdef BETAVERSION
#include "bscore/bsstring.h"
#endif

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
    bool QFlag(QUEST_STAGE_DATA::FLAGS aeFlag) const { return (ucFlags & aeFlag) != 0; }
    void SetFlag(QUEST_STAGE_DATA::FLAGS aeFlag, bool abVal) {
        if (abVal)
            ucFlags |= aeFlag;
        else
            ucFlags &= ~aeFlag;
    }
    QUEST_STAGE_DATA() : usIndex(0), ucFlags(0) {}
    unsigned short usIndex;
    unsigned char ucFlags;
};

class TESQuestStage {
public:
    TESQuestStage();
    ~TESQuestStage();
    void AddStageItem(TESQuestStageItem *apItem);
    TESQuestStageItem *GetStageItemAt(unsigned int auiItemNumber) const;
    TESQuestStageItem *GetStageItem(unsigned char acIndex) const;
    void Load(TESFile *apFile);
    void InitItem(TESForm *apOwner);
    void ClearStageItemList();
    void RemoveStageItem(TESQuestStageItem *apItem);
    bool HasJournalEntry() const;
    void SetDone(bool abDone) { m_Data.SetFlag(QUEST_STAGE_DATA::DONE, abDone); }
    bool SetDone(TESQuest *apQuest, bool abAllItems);
    bool GetDone() const { return m_Data.QFlag(QUEST_STAGE_DATA::DONE); }
    bool GetStartUpStage() const { return m_Data.QFlag(QUEST_STAGE_DATA::START_UP); }
    bool GetShutDownStage() const { return m_Data.QFlag(QUEST_STAGE_DATA::SHUT_DOWN); }
    bool GetKeepInstance() const { return m_Data.QFlag(QUEST_STAGE_DATA::KEEP_INSTANCE); }
    void SetIndex(unsigned short);
    unsigned short GetIndex() const { return m_Data.usIndex; }
protected:
    QUEST_STAGE_DATA *GetData();
public:
    template <class Functor>
    void ForEachStageItem(const Functor &arFunctor) const { ListStageItemsA.ForEach(arFunctor); }
public:
    static const unsigned short usInvalidStageIndexC;
private:
    BSTArray<TESQuestStageItem *> ListStageItemsA;
    QUEST_STAGE_DATA m_Data;
};

class TESQuestStageItem {
public:
    TESQuestStageItem();
    ~TESQuestStageItem();
    bool Load(TESFile *apFile);
    void LoadLogEntry(TESFile &arFile);
    void InitItem(TESForm *apOwner, TESQuestStage *apItem);
    TESCondition *GetConditions() { return &objConditions; }
    void SetConditions(TESCondition *apCond);
    bool GetEndQuest() const { return m_Data & 1; }
    void SetEndQuest(bool);
    bool GetFailQuest() const { return (m_Data >> 1) & 1; }
    void SetFailQuest(bool);
    void ErrorCheckResults(TESTopic *);
    void SetNextQuest(TESQuest *apNextQuest) { m_pNextQuest = apNextQuest; }
    TESQuest *GetNextQuest() const { return m_pNextQuest; }
    void SetHasLogEntry(bool abHasLogEntry) { m_bHasLogEntry = abHasLogEntry; }
    bool QHasLogEntry() const { return m_bHasLogEntry; }
    const char *GetLogEntry(const TESQuest *apOwnerQuest) const;
    TESQuest *GetOwner() const { return m_pOwner; }
    void Resolve(bool abAlwaysPass);
    void SetIndex(unsigned char aucIndex) { ucIndex = aucIndex; }
    unsigned char GetIndex() const { return ucIndex; }
protected:
    unsigned char &GetData();
private:
    TESCondition objConditions;
    TESQuest *m_pNextQuest;
    BGSLocalizedStringDL LogEntry;
    unsigned char m_Data;
#ifdef BETAVERSION
    BSString cNotes;
#endif
    unsigned char ucIndex;
    bool m_bHasLogEntry;
    TESQuest *m_pOwner;
    TESQuestStage *pOwningStage;
#ifdef BETAVERSION
public:
    unsigned __int64 GetNotesLength() const;
    const char *GetNotes() const { return cNotes.QString(); }
    void SetNotes(const char *apNotes) { cNotes.Set(apNotes, 0); }
#endif
};
