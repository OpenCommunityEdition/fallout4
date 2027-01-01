#include "bscore/bscoretypes.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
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
#include "game/script/bgsgamescriptprofiler.h"
#include "game/script/bgsgamevm.h"
#include "game/script/bgsgamevm.local.h"
#include "game/script/eventhandlers/bgsgamescriptcustomeventhandler.h"
#include "game/script/eventhandlers/bgsgamescriptloseventhandler.h"

extern SettingT<INISettingCollection> bVMEnableProfiling;
extern Main *appMain;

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

void BaseCallbackAdapter::CallCanceled() {
    DecrementWaitingAndCall();
}

void BaseCallbackAdapter::EndMultiDispatch() {
    DecrementWaitingAndCall();
}

bool BaseCallbackAdapter::CanSave() const {
    return true;
}

bool LatentCallback::HasCallback() const {
    return true;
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

void GameVM::StartSaveLoad() {
    FreezeAndWait();
    kObjectBindPolicy.StartSaveLoad();
    bSaveLoad = true;
    UnregisterForAllGameEvents();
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

void GameVM::UpdateGameTimeImpl() {
    uiCurrentGameTime = static_cast<unsigned int>(static_cast<__int64>(Calendar::QInstance().GetDaysPassedExact() * 1000.0f));
}
