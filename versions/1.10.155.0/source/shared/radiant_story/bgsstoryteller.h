#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "shared/tesforms/character/testopicdef.h"

class BGSDialogueBranch;
class BGSKeyword;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSStoryEvent;
class BGSStoryTeller;
class BSTArrayHeapAllocator;
class TESObjectREFR;
class TESQuest;
class TESTopic;
class TESTopicInfo;
struct TESQuestStageItemDoneEvent;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
namespace BSJobs { class JobList; }

class BGSStoryTeller : public BSTSingletonSDM<BGSStoryTeller, BSTSingletonSDMOpStaticBuffer>, private BSTEventSink<TESQuestStageItemDoneEvent> {
public:
    class CompleteQuestSceneActionsforReferenceFunctor {
    public:
        CompleteQuestSceneActionsforReferenceFunctor() : pRef(0) {}
        BSContainer::ForEachResult operator()(TESQuest * apQuest);
        TESObjectREFR * pRef;  // 0x0
    };
    BGSStoryTeller();
    virtual ~BGSStoryTeller();
    virtual BSEventNotifyControl ProcessEvent(const TESQuestStageItemDoneEvent &, BSTEventSource<TESQuestStageItemDoneEvent> *);
    unsigned int QNumberofRunningQuests() const { return RunningQuestsA.QSize(); }
    void AddStoryEvent(const BGSStoryEvent & aStoryEvent);
    void FindQuestsForEventsAndUpdate(BSJobs::JobList * apJobList);
    void FindQuestsForEvents();
    void FindQuestsForAllEventsInQueue();
    void CompleteQuestSceneActionsforReference(TESObjectREFR * apRef);
    void BeginStartUpQuest(TESQuest * apQuest);
    void BeginShutDownQuest(TESQuest * apQuest);
    void UpdateRunningQuests(BSJobs::JobList * apJobList);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void Revert(BGSLoadGameBuffer *);
    void RunStartUpQuests();
    void MakeSureStartUpQuestsRunning();
    void HandleGoDormant(TESQuest & arQuest);
    TESTopicInfo * GetRunningQuestTopicInfo(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR * apActor, TESObjectREFR * apTarget, TESTopic * apPrevTopic, BGSDialogueBranch * apBranch, BGSKeyword * apKeyword);
    void BuildDialogueMenuTopicArrays(DIALOGUE_TYPE, BGSDialogueBranch *);
    bool GetIsQuestRunning(TESQuest *) const;
    bool GetIsQuestStarted(TESQuest * apQuest) const;
    void AddWaitingStageForQuest(unsigned int auiQuestID, unsigned int auiStageID, unsigned int auiStageItemID);
    bool QStartUpQuestsInitted() { return bStartUpQuestsInitted; }
    const BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> & QImmediateEvents() { return ImmediateEventsA; }
    const BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> & QStoryEventQueue() { return StoryEventQueueA; }
    const BSTArray<TESQuest *, BSTArrayHeapAllocator> & QStartQuests() { return QueuedStartQuestsA; }
    const BSTArray<TESQuest *, BSTArrayHeapAllocator> &QRunningQuests() { return RunningQuestsA; }
    const BSTArray<TESQuest *, BSTArrayHeapAllocator> & QGreetingTopicQuests();
    const BSTArray<TESQuest *, BSTArrayHeapAllocator> & QHelloTopicQuests();
    const BSTArray<TESQuest *, BSTArrayHeapAllocator> & QStopQuests() { return QueuedStopQuestsA; }
    void AddQuestToTopicArrays(TESQuest & arQuest);
protected:
    void ShutDownQuestHelper(TESQuest & arQuest);
    bool IsQuestWaitingOnStage(const TESQuest & aQuest) const;
    void RemoveWaitingStageForQuest(unsigned int auiQuestID, unsigned int auiStageID, unsigned int auiStageItemID);
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> ImmediateEventsA;  // 0x10
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> StoryEventQueueA;  // 0x28
    BSTArray<TESQuest *, BSTArrayHeapAllocator> QueuedStartQuestsA;  // 0x40
    BSTArray<TESQuest *, BSTArrayHeapAllocator> RunningQuestsA;  // 0x58
    BSTArray<TESQuest *, BSTArrayHeapAllocator> QueuedStopQuestsA;  // 0x70
    BSTArray<TESQuest *, BSTArrayHeapAllocator> InfoClearQuestsA;  // 0x88
    BSTArray<TESQuest *, BSTArrayHeapAllocator> HelloTopicQuestsA;  // 0xa0
    BSTArray<TESQuest *, BSTArrayHeapAllocator> GreetingTopicQuestsA;  // 0xb8
    bool bStartUpQuestsInitted;  // 0xd0
    BSTHashMap<unsigned int, BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable> QuestStageWaitMap;  // 0xd8
};
