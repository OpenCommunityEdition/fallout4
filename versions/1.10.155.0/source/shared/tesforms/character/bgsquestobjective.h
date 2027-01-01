#pragma once
#include "bscore/bstarray.h"
#include "shared/misc/bgslocalizedstring.h"

class BGSQuestObjective;
class BSTArrayHeapAllocator;
class QuestTargetArray;
class TESFile;
class TESQuest;
class TESQuestTarget;
template <class T> class BSScrapArray;

class QuestTargetArray : public BSTArray<TESQuestTarget *, BSTArrayHeapAllocator> {
public:
    QuestTargetArray(const BSScrapArray<TESQuestTarget *> & arSource);
    bool CheckRepath();
private:
    unsigned __int64 uiNextRepath;  // 0x18
};

enum QUEST_OBJECTIVE_STATE {
    QOS_DORMANT,
    QOS_DISPLAYED,
    QOS_COMPLETED,
    QOS_COMPLETED_DISPLAYED,
    QOS_FAILED,
    QOS_FAILED_DISPLAYED,
};

enum QUEST_OBJECTIVE_FLAGS {
    QOF_OR_WITH_PREVIOUS = 1,
    QOF_NO_STATS_TRACKING,
};

class BGSQuestObjective {
public:
    BGSQuestObjective();
    ~BGSQuestObjective();
    void InitializeData();
    void ClearData();
    void InitItem(TESQuest * apUser);
    void Load(TESFile * apFile);
    void AddTarget(TESQuestTarget * apTarget);
    void RemoveTarget(TESQuestTarget * apTarget);
    void ClearTargetList();
    bool GetCompleted() const;
    bool GetFailed() const;
    bool GetDisplayed() const;
    bool CheckState(QUEST_OBJECTIVE_STATE) const;
    void SetState(QUEST_OBJECTIVE_STATE aeNewState);
    void SetStateSimple(QUEST_OBJECTIVE_STATE aeState);
    QUEST_OBJECTIVE_STATE GetState() const;
    unsigned short QIndex() const;
    void SetIndex(unsigned short);
    unsigned int GetDisplayTextLength() const;
    const char * GetDisplayText() const;
    void SetDisplayText(const char *);
    TESQuest * GetOwner() const;
    void SetOwner(TESQuest * apQuest);
    bool QOrWithPrevious() const;
    void SetOrWithPrevious(bool);
    bool QNoStatsTracking() const;
    void SetNoStatsTracking(bool);
    void UpdateCurrentTargetList(BSScrapArray<TESQuestTarget *> & arTargetArray, bool abPath);
    void UpdateCurrentTargetList(QuestTargetArray & arTargetArray, bool abPath);
protected:
    void SetORedObjectiveStates(QUEST_OBJECTIVE_STATE aeNewState);
    BGSLocalizedString strDisplayText;  // 0x0
    TESQuest * pOwnerQuest;  // 0x8
    TESQuestTarget ** pTargetsA;  // 0x10
    unsigned int uiNumTargets;  // 0x18
    unsigned short usIndex;  // 0x1c
    bool bInitialized;  // 0x1e
    char cState;  // 0x1f
    unsigned int uiFlags;  // 0x20
};

namespace ObjectiveState {

struct Event {
    Event(const BGSQuestObjective * apObj, QUEST_OBJECTIVE_STATE aePrevState, QUEST_OBJECTIVE_STATE aeNewState);
    QUEST_OBJECTIVE_STATE ePrevState;  // 0x0
    QUEST_OBJECTIVE_STATE eNewState;  // 0x4
    const BGSQuestObjective * pObj;  // 0x8
};

}  // namespace ObjectiveState
