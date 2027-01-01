#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresource.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/misc/calendar.h"
#include "game/misc/main.h"
#include "game/script/bgsgamescripthandlepolicy.h"
#include "game/script/bgsgamescriptprofiler.h"
#include "game/script/bgsgamevm.h"
#include "game/script/bgsgamevm.local.h"
#include "game/script/eventhandlers/bgsgamescriptbasiceventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptcombateventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptcustomeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptfragmenteventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptinventoryeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptloseventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptmenueventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptsleepeventhandler.h"
#include "game/script/eventhandlers/bgsgamescripttrackedstatseventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptwaiteventhandler.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

extern SettingT<INISettingCollection> bVMEnableProfiling;
extern Main *appMain;
namespace TESObjectREFR_Events { void RegisterForFormDeleteEvent(BSTEventSink<TESFormDeleteEvent> *); }
namespace TESObjectREFR_Events { void RegisterForResolveNPCTemplatesEvent(BSTEventSink<TESResolveNPCTemplatesEvent> *); }
namespace TESObjectREFR_Events { void RegisterForUniqueIDChange(BSTEventSink<TESUniqueIDChangeEvent> *); }
namespace TESObjectREFR_Events { void UnregisterForFormDeleteEvent(BSTEventSink<TESFormDeleteEvent> *); }
namespace TESObjectREFR_Events { void UnregisterForResolveNPCTemplatesEvent(BSTEventSink<TESResolveNPCTemplatesEvent> *); }
namespace TESObjectREFR_Events { void UnregisterForUniqueIDChange(BSTEventSink<TESUniqueIDChangeEvent> *); }
extern __declspec(thread) MEM_CONTEXT etMemContextS;

SettingT<INISettingCollection> fVMUpdateBudgetMS("fUpdateBudgetMS:Papyrus", 1.2f);
SettingT<INISettingCollection> fVMExtraTaskletBudgetMS("fExtraTaskletBudgetMS:Papyrus", 1.2f);
SettingT<INISettingCollection> fVMPostLoadUpdateTimeMS("fPostLoadUpdateTimeMS:Papyrus", 500.0f);
SettingT<INISettingCollection> iVMMinMemoryPageSize("iMinMemoryPageSize:Papyrus", 128);
SettingT<INISettingCollection> iVMMaxMemoryPageSize("iMaxMemoryPageSize:Papyrus", 512);
SettingT<INISettingCollection> iVMMaxAllocatedMemoryBytes("iMaxAllocatedMemoryBytes:Papyrus", 153600);
SettingT<INISettingCollection> iVMMaxStackDepth("iMaxStackDepth:Papyrus", 100);
SettingT<INISettingCollection> bVMLoadDebugInfo("bLoadDebugInformation:Papyrus", false);
SettingT<INISettingCollection> bVMEnableProfiling("bEnableProfiling:Papyrus", false);
SettingT<INISettingCollection> bVMAssertOnOverflow("bAssertOnOverflow:Papyrus", false);

namespace {

ScriptFoundCallback::ScriptFoundCallback() {}

ScriptFoundCallback::~ScriptFoundCallback() {}

BaseCallbackAdapter::BaseCallbackAdapter() : WaitingCalls(0) {}

void BaseCallbackAdapter::CallQueued() {
    BSAutoLock<BSSpinLock> autoLock(DataLock);
    ++WaitingCalls;
}

void BaseCallbackAdapter::CallCanceled() {
    DecrementWaitingAndCall();
}

void BaseCallbackAdapter::StartMultiDispatch() {
    BSAutoLock<BSSpinLock> autoLock(DataLock);
    ++WaitingCalls;
}

void BaseCallbackAdapter::EndMultiDispatch() {
    DecrementWaitingAndCall();
}

bool BaseCallbackAdapter::CanSave() const {
    return true;
}

EventCallbackAdapter::EventCallbackAdapter() {}

EventCallbackAdapter::EventCallbackAdapter(const BSTSmartPointer<REFREventCallbacks::IEventCallback,
                                           BSTSmartPointerIntrusiveRefCount> &aspCallback) : spCallback(aspCallback) {}

LatentCallback::LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &aspVM,
                               unsigned int aStackID) : spVM(aspVM), StackID(aStackID), ReturnAValue(true) {}

bool LatentCallback::HasCallback() const {
    return true;
}

void BaseCallbackAdapter::IncrementWaiting() {
    BSAutoLock<BSSpinLock> autoLock(DataLock);
    ++WaitingCalls;
}

bool EventCallbackAdapter::SaveImpl(BSStorage &arStorage) const {
    if (spCallback)
        return spCallback->Save(arStorage);
    return false;
}

bool EventCallbackAdapter::LoadImpl(const BSStorage &aStorage) {
    return REFREventCallbacks::IEventCallback::LoadAndCreate(aStorage, spCallback);
}

void EventCallbackAdapter::CallImpl(const BSScript::Variable &arVariable) {
    (*spCallback)();
}

UserLogDeleteFunctor::UserLogDeleteFunctor() {}

BSContainer::ForEachResult UserLogDeleteFunctor::operator()(const BSFixedString &arFixedString, BSScript::ErrorLogger *apErrorLogger) {
    delete apErrorLogger;
    return BSContainer::Continue;
}

SaveUserLogFunctor::SaveUserLogFunctor(BSStorage &arkStorage) : bSuccess(true), rkStorage(arkStorage) {}

bool SaveUserLogFunctor::QSuccess() const {
    return bSuccess;
}

SaveDelayedFunctorsFunctor::SaveDelayedFunctorsFunctor(BSStorage &arkStorage) : bSuccess(true), rkStorage(arkStorage) {}

bool SaveDelayedFunctorsFunctor::QSuccess() const {
    return bSuccess;
}

void ExitToMainMenuCallback::operator()(char acValue) {
    appMain->ResetGame();
}

}  // namespace

void GameVM::PreSave() {
    GameScript::CustomEventHandler::QInstance().PreSave(*pSaveLoadInterface);
    GameScript::LOSEventHandler::QInstance().PreSave(*pSaveLoadInterface);
}

bool GameVM::LoadStackCallback(const BSStorage &arStorage, bool &arValue,
                               BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) const {
    return BaseCallbackAdapter::LoadAndCreate(arStorage, arTSmartPointer);
}

void GameVM::FinalizeScriptLoad() {
    kObjectBindPolicy.ResolveScriptProperties();
}

void GameVM::UpdateGameTime() {
    BSAutoLock<BSSpinLock> autoLock(kVMTimeLock);
    uiCurrentGameTime = static_cast<unsigned int>(static_cast<__int64>(Calendar::QInstance().GetDaysPassedExact() * 1000.0f));
}

void GameVM::Freeze(bool abFreeze) {
    BSAutoLock<BSSpinLock> autoLock(kFreezeLock);
    bFrozen = abFreeze;
}

BSEventNotifyControl GameVM::ProcessEvent(const InputEnableLayerDestroyedEvent &arInputEnableLayerDestroyedEvent,
                                          BSTEventSource<InputEnableLayerDestroyedEvent> *apTEventSource) {
    if (arInputEnableLayerDestroyedEvent.QLayerID() != 0xFFFFFFFF)
        ForceReleaseObject(GameScript::HandlePolicy::GetHandleForInputEnableLayerID(arInputEnableLayerDestroyedEvent.QLayerID()));
    return Continue;
}

BSEventNotifyControl GameVM::ProcessEvent(const TESFormDeleteEvent &arFormDeleteEvent, BSTEventSource<TESFormDeleteEvent> *apTEventSource) {
    if (arFormDeleteEvent.uiFormID != 0)
        ForceReleaseObject(GameScript::HandlePolicy::GetHandleForFormID(arFormDeleteEvent.uiFormID));
    return Continue;
}

BSEventNotifyControl GameVM::ProcessEvent(const TESFormIDRemapEvent &arFormIDRemapEvent,
                                          BSTEventSource<TESFormIDRemapEvent> *apTEventSource) {
    if (!bSaveLoad)
        HandleIDRemap(arFormIDRemapEvent.uiOldID, arFormIDRemapEvent.uiNewID);
    else
        kHandlePolicy.HandleSaveLoadRemap(arFormIDRemapEvent.uiOldID, arFormIDRemapEvent.uiNewID);
    return Continue;
}

void GameVM::StartSaveLoad() {
    FreezeAndWait();
    kObjectBindPolicy.StartSaveLoad();
    bSaveLoad = true;
    UnregisterForAllGameEvents();
}

void GameVM::EndSaveLoad() {
    if (pSaveLoadInterface) {
        pSaveLoadInterface->CleanupLoad();
        pSaveLoadInterface->CleanupSave();
    }
    RegisterForAllGameEvents();
    bSaveLoad = false;
    kHandlePolicy.DropSaveLoadRemapData();
    kObjectBindPolicy.EndSaveLoad();
    kHandlePolicy.UpdatePersistence();
    BSAutoLock<BSSpinLock> autoLock(kFreezeLock);
    bFrozen = false;
}

void GameVM::DumpStackFrameToLog(unsigned int auiStackID, unsigned int auiFrame) {
    if (pDebugInterface)
        pDebugInterface->DumpStackFrameToLog(auiStackID, auiFrame, false);
}

GameScript::Profiler *GameVM::GetProfiler() {
    if (bVMEnableProfiling.Bool())
        return &kProfiler;
    return 0;
}

BSResource::ArchiveFoundStreamCB *GameVM::GetArchiveFoundStreamCB() {
    return &BSTSingletonImplicit<ScriptFoundCallback>::QInstance();
}

void GameVM::RegisterForAllGameEvents() {
    GameScript::BasicEventHandler::QInstance().RegisterForAllGameEvents();
    GameScript::CombatEventHandler::QInstance().RegisterForAllGameEvents();
    GameScript::FragmentEventHandler::QInstance().RegisterForAllGameEvents();
    GameScript::InventoryEventHandler::QInstance().RegisterForAllGameEvents();
    GameScript::MenuEventHandler::QInstance().RegisterForAllGameEvents();
    GameScript::SleepEventHandler::QInstance().RegisterForAllGameEvents();
    GameScript::TrackedStatsEventHandler::QInstance().RegisterForAllGameEvents();
    GameScript::WaitEventHandler::QInstance().RegisterForAllGameEvents();
    TESObjectREFR_Events::RegisterForFormDeleteEvent(this);
    TESObjectREFR_Events::RegisterForResolveNPCTemplatesEvent(this);
    TESObjectREFR_Events::RegisterForUniqueIDChange(this);
    BSInputEnableManager::QInstance().RegisterForLayerDestroyed(this);
}

void GameVM::UnregisterForAllGameEvents() {
    GameScript::BasicEventHandler::QInstance().UnregisterForAllGameEvents();
    GameScript::CombatEventHandler::QInstance().UnregisterForAllGameEvents();
    GameScript::FragmentEventHandler::QInstance().UnregisterForAllGameEvents();
    GameScript::InventoryEventHandler::QInstance().UnregisterForAllGameEvents();
    GameScript::MenuEventHandler::QInstance().UnregisterForAllGameEvents();
    GameScript::SleepEventHandler::QInstance().UnregisterForAllGameEvents();
    GameScript::TrackedStatsEventHandler::QInstance().UnregisterForAllGameEvents();
    GameScript::WaitEventHandler::QInstance().UnregisterForAllGameEvents();
    TESObjectREFR_Events::UnregisterForFormDeleteEvent(this);
    TESObjectREFR_Events::UnregisterForResolveNPCTemplatesEvent(this);
    TESObjectREFR_Events::UnregisterForUniqueIDChange(this);
    BSInputEnableManager::QInstance().UnregisterForLayerDestroyed(this);
}

void GameVM::HandleIDRemap(unsigned int aOldID, unsigned int aNewID) {
    AutoMemContext memContext(MC_VM_SYSTEM, true, __FILE__, __LINE__);
    unsigned __int64 uiHandleForFormID = GameScript::HandlePolicy::GetHandleForFormID(aOldID);
    HandleChanged(uiHandleForFormID, GameScript::HandlePolicy::GetHandleForFormID(aNewID));
}

void GameVM::UpdateGameTimeImpl() {
    uiCurrentGameTime = static_cast<unsigned int>(static_cast<__int64>(Calendar::QInstance().GetDaysPassedExact() * 1000.0f));
}
