#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"

class BSStorage;
struct BGSEventProcessedEvent;
struct TESQuestStageItemDoneEvent;
struct TESQuestStartStopEvent;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVirtualMachine; }
namespace GameScript { class QuestCallbackMgr; }
namespace GameScript { namespace QuestMgrInternal { class WaitingOnProcessEventScripts; class WaitingOnQuestStageScripts; class WaitingOnQuestStartScripts; }}

namespace GameScript {

class QuestCallbackMgr : public BSTSingletonSDM<GameScript::QuestCallbackMgr, BSTSingletonSDMOpStaticBuffer>, private BSTEventSink<TESQuestStageItemDoneEvent>, private BSTEventSink<TESQuestStartStopEvent>, private BSTEventSink<BGSEventProcessedEvent> {
public:
    QuestCallbackMgr();
    virtual ~QuestCallbackMgr();
    void WaitForQuestStart(unsigned int auiQuestFormID, unsigned int auiStackID, BSScript::IVirtualMachine * apVM);
    void WaitForQuestStart(unsigned int auiQuestFormID, unsigned int auiStageToSet, unsigned int auiStackID, BSScript::IVirtualMachine * apVM);
    void WaitForProcessEvent(unsigned int auiEventID, unsigned int auiStackID, BSScript::IVirtualMachine * apVM);
    bool WaitForQuestStage(unsigned int auiQuestFormID, unsigned int auiStageToWaitFor, unsigned int auiStackID, BSScript::IVirtualMachine * apVM);
    void ClearStageWait(unsigned int auiQuestFormID, unsigned int auiStageToWaitFor, unsigned int auiStackID);
    virtual BSEventNotifyControl ProcessEvent(const BGSEventProcessedEvent &, BSTEventSource<BGSEventProcessedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESQuestStartStopEvent &, BSTEventSource<TESQuestStartStopEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESQuestStageItemDoneEvent &, BSTEventSource<TESQuestStageItemDoneEvent> *);
    bool SaveGame(BSStorage & arkStorage) const;
    bool LoadGame(const BSStorage & akStorage);
    void DropAllRunningData();
private:
    void WaitForQuestStartImpl(unsigned int auiQuestFormID, bool abSetStageOnStart, unsigned int auiStageToSet, unsigned int auiStackID, BSScript::IVirtualMachine * apVM);
    void WaitForProcessEventImpl(unsigned int auiEventID, unsigned int auiStackID, BSScript::IVirtualMachine * apVM);
    BSSpinLock kWaitingOnQuestStartLock;  // 0x1c
    BSTHashMap<unsigned int, BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingOnQuestStart;  // 0x28
    BSSpinLock kWaitingOnQuestStageLock;  // 0x58
    BSTHashMap<unsigned int, BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingOnQuestStage;  // 0x60
    BSSpinLock kWaitingOnProcessEventLock;  // 0x90
    BSTHashMap<unsigned int, BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kWaitingOnProcessEvent;  // 0x98
};

}  // namespace GameScript
