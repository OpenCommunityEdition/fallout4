#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bscore/bstimer.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bstinterpolator.h"
#include "bsresource/bsresource.h"
#include "bsresource/bsresourceid.h"
#include "bsscript/bsscriptboundscript.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptevents.h"
#include "bsscript/bsscriptistore.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptmemorypagepolicy.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptobjectbindpolicy.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscripttypeinfo.h"
#include "bsscript/bsscripttypetraits.h"
#include "bsscript/bsscriptvariable.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsmemstorage.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/bgsplayerevents.h"
#include "game/interface/menus/messageboxmenu.h"
#include "game/magic/activeeffect.h"
#include "game/misc/calendar.h"
#include "game/misc/main.h"
#include "game/savegame/bgssaveloadmanager.h"
#include "game/script/bgsgamescriptargumenthelpers.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bgsgamescriptevents.h"
#include "game/script/bgsgamescripthandlepolicy.h"
#include "game/script/bgsgamescriptlogger.h"
#include "game/script/bgsgamescriptprofiler.h"
#include "game/script/bgsgamescriptstore.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bgsgamevm.h"
#include "game/script/bgsgamevm.local.h"
#include "game/script/eventhandlers/bgsgamescriptanimcallbackmgr.h"
#include "game/script/eventhandlers/bgsgamescriptbasiceventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptcombateventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptcustomeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptdistanceeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptfragmenteventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptinventoryeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptloseventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptmenueventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptpathingcallbackmgr.h"
#include "game/script/eventhandlers/bgsgamescriptquestcallbackmgr.h"
#include "game/script/eventhandlers/bgsgamescriptsleepeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptsoundcallbackmgr.h"
#include "game/script/eventhandlers/bgsgamescriptteleporteventhandler.h"
#include "game/script/eventhandlers/bgsgamescripttimereventhandler.h"
#include "game/script/eventhandlers/bgsgamescripttrackedstatseventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptwaiteventhandler.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/gridcell.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsrefcollectionalias.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesqueststage.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

extern SettingT<INISettingCollection> bVMEnableProfiling;
extern Main *appMain;
namespace TESObjectREFR_Events { void RegisterForFormDeleteEvent(BSTEventSink<TESFormDeleteEvent> *); }
namespace TESObjectREFR_Events { void RegisterForResolveNPCTemplatesEvent(BSTEventSink<TESResolveNPCTemplatesEvent> *); }
namespace TESObjectREFR_Events { void RegisterForUniqueIDChange(BSTEventSink<TESUniqueIDChangeEvent> *); }
namespace TESObjectREFR_Events { void UnregisterForFormDeleteEvent(BSTEventSink<TESFormDeleteEvent> *); }
namespace TESObjectREFR_Events { void UnregisterForResolveNPCTemplatesEvent(BSTEventSink<TESResolveNPCTemplatesEvent> *); }
namespace TESObjectREFR_Events { void UnregisterForUniqueIDChange(BSTEventSink<TESUniqueIDChangeEvent> *); }
#undef BS_FILE
#define BS_FILE "Script\\BGSGameVM.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;
#undef BS_FILE
#define BS_FILE "Script\\BGSGameVM.cpp"
#include <ctype.h>
extern SettingT<INISettingCollection> fVMUpdateBudgetMS, fVMExtraTaskletBudgetMS, fVMPostLoadUpdateTimeMS;
extern SettingT<INISettingCollection> iVMMinMemoryPageSize, iVMMaxMemoryPageSize, iVMMaxAllocatedMemoryBytes, iVMMaxStackDepth, bVMLoadDebugInfo;
extern SettingT<GameSettingCollection> sSaveGameCorruptMenuMessage;
extern TES *tes;
extern BSTimer appTimer;
extern BGSSaveLoadManager *pSaveLoadManager;
namespace GameScript { void BindEverythingToScript(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM); }
namespace GameScript { void CleanupAllBindings(const BSTSmartPointer<BSScript::IVirtualMachine> &apVM); }
namespace GameScript { void ClearAllBindingData(); }
namespace GameScript { bool SaveAllBindingData(BSStorage &arkStorage); }
namespace GameScript { bool LoadAllBindingData(const BSStorage &akStorage); }
namespace GameScript { void PreloadScriptArchive(BSScript::IVirtualMachine &arkVM); }
namespace TESObjectREFR_Events { void RegisterForInitScript(BSTEventSink<TESInitScriptEvent> *apSink); }
namespace TESObjectREFR_Events { void UnregisterForInitScript(BSTEventSink<TESInitScriptEvent> *apSink); }
namespace TESObjectREFR_Events { void RegisterForFormIDRemap(BSTEventSink<TESFormIDRemapEvent> *apSink); }
namespace TESObjectREFR_Events { void UnregisterForFormIDRemap(BSTEventSink<TESFormIDRemapEvent> *apSink); }
namespace BSScript { bool CreateVirtualMachine(BSTSmartPointer<IVirtualMachine> &apNewVM, IVMSaveLoadInterface *&apNewSaveLoadInterface, IVMDebugInterface *&apNewDebugInterface, ErrorLogger &arkErrorLogger, IMemoryPagePolicy &arkMemoryPagePolicy, IObjectHandlePolicy &arkObjectHandlePolicy, ObjectBindPolicy &arkObjectBindPolicy, IClientVM &arkClientVM, IStackCallbackSaveInterface &arkStackCallbackSaveInterface, IProfilePolicy *apProfilePolicy, ISavePatcherInterface &arkSavePatcherInterface); }
namespace {
const float minUpdateBudgetMSC = 0.1f;
const float maxUpdateBudgetMSC = 10.0f;
const float minPostLoadUpdateMSC = 0.1f;
const float maxPostLoadUpdateMSC = 10000.0f;
const float fDelayedFunctionBudgetPercentC = 0.05f;
const float fVMUpdateBudgetPercentC = 0.9f;
const float fCoreVMRemainingPercentC = 0.9f;
const float fCoreVMMinimumTimeC = 0.1f;
const float fFreezeTimeoutMSC = 30000.0f;
const unsigned short usSaveGameVersionC = 17;
const char sScriptCompiledExtC[] = ".pex";
// The counts that are over their limits at the moment, in GameVM::uiOverflowFlags.
enum OverflowFlag {
    OVERFLOW_SUSPENDED_STACKS = 1 << 1,
    OVERFLOW_RUNNING_STACKS = 1 << 2,
    OVERFLOW_STACK_MEMORY = 1 << 3,
};
}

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

const BSFixedString sQuestScriptC("Quest");
const BSFixedString sSetStageFuncC("SetCurrentStageID");
const BSResource::ID ScriptExtIDC(sScriptCompiledExtC);

ScriptFoundCallback::ScriptFoundCallback() {}

ScriptFoundCallback::~ScriptFoundCallback() {}

void ScriptFoundCallback::operator()(const char *apArchiveName, const char *apFilename, const BSResource::ID &akID) {
    if (akID.QExt() == ScriptExtIDC.QExt()) {
        // the name of the script is the one of the file, without the extension
        char sBuffer[1024];
        BSstrcpy(sBuffer, sizeof(sBuffer), apFilename);
        unsigned int uiExtPos = BSstrlen(sBuffer);
        if (uiExtPos > 4)
            uiExtPos -= 4;
        sBuffer[uiExtPos] = '\0';
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 191);
        BSAutoLock<BSSpinLock> kLock(kSetLock);
        kFoundScripts.AddElement(BSFixedString(sBuffer));
    }
}

void ScriptFoundCallback::SwapScriptSet(BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> &arkScripts) {
    BSAutoLock<BSSpinLock> kLock(kSetLock);
    kFoundScripts.Swap(arkScripts);
}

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

void BaseCallbackAdapter::operator()(BSScript::Variable aReturnValue) {
    {
        BSAutoLock<BSSpinLock> Lock(DataLock);
        // with more than one call the value is the one of the last that came back
        ValueToReturn = aReturnValue;
    }
    DecrementWaitingAndCall();
}

bool BaseCallbackAdapter::CanSave() const {
    return true;
}

EventCallbackAdapter::EventCallbackAdapter() {}

EventCallbackAdapter::EventCallbackAdapter(const BSTSmartPointer<REFREventCallbacks::IEventCallback,
                                           BSTSmartPointerIntrusiveRefCount> &aspCallback) : spCallback(aspCallback) {}

StackCallbackType EventCallbackAdapter::GetCallbackType() const {
    return EVENT_CALLBACK;
}

bool EventCallbackAdapter::HasCallback() const {
    return spCallback != 0;
}

LatentCallback::LatentCallback() : StackID(0), ReturnAValue(true) {
    QGlobalScriptVM(spVM);
}

LatentCallback::LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &aspVM,
                               unsigned int aStackID) : spVM(aspVM), StackID(aStackID), ReturnAValue(true) {}

LatentCallback::LatentCallback(const BSTSmartPointer<BSScript::IVirtualMachine> &aspVM, unsigned int aStackID, NoReturnValueTag)
    : spVM(aspVM), StackID(aStackID), ReturnAValue(false) {}

StackCallbackType LatentCallback::GetCallbackType() const {
    return LATENT_CALLBACK;
}

bool LatentCallback::HasCallback() const {
    return true;
}

bool BaseCallbackAdapter::Save(BSStorage &arStorage) const {
    StackCallbackType eCallbackType = HasCallback() ? GetCallbackType() : NO_CALLBACK;
    bool RetVal = arStorage.Write(static_cast<unsigned char>(eCallbackType)) == BSStorageDefs::NONE;
    if (RetVal && eCallbackType != NO_CALLBACK) {
        RetVal = SaveImpl(arStorage);
        RetVal = RetVal && arStorage.Write(WaitingCalls) == BSStorageDefs::NONE;
    }
    return RetVal;
}

bool BaseCallbackAdapter::LoadAndCreate(const BSStorage &aStorage, BSTSmartPointer<BSScript::IStackCallbackFunctor> &arspCallback) {
    unsigned char ucCallbackType = NO_CALLBACK;
    bool RetVal = aStorage.Read(ucCallbackType) == BSStorageDefs::NONE && ucCallbackType < MAX_CALLBACK;
    if (RetVal) {
        std::unique_ptr<BaseCallbackAdapter> spBaseAdapter;
        switch (ucCallbackType) {
        case NO_CALLBACK:
            break;
        case EVENT_CALLBACK:
            spBaseAdapter.reset(new EventCallbackAdapter);
            break;
        case LATENT_CALLBACK:
            spBaseAdapter.reset(new LatentCallback);
            break;
        default:
            RetVal = false;
            break;
        }
        if (spBaseAdapter) {
            RetVal = spBaseAdapter->LoadImpl(aStorage);
            RetVal = RetVal && aStorage.Read(spBaseAdapter->WaitingCalls) == BSStorageDefs::NONE;
            if (RetVal)
                arspCallback = BSTSmartPointer<BSScript::IStackCallbackFunctor>(spBaseAdapter.release());
        }
    }
    return RetVal;
}

void BaseCallbackAdapter::IncrementWaiting() {
    BSAutoLock<BSSpinLock> autoLock(DataLock);
    ++WaitingCalls;
}

void BaseCallbackAdapter::DecrementWaitingAndCall() {
    BSScript::Variable RetVal;
    unsigned int RemainingCalls;
    {
        BSAutoLock<BSSpinLock> Lock(DataLock);
        if (WaitingCalls > 0)
            --WaitingCalls;
        RemainingCalls = WaitingCalls;
        if (RemainingCalls == 0)
            RetVal = ValueToReturn;
    }
    if (RemainingCalls == 0)
        CallImpl(RetVal);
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

bool LatentCallback::SaveImpl(BSStorage &arStorage) const {
    bool RetVal = arStorage.Write(StackID) == BSStorageDefs::NONE;
    RetVal = RetVal && arStorage.Write(static_cast<unsigned char>(ReturnAValue ? 1 : 0)) == BSStorageDefs::NONE;
    return RetVal;
}

bool LatentCallback::LoadImpl(const BSStorage &aStorage) {
    QGlobalScriptVM(spVM);
    bool RetVal = aStorage.Read(StackID) == BSStorageDefs::NONE;
    unsigned char ReturnValueFlag = 0;
    RetVal = RetVal && aStorage.Read(ReturnValueFlag) == BSStorageDefs::NONE;
    ReturnAValue = ReturnValueFlag != 0;
    return RetVal;
}

void LatentCallback::CallImpl(const BSScript::Variable &aReturnValue) {
    if (ReturnAValue) {
        if (aReturnValue.QType().GetRawType() == BSScript::TypeInfo::VAR) {
            spVM->ReturnFromLatent(StackID, aReturnValue);
        } else {
            // the functions that wait for this return a var
            BSScript::Variable WrappedVar((BSScript::TypeInfo(BSScript::TypeInfo::VAR)));
            WrappedVar.FromVar(aReturnValue);
            spVM->ReturnFromLatent(StackID, WrappedVar);
        }
    } else {
        spVM->ReturnFromLatent(StackID, BSScript::Variable::QNoneValue());
    }
}

UserLogDeleteFunctor::UserLogDeleteFunctor() {}

BSContainer::ForEachResult UserLogDeleteFunctor::operator()(const BSFixedString &arFixedString, BSScript::ErrorLogger *apErrorLogger) {
    delete apErrorLogger;
    return BSContainer::Continue;
}

// The name becomes the one of a file.
bool ValidateUserLogName(const BSFixedString &asLogName) {
    bool bRetVal = true;
    for (const char *pCurPos = asLogName; *pCurPos && bRetVal; ++pCurPos) {
        char cCurChar = *pCurPos;
        bRetVal = isalnum(cCurChar) || cCurChar == ' ' || cCurChar == '_';
    }
    return bRetVal;
}

SaveUserLogFunctor::SaveUserLogFunctor(BSStorage &arkStorage) : bSuccess(true), rkStorage(arkStorage) {}

bool SaveUserLogFunctor::QSuccess() const {
    return bSuccess;
}

BSContainer::ForEachResult SaveUserLogFunctor::operator()(const BSFixedString &asLogName, const BSScript::ErrorLogger *) {
    bSuccess = bSuccess && rkStorage.WriteString(asLogName, false) == BSStorageDefs::NONE;
    return bSuccess ? BSContainer::Continue : BSContainer::Stop;
}

SaveDelayedFunctorsFunctor::SaveDelayedFunctorsFunctor(BSStorage &arkStorage) : bSuccess(true), rkStorage(arkStorage) {}

bool SaveDelayedFunctorsFunctor::QSuccess() const {
    return bSuccess;
}

BSContainer::ForEachResult SaveDelayedFunctorsFunctor::operator()(const BSTSmartPointer<GameScript::DelayFunctor> &apFunctor) {
    bSuccess = bSuccess && apFunctor->Save(rkStorage);
    return bSuccess ? BSContainer::Continue : BSContainer::Stop;
}

EventRelayFunctor::EventRelayFunctor(const BSFixedString &asEventName,
                                     const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &aArgsGenerator,
                                     const TESObjectREFR *apSender, BSScript::IVirtualMachine &arVM,
                                     const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object> const &)> &aEventFilter,
                                     const BSTSmartPointer<BSScript::IStackCallbackFunctor> &apCallback)
    : sEventName(asEventName), ArgsGenerator(aArgsGenerator), pSender(apSender), rVM(arVM), EventFilter(aEventFilter),
      pCallback(apCallback) {}

BSContainer::ForEachResult EventRelayFunctor::operator()(const BGSRefAlias &akAlias) {
    const BGSRefCollectionAlias *pRefCollection = BGSRefCollectionAlias::IsRefCollectionAlias(&akAlias);
    const BSScript::IObjectHandlePolicy &rHandlePolicy = rVM.GetObjectHandlePolicy();
    unsigned __int64 hObjHandle = rHandlePolicy.EmptyHandle();
    if (pRefCollection) {
        hObjHandle = rHandlePolicy.GetHandleForObject(REF_COLL_ALIAS_ID, &akAlias);
        if (hObjHandle != rHandlePolicy.EmptyHandle()) {
            // the scripts of a collection get to know which of its references the event comes from
            rVM.SendEvent(hObjHandle, sEventName,
                          [this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
                              AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 734);
                              BSScrapArray<BSScript::Variable> EventArgsA;
                              bool bRetVal = ArgsGenerator.Functor(EventArgsA);
                              if (bRetVal) {
                                  arArgs.SetSize(EventArgsA.QSize() + 1);
                                  arArgs[0] = BSScript::TypeTraits<const TESObjectREFR *>::CreateVarFromValue(pSender, rVM);
                                  for (unsigned int uiCurArg = 0; uiCurArg < EventArgsA.QSize(); ++uiCurArg)
                                      arArgs[uiCurArg + 1] = EventArgsA[uiCurArg];
                              }
                              return bRetVal;
                          },
                          EventFilter, pCallback);
        }
    } else {
        hObjHandle = rHandlePolicy.GetHandleForObject(REF_ALIAS_ID, &akAlias);
        if (hObjHandle != rHandlePolicy.EmptyHandle())
            rVM.SendEvent(hObjHandle, sEventName, ArgsGenerator, EventFilter, pCallback);
    }
    return BSContainer::Continue;
}

EffectEventRelayFunctor::EffectEventRelayFunctor(
    const BSFixedString &asEventName, const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &aArgsGenerator,
    BSScript::IVirtualMachine &arVM, const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object> const &)> &aEventFilter,
    const BSTSmartPointer<BSScript::IStackCallbackFunctor> &apCallback)
    : sEventName(asEventName), ArgsGenerator(aArgsGenerator), rVM(arVM), EventFilter(aEventFilter), pCallback(apCallback) {}

BSContainer::ForEachResult EffectEventRelayFunctor::operator()(const BSTSmartPointer<ActiveEffect> &apEffect) {
    if (apEffect && apEffect->QUniqueID() != 0) {
        unsigned __int64 hObjHandle = rVM.GetObjectHandlePolicy().GetHandleForObject(ACTIVE_EFFECT_ID, apEffect.GetPtr());
        rVM.SendEvent(hObjHandle, sEventName, ArgsGenerator, EventFilter, pCallback);
    }
    return BSContainer::Continue;
}

void ExitToMainMenuCallback::operator()(char acValue) {
    appMain->ResetGame();
}

}  // namespace

GameVM::GameVM()
    : pImpl(0), kMemoryPagePolicy(iVMMinMemoryPageSize.Int(), iVMMaxMemoryPageSize.Int(), iVMMaxAllocatedMemoryBytes.Int(), iVMMaxStackDepth.Int()),
      kScriptLoader(kLogger, bVMLoadDebugInfo.Bool(), false), kLogger("Papyrus", "Logs/Script"), pScriptStore(0), bFrozen(false), uiCurrentTime(0),
      uiCurrentMenuModeTime(0), uiCurrentGameTime(0), bUpdateHasBeenRun(false), bSaveLoad(false),
      kRenderSafeFunctorQueue1(&kRenderSafeFunctorPool1), kRenderSafeFunctorQueue2(&kRenderSafeFunctorPool2),
      kPostRenderFunctorQueue1(&kPostRenderFunctorPool1), kPostRenderFunctorQueue2(&kPostRenderFunctorPool2),
      pRenderSafeQueueToReadFrom(&kRenderSafeFunctorQueue1), pRenderSafeQueueToWriteTo(&kRenderSafeFunctorQueue2),
      pPostRenderQueueToReadFrom(&kPostRenderFunctorQueue1), pPostRenderQueueToWriteTo(&kPostRenderFunctorQueue2),
      uiInitialSuspendOverageTime(0), uiInitialRunningOverageTime(0), uiInitialStackMemoryOverageTime(0), uiLastWarningTime(0),
      uiOverflowFlags(0) {
    BSScript::IProfilePolicy *pProfilePolicy = 0;
    if (bVMEnableProfiling.Bool())
        pProfilePolicy = &kProfiler;
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 853);
    if (!BSScript::CreateVirtualMachine(pImpl, pSaveLoadInterface, pDebugInterface, kLogger, kMemoryPagePolicy, kHandlePolicy,
                                        kObjectBindPolicy, *this, *this, pProfilePolicy, kSavePatcher)) {
        pImpl = 0;
        pSaveLoadInterface = 0;
        kLogger.PostError("Unable to initialize script virtual machine", BSScript::ErrorLogger::ERR_ERROR);
    } else {
        pScriptStore = BSTSmartPointer<BSScript::IStore>(new GameScript::Store);
        kScriptLoader.SetScriptStore(pScriptStore);
        pImpl->SetLoader(&kScriptLoader);
        GameScript::BindEverythingToScript(pImpl);
        // the events of the game go to the scripts through these
        GameScript::BasicEventHandler::InitSDM(this);
        GameScript::CombatEventHandler::InitSDM();
        GameScript::CustomEventHandler::InitSDM();
        GameScript::DistanceEventHandler::InitSDM();
        GameScript::FragmentEventHandler::InitSDM(this);
        GameScript::InventoryEventHandler::InitSDM(this);
        GameScript::LOSEventHandler::InitSDM();
        GameScript::MenuEventHandler::InitSDM();
        GameScript::SleepEventHandler::InitSDM();
        GameScript::TeleportEventHandler::InitSDM();
        GameScript::TimerEventHandler::InitSDM(this);
        GameScript::TrackedStatsEventHandler::InitSDM();
        GameScript::WaitEventHandler::InitSDM();
        RegisterForAllGameEvents();
        pImpl->RegisterForStatsEvent(this);
        TESObjectREFR_Events::RegisterForInitScript(this);
        TESObjectREFR_Events::RegisterForFormIDRemap(this);

        // the settings can have any value
        BSClamp(fVMUpdateBudgetMS.FloatR(), minUpdateBudgetMSC, maxUpdateBudgetMSC);
        BSClamp(fVMExtraTaskletBudgetMS.FloatR(), minUpdateBudgetMSC, maxUpdateBudgetMSC);
        BSClamp(fVMPostLoadUpdateTimeMS.FloatR(), minPostLoadUpdateMSC, maxPostLoadUpdateMSC);

        BSStaticStringT<1024> MessageBuffer;
        MessageBuffer.SPrintF("Update budget: %fms (Extra tasklet budget: %fms, Load screen budget: %fms)", fVMUpdateBudgetMS.Float(),
                              fVMExtraTaskletBudgetMS.Float(), fVMPostLoadUpdateTimeMS.Float());
        kLogger.PostError(MessageBuffer.QString(), BSScript::ErrorLogger::ERR_INFO);
        MessageBuffer.SPrintF("Memory page: %u (min) %u (max) %u (max total)", kMemoryPagePolicy.QMinPageSize(),
                              kMemoryPagePolicy.QMaxPageSize(), kMemoryPagePolicy.QMaxAllocatedMemory());
        kLogger.PostError(MessageBuffer.QString(), BSScript::ErrorLogger::ERR_INFO);
        MessageBuffer.SPrintF("Maximum stack depth: %u", kMemoryPagePolicy.QMaxStackDepth());
        kLogger.PostError(MessageBuffer.QString(), BSScript::ErrorLogger::ERR_INFO);
        kLogger.PostError("This is a script log only and does not contain information on any other part of the game, including crashes.",
                          BSScript::ErrorLogger::ERR_INFO);
        GameScript::PreloadScriptArchive(*pImpl);
    }
}

GameVM::~GameVM() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 923);
    DropAllRunningData();
    UnregisterForAllGameEvents();
    pImpl->UnregisterForStatsEvent(this);
    TESObjectREFR_Events::UnregisterForInitScript(this);
    TESObjectREFR_Events::UnregisterForFormIDRemap(this);
    GameScript::WaitEventHandler::KillSDM();
    GameScript::TrackedStatsEventHandler::KillSDM();
    GameScript::TimerEventHandler::KillSDM();
    GameScript::TeleportEventHandler::KillSDM();
    GameScript::SleepEventHandler::KillSDM();
    GameScript::MenuEventHandler::KillSDM();
    GameScript::LOSEventHandler::KillSDM();
    GameScript::InventoryEventHandler::KillSDM();
    GameScript::FragmentEventHandler::KillSDM();
    GameScript::DistanceEventHandler::KillSDM();
    GameScript::CustomEventHandler::KillSDM();
    GameScript::CombatEventHandler::KillSDM();
    GameScript::BasicEventHandler::KillSDM();
    GameScript::CleanupAllBindings(pImpl);
    pSaveLoadInterface = 0;
    pImpl = 0;
}

void GameVM::BeginShutdown() {
    Freeze(true);
    BSPrecisionTimer kFreezeTimer(fFreezeTimeoutMSC);
    bool bAbort = false;
    while (!pImpl->IsCompletelyFrozen() && !bAbort) {
        pImpl->Update(fVMUpdateBudgetMS.Float());
        if (kFreezeTimer.Check()) {
            kLogger.PostError("Warning: Aborting shutdown freeze - timer expired", BSScript::ErrorLogger::ERR_WARNING);
            bAbort = true;
        }
    }
}

void GameVM::PostThreadInit() {
    GameScript::PathingCallbackMgr::InitSDM();
}

bool GameVM::IsVMFrozen() const {
    BSAutoLock<BSSpinLock> kLock(kFreezeLock);
    return bFrozen;
}

void GameVM::PreSave() {
    GameScript::CustomEventHandler::QInstance().PreSave(*pSaveLoadInterface);
    GameScript::LOSEventHandler::QInstance().PreSave(*pSaveLoadInterface);
}

bool GameVM::SaveStackCallback(BSStorage &arBuffer, const BSTSmartPointer<BSScript::IStackCallbackFunctor> &akCallback) const {
    bool bRetVal = false;
    bool bHasCallback = akCallback != 0;
    if (bHasCallback) {
        if (akCallback->CanSave()) {
            bRetVal = static_cast<const BaseCallbackAdapter *>(akCallback.GetPtr())->Save(arBuffer);
        } else {
            pImpl->PostErrorToLogger("Attempting to save callback that cannot be saved", BSScript::ErrorLogger::ERR_ERROR);
            bHasCallback = false;
        }
    }
    if (!bHasCallback)
        bRetVal = arBuffer.Write(static_cast<unsigned char>(NO_CALLBACK)) == BSStorageDefs::NONE;
    return bRetVal;
}

bool GameVM::LoadStackCallback(const BSStorage &arStorage, bool &arValue,
                               BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> &arTSmartPointer) const {
    return BaseCallbackAdapter::LoadAndCreate(arStorage, arTSmartPointer);
}

void GameVM::FinalizeScriptLoad() {
    kObjectBindPolicy.ResolveScriptProperties();
}

void GameVM::UpdateTime() {
    bool bIsFrozen;
    {
        BSAutoLock<BSSpinLock> kLock(kFreezeLock);
        bIsFrozen = bFrozen;
    }
    BSAutoLock<BSSpinLock> kLock(kVMTimeLock);
    if (!bIsFrozen) {
        const float fDeltaSeconds = BSMAX(appTimer.QDeltaSeconds(), 0.0f);
        unsigned int uiDeltaMS = static_cast<unsigned int>(static_cast<__int64>(fDeltaSeconds * 1000.0f));
        uiCurrentMenuModeTime += uiDeltaMS;
        if (!appMain->IsInMenuMode())
            uiCurrentTime += uiDeltaMS;
    }
    UpdateGameTimeImpl();
}

void GameVM::UpdateGameTime() {
    BSAutoLock<BSSpinLock> autoLock(kVMTimeLock);
    uiCurrentGameTime = static_cast<unsigned int>(static_cast<__int64>(Calendar::QInstance().GetDaysPassedExact() * 1000.0f));
}

void GameVM::Update(float afUpdateBudgetMS) {
    bUpdateHasBeenRun = true;
    if (!(afUpdateBudgetMS > 0.0f))
        afUpdateBudgetMS = fVMUpdateBudgetMS.Float() * fVMUpdateBudgetPercentC;
    BSPrecisionTimer Timer(afUpdateBudgetMS);
    bool bIsFrozen;
    {
        BSAutoLock<BSSpinLock> kLock(kFreezeLock);
        bIsFrozen = bFrozen;
    }
    if (!bIsFrozen) {
        unsigned int uiTimersCount = 0;
        unsigned int uiLOSCount = 0;
        unsigned int uiDistanceCount = 0;
        GameScript::TimerEventHandler::QInstance().Update(uiTimersCount);
        GameScript::LOSEventHandler::QInstance().Update(uiLOSCount);
        GameScript::DistanceEventHandler::QInstance().Update(uiDistanceCount);
        BSTEventSource<GameScript::StatsEvent>::Notify(GameScript::StatsEvent(uiTimersCount, uiLOSCount, uiDistanceCount,
                                                                              kHandlePolicy.GetPersistCount(),
                                                                              kMemoryPagePolicy.GetCurrentMemorySize()));
        BSAutoLock<BSSpinLock> kLock(kStatsWarningLock);
        if (kMemoryPagePolicy.OutOfMemory())
            uiOverflowFlags |= OVERFLOW_STACK_MEMORY;
        else
            uiOverflowFlags &= ~OVERFLOW_STACK_MEMORY;
    }
    if (pImpl) {
        float fRemainingTime = BSMAX(Timer.RemainingTime() * fCoreVMRemainingPercentC, fCoreVMMinimumTimeC);
        pImpl->Update(fRemainingTime);
    }
    if (!bIsFrozen) {
        kHandlePolicy.UpdatePersistence();
        HandleOverflows();
    }
}

void GameVM::UpdateTasklets(float afTimeOverrideMS) {
    if (pImpl)
        pImpl->UpdateTasklets(afTimeOverrideMS > 0.0f ? afTimeOverrideMS : fVMExtraTaskletBudgetMS.Float());
}

void GameVM::DispatchRenderSafeCalls(float afDispatchBudgetMS) {
    {
        // what the functors queue waits for the next time
        BSAutoLock<BSSpinLock> kLock(kRenderSafeQueueLock);
        BSSwap(pRenderSafeQueueToReadFrom, pRenderSafeQueueToWriteTo);
    }
    if (!IsFrozen()) {
        if (!(afDispatchBudgetMS > 0.0f))
            afDispatchBudgetMS = fVMUpdateBudgetMS.Float() * fDelayedFunctionBudgetPercentC;
        DispatchFunctors(pRenderSafeQueueToReadFrom, pRenderSafeQueueToWriteTo, kRenderSafeQueueLock, afDispatchBudgetMS);
    }
}

void GameVM::DispatchPostRenderCalls(float afDispatchBudgetMS) {
    {
        BSAutoLock<BSSpinLock> kLock(kPostRenderQueueLock);
        BSSwap(pPostRenderQueueToReadFrom, pPostRenderQueueToWriteTo);
    }
    if (!IsFrozen()) {
        if (!(afDispatchBudgetMS > 0.0f))
            afDispatchBudgetMS = fVMUpdateBudgetMS.Float() * fDelayedFunctionBudgetPercentC;
        DispatchFunctors(pPostRenderQueueToReadFrom, pPostRenderQueueToWriteTo, kPostRenderQueueLock, afDispatchBudgetMS);
    }
}

void GameVM::ForceFullUpdate(float aTimeInMS) {
    UpdateGameTime();
    BSPrecisionTimer Timer(aTimeInMS);
    while (!Timer.Check()) {
        const float RemainingTime = Timer.RemainingTime();
        const float UpdateTime = RemainingTime * fVMUpdateBudgetPercentC;
        const float DispatchTime = RemainingTime * fDelayedFunctionBudgetPercentC;
        Update(UpdateTime);
        DispatchRenderSafeCalls(DispatchTime);
        DispatchPostRenderCalls(DispatchTime);
        pImpl->UpdateTasklets(0.0f);
    }
}

bool GameVM::OpenUserLog(const BSFixedString &asLogName) {
    bool bRetVal = ValidateUserLogName(asLogName);
    BSAutoLock<BSSpinLock> kLock(kUserLogLock);
    BSScript::ErrorLogger *pOldLogger;
    bRetVal = bRetVal && (!kUserLogs.GetAt(asLogName, pOldLogger) || !pOldLogger);
    if (bRetVal) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1236);
        static const char sBaseFolder[] = "Logs/Script/User";
        BSScript::ErrorLogger *pNewLogger = new GameScript::Logger(asLogName, sBaseFolder);
        kUserLogs.SetAt(asLogName, pNewLogger);
    }
    return bRetVal;
}

void GameVM::CloseUserLog(const BSFixedString &asLogName) {
    BSAutoLock<BSSpinLock> kLock(kUserLogLock);
    BSScript::ErrorLogger *pLogger;
    if (kUserLogs.GetAt(asLogName, pLogger)) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1262);
        delete pLogger;
        kUserLogs.Remove(asLogName);
    }
}

bool GameVM::LogToUserLog(const BSFixedString &asLogName, const char *asMsg, BSScript::ErrorLogger::Severity aeSeverity) {
    bool bRetVal = false;
    BSAutoLock<BSSpinLock> kLock(kUserLogLock);
    BSScript::ErrorLogger *pLogger;
    if (kUserLogs.GetAt(asLogName, pLogger) && pLogger) {
        bRetVal = true;
        pLogger->PostError(asMsg, aeSeverity);
    }
    return bRetVal;
}

void GameVM::UnregisterForAllEvents(unsigned __int64 ahObject) {
    BSTObjectArena<BSTSmartPointer<BSScript::Object>, BSTObjectArenaScrapAlloc, 32> UnregisterObjects;
    pImpl->ForEachBoundObject(ahObject, [&UnregisterObjects](BSScript::Object *apObject) -> BSContainer::ForEachResult {
        UnregisterObjects.Add(apObject);
        return BSContainer::Continue;
    });
    for (BSTSmartPointer<BSScript::Object> spObj : UnregisterObjects)
        UnregisterForAllEvents(spObj);
}

void GameVM::UnregisterForAllEvents(const BSTSmartPointer<BSScript::Object> &ahObject) {
    GameScript::AnimCallbackMgr::QInstance().RemoveAllEvents(ahObject);
    GameScript::CombatEventHandler::QInstance().UnregisterForAllHitEvents(ahObject, kHandlePolicy.EmptyHandle());
    GameScript::CombatEventHandler::QInstance().UnregisterForAllMagicEffectApplyEvents(ahObject, kHandlePolicy.EmptyHandle());
    GameScript::CombatEventHandler::QInstance().UnregisterForAllRadiationDamageEvents(ahObject);
    GameScript::CustomEventHandler::QInstance().UnregisterForAllCustomEvents(ahObject);
    GameScript::DistanceEventHandler::QInstance().UnregisterForAllDistanceEvents(ahObject);
    GameScript::InventoryEventHandler::QInstance().RemoveAllInventoryEventFilters(ahObject);
    GameScript::LOSEventHandler::QInstance().UnregisterForAllLOSEvents(ahObject);
    GameScript::MenuEventHandler::QInstance().UnregisterForAllMenuOpenCloseEvents(ahObject);
    GameScript::MenuEventHandler::QInstance().UnregisterForLooksMenuEvent(ahObject);
    GameScript::MenuEventHandler::QInstance().UnregisterForAllTutorialEvents(ahObject);
    GameScript::SleepEventHandler::QInstance().UnregisterObjForEvents(ahObject);
    GameScript::TeleportEventHandler::QInstance().UnregisterObjForEvents(ahObject);
    GameScript::TimerEventHandler::QInstance().CancelAllTimers(ahObject);
    GameScript::TimerEventHandler::QInstance().CancelAllGameTimeTimers(ahObject);
    GameScript::TrackedStatsEventHandler::QInstance().UnregisterForAllStatEvents(ahObject);
    GameScript::WaitEventHandler::QInstance().UnregisterObjForEvents(ahObject);
    pImpl->RemoveAllEventRelays(ahObject);
}

bool GameVM::QueueRenderSafeCall(const BSTSmartPointer<GameScript::DelayFunctor> &apFunctor) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1334);
    BSAutoLock<BSSpinLock> kLock(kRenderSafeQueueLock);
    return apFunctor && pRenderSafeQueueToWriteTo->Push(apFunctor);
}

bool GameVM::QueuePostRenderCall(const BSTSmartPointer<GameScript::DelayFunctor> &apFunctor) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1346);
    BSAutoLock<BSSpinLock> kLock(kPostRenderQueueLock);
    return apFunctor && pPostRenderQueueToWriteTo->Push(apFunctor);
}

void GameVM::Freeze(bool abFreeze) {
    BSAutoLock<BSSpinLock> autoLock(kFreezeLock);
    bFrozen = abFreeze;
}

void GameVM::FreezeAndWait() {
    Freeze(true);
    BSPrecisionTimer FreezeTimer(fFreezeTimeoutMSC);
    bool AbortWait = false;
    while (!IsCompletelyFrozen() && !AbortWait) {
        // what runs at the moment has to come to an end
        Update(0.0f);
        pImpl->UpdateTasklets(0.0f);
        if (FreezeTimer.Check()) {
            kLogger.PostError("error: VM timed out while waiting to freeze!", BSScript::ErrorLogger::ERR_ERROR);
            AbortWait = true;
        }
    }
}

bool GameVM::IsFrozen() const {
    BSAutoLock<BSSpinLock> kLock(kFreezeLock);
    return bFrozen;
}

bool GameVM::IsCompletelyFrozen() const {
    bool bRetVal = false;
    BSAutoLock<BSSpinLock> kLock(kFreezeLock);
    if (bFrozen)
        bRetVal = pImpl->IsCompletelyFrozen();
    return bRetVal;
}

BSEventNotifyControl GameVM::ProcessEvent(const BSScript::StatsEvent &akEvent, BSTEventSource<BSScript::StatsEvent> *) {
    const bool bTooManySuspended = akEvent.uiSuspendedStacksCount > 100;
    const bool bTooManyRunning = akEvent.uiRunningStacksCount > 200;
    BSAutoLock<BSSpinLock> kLock(kStatsWarningLock);
    if (bTooManySuspended)
        uiOverflowFlags |= OVERFLOW_SUSPENDED_STACKS;
    else
        uiOverflowFlags &= ~OVERFLOW_SUSPENDED_STACKS;
    if (bTooManyRunning)
        uiOverflowFlags |= OVERFLOW_RUNNING_STACKS;
    else
        uiOverflowFlags &= ~OVERFLOW_RUNNING_STACKS;
    return Continue;
}

BSEventNotifyControl GameVM::ProcessEvent(const InputEnableLayerDestroyedEvent &arInputEnableLayerDestroyedEvent,
                                          BSTEventSource<InputEnableLayerDestroyedEvent> *apTEventSource) {
    if (arInputEnableLayerDestroyedEvent.QLayerID() != 0xFFFFFFFF)
        ForceReleaseObject(GameScript::HandlePolicy::GetHandleForInputEnableLayerID(arInputEnableLayerDestroyedEvent.QLayerID()));
    return Continue;
}

BSEventNotifyControl GameVM::ProcessEvent(const PositionPlayerEvent &aEvent, BSTEventSource<PositionPlayerEvent> *) {
    PositionPlayerEvent::EVENT_TYPE EventType = aEvent.QType();
    if (EventType == PositionPlayerEvent::PRE_POSITION_PLAYER) {
        // the time of the load screen is not the one of the scripts
        GameScript::Profiler *pProfiler = GetProfiler();
        if (pProfiler)
            pProfiler->VMPaused(true);
    } else if (EventType == PositionPlayerEvent::FINISH_POSITION_PLAYER) {
        GameScript::Profiler *pProfiler = GetProfiler();
        if (pProfiler)
            pProfiler->VMPaused(false);
        GameScript::TeleportEventHandler::QInstance().PlayerTeleported();
        // gives the scripts some time before the player sees the place
        if (!aEvent.QNoLoadScreen())
            ForceFullUpdate(fVMPostLoadUpdateTimeMS.Float());
    }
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

BSEventNotifyControl GameVM::ProcessEvent(const TESInitScriptEvent &aEvent, BSTEventSource<TESInitScriptEvent> *) {
    unsigned __int64 hObjHandle = pImpl->GetObjectHandlePolicy().GetHandleForObject((*aEvent.hObjectInitialized).GetFormType(),
                                                                                    aEvent.hObjectInitialized);
    kObjectBindPolicy.InitScripts(hObjHandle);
    return Continue;
}

BSEventNotifyControl GameVM::ProcessEvent(const TESResolveNPCTemplatesEvent &aEvent, BSTEventSource<TESResolveNPCTemplatesEvent> *) {
    TESForm *const pForm = TESForm::GetFormByNumericID(aEvent.uiNPCFormID);
    if (pForm && pForm->GetFormType() == NPC__ID) {
        unsigned __int64 hNPCHandle = kHandlePolicy.GetHandleForObject(NPC__ID, pForm);
        kObjectBindPolicy.ResolveNPCTemplate(hNPCHandle);
    }
    return Continue;
}

BSEventNotifyControl GameVM::ProcessEvent(const TESUniqueIDChangeEvent &aEvent, BSTEventSource<TESUniqueIDChangeEvent> *) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1548);
    unsigned __int64 hOldHandle = kHandlePolicy.EmptyHandle();
    unsigned __int64 hNewHandle = kHandlePolicy.EmptyHandle();
    bool bIsNewObject = false;
    bool bIsDeletedObject = false;
    // without a unique ID the object is, or was, a reference of its own
    if (aEvent.usOldUniqueID == TESUniqueIDChangeEvent::usInvalidUniqueID_C) {
        bIsNewObject = aEvent.uiOldBaseID == 0;
        hOldHandle = GameScript::HandlePolicy::GetHandleForFormID(aEvent.uiOldBaseID);
    } else {
        hOldHandle = GameScript::HandlePolicy::GetHandleForInventoryID(aEvent.usOldUniqueID, aEvent.uiOldBaseID);
    }
    if (aEvent.usNewUniqueID == TESUniqueIDChangeEvent::usInvalidUniqueID_C) {
        bIsDeletedObject = aEvent.uiNewBaseID == 0;
        hNewHandle = GameScript::HandlePolicy::GetHandleForFormID(aEvent.uiNewBaseID);
    } else {
        hNewHandle = GameScript::HandlePolicy::GetHandleForInventoryID(aEvent.usNewUniqueID, aEvent.uiNewBaseID);
    }
    // nothing of an older object may be left at the place that the new one gets
    unsigned __int64 hCleanupHandle = bIsDeletedObject ? hOldHandle : hNewHandle;
    if (hCleanupHandle != kHandlePolicy.EmptyHandle())
        ForceReleaseObject(hCleanupHandle);
    if (bIsNewObject) {
        unsigned __int64 hBaseObj = GameScript::HandlePolicy::GetHandleForFormID(aEvent.uiObjectID);
        kObjectBindPolicy.InitInventoryItemScripts(hNewHandle, hBaseObj);
    } else if (!bIsDeletedObject) {
        HandleChanged(hOldHandle, hNewHandle);
    }
    return Continue;
}

void GameVM::ForceReleaseObject(unsigned __int64 aObject) {
    if (aObject != kHandlePolicy.EmptyHandle()) {
        UnregisterForAllEvents(aObject);
        kObjectBindPolicy.HandleObjectDeletion(aObject);
        GameScript::CombatEventHandler::QInstance().ForceReleaseObject(aObject);
        GameScript::DistanceEventHandler::QInstance().ForceReleaseObject(aObject);
        GameScript::LOSEventHandler::QInstance().ForceReleaseObject(aObject);
        kProfiler.UnregisterObjectForProfile(aObject);
    }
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

void GameVM::SaveGame(BSStorage &arStorage) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 1666);
    if (IsCompletelyFrozen()) {
        if (pSaveLoadInterface) {
            // the game saves twice: the first time only to know the size
            const bool bCalculatingFileSize = pSaveLoadManager->GetSimulatedMode();
            const bool bSaveSucceded = SaveGameImpl(arStorage, bCalculatingFileSize);
            if (!bSaveSucceded)
                kLogger.PostError("Errors occurred while saving the Papyrus save game data", BSScript::ErrorLogger::ERR_ERROR);
            if (!bCalculatingFileSize)
                pSaveLoadInterface->CleanupSave();
        }
    } else {
        kLogger.PostError("Someone tried to save without freezing the Papyrus VM first. Script save will be flagged as invalid!",
                          BSScript::ErrorLogger::ERR_ERROR);
        if (pSaveLoadInterface) {
            pSaveLoadInterface->MarkSaveInvalid(arStorage);
            arStorage.Write(static_cast<unsigned short>(0xFFFF));
        }
    }
}

void GameVM::LoadGame(const BSStorage &aStorage) {
    if (pSaveLoadInterface) {
        UpdateGameTime();
        // the references that are there already can have scripts that the save game knows nothing of
        tes->ForEachLoadedReference([this](TESObjectREFR *apRef) -> BSContainer::ForEachResult {
            if (apRef) {
                const unsigned __int64 Handle = kHandlePolicy.GetHandleForObject(REFR_ID, apRef);
                kObjectBindPolicy.InitScripts(Handle);
            }
            return BSContainer::Continue;
        });
        bool bFatalLoad = false;
        if (!LoadGameImpl(aStorage, bFatalLoad))
            kLogger.PostError("Errors occurred while loading the Papyrus save game data", BSScript::ErrorLogger::ERR_FATAL);
        if (bFatalLoad) {
            // the game cannot go on
            MessageMenuManager::QInstance().CreateOKMessage("", sSaveGameCorruptMenuMessage.String(), new ExitToMainMenuCallback, WARN_SAVELOAD, false);
        }
        pSaveLoadInterface->CleanupLoad();
    }
}

void GameVM::Revert() {
    kLogger.PostError("Reverting game...", BSScript::ErrorLogger::ERR_INFO);
    DropAllRunningData();
    kObjectBindPolicy.ResetAllScripts();
}

void GameVM::DumpRunningStacksToLog() {
    if (pDebugInterface) {
        Freeze(true);
        BSPrecisionTimer kFreezeTimer(fFreezeTimeoutMSC);
        bool bAbort = false;
        while (!IsCompletelyFrozen() && !bAbort) {
            Update(0.0f);
            pImpl->UpdateTasklets(0.0f);
            if (kFreezeTimer.Check()) {
                kLogger.PostError("error: VM timed out while waiting to freeze! Stacks will not be dumped.",
                                  BSScript::ErrorLogger::ERR_ERROR);
                bAbort = true;
            }
        }
        if (!bAbort)
            pDebugInterface->DumpRunningStacksToLog();
        Freeze(false);
    }
}

void GameVM::DumpStackFrameToLog(unsigned int auiStackID, unsigned int auiFrame) {
    if (pDebugInterface)
        pDebugInterface->DumpStackFrameToLog(auiStackID, auiFrame, false);
}

void GameVM::GetStackFrame(unsigned int auiStackID, unsigned int auiFrame, BSFixedString &arsFrame) {
    arsFrame = BSFixedString::QEmptyString();
    if (pDebugInterface)
        pDebugInterface->GetStackFrame(auiStackID, auiFrame, false, arsFrame);
}

void GameVM::DumpPersistenceInformationToLog(unsigned __int64 aObject) {
    if (aObject != kHandlePolicy.EmptyHandle() && pDebugInterface) {
        Freeze(true);
        BSPrecisionTimer FreezeTimer(fFreezeTimeoutMSC);
        bool AbortFreezeWait = false;
        while (!IsCompletelyFrozen() && !AbortFreezeWait) {
            Update(0.0f);
            pImpl->UpdateTasklets(0.0f);
            if (FreezeTimer.Check()) {
                kLogger.PostError("error: VM timed out while waiting to freeze! Persistence information will not be dumped.",
                                  BSScript::ErrorLogger::ERR_ERROR);
                AbortFreezeWait = true;
            }
        }
        if (!AbortFreezeWait) {
            kLogger.PostError(
                [aObject, this](BSFixedString &arMessage) {
                    BSFixedString ObjectString;
                    kHandlePolicy.ConvertHandleToString(aObject, ObjectString);
                    BSStaticStringT<1024> Buffer;
                    Buffer.SPrintF("Persistence information for %s:", static_cast<const char *>(ObjectString));
                    arMessage << Buffer.QString();
                },
                BSScript::ErrorLogger::ERR_INFO);
            pDebugInterface->DumpPersistenceInformationToLog("\t", aObject);
            GameScript::AnimCallbackMgr::QInstance().DumpEventInformationToLog("\t", aObject, BSFixedString::QEmptyString(), kLogger);
            GameScript::CombatEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, BSFixedString::QEmptyString(), *pImpl);
            GameScript::CustomEventHandler::QInstance().DumpPersistenceInformationToLog("\t", aObject, kLogger);
            GameScript::DistanceEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, BSFixedString::QEmptyString(), kLogger);
            GameScript::InventoryEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, BSFixedString::QEmptyString(), kLogger);
            GameScript::LOSEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, BSFixedString::QEmptyString(), kLogger);
            GameScript::MenuEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, BSFixedString::QEmptyString(), kLogger);
            GameScript::SleepEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, BSFixedString::QEmptyString(), kLogger);
            GameScript::TeleportEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, BSFixedString::QEmptyString(), kLogger);
            GameScript::TimerEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, BSFixedString::QEmptyString(), kLogger);
            GameScript::TrackedStatsEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, BSFixedString::QEmptyString(), kLogger);
            GameScript::WaitEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, BSFixedString::QEmptyString(), kLogger);
        }
        Freeze(false);
    }
}

void GameVM::DumpEventRegistrationsToLog(unsigned __int64 aObject, const BSFixedString &aScriptName) {
    if (aObject != kHandlePolicy.EmptyHandle() && pDebugInterface) {
        kLogger.PostError(
            [aObject, aScriptName, this](BSFixedString &arMessage) {
                BSFixedString ObjectString;
                kHandlePolicy.ConvertHandleToString(aObject, ObjectString);
                BSStaticStringT<1024> Buffer;
                if (aScriptName.QEmpty())
                    Buffer.SPrintF("Event registrations for all scripts on %s:", static_cast<const char *>(ObjectString));
                else
                    Buffer.SPrintF("Event registrations for [%s <%s>]:", static_cast<const char *>(aScriptName),
                                   static_cast<const char *>(ObjectString));
                arMessage << Buffer.QString();
            },
            BSScript::ErrorLogger::ERR_INFO);
        pDebugInterface->DumpEventRelayInformationToLog("\t", aObject, aScriptName);
        GameScript::AnimCallbackMgr::QInstance().DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        GameScript::CombatEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, aScriptName, *pImpl);
        GameScript::CustomEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        GameScript::DistanceEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        GameScript::InventoryEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        GameScript::LOSEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        GameScript::MenuEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        GameScript::SleepEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        GameScript::TeleportEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        GameScript::TimerEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        GameScript::TrackedStatsEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
        GameScript::WaitEventHandler::QInstance().DumpEventInformationToLog("\t", aObject, aScriptName, kLogger);
    }
}

GameScript::Profiler *GameVM::GetProfiler() {
    if (bVMEnableProfiling.Bool())
        return &kProfiler;
    return 0;
}

void GameVM::ReloadScripts(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> &akScriptFiles, bool abKeepData,
                           unsigned int *apuiScriptsSucceeded, unsigned int *apuiScriptsFailed) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 2035);
    bool bReloadSuccess = false;
    kLogger.PostError("Starting script reload...", BSScript::ErrorLogger::ERR_INFO);
    unsigned int uiSuccessCount = 0;
    unsigned int uiFailCount = 0;
    BSStorage *pSaveGame = 0;
    if (abKeepData) {
        // the data goes to a save game in memory, and back from it into the new scripts
        StartSaveLoad();
        if (IsCompletelyFrozen() && pSaveLoadInterface) {
            BSCounterStorage kCounterStorage;
            bReloadSuccess = SaveGameImpl(kCounterStorage, true);
            pSaveGame = new BSMemStorageAllocated<BSMemStorageHeapAllocator>(kCounterStorage.GetSize());
            bReloadSuccess = bReloadSuccess && SaveGameImpl(*pSaveGame, false);
            pSaveLoadInterface->CleanupSave();
        }
    } else {
        bReloadSuccess = true;
    }
    if (bReloadSuccess) {
        DropAllRunningData();
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> kFullReloadList;
        pImpl->CalculateFullReloadList(akScriptFiles, kFullReloadList);
        for (const BSFixedString &sScriptName : kFullReloadList) {
            char sBuffer[1024];
            if (pImpl->ReloadType(sScriptName)) {
                BSsprintf(sBuffer, sizeof(sBuffer), "Reloaded %s", static_cast<const char *>(sScriptName));
                pImpl->PostErrorToLogger(sBuffer, BSScript::ErrorLogger::ERR_INFO);
                ++uiSuccessCount;
            } else {
                BSsprintf(sBuffer, sizeof(sBuffer), "Failed to reload %s", static_cast<const char *>(sScriptName));
                pImpl->PostErrorToLogger(sBuffer, BSScript::ErrorLogger::ERR_ERROR);
                ++uiFailCount;
            }
        }
        kObjectBindPolicy.ResetAllScripts();
        if (abKeepData && pSaveGame) {
            bool bFatalLoad;
            pSaveGame->Seek(0, BSStorageDefs::BEGIN);
            bReloadSuccess = LoadGameImpl(*pSaveGame, bFatalLoad);
            pSaveLoadInterface->CleanupLoad();
        }
    }
    if (abKeepData)
        EndSaveLoad();
    delete pSaveGame;
    if (!bReloadSuccess)
        kLogger.PostError("Script reload FAILED", BSScript::ErrorLogger::ERR_ERROR);
    else
        kLogger.PostError("Script reload SUCCESS", BSScript::ErrorLogger::ERR_INFO);
    if (apuiScriptsSucceeded)
        *apuiScriptsSucceeded = uiSuccessCount;
    if (apuiScriptsFailed)
        *apuiScriptsFailed = uiFailCount;
}

BSResource::ArchiveFoundStreamCB *GameVM::GetArchiveFoundStreamCB() {
    return &BSTSingletonImplicit<ScriptFoundCallback>::QInstance();
}

void GameVM::ReloadAllFoundScripts() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 2146);
    BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> kScriptList;
    ScriptFoundCallback::QInstance().SwapScriptSet(kScriptList);
    if (kScriptList.QSize() != 0)
        ReloadScripts(kScriptList, false, 0, 0);
}

unsigned int GameVM::GetCurrentVMTime() const {
    BSAutoLock<BSSpinLock> kLock(kVMTimeLock);
    return uiCurrentTime;
}

unsigned int GameVM::GetCurrentVMMenuModeTime() const {
    BSAutoLock<BSSpinLock> kLock(kVMTimeLock);
    return uiCurrentMenuModeTime;
}

unsigned int GameVM::GetCurrentVMGameTime() const {
    BSAutoLock<BSSpinLock> kLock(kVMTimeLock);
    return uiCurrentGameTime;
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

void GameVM::SendEventToObjectAndRelated(unsigned __int64 ahObject, const BSFixedString &asEventName,
                                         const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &aArgs,
                                         const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object> const &)> &aFilter,
                                         const BSTSmartPointer<BSScript::IStackCallbackFunctor> &apCallback) const {
    if (apCallback)
        apCallback->StartMultiDispatch();
    pImpl->SendEvent(ahObject, asEventName, aArgs, aFilter, apCallback);
    SendEventToRelated(ahObject, asEventName, aArgs, aFilter, apCallback);
    if (apCallback)
        apCallback->EndMultiDispatch();
}

void GameVM::SendEventToRelated(unsigned __int64 ahObject, const BSFixedString &asEventName,
                                const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &aArgs,
                                const BSTThreadScrapFunction<bool __cdecl(BSTSmartPointer<BSScript::Object> const &)> &aFilter,
                                const BSTSmartPointer<BSScript::IStackCallbackFunctor> &apCallback) const {
    if (apCallback)
        apCallback->StartMultiDispatch();
    TESObjectREFR *pObject = static_cast<TESObjectREFR *>(pImpl->GetObjectHandlePolicy().GetObjectForHandle(REFR_ID, ahObject));
    if (pObject) {
        if (pObject->HasAlias()) {
            AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 2253);
            EventRelayFunctor Functor(asEventName, aArgs, pObject, *pImpl, aFilter, apCallback);
            pObject->ForEachAlias(Functor);
        }
        Actor *pActor = pObject->IsActor();
        if (pActor) {
            EffectEventRelayFunctor Functor(asEventName, aArgs, *pImpl, aFilter, apCallback);
            pActor->ForEachActiveEffect(Functor);
        }
    }
    if (apCallback)
        apCallback->EndMultiDispatch();
}

void GameVM::DispatchFragment(unsigned int aFormID, const BSFixedString &aFragmentObjectName, const BSFixedString &aFragmentFunctionName,
                              const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &aFragmentArgs,
                              const BSFixedString &aEventName,
                              const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &aEventArgs,
                              const TESQuest *apQuest, unsigned short aStageToSet,
                              const BSTSmartPointer<REFREventCallbacks::IEventCallback> &aspCallback,
                              const BSTThreadScrapFunction<void __cdecl(BSFixedString &)> &aQuestSetterName) {
    const TESForm *pForm = TESForm::GetFormByNumericID(aFormID);
    if (pForm) {
        AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 2289);
        // the callback comes when all of the calls are done
        BSTSmartPointer<BSScript::IStackCallbackFunctor> spCallbackAdapter;
        if (aspCallback)
            spCallbackAdapter = BSTSmartPointer<BSScript::IStackCallbackFunctor>(new EventCallbackAdapter(aspCallback));
        const unsigned __int64 ObjHandle = pImpl->GetObjectHandlePolicy().GetHandleForObject(pForm->GetFormType(), pForm);
        if (spCallbackAdapter)
            spCallbackAdapter->StartMultiDispatch();
        if (!aFragmentObjectName.QEmpty() && !aFragmentFunctionName.QEmpty()) {
            BSTSmartPointer<BSScript::BoundScript> spBindInfo;
            kFragmentSystem.GetFragmentBoundInfo(aFormID, spBindInfo);
            if (spBindInfo && spBindInfo->QType() == aFragmentObjectName)
                pImpl->DispatchUnboundMethodCall(ObjHandle, spBindInfo, aFragmentFunctionName, aFragmentArgs, spCallbackAdapter);
            else
                pImpl->DispatchMethodCall(ObjHandle, aFragmentObjectName, aFragmentFunctionName, aFragmentArgs, spCallbackAdapter);
        }
        if (!aEventName.QEmpty())
            SendEventToObjectAndRelated(ObjHandle, aEventName, aEventArgs, nullptr, spCallbackAdapter);
        SetQuestStageImpl(apQuest, aStageToSet, spCallbackAdapter, aQuestSetterName);
        if (spCallbackAdapter)
            spCallbackAdapter->EndMultiDispatch();
    } else if (aspCallback) {
        (*aspCallback)();
    }
}

void GameVM::SetQuestStage(const TESQuest *apQuest, unsigned short aStageToSet,
                           const BSTSmartPointer<REFREventCallbacks::IEventCallback> &aspCallback,
                           const BSTThreadScrapFunction<void __cdecl(BSFixedString &)> &aQuestSetterName) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 2349);
    BSTSmartPointer<BSScript::IStackCallbackFunctor> spCallbackAdapter;
    if (aspCallback)
        spCallbackAdapter = BSTSmartPointer<BSScript::IStackCallbackFunctor>(new EventCallbackAdapter(aspCallback));
    SetQuestStageImpl(apQuest, aStageToSet, spCallbackAdapter, aQuestSetterName);
}

void GameVM::CallGlobalFunctionLatent(const BSFixedString &aScriptName, const BSFixedString &aFuncName,
                                      const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &aArgs,
                                      unsigned int auiStackID) {
    if (!pImpl->DispatchStaticCall(aScriptName, aFuncName, aArgs,
                                   BSTSmartPointer<BSScript::IStackCallbackFunctor>(new LatentCallback(pImpl, auiStackID)))) {
        pImpl->PostErrorToLogger(
            [&aScriptName, &aFuncName](BSFixedString &arMessage) {
                BSStaticStringT<1024> Buffer;
                Buffer.SPrintF("Failed to call global function %s.%s - script or function name likely invalid",
                               static_cast<const char *>(aScriptName), static_cast<const char *>(aFuncName));
                arMessage << Buffer.QString();
            },
            auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void GameVM::CallMemberFunctionLatent(const BSTSmartPointer<BSScript::Object> &aspObject, const BSFixedString &aFuncName,
                                      const BSTThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable> &)> &aArgs,
                                      unsigned int auiStackID) {
    if (!pImpl->DispatchMethodCall(aspObject, aFuncName, aArgs,
                                   BSTSmartPointer<BSScript::IStackCallbackFunctor>(new LatentCallback(pImpl, auiStackID)))) {
        pImpl->PostErrorToLogger(
            [&aspObject, &aFuncName](BSFixedString &arMessage) {
                char ObjectName[1024];
                aspObject->CastToString(ObjectName, sizeof(ObjectName), false);
                BSStaticStringT<1024> Buffer;
                Buffer.SPrintF("Failed to call member function %s on %s - function name likely invalid, or object incorrect type",
                               static_cast<const char *>(aFuncName), ObjectName);
                arMessage << Buffer.QString();
            },
            auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void GameVM::SetPropertyValueLatent(const BSTSmartPointer<BSScript::Object> &aspObject, const BSFixedString &aPropName,
                                    const BSScript::Variable &aValue, unsigned int auiStackID) {
    if (!pImpl->SetPropertyValue(aspObject, aPropName, aValue,
                                 BSTSmartPointer<BSScript::IStackCallbackFunctor>(
                                     new LatentCallback(pImpl, auiStackID, LatentCallback::NoReturnValueTag())))) {
        pImpl->PostErrorToLogger(
            [&aspObject, &aPropName](BSFixedString &arMessage) {
                char ObjectName[1024];
                aspObject->CastToString(ObjectName, sizeof(ObjectName), false);
                BSStaticStringT<1024> Buffer;
                Buffer.SPrintF("Failed to set property %s on %s - the name may be invalid or the property may be read only or const",
                               static_cast<const char *>(aPropName), ObjectName);
                arMessage << Buffer.QString();
            },
            auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void GameVM::GetPropertyValueLatent(const BSTSmartPointer<BSScript::Object> &aspObject, const BSFixedString &aPropName,
                                    unsigned int auiStackID) {
    if (!pImpl->GetPropertyValue(aspObject, aPropName,
                                 BSTSmartPointer<BSScript::IStackCallbackFunctor>(new LatentCallback(pImpl, auiStackID)))) {
        pImpl->PostErrorToLogger(
            [&aspObject, &aPropName](BSFixedString &arMessage) {
                char ObjectName[1024];
                aspObject->CastToString(ObjectName, sizeof(ObjectName), false);
                BSStaticStringT<1024> Buffer;
                Buffer.SPrintF("Failed to get property %s on %s - the name may be invalid or the property may be write only",
                               static_cast<const char *>(aPropName), ObjectName);
                arMessage << Buffer.QString();
            },
            auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
}

void GameVM::SetQuestStageImpl(const TESQuest *apQuest, unsigned short aStageToSet,
                               BSTSmartPointer<BSScript::IStackCallbackFunctor> &aspCallback,
                               const BSTThreadScrapFunction<void __cdecl(BSFixedString &)> &aQuestSetterName) {
    if (aspCallback)
        aspCallback->StartMultiDispatch();
    if (apQuest && aStageToSet != TESQuestStage::usInvalidStageIndexC) {
        if (GameScript::GetQuestFormIDToTrack(*pImpl) == apQuest->GetFormID()) {
            kLogger.PostError(
                [apQuest, aStageToSet, &aQuestSetterName](BSFixedString &arMessage) {
                    BSFixedString SourceName;
                    if (aQuestSetterName.Functor)
                        aQuestSetterName.Functor(SourceName);
                    else
                        SourceName << "<unknown>";
                    BSStaticStringT<1024> Buffer;
                    Buffer.SPrintF("%s (%08X): Quest stage %u set by %s", apQuest->GetFormEditorID(), apQuest->GetFormID(), aStageToSet,
                                   static_cast<const char *>(SourceName));
                    arMessage << Buffer.QString();
                },
                BSScript::ErrorLogger::ERR_INFO);
        }
        const unsigned __int64 QuestHandle = pImpl->GetObjectHandlePolicy().GetHandleForObject(apQuest->GetFormType(), apQuest);
        GameScript::SingleSimpleArgument<unsigned int> StageArguments(aStageToSet, *pImpl);
        if (!pImpl->DispatchMethodCall(QuestHandle, sQuestScriptC, sSetStageFuncC, StageArguments, aspCallback)) {
            // the quest has no script of its own, so the function gets called without one
            BSTSmartPointer<BSScript::BoundScript> pScript;
            BSScript::BoundScript::Create(pScript, sQuestScriptC, static_cast<BSScript::BoundScript::DiffType>(0));
            pImpl->DispatchUnboundMethodCall(QuestHandle, pScript, sSetStageFuncC, StageArguments, aspCallback);
        }
    }
    if (aspCallback)
        aspCallback->EndMultiDispatch();
}

void GameVM::DropAllRunningData() {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 2516);
    BSTSmartPointer<GameScript::DelayFunctor> pTemp;
    {
        BSAutoLock<BSSpinLock> kLock(kRenderSafeQueueLock);
        while (pRenderSafeQueueToReadFrom->Pop(pTemp)) {}
        while (pRenderSafeQueueToWriteTo->Pop(pTemp)) {}
    }
    {
        BSAutoLock<BSSpinLock> kLock(kPostRenderQueueLock);
        while (pPostRenderQueueToReadFrom->Pop(pTemp)) {}
        while (pPostRenderQueueToWriteTo->Pop(pTemp)) {}
    }
    {
        BSAutoLock<BSSpinLock> kLock(kUserLogLock);
        UserLogDeleteFunctor kDeleteFunctor;
        kUserLogs.ClearEach(kDeleteFunctor);
    }
    GameScript::CombatEventHandler::QInstance().DropAllRunningData();
    GameScript::CustomEventHandler::QInstance().DropAllRunningData();
    GameScript::DistanceEventHandler::QInstance().DropAllRunningData();
    GameScript::InventoryEventHandler::QInstance().DropAllRunningData();
    GameScript::LOSEventHandler::QInstance().DropAllRunningData();
    GameScript::MenuEventHandler::QInstance().DropAllRunningData();
    GameScript::SleepEventHandler::QInstance().DropAllRunningData();
    GameScript::TeleportEventHandler::QInstance().DropAllRunningData();
    GameScript::TimerEventHandler::QInstance().DropAllRunningData();
    GameScript::TrackedStatsEventHandler::QInstance().DropAllRunningData();
    GameScript::WaitEventHandler::QInstance().DropAllRunningData();
    GameScript::AnimCallbackMgr::QInstance().DropAllRunningData();
    GameScript::PathingCallbackMgr::QInstance().DropAllRunningData();
    GameScript::QuestCallbackMgr::QInstance().DropAllRunningData();
    GameScript::SoundCallbackMgr::QInstance().DropAllRunningData();
    kObjectBindPolicy.DropAllRunningData();
    kProfiler.DropAllRunningData();
    GameScript::ClearAllBindingData();
    pSaveLoadInterface->DropAllRunningData();
    kHandlePolicy.DropAllPersistenceData();
}

bool GameVM::SaveGameImpl(BSStorage &arStorage, bool abCalculatingFileSize) {
    if (abCalculatingFileSize)
        kLogger.PostError("Calculating save size...", BSScript::ErrorLogger::ERR_INFO);
    else
        kLogger.PostError("Saving game...", BSScript::ErrorLogger::ERR_INFO);
    GameScript::SaveFileHandleReaderWriter HandleReaderWriter(kHandlePolicy);
    bool bSaveSucceeded = pSaveLoadInterface->SaveGame(arStorage, HandleReaderWriter, abCalculatingFileSize);
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 2594);
    bSaveSucceeded = bSaveSucceeded && arStorage.Write(usSaveGameVersionC) == BSStorageDefs::NONE;
    bSaveSucceeded = bSaveSucceeded && GameScript::TimerEventHandler::QInstance().SaveGame(*pSaveLoadInterface, arStorage);
    bSaveSucceeded = bSaveSucceeded && SaveUserLogs(arStorage);
    bSaveSucceeded = bSaveSucceeded && SaveDelayedFunctors(arStorage);
    bSaveSucceeded = bSaveSucceeded && GameScript::LOSEventHandler::QInstance().SaveGame(*pSaveLoadInterface, HandleReaderWriter, arStorage);
    bSaveSucceeded = bSaveSucceeded && GameScript::SleepEventHandler::QInstance().SaveGame(*pSaveLoadInterface, arStorage);
    bSaveSucceeded =
        bSaveSucceeded && GameScript::TrackedStatsEventHandler::QInstance().SaveGame(*pSaveLoadInterface, HandleReaderWriter, arStorage);
    bSaveSucceeded = bSaveSucceeded && GameScript::InventoryEventHandler::QInstance().SaveGame(*pSaveLoadInterface, arStorage);
    bSaveSucceeded = bSaveSucceeded && GameScript::CustomEventHandler::QInstance().SaveGame(*pSaveLoadInterface, arStorage);
    bSaveSucceeded =
        bSaveSucceeded && GameScript::CombatEventHandler::QInstance().SaveGame(*pSaveLoadInterface, HandleReaderWriter, arStorage);
    bSaveSucceeded =
        bSaveSucceeded && GameScript::DistanceEventHandler::QInstance().SaveGame(*pSaveLoadInterface, HandleReaderWriter, arStorage);
    bSaveSucceeded = bSaveSucceeded && GameScript::MenuEventHandler::QInstance().SaveGame(*pSaveLoadInterface, HandleReaderWriter, arStorage);
    bSaveSucceeded = bSaveSucceeded && GameScript::WaitEventHandler::QInstance().SaveGame(*pSaveLoadInterface, arStorage);
    bSaveSucceeded = bSaveSucceeded && GameScript::TeleportEventHandler::QInstance().SaveGame(*pSaveLoadInterface, arStorage);
    bSaveSucceeded = bSaveSucceeded && GameScript::SaveAllBindingData(arStorage);

    bSaveSucceeded = bSaveSucceeded && GameScript::AnimCallbackMgr::QInstance().SaveGame(*pSaveLoadInterface, arStorage);
    bSaveSucceeded = bSaveSucceeded && GameScript::PathingCallbackMgr::QInstance().SaveGame(arStorage);
    bSaveSucceeded = bSaveSucceeded && GameScript::QuestCallbackMgr::QInstance().SaveGame(arStorage);
    bSaveSucceeded = bSaveSucceeded && GameScript::SoundCallbackMgr::QInstance().SaveGame(arStorage);
    return bSaveSucceeded;
}

bool GameVM::SaveUserLogs(BSStorage &arkStorage) {
    BSAutoLock<BSSpinLock> kLock(kUserLogLock);
    bool bRetVal = arkStorage.Write(kUserLogs.QSize()) == BSStorageDefs::NONE;
    if (bRetVal) {
        SaveUserLogFunctor kFunctor(arkStorage);
        kUserLogs.ForEach(kFunctor);
        bRetVal = kFunctor.QSuccess();
    }
    return bRetVal;
}

bool GameVM::SaveDelayedFunctors(BSStorage &arkStorage) {
    bool bRetVal = true;
    {
        BSAutoLock<BSSpinLock> kLock(kRenderSafeQueueLock);
        bRetVal = SaveDelayFunctorQueue(arkStorage, pRenderSafeQueueToReadFrom);
        bRetVal = bRetVal && SaveDelayFunctorQueue(arkStorage, pRenderSafeQueueToWriteTo);
    }
    {
        BSAutoLock<BSSpinLock> kLock(kPostRenderQueueLock);
        bRetVal = bRetVal && SaveDelayFunctorQueue(arkStorage, pPostRenderQueueToReadFrom);
        bRetVal = bRetVal && SaveDelayFunctorQueue(arkStorage, pPostRenderQueueToWriteTo);
    }
    return bRetVal;
}

bool GameVM::LoadGameImpl(const BSStorage &aStorage, bool &arbFatalLoad) {
    kLogger.PostError("Loading game...", BSScript::ErrorLogger::ERR_INFO);
    kObjectBindPolicy.ResolveScriptProperties();
    GameScript::SaveFileHandleReaderWriter HandleReaderWriter(kHandlePolicy);
    bool bDataValid = true;
    bool bDataMissing = false;
    bool bLoadSucceeded = pSaveLoadInterface->LoadGame(aStorage, HandleReaderWriter, bDataValid, bDataMissing);
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 2706);
    unsigned short usLoadedVersion = 0;
    bLoadSucceeded = bLoadSucceeded && aStorage.Read(usLoadedVersion) == BSStorageDefs::NONE;
    bDataMissing = bDataMissing || usLoadedVersion == 0xFFFF;
    BSScrapArray<unsigned int> ForceReturnLatents;
    if (!bDataMissing) {
        if (usLoadedVersion > usSaveGameVersionC) {
            kLogger.PostError(
                [&usLoadedVersion](BSFixedString &arMessage) {
                    BSStaticStringT<1024> sErrorString;
                    sErrorString.SPrintF("GameVM save file version number is too new. Expected %u or lower, found %u", usSaveGameVersionC,
                                         usLoadedVersion);
                    arMessage << sErrorString.QString();
                },
                BSScript::ErrorLogger::ERR_ERROR);
            bLoadSucceeded = false;
        } else if (bLoadSucceeded) {
            bLoadSucceeded =
                GameScript::TimerEventHandler::QInstance().LoadGame(*pSaveLoadInterface, aStorage, bDataValid) &&
                LoadUserLogs(aStorage, bDataValid) && LoadDelayedFunctors(aStorage, usLoadedVersion, ForceReturnLatents, bDataValid) &&
                GameScript::LOSEventHandler::QInstance().LoadGame(*pSaveLoadInterface, HandleReaderWriter, usLoadedVersion, aStorage,
                                                                  bDataValid) &&
                GameScript::SleepEventHandler::QInstance().LoadGame(*pSaveLoadInterface, aStorage, bDataValid) &&
                GameScript::TrackedStatsEventHandler::QInstance().LoadGame(*pSaveLoadInterface, HandleReaderWriter, usLoadedVersion,
                                                                           aStorage, bDataValid) &&
                GameScript::InventoryEventHandler::QInstance().LoadGame(*pSaveLoadInterface, aStorage, usLoadedVersion, bDataValid) &&
                GameScript::CustomEventHandler::QInstance().LoadGame(*pSaveLoadInterface, aStorage, bDataValid);
            if (usLoadedVersion >= 2) {
                bLoadSucceeded = bLoadSucceeded && GameScript::CombatEventHandler::QInstance().LoadGame(
                                                       *pSaveLoadInterface, HandleReaderWriter, aStorage, usLoadedVersion, bDataValid);
            }
            if (usLoadedVersion >= 3) {
                bLoadSucceeded = bLoadSucceeded && GameScript::DistanceEventHandler::QInstance().LoadGame(
                                                       *pSaveLoadInterface, HandleReaderWriter, aStorage, bDataValid);
            }
            if (usLoadedVersion >= 5) {
                bLoadSucceeded = bLoadSucceeded && GameScript::MenuEventHandler::QInstance().LoadGame(
                                                       *pSaveLoadInterface, HandleReaderWriter, aStorage, usLoadedVersion, bDataValid);
            }
            if (usLoadedVersion >= 9) {
                bLoadSucceeded = bLoadSucceeded &&
                                 GameScript::WaitEventHandler::QInstance().LoadGame(*pSaveLoadInterface, aStorage, bDataValid) &&
                                 GameScript::TeleportEventHandler::QInstance().LoadGame(*pSaveLoadInterface, aStorage, bDataValid);
            }
            bLoadSucceeded = bLoadSucceeded && GameScript::LoadAllBindingData(aStorage);

            bLoadSucceeded = bLoadSucceeded && GameScript::AnimCallbackMgr::QInstance().LoadGame(*pSaveLoadInterface, aStorage, bDataValid);
            bLoadSucceeded = bLoadSucceeded && GameScript::PathingCallbackMgr::QInstance().LoadGame(aStorage);
            bLoadSucceeded = bLoadSucceeded && GameScript::QuestCallbackMgr::QInstance().LoadGame(aStorage);
            bLoadSucceeded = bLoadSucceeded && GameScript::SoundCallbackMgr::QInstance().LoadGame(aStorage);
        }
    } else {
        kLogger.PostError("Papyrus attempted to load a save flagged as invalid. Load ignored.", BSScript::ErrorLogger::ERR_ERROR);
    }
    arbFatalLoad = !bLoadSucceeded || bDataMissing;

    // the scripts that wait for what could not be loaded would wait for ever
    BSScript::Variable NoneVal;
    for (unsigned int StackID : ForceReturnLatents) {
        pImpl->PostErrorToLogger("Forcing return for this stack due to failed savegame load for latent function call", StackID,
                                 BSScript::ErrorLogger::ERR_ERROR);
        pImpl->ReturnFromLatent(StackID, NoneVal);
    }
    return bLoadSucceeded && bDataValid;
}

bool GameVM::LoadUserLogs(const BSStorage &akStorage, bool &arbDataValid) {
    BSAutoLock<BSSpinLock> kLock(kUserLogLock);
    unsigned int uiCount = 0;
    bool bRetVal = akStorage.Read(uiCount) == BSStorageDefs::NONE;
    BSFixedString sLogName;
    for (unsigned int uiCurLog = 0; uiCurLog < uiCount && bRetVal; ++uiCurLog) {
        bRetVal = akStorage.ReadString(sLogName, false) == BSStorageDefs::NONE;
        if (bRetVal)
            arbDataValid = OpenUserLog(sLogName) && arbDataValid;
    }
    return bRetVal;
}

bool GameVM::LoadDelayedFunctors(const BSStorage &aStorage, unsigned short aLoadedVersion, BSScrapArray<unsigned int> &arFailedLatents,
                                 bool &arDataValid) {
    bool RetVal = true;
    {
        BSAutoLock<BSSpinLock> kLock(kRenderSafeQueueLock);
        RetVal = LoadDelayFunctorQueue(aStorage, aLoadedVersion, pRenderSafeQueueToReadFrom, arFailedLatents, arDataValid);
        RetVal = RetVal && LoadDelayFunctorQueue(aStorage, aLoadedVersion, pRenderSafeQueueToWriteTo, arFailedLatents, arDataValid);
    }
    {
        BSAutoLock<BSSpinLock> kLock(kPostRenderQueueLock);
        RetVal = RetVal && LoadDelayFunctorQueue(aStorage, aLoadedVersion, pPostRenderQueueToReadFrom, arFailedLatents, arDataValid);
        RetVal = RetVal && LoadDelayFunctorQueue(aStorage, aLoadedVersion, pPostRenderQueueToWriteTo, arFailedLatents, arDataValid);
    }
    return RetVal;
}

bool GameVM::SaveDelayFunctorQueue(BSStorage &arkStorage, const DelayFunctorQueue *apQueue) const {
    ForEachCounter<BSTSmartPointer<GameScript::DelayFunctor> > kCounter;
    apQueue->ForEach(kCounter);
    bool bRetVal = arkStorage.Write(kCounter.QCount()) == BSStorageDefs::NONE;
    if (bRetVal) {
        SaveDelayedFunctorsFunctor kFunctor(arkStorage);
        apQueue->ForEach(kFunctor);
        bRetVal = kFunctor.QSuccess();
    }
    return bRetVal;
}

bool GameVM::LoadDelayFunctorQueue(const BSStorage &aStorage, unsigned short aLoadedVersion, DelayFunctorQueue *apQueue,
                                   BSScrapArray<unsigned int> &arFailedLatents, bool &arDataValid) {
    unsigned int FunctorCount = 0;
    bool RetVal = aStorage.Read(FunctorCount) == BSStorageDefs::NONE;
    BSTSmartPointer<GameScript::DelayFunctor> spFunctor;
    for (unsigned int CurFunctor = 0; CurFunctor < FunctorCount && RetVal; ++CurFunctor) {
        bool FunctorValid = true;
        RetVal = GameScript::DelayFunctor::LoadAndCreate(aStorage, aLoadedVersion, spFunctor, FunctorValid);
        if (RetVal && FunctorValid) {
            apQueue->Push(spFunctor);
        } else {
            arDataValid = arDataValid && FunctorValid;
            kLogger.PostError("Failed to load delayed functor - call will be aborted", BSScript::ErrorLogger::ERR_ERROR);
            if (spFunctor->IsLatent())
                arFailedLatents.Add(spFunctor->QStackID());
        }
    }
    return RetVal;
}

void GameVM::DispatchFunctors(DelayFunctorQueue *&arkReadQueue, DelayFunctorQueue *&arkWriteQueue, BSSpinLock &arkLock, float afTimeBudget) {
    AutoMemContext tempMemContext(MC_VM_SYSTEM, true, BS_FILE, 2901);
    BSTSmartPointer<GameScript::DelayFunctor> pDelayedFunction;
    BSScript::Variable kRetVal;
    BSPrecisionTimer kTimer(afTimeBudget);
    bool bContinue = true;
    while (bContinue) {
        arkLock.Lock();
        bContinue = arkReadQueue->TryPop(pDelayedFunction);
        arkLock.Unlock();
        if (bContinue && pDelayedFunction) {
            kRetVal = (*pDelayedFunction)();
            if (pDelayedFunction->WantsRequeue()) {
                arkLock.Lock();
                arkWriteQueue->TryPush(pDelayedFunction);
                arkLock.Unlock();
            } else if (pDelayedFunction->IsLatent()) {
                pImpl->ReturnFromLatent(pDelayedFunction->QStackID(), kRetVal);
            }
        }
        bContinue = bContinue && !kTimer.Check();
    }
}

void GameVM::HandleIDRemap(unsigned int aOldID, unsigned int aNewID) {
    AutoMemContext memContext(MC_VM_SYSTEM, true, BS_FILE, 2937);
    unsigned __int64 uiHandleForFormID = GameScript::HandlePolicy::GetHandleForFormID(aOldID);
    HandleChanged(uiHandleForFormID, GameScript::HandlePolicy::GetHandleForFormID(aNewID));
}

void GameVM::HandleChanged(unsigned __int64 aOldHandle, unsigned __int64 aNewHandle) {
    if (aOldHandle != kHandlePolicy.EmptyHandle() && aNewHandle != kHandlePolicy.EmptyHandle()) {
        kProfiler.HandleObjectMove(aOldHandle, aNewHandle);
        pImpl->MoveBoundObjects(aOldHandle, aNewHandle);
        GameScript::CombatEventHandler::QInstance().HandleChanged(aOldHandle, aNewHandle);
        GameScript::DistanceEventHandler::QInstance().HandleChanged(aOldHandle, aNewHandle);
        GameScript::LOSEventHandler::QInstance().HandleChanged(aOldHandle, aNewHandle);
    }
}

void GameVM::HandleOverflows() {
    const unsigned int uiCurrentTimeC = GetCurrentVMMenuModeTime();
    bool bSuspendedOver = false;
    bool bRunningOver = false;
    bool bStackMemoryOver = false;
    bool bIssueWarning = false;
    {
        // a warning comes when a count is over its limit for some time, and not more than once in a minute
        auto CheckOverflow = [this, &uiCurrentTimeC, &bIssueWarning](unsigned int auiFlag, unsigned int auiMaxOverageTime,
                                                                     unsigned int &aruiInitialOverageTime, bool &arbIsOver) {
            if (uiOverflowFlags & auiFlag) {
                arbIsOver = true;
                if (aruiInitialOverageTime == 0) {
                    aruiInitialOverageTime = uiCurrentTimeC;
                } else if (aruiInitialOverageTime + auiMaxOverageTime < uiCurrentTimeC &&
                           (uiLastWarningTime + 60000 < uiCurrentTimeC || uiLastWarningTime == 0)) {
                    bIssueWarning = true;
                    uiLastWarningTime = uiCurrentTimeC;
                }
            } else {
                arbIsOver = false;
                aruiInitialOverageTime = 0;
            }
        };
        BSAutoLock<BSSpinLock> kLock(kStatsWarningLock);
        CheckOverflow(OVERFLOW_SUSPENDED_STACKS, 5000, uiInitialSuspendOverageTime, bSuspendedOver);
        CheckOverflow(OVERFLOW_RUNNING_STACKS, 5000, uiInitialRunningOverageTime, bRunningOver);
        CheckOverflow(OVERFLOW_STACK_MEMORY, 5000, uiInitialStackMemoryOverageTime, bStackMemoryOver);
    }
    if (bSuspendedOver || bRunningOver || bStackMemoryOver) {
        // so that the stacks that are there can come to an end
        kMemoryPagePolicy.IgnoreUpperMemoryLimit(true);
        pImpl->SetOverstressed(true);
        if (bIssueWarning) {
            const char *sStacks = bRunningOver ? (bSuspendedOver ? "running and suspended" : "running") : "suspended";
            if (bSuspendedOver || bRunningOver) {
                kLogger.PostError(
                    [&sStacks](BSFixedString &arMessage) {
                        BSStaticStringT<1024> sBuffer;
                        sBuffer.SPrintF("Count of %s stacks is over our warning threshold, dumping stacks:", sStacks);
                        arMessage << sBuffer.QString();
                    },
                    BSScript::ErrorLogger::ERR_INFO);
            } else {
                kLogger.PostError("Out of stack memory, dumping stacks:", BSScript::ErrorLogger::ERR_ERROR);
            }
            DumpRunningStacksToLog();
        }
    } else {
        kMemoryPagePolicy.IgnoreUpperMemoryLimit(false);
        pImpl->SetOverstressed(false);
    }
}

void GameVM::UpdateGameTimeImpl() {
    uiCurrentGameTime = static_cast<unsigned int>(static_cast<__int64>(Calendar::QInstance().GetDaysPassedExact() * 1000.0f));
}
