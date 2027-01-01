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
    QuestTargetArray(const BSScrapArray<TESQuestTarget *> &arSource);
    bool CheckRepath();
private:
    unsigned __int64 uiNextRepath;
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
    void InitItem(TESQuest *apUser);
    void Load(TESFile *apFile);
    void AddTarget(TESQuestTarget *apTarget);
    void RemoveTarget(TESQuestTarget *apTarget);
    void ClearTargetList();
    bool GetCompleted() const { return cState == QOS_COMPLETED || cState == QOS_COMPLETED_DISPLAYED; }
    bool GetFailed() const { return cState == QOS_FAILED || cState == QOS_FAILED_DISPLAYED; }
    bool GetDisplayed() const { return cState == 1 || cState == 3 || cState == 5; }
    bool CheckState(QUEST_OBJECTIVE_STATE) const;
    void SetState(QUEST_OBJECTIVE_STATE aeNewState);
    void SetStateSimple(QUEST_OBJECTIVE_STATE aeState) { cState = aeState; }
    QUEST_OBJECTIVE_STATE GetState() const { return static_cast<QUEST_OBJECTIVE_STATE>(cState); }
    unsigned short QIndex() const { return usIndex; }
    void SetIndex(unsigned short);
    unsigned int GetDisplayTextLength() const;
    const char *GetDisplayText() const { return strDisplayText.QString(); }
    void SetDisplayText(const char *);
    TESQuest *GetOwner() const { return pOwnerQuest; }
    void SetOwner(TESQuest *apQuest) { pOwnerQuest = apQuest; }
    bool QOrWithPrevious() const { return (uiFlags & 1) > 0; }
    void SetOrWithPrevious(bool);
    bool QNoStatsTracking() const { return (uiFlags & 2) > 0; }
    void SetNoStatsTracking(bool);
    void UpdateCurrentTargetList(BSScrapArray<TESQuestTarget *> &arTargetArray, bool abPath);
    void UpdateCurrentTargetList(QuestTargetArray &arTargetArray, bool abPath);
protected:
    void SetORedObjectiveStates(QUEST_OBJECTIVE_STATE aeNewState);
public:
    template <class Functor>
    void VisitTargets(Functor &arFunc) {
        for (unsigned int i = 0; i < uiNumTargets; ++i) {
            if (arFunc(pTargetsA[i]) != BSContainer::Continue)
                i = uiNumTargets;
        }
    }
protected:
    BGSLocalizedString strDisplayText;
    TESQuest *pOwnerQuest;
    TESQuestTarget **pTargetsA;
    unsigned int uiNumTargets;
    unsigned short usIndex;
    bool bInitialized;
    char cState;
    unsigned int uiFlags;
};

namespace ObjectiveState {

struct Event {
    Event(const BGSQuestObjective *apObj, QUEST_OBJECTIVE_STATE aePrevState, QUEST_OBJECTIVE_STATE aeNewState)
        : ePrevState(aePrevState), eNewState(aeNewState), pObj(apObj) {}
    QUEST_OBJECTIVE_STATE ePrevState;
    QUEST_OBJECTIVE_STATE eNewState;
    const BGSQuestObjective *pObj;
};

}  // namespace ObjectiveState
