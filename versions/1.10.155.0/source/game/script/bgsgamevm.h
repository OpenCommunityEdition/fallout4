#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstfreelist.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscriptcompiledscriptloader.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptmemorypagepolicy.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bgsgamescriptfragmentsystem.h"
#include "game/script/bgsgamescripthandlepolicy.h"
#include "game/script/bgsgamescriptlogger.h"
#include "game/script/bgsgamescriptobjectbindpolicy.h"
#include "game/script/bgsgamescriptprofiler.h"
#include "game/script/bgsgamescriptsavepatcher.h"

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\Game/Script/BGSGameVM.h"

class BSFixedString;
class BSStorage;
class GameVM;
class InputEnableLayerDestroyedEvent;
class TESQuest;
struct PositionPlayerEvent;
struct TESFormDeleteEvent;
struct TESFormIDRemapEvent;
struct TESInitScriptEvent;
struct TESResolveNPCTemplatesEvent;
struct TESUniqueIDChangeEvent;
template <class T> class BSScrapArray;
template <class T> class BSTThreadScrapFunction;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

namespace BSResource {
class ArchiveFoundStreamCB;
}

namespace BSScript {
class IStackCallbackFunctor;
class IStore;
class IVMDebugInterface;
class IVMSaveLoadInterface;
class IVirtualMachine;
class Object;
class Variable;
struct StatsEvent;
}

namespace GameScript {
class DelayFunctor;
struct StatsEvent;
}

namespace REFREventCallbacks {
class IEventCallback;
}

class GameVM : public BSTSingletonSDM<GameVM, BSTSingletonSDMOpStaticBuffer>,
               private BSScript::IClientVM,
               private BSScript::IStackCallbackSaveInterface,
               private BSTEventSink<BSScript::StatsEvent>,
               private BSTEventSink<InputEnableLayerDestroyedEvent>,
               public BSTEventSink<PositionPlayerEvent>,
               private BSTEventSink<TESFormDeleteEvent>,
               private BSTEventSink<TESFormIDRemapEvent>,
               private BSTEventSink<TESInitScriptEvent>,
               private BSTEventSink<TESResolveNPCTemplatesEvent>,
               private BSTEventSink<TESUniqueIDChangeEvent>,
               private BSTEventSource<GameScript::StatsEvent> {
public:
    typedef BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor>, 512> DelayFunctorPool;
    typedef BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor> > DelayFunctorQueue;
private:
    GameVM(const GameVM &);
public:
    GameVM();
    virtual ~GameVM();
    void BeginShutdown();
    static void PostThreadInit();
    virtual bool IsVMFrozen() const;
    virtual void PreSave();
    virtual bool SaveStackCallback(BSStorage &arBuffer, const BSTSmartPointer<BSScript::IStackCallbackFunctor> &akCallback) const;
    virtual bool LoadStackCallback(const BSStorage &, bool &, BSTSmartPointer<BSScript::IStackCallbackFunctor> &) const;
    void FinalizeScriptLoad();
    void UpdateTime();
    void UpdateGameTime();
    void Update(float afUpdateBudgetMS);
    void UpdateTasklets(float afTimeOverrideMS);
    void DispatchRenderSafeCalls(float afDispatchBudgetMS);
    void DispatchPostRenderCalls(float afDispatchBudgetMS);
    void ForceFullUpdate(float aTimeInMS);
    void QVM(BSTSmartPointer<BSScript::IVirtualMachine> &arVM) const { arVM = pImpl; }
    GameScript::FragmentSystem &QFragmentSystem() { return kFragmentSystem; }
    GameScript::ObjectBindPolicy &QObjectBindPolicy() { return kObjectBindPolicy; }
    GameScript::HandlePolicy &QHandlePolicy() { return kHandlePolicy; }
    void LogMessage(const char *asMsg, BSScript::ErrorLogger::Severity aeSeverity) { kLogger.PostError(asMsg, aeSeverity); }
    bool OpenUserLog(const BSFixedString &asLogName);
    void CloseUserLog(const BSFixedString &asLogName);
    bool LogToUserLog(const BSFixedString &asLogName, const char *asMsg, BSScript::ErrorLogger::Severity aeSeverity);
    void UnregisterForAllEvents(const BSTSmartPointer<BSScript::Object> &ahObject);
    void UnregisterForAllEvents(unsigned __int64 ahObject);
    bool QueueRenderSafeCall(const BSTSmartPointer<GameScript::DelayFunctor> &apFunctor);
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor> &apFunctor);
    void Freeze(bool abFreeze);
    void FreezeAndWait();
    bool IsFrozen() const;
    bool IsCompletelyFrozen() const;
    virtual BSEventNotifyControl ProcessEvent(const TESUniqueIDChangeEvent &, BSTEventSource<TESUniqueIDChangeEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESResolveNPCTemplatesEvent &, BSTEventSource<TESResolveNPCTemplatesEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESInitScriptEvent &, BSTEventSource<TESInitScriptEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESFormIDRemapEvent &, BSTEventSource<TESFormIDRemapEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESFormDeleteEvent &, BSTEventSource<TESFormDeleteEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const InputEnableLayerDestroyedEvent &, BSTEventSource<InputEnableLayerDestroyedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const BSScript::StatsEvent &, BSTEventSource<BSScript::StatsEvent> *);
    void ForceReleaseObject(unsigned __int64 aObject);

    void RegisterForStatsEvent(BSTEventSink<GameScript::StatsEvent> *apSink) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 242);
        BSTEventSource<GameScript::StatsEvent>::RegisterSink(apSink);
    }

    void UnregisterForStatsEvent(BSTEventSink<GameScript::StatsEvent> *apSink) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 243);
        BSTEventSource<GameScript::StatsEvent>::UnregisterSink(apSink);
    }

    void StartSaveLoad();
    void EndSaveLoad();
    void SaveGame(BSStorage &arStorage);
    void LoadGame(const BSStorage &aStorage);
    void Revert();
    void DumpRunningStacksToLog();
    void DumpStackFrameToLog(unsigned int auiStackID, unsigned int auiFrame);
    void GetStackFrame(unsigned int auiStackID, unsigned int auiFrame, BSFixedString &arsFrame);
    void DumpPersistenceInformationToLog(unsigned __int64 aObject);
    void DumpEventRegistrationsToLog(unsigned __int64 aObject, const BSFixedString &aScriptName);
    GameScript::Profiler *GetProfiler();
    void ReloadScripts(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> &akScriptFiles, bool abKeepData,
                       unsigned int *apuiScriptsSucceeded, unsigned int *apuiScriptsFailed);
    static BSResource::ArchiveFoundStreamCB *GetArchiveFoundStreamCB();
    void ReloadAllFoundScripts();
    unsigned int GetCurrentVMTime() const;
    unsigned int GetCurrentVMMenuModeTime() const;
    unsigned int GetCurrentVMGameTime() const;
    void SendEventToObjectAndRelated(unsigned __int64 ahObject, const BSFixedString &asEventName,
                                     const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &aArgs,
                                     const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object> const &)> &aFilter,
                                     const BSTSmartPointer<BSScript::IStackCallbackFunctor> &apCallback =
                                         BSTSmartPointer<BSScript::IStackCallbackFunctor>()) const;
    void SendEventToRelated(unsigned __int64 ahObject, const BSFixedString &asEventName,
                            const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &aArgs,
                            const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object> const &)> &aFilter,
                            const BSTSmartPointer<BSScript::IStackCallbackFunctor> &apCallback =
                                BSTSmartPointer<BSScript::IStackCallbackFunctor>()) const;
    void DispatchFragment(unsigned int aFormID, const BSFixedString &aFragmentObjectName, const BSFixedString &aFragmentFunctionName,
                          const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &aFragmentArgs,
                          const BSFixedString &aEventName,
                          const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &aEventArgs,
                          const TESQuest *apQuest, unsigned short aStageToSet,
                          const BSTSmartPointer<REFREventCallbacks::IEventCallback> &aspCallback,
                          const BSTThreadScrapFunction<void __cdecl(BSFixedString &)> &aQuestSetterName);
    void SetQuestStage(const TESQuest *apQuest, unsigned short aStageToSet,
                       const BSTSmartPointer<REFREventCallbacks::IEventCallback> &aspCallback,
                       const BSTThreadScrapFunction<void __cdecl(BSFixedString &)> &aQuestSetterName);
    void CallGlobalFunctionLatent(const BSFixedString &aScriptName, const BSFixedString &aFuncName,
                                  const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &aArgs,
                                  unsigned int auiStackID);
    void CallMemberFunctionLatent(const BSTSmartPointer<BSScript::Object> &aspObject, const BSFixedString &aFuncName,
                                  const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &aArgs,
                                  unsigned int auiStackID);
    void SetPropertyValueLatent(const BSTSmartPointer<BSScript::Object> &aspObject, const BSFixedString &aPropName,
                                const BSScript::Variable &aValue, unsigned int auiStackID);
    void GetPropertyValueLatent(const BSTSmartPointer<BSScript::Object> &aspObject, const BSFixedString &aPropName,
                                unsigned int auiStackID);
private:
    GameVM &operator=(const GameVM &);
    void SetQuestStageImpl(const TESQuest *apQuest, unsigned short aStageToSet,
                           BSTSmartPointer<BSScript::IStackCallbackFunctor> &aspCallback,
                           const BSTThreadScrapFunction<void __cdecl(BSFixedString &)> &aQuestSetterName);
    void RegisterForAllGameEvents();
    void UnregisterForAllGameEvents();
    void DropAllRunningData();
    bool SaveGameImpl(BSStorage &arStorage, bool abCalculatingFileSize);
    bool SaveUserLogs(BSStorage &arkStorage);
    bool SaveDelayedFunctors(BSStorage &arkStorage);
    bool LoadGameImpl(const BSStorage &aStorage, bool &arbFatalLoad);
    bool LoadUserLogs(const BSStorage &akStorage, bool &arbDataValid);
    bool LoadDelayedFunctors(const BSStorage &aStorage, unsigned short aLoadedVersion, BSScrapArray<unsigned int> &arFailedLatents,
                             bool &arDataValid);
    void HandleIDRemap(unsigned int aOldID, unsigned int aNewID);
    void HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle);
    void HandleOverflows();
    void UpdateGameTimeImpl();
    bool SaveDelayFunctorQueue(BSStorage &arkStorage,
                               const BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor> > *apQueue) const;
    bool LoadDelayFunctorQueue(const BSStorage &aStorage, unsigned short aLoadedVersion,
                               BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor> > *apQueue,
                               BSScrapArray<unsigned int> &arFailedLatents, bool &arDataValid);
    void DispatchFunctors(BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor> > *& arkReadQueue,
                          BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor> > *& arkWriteQueue, BSSpinLock &arkLock,
                          float afTimeBudget);
    static const unsigned int uiGameFunctorMaxC;
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;
    BSScript::IVMSaveLoadInterface *pSaveLoadInterface;
    BSScript::IVMDebugInterface *pDebugInterface;
    BSScript::SimpleAllocMemoryPagePolicy kMemoryPagePolicy;
    BSScript::CompiledScriptLoader kScriptLoader;
    GameScript::Logger kLogger;
    GameScript::HandlePolicy kHandlePolicy;
    GameScript::ObjectBindPolicy kObjectBindPolicy;
    BSTSmartPointer<BSScript::IStore> pScriptStore;
    GameScript::FragmentSystem kFragmentSystem;
    GameScript::Profiler kProfiler;
    GameScript::SavePatcher kSavePatcher;
    mutable BSSpinLock kFreezeLock;
    bool bFrozen;
    mutable BSSpinLock kVMTimeLock;
    unsigned int uiCurrentTime;
    unsigned int uiCurrentMenuModeTime;
    unsigned int uiCurrentGameTime;
    bool bUpdateHasBeenRun;
    bool bSaveLoad;
    BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor>, 512> kRenderSafeFunctorPool1;
    BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor> > kRenderSafeFunctorQueue1;
    BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor>, 512> kRenderSafeFunctorPool2;
    BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor> > kRenderSafeFunctorQueue2;
    BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor>, 512> kPostRenderFunctorPool1;
    BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor> > kPostRenderFunctorQueue1;
    BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor>, 512> kPostRenderFunctorPool2;
    BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor> > kPostRenderFunctorQueue2;
    BSSpinLock kRenderSafeQueueLock;
    BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor> > *pRenderSafeQueueToReadFrom;
    BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor> > *pRenderSafeQueueToWriteTo;
    BSSpinLock kPostRenderQueueLock;
    BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor> > *pPostRenderQueueToReadFrom;
    BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor> > *pPostRenderQueueToWriteTo;
    BSSpinLock kUserLogLock;
    BSTHashMap<BSFixedString, BSScript::ErrorLogger *, BSTDefaultScatterTable> kUserLogs;
    BSSpinLock kStatsWarningLock;
    unsigned int uiInitialSuspendOverageTime;
    unsigned int uiInitialRunningOverageTime;
    unsigned int uiInitialStackMemoryOverageTime;
    unsigned int uiLastWarningTime;
    unsigned int uiOverflowFlags;
};

inline void QGlobalScriptVM(BSTSmartPointer<BSScript::IVirtualMachine> &arVM) { GameVM::QInstance().QVM(arVM); }
