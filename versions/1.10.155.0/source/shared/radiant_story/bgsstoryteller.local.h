#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "shared/tesforms/character/tesquest.h"

class BGSStoryTeller;
class BSTArrayHeapAllocator;
class TESForm;
class TESTopicInfo;

namespace `anonymous-namespace' {

class GetRunningQuestTopicInfoFunctor {
public:
    GetRunningQuestTopicInfoFunctor();
    BSContainer::ForEachResult operator()(TESQuest *);
    void PickRandomTopic();
    BSTArray<TESTopicInfo *, BSTArrayHeapAllocator> DialogueTopicInfoArray;  // 0x0
    TESTopicInfo * pTopicInfo;  // 0x18
    TESQuest::GetAllMatchingInfosFunctor Matcher;  // 0x20
};

struct RunQuestsFunctor {
    RunQuestsFunctor(BGSStoryTeller *);
    BSContainer::ForEachResult operator()(TESForm *);
    BGSStoryTeller * pStoryTeller;  // 0x0
};

class StartUpStartUpQuestsFunctor {
public:
    BSContainer::ForEachResult operator()(TESForm *);
};

}  // namespace `anonymous-namespace'
