#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "shared/radiant_story/bgsstorymanagernodebase.h"
#include "shared/radiant_story/bgsstorymanagertreevisitor.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSStoryManagerTreeForm;
class BSTArrayHeapAllocator;
class TESFile;
class TESQuest;
template <class T, class U> struct BSTDefaultScatterTable;

class BGSStoryManagerQuestNode : public BGSStoryManagerNodeBase {
public:
    BGSStoryManagerQuestNode();
    void AddChild(TESQuest * apChild, int aiAtIndex);
    void RemoveChild(TESQuest * apChild);
    bool GetQuestFlag(TESQuest * apQuest, unsigned int aiFlag) const;
    void SetQuestFlag(TESQuest * apQuest, unsigned int aiFlag, bool abVal);
    unsigned int GetQuestFlags(TESQuest * apQuest) const;
    float GetQuestHoursUntilReset(TESQuest * apQuest) const;
    float GetQuestDaysUntilReset(TESQuest *apQuest) const { return GetQuestHoursUntilReset(apQuest) / 24.0f; }
    void SetQuestHoursUntilReset(TESQuest * apQuest, float afTime);
    unsigned int QNumQuestsToStart() const { return uiNumQuestsToStart; }
    bool QSharesEvent() const { return (iFlags & 0x20000) ? true : false; }
    const BSTArray<TESQuest *, BSTArrayHeapAllocator> &QChildren() const { return Children; }
    virtual unsigned int QChildCount() const { return Children.QSize(); }
    virtual BGSStoryManagerTreeForm * GetChild(unsigned int uiIndex) const;
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual BGSStoryManagerTreeVisitor::VisitControl AcceptVisitor(BGSStoryManagerTreeVisitor & aVisitor);
    virtual unsigned int GetQuestsStarted() const;
    unsigned int ResetRunStateForAllChildren(unsigned int aiQueryID);
    bool ShouldRunQuest(unsigned int auiQueryID, unsigned int auiIndex, bool abWarn) const;
    void SetChildHasBeenRun(unsigned int aiIndex, float afTimeStamp) {
        ChildrenLastRunA[aiIndex] = afTimeStamp;
        AddChange(0x80000000);
    }
    float QChildLastRun(unsigned int aiIndex) const { return ChildrenLastRunA[aiIndex]; }
    virtual void Revert(BGSLoadFormBuffer *);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    BSTArray<TESQuest *, BSTArrayHeapAllocator> Children;  // 0x48
    BSTHashMap<TESQuest *, unsigned int, BSTDefaultScatterTable> PerQuestFlags;  // 0x60
    BSTHashMap<TESQuest *, float, BSTDefaultScatterTable> PerQuestHoursUntilReset;  // 0x90
    unsigned int uiNumQuestsToStart;  // 0xc0
    BSTArray<float, BSTArrayHeapAllocator> ChildrenLastRunA;  // 0xc8
};
