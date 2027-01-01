#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"

class BGSRegisteredStoryEvent;
class BGSStoryEvent;
class BGSStoryManager;
class BGSStoryManagerBranchNode;
class BGSStoryManagerEventNode;
class BGSStoryManagerNodeBase;
class BGSStoryManagerQuestFinder;
class BGSStoryManagerTreeForm;
class BSLog;
class PeriodicUpdateTimer;
class TESQuest;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BGSStoryManager : public BSTSingletonSDM<BGSStoryManager, BSTSingletonSDMOpStaticBuffer> {
public:
    enum LOG_ENTRY_TYPE {
        LOG_ENTRY_STARTEDPROCESSINGEVENT,
        LOG_ENTRY_TIMEDOUTPROCESSINGEVENT,
        LOG_ENTRY_FINISHEDPROCESSINGEVENT,
        LOG_ENTRY_ENTEREDNODE,
        LOG_ENTRY_FAILEDCONDITIONSONNODE,
        LOG_ENTRY_FAILEDMAXQUESTSUNDERNODE,
        LOG_ENTRY_QUESTISRUNNING,
        LOG_ENTRY_WAITINGTORESETQUEST,
        LOG_ENTRY_ALREADYRANQUEST_DOONCE,
        LOG_ENTRY_ALREADYRANQUEST_DOALLNODE,
        LOG_ENTRY_RESETTING_DOALLNODE,
        LOG_ENTRY_STARTEDQUEST,
        LOG_ENTRY_FAILEDCONDITIONSONQUEST,
        LOG_ENTRY_FAILEDTOFILLALIASESONQUEST,
        LOG_ENTRY_TIMEDOUTFILLINGALIASESONQUEST,
    };
    virtual ~BGSStoryManager();
    BGSStoryManager();
    void GetQuestsForEvent(const BGSStoryEvent * apEvent, PeriodicUpdateTimer * apTimer, bool & arbTimedOut, bool & arbSharedEvent, bool & arbStillLooking, BSScrapArray<TESQuest *> & aOutArray);
    void Revert();
    void AddLogEntry(BGSStoryManager::LOG_ENTRY_TYPE aeType, const BGSStoryEvent * apEvent, BGSStoryManagerTreeForm * apForm, BGSStoryManagerNodeBase * apParentForm, bool abConsumedEvent, float afTimePassed, float afTimeUntilReset);
    void AddEventNode(const BGSRegisteredStoryEvent * apEvent, BGSStoryManagerEventNode * apNode);
    void RemoveEventNode(const BGSRegisteredStoryEvent * apEvent);
    BGSStoryManagerEventNode * GetNodeForEvent(const BGSRegisteredStoryEvent * apEvent) const;
    void ClearData();
    BGSStoryManagerBranchNode * QRoot() const;
    void SetRoot(BGSStoryManagerBranchNode *apRoot) { pRoot = apRoot; }
protected:
    BGSStoryManagerBranchNode * pRoot;  // 0x10
    BSTHashMap<const BGSRegisteredStoryEvent *, BGSStoryManagerEventNode *, BSTDefaultScatterTable> EventBranchMap;  // 0x18
    BGSStoryManagerQuestFinder * pVisitor;  // 0x48
    unsigned int iNextQueryID;  // 0x50
    BSLog * pLog;  // 0x58
};
