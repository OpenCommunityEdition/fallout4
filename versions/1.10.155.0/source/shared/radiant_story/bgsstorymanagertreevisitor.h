#pragma once
#include "bscore/bstarray.h"

class BGSStoryManagerBranchNode;
class BGSStoryManagerQuestNode;
class BGSStoryManagerTreeForm;
class BSTArrayHeapAllocator;
class PeriodicUpdateTimer;
class TESQuest;

class BGSStoryManagerTreeVisitor {
public:
    enum VisitControl {
        Stop,
        TimedOut,
        Continue,
    };
    virtual ~BGSStoryManagerTreeVisitor() {}
    virtual BGSStoryManagerTreeVisitor::VisitControl VisitBranchNode(BGSStoryManagerBranchNode &) = 0;
    virtual BGSStoryManagerTreeVisitor::VisitControl VisitQuestNode(BGSStoryManagerQuestNode &, bool) = 0;
    virtual BGSStoryManagerTreeVisitor::VisitControl VisitQuest(TESQuest &) = 0;
    virtual void Revert() = 0;
    BGSStoryManagerTreeVisitor() : pTimer(0), iCurrentCursorDepth(-1), pLastQuestParent(0), iQueryID(0) {}
    PeriodicUpdateTimer * pTimer;  // 0x8
    int iCurrentCursorDepth;  // 0x10
    BGSStoryManagerQuestNode * pLastQuestParent;  // 0x18
    BSTArray<BGSStoryManagerTreeForm *, BSTArrayHeapAllocator> CursorAncestry;  // 0x20
    unsigned int iQueryID;  // 0x38
};
