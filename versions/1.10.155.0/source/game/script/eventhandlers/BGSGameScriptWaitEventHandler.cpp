#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bscore/bstscrapfunction.h"
#include "bscore/memorycontexttracker.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bsscript/bsscriptvariable.h"
#include "game/script/bgsgamescripttypetraits.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescriptwaiteventhandler.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

namespace {

const BSFixedString sOnPlayerWaitStartEventC("OnPlayerWaitStart");
const BSFixedString sOnPlayerWaitStopEventC("OnPlayerWaitStop");

}  // namespace

namespace GameScript {

WaitEventHandler::WaitEventHandler() {
    QGlobalScriptVM(spVM);
}

WaitEventHandler::~WaitEventHandler() {}

void WaitEventHandler::RegisterForAllGameEvents() {
    TESObjectREFR_Events::RegisterForWaitStartEvent(this);
    TESObjectREFR_Events::RegisterForWaitStopEvent(this);
}

void WaitEventHandler::UnregisterForAllGameEvents() {
    TESObjectREFR_Events::UnregisterForWaitStartEvent(this);
    TESObjectREFR_Events::UnregisterForWaitStopEvent(this);
}

void WaitEventHandler::DropAllRunningData() {
    EventManager.DropAllRunningData();
}

bool WaitEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, BSStorage &arStorage) const {
    return EventManager.SaveGame(aSaveLoadInterface, arStorage);
}

bool WaitEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arDataValid) {
    return EventManager.LoadGame(aSaveLoadInterface, aStorage, arDataValid, "wait", *spVM);
}

void WaitEventHandler::RegisterObjForEvents(const BSTSmartPointer<BSScript::Object> &aspObject) {
    EventManager.Register(aspObject);
}

void WaitEventHandler::UnregisterObjForEvents(const BSTSmartPointer<BSScript::Object> &aspObject) {
    EventManager.Unregister(aspObject);
}

BSEventNotifyControl WaitEventHandler::ProcessEvent(const TESWaitStartEvent &arEvt, BSTEventSource<TESWaitStartEvent> *) {
    EventManager.Broadcast(*spVM, sOnPlayerWaitStartEventC,
                           [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
                               arArgs.SetSize(2);
                               arArgs[0] = BSScript::TypeTraits<float>::CreateVarFromValue(arEvt.fStartTime, *spVM);
                               arArgs[1] = BSScript::TypeTraits<float>::CreateVarFromValue(arEvt.fDesiredEndTime, *spVM);
                               return true;
                           },
                           BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    return Continue;
}

BSEventNotifyControl WaitEventHandler::ProcessEvent(const TESWaitStopEvent &arEvt, BSTEventSource<TESWaitStopEvent> *) {
    EventManager.Broadcast(*spVM, sOnPlayerWaitStopEventC,
                           [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
                               arArgs.SetSize(1);
                               arArgs[0] = BSScript::TypeTraits<bool>::CreateVarFromValue(arEvt.bInterrupted, *spVM);
                               return true;
                           },
                           BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    return Continue;
}

void WaitEventHandler::DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                               BSScript::ErrorLogger &arLogger) const {
    BSStaticStringT<64> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);

    arLogger.PostError(
        [apLinePrefix](BSFixedString &arMessage) {
            BSStaticStringT<1024> buffer;
            buffer.SPrintF("%sWait Events:", apLinePrefix);
            arMessage << buffer.QString();
        },
        BSScript::ErrorLogger::ERR_INFO);

    EventManager.DumpEventInformationToLog(indentedPrefix.QString(), "wait", aObject, aScriptName, arLogger);
}

}  // namespace GameScript
