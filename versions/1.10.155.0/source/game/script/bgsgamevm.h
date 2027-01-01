#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstfreelist.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bsscript/bsscriptcompiledscriptloader.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptmemorypagepolicy.h"
#include "bssystem/bstmessagequeue.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptfragmentsystem.h"
#include "game/script/bgsgamescripthandlepolicy.h"
#include "game/script/bgsgamescriptlogger.h"
#include "game/script/bgsgamescriptobjectbindpolicy.h"
#include "game/script/bgsgamescriptprofiler.h"
#include "game/script/bgsgamescriptsavepatcher.h"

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
template <class T, class U> class BSTSet;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
template <class T> class BSTThreadScrapFunction;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class ArchiveFoundStreamCB; }
namespace BSScript { class IStackCallbackFunctor; class IStore; class IVMDebugInterface; class IVMSaveLoadInterface; class IVirtualMachine; class Object; class Variable; struct StatsEvent; }
namespace GameScript { class DelayFunctor; struct StatsEvent; }
namespace REFREventCallbacks { class IEventCallback; }

class GameVM : public BSTSingletonSDM<GameVM, BSTSingletonSDMOpStaticBuffer>, private BSScript::IClientVM, private BSScript::IStackCallbackSaveInterface, private BSTEventSink<BSScript::StatsEvent>, private BSTEventSink<InputEnableLayerDestroyedEvent>, public BSTEventSink<PositionPlayerEvent>, private BSTEventSink<TESFormDeleteEvent>, private BSTEventSink<TESFormIDRemapEvent>, private BSTEventSink<TESInitScriptEvent>, private BSTEventSink<TESResolveNPCTemplatesEvent>, private BSTEventSink<TESUniqueIDChangeEvent>, private BSTEventSource<GameScript::StatsEvent> {
public:
    typedef BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512> DelayFunctorPool;
    typedef BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> > DelayFunctorQueue;
private:
    GameVM(const GameVM &);
public:
    GameVM();
    virtual ~GameVM();
    void BeginShutdown();
    static void PostThreadInit();
    virtual bool IsVMFrozen() const;
    virtual void PreSave();
    virtual bool SaveStackCallback(BSStorage & arBuffer, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & akCallback) const;
    virtual bool LoadStackCallback(const BSStorage &, bool &, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &) const;
    void FinalizeScriptLoad();
    void UpdateTime();
    void UpdateGameTime();
    void Update(float afUpdateBudgetMS);
    void UpdateTasklets(float afTimeOverrideMS);
    void DispatchRenderSafeCalls(float afDispatchBudgetMS);
    void DispatchPostRenderCalls(float afDispatchBudgetMS);
    void ForceFullUpdate(float aTimeInMS);
    void QVM(BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> & arVM) const;
    GameScript::FragmentSystem & QFragmentSystem();
    GameScript::ObjectBindPolicy & QObjectBindPolicy();
    GameScript::HandlePolicy & QHandlePolicy();
    void LogMessage(const char * asMsg, BSScript::ErrorLogger::Severity aeSeverity);
    bool OpenUserLog(const BSFixedString & asLogName);
    void CloseUserLog(const BSFixedString & asLogName);
    bool LogToUserLog(const BSFixedString & asLogName, const char * asMsg, BSScript::ErrorLogger::Severity aeSeverity);
    void UnregisterForAllEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & ahObject);
    void UnregisterForAllEvents(unsigned __int64 ahObject);
    bool QueueRenderSafeCall(const BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> & apFunctor);
    bool QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> & apFunctor);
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
    void RegisterForStatsEvent(BSTEventSink<GameScript::StatsEvent> * apSink);
    void UnregisterForStatsEvent(BSTEventSink<GameScript::StatsEvent> * apSink);
    void StartSaveLoad();
    void EndSaveLoad();
    void SaveGame(BSStorage & arStorage);
    void LoadGame(const BSStorage & aStorage);
    void Revert();
    void DumpRunningStacksToLog();
    void DumpStackFrameToLog(unsigned int auiStackID, unsigned int auiFrame);
    void GetStackFrame(unsigned int auiStackID, unsigned int auiFrame, BSFixedString & arsFrame);
    void DumpPersistenceInformationToLog(unsigned __int64 aObject);
    void DumpEventRegistrationsToLog(unsigned __int64 aObject, const BSFixedString & aScriptName);
    GameScript::Profiler * GetProfiler();
    void ReloadScripts(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> & akScriptFiles, bool abKeepData, unsigned int * apuiScriptsSucceeded, unsigned int * apuiScriptsFailed);
    static BSResource::ArchiveFoundStreamCB * GetArchiveFoundStreamCB();
    void ReloadAllFoundScripts();
    unsigned int GetCurrentVMTime() const;
    unsigned int GetCurrentVMMenuModeTime() const;
    unsigned int GetCurrentVMGameTime() const;
    void SendEventToObjectAndRelated(unsigned __int64 ahObject, const BSFixedString & asEventName, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> & aArgs, const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &)> & aFilter, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & apCallback) const;
    void SendEventToRelated(unsigned __int64 ahObject, const BSFixedString & asEventName, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> & aArgs, const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> const &)> & aFilter, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & apCallback) const;
    void DispatchFragment(unsigned int aFormID, const BSFixedString & aFragmentObjectName, const BSFixedString & aFragmentFunctionName, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> & aFragmentArgs, const BSFixedString & aEventName, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> & aEventArgs, const TESQuest * apQuest, unsigned short aStageToSet, const BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> & aspCallback, const BSTThreadScrapFunction<void __cdecl(BSFixedString &)> & aQuestSetterName);
    void SetQuestStage(const TESQuest * apQuest, unsigned short aStageToSet, const BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> & aspCallback, const BSTThreadScrapFunction<void __cdecl(BSFixedString &)> & aQuestSetterName);
    void CallGlobalFunctionLatent(const BSFixedString & aScriptName, const BSFixedString & aFuncName, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> & aArgs, unsigned int auiStackID);
    void CallMemberFunctionLatent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & aspObject, const BSFixedString & aFuncName, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> & aArgs, unsigned int auiStackID);
    void SetPropertyValueLatent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & aspObject, const BSFixedString & aPropName, const BSScript::Variable & aValue, unsigned int auiStackID);
    void GetPropertyValueLatent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & aspObject, const BSFixedString & aPropName, unsigned int auiStackID);
private:
    GameVM & operator=(const GameVM &);
    void SetQuestStageImpl(const TESQuest * apQuest, unsigned short aStageToSet, BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> & aspCallback, const BSTThreadScrapFunction<void __cdecl(BSFixedString &)> & aQuestSetterName);
    void RegisterForAllGameEvents();
    void UnregisterForAllGameEvents();
    void DropAllRunningData();
    bool SaveGameImpl(BSStorage & arStorage, bool abCalculatingFileSize);
    bool SaveUserLogs(BSStorage & arkStorage);
    bool SaveDelayedFunctors(BSStorage & arkStorage);
    bool LoadGameImpl(const BSStorage & aStorage, bool & arbFatalLoad);
    bool LoadUserLogs(const BSStorage & akStorage, bool & arbDataValid);
    bool LoadDelayedFunctors(const BSStorage & aStorage, unsigned short aLoadedVersion, BSScrapArray<unsigned int> & arFailedLatents, bool & arDataValid);
    void HandleIDRemap(unsigned int aOldID, unsigned int aNewID);
    void HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle);
    void HandleOverflows();
    void UpdateGameTimeImpl();
    bool SaveDelayFunctorQueue(BSStorage & arkStorage, const BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> > * apQueue) const;
    bool LoadDelayFunctorQueue(const BSStorage & aStorage, unsigned short aLoadedVersion, BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> > * apQueue, BSScrapArray<unsigned int> & arFailedLatents, bool & arDataValid);
    void DispatchFunctors(BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> > *& arkReadQueue, BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> > *& arkWriteQueue, BSSpinLock & arkLock, float afTimeBudget);
    static const unsigned int uiGameFunctorMaxC;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pImpl;  // 0xb0
    BSScript::IVMSaveLoadInterface * pSaveLoadInterface;  // 0xb8
    BSScript::IVMDebugInterface * pDebugInterface;  // 0xc0
    BSScript::SimpleAllocMemoryPagePolicy kMemoryPagePolicy;  // 0xc8
    BSScript::CompiledScriptLoader kScriptLoader;  // 0xf8
    GameScript::Logger kLogger;  // 0x130
    GameScript::HandlePolicy kHandlePolicy;  // 0x1e0
    GameScript::ObjectBindPolicy kObjectBindPolicy;  // 0x288
    BSTSmartPointer<BSScript::IStore, BSTSmartPointerIntrusiveRefCount> pScriptStore;  // 0x360
    GameScript::FragmentSystem kFragmentSystem;  // 0x368
    GameScript::Profiler kProfiler;  // 0x4f0
    GameScript::SavePatcher kSavePatcher;  // 0x5f0
    BSSpinLock kFreezeLock;  // 0x5f8
    bool bFrozen;  // 0x600
    BSSpinLock kVMTimeLock;  // 0x604
    unsigned int uiCurrentTime;  // 0x60c
    unsigned int uiCurrentMenuModeTime;  // 0x610
    unsigned int uiCurrentGameTime;  // 0x614
    bool bUpdateHasBeenRun;  // 0x618
    bool bSaveLoad;  // 0x619
    BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512> kRenderSafeFunctorPool1;  // 0x620
    BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> > kRenderSafeFunctorQueue1;  // 0x2638
    BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512> kRenderSafeFunctorPool2;  // 0x2660
    BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> > kRenderSafeFunctorQueue2;  // 0x4678
    BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512> kPostRenderFunctorPool1;  // 0x46a0
    BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> > kPostRenderFunctorQueue1;  // 0x66b8
    BSTStaticFreeList<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>, 512> kPostRenderFunctorPool2;  // 0x66e0
    BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> > kPostRenderFunctorQueue2;  // 0x86f8
    BSSpinLock kRenderSafeQueueLock;  // 0x8720
    BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> > * pRenderSafeQueueToReadFrom;  // 0x8728
    BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> > * pRenderSafeQueueToWriteTo;  // 0x8730
    BSSpinLock kPostRenderQueueLock;  // 0x8738
    BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> > * pPostRenderQueueToReadFrom;  // 0x8740
    BSTCommonLLMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> > * pPostRenderQueueToWriteTo;  // 0x8748
    BSSpinLock kUserLogLock;  // 0x8750
    BSTHashMap<BSFixedString, BSScript::ErrorLogger *, BSTDefaultScatterTable> kUserLogs;  // 0x8758
    BSSpinLock kStatsWarningLock;  // 0x8788
    unsigned int uiInitialSuspendOverageTime;  // 0x8790
    unsigned int uiInitialRunningOverageTime;  // 0x8794
    unsigned int uiInitialStackMemoryOverageTime;  // 0x8798
    unsigned int uiLastWarningTime;  // 0x879c
    unsigned int uiOverflowFlags;  // 0x87a0
};
