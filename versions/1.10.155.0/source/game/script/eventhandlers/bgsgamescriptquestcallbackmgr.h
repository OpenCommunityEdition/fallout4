#pragma once
#include "bssystem/bstsmartpointer.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"

class BSStorage;
struct BGSEventProcessedEvent;
struct TESQuestStageItemDoneEvent;
struct TESQuestStartStopEvent;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

namespace BSScript {
class IVirtualMachine;
}

namespace GameScript {
class QuestCallbackMgr;
}

namespace GameScript {
namespace QuestMgrInternal {
class WaitingOnProcessEventScripts;
class WaitingOnQuestStageScripts;
class WaitingOnQuestStartScripts;
}}

namespace GameScript {

class QuestCallbackMgr : public BSTSingletonSDM<QuestCallbackMgr, BSTSingletonSDMOpStaticBuffer>,
                         private BSTEventSink<TESQuestStageItemDoneEvent>,
                         private BSTEventSink<TESQuestStartStopEvent>,
                         private BSTEventSink<BGSEventProcessedEvent> {
public:
    QuestCallbackMgr();
    virtual ~QuestCallbackMgr();

    void WaitForQuestStart(unsigned int auiQuestFormID, unsigned int auiStackID, BSScript::IVirtualMachine *apVM) {
        WaitForQuestStartImpl(auiQuestFormID, false, 0, auiStackID, apVM);
    }

    void WaitForQuestStart(unsigned int auiQuestFormID, unsigned int auiStageToSet, unsigned int auiStackID,
                           BSScript::IVirtualMachine *apVM) {
        WaitForQuestStartImpl(auiQuestFormID, true, auiStageToSet, auiStackID, apVM);
    }

    void WaitForProcessEvent(unsigned int auiEventID, unsigned int auiStackID, BSScript::IVirtualMachine *apVM) {
        WaitForProcessEventImpl(auiEventID, auiStackID, apVM);
    }

    bool WaitForQuestStage(unsigned int auiQuestFormID, unsigned int auiStageToWaitFor, unsigned int auiStackID,
                           BSScript::IVirtualMachine *apVM);
    void ClearStageWait(unsigned int auiQuestFormID, unsigned int auiStageToWaitFor, unsigned int auiStackID);
    virtual BSEventNotifyControl ProcessEvent(const BGSEventProcessedEvent &, BSTEventSource<BGSEventProcessedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESQuestStartStopEvent &, BSTEventSource<TESQuestStartStopEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESQuestStageItemDoneEvent &, BSTEventSource<TESQuestStageItemDoneEvent> *);
    bool SaveGame(BSStorage &arkStorage) const;
    bool LoadGame(const BSStorage &akStorage);
    void DropAllRunningData();
private:
    void WaitForQuestStartImpl(unsigned int auiQuestFormID, bool abSetStageOnStart, unsigned int auiStageToSet, unsigned int auiStackID,
                               BSScript::IVirtualMachine *apVM);
    void WaitForProcessEventImpl(unsigned int auiEventID, unsigned int auiStackID, BSScript::IVirtualMachine *apVM);
    mutable BSSpinLock kWaitingOnQuestStartLock;
    BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStartScripts>, BSTDefaultScatterTable> kWaitingOnQuestStart;
    mutable BSSpinLock kWaitingOnQuestStageLock;
    BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnQuestStageScripts>, BSTDefaultScatterTable> kWaitingOnQuestStage;
    mutable BSSpinLock kWaitingOnProcessEventLock;
    BSTHashMap<unsigned int, BSTSmartPointer<QuestMgrInternal::WaitingOnProcessEventScripts>, BSTDefaultScatterTable>
        kWaitingOnProcessEvent;
};

}  // namespace GameScript
