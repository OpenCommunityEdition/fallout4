#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "shared/radiant_story/bgsstorymanagertreevisitor.h"

class BGSStoryEvent;
class BGSStoryManagerBranchNode;
class BGSStoryManagerQuestNode;
class TESQuest;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
template <class T> struct BSTScatterTableDefaultHashPolicy;

class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
    BGSStoryManagerQuestFinder() : uiEventID(0), pEvent(0), pFoundQuestA(0), bSharedEvent(false) {}
    virtual BGSStoryManagerTreeVisitor::VisitControl VisitBranchNode(BGSStoryManagerBranchNode & aNode);
    virtual BGSStoryManagerTreeVisitor::VisitControl VisitQuestNode(BGSStoryManagerQuestNode & aNode, bool abCanReset);
    virtual BGSStoryManagerTreeVisitor::VisitControl VisitQuest(TESQuest & aQuest);
    virtual void Revert();
    unsigned int uiEventID;  // 0x40
    const BGSStoryEvent * pEvent;  // 0x48
    BSScrapArray<TESQuest *> * pFoundQuestA;  // 0x50
    bool bSharedEvent;  // 0x58
    bool bStillLooking;  // 0x59
    BSTHashMap<BGSStoryManagerQuestNode *, unsigned int, BSTDefaultScatterTable> NumQuestsStarted;  // 0x60
    BSTSet<TESQuest *, BSTScatterTableDefaultHashPolicy> KnownFailures;  // 0x90
};
