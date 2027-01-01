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
#include "game/script/eventhandlers/bgsgamescriptsleepeventhandler.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

namespace {

const BSFixedString sOnPlayerSleepStartEventC("OnPlayerSleepStart");
const BSFixedString sOnPlayerSleepStopEventC("OnPlayerSleepStop");

}  // namespace

namespace GameScript {

SleepEventHandler::SleepEventHandler() {
    QGlobalScriptVM(spVM);
}

SleepEventHandler::~SleepEventHandler() {}

void SleepEventHandler::RegisterForAllGameEvents() {
    TESObjectREFR_Events::RegisterForSleepStartEvent(this);
    TESObjectREFR_Events::RegisterForSleepStopEvent(this);
}

void SleepEventHandler::UnregisterForAllGameEvents() {
    TESObjectREFR_Events::UnregisterForSleepStartEvent(this);
    TESObjectREFR_Events::UnregisterForSleepStopEvent(this);
}

void SleepEventHandler::DropAllRunningData() {
    EventManager.DropAllRunningData();
}

bool SleepEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, BSStorage &arStorage) const {
    return EventManager.SaveGame(aSaveLoadInterface, arStorage);
}

bool SleepEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arDataValid) {
    return EventManager.LoadGame(aSaveLoadInterface, aStorage, arDataValid, "sleep", *spVM);
}

void SleepEventHandler::RegisterObjForEvents(const BSTSmartPointer<BSScript::Object> &aspObject) {
    EventManager.Register(aspObject);
}

void SleepEventHandler::UnregisterObjForEvents(const BSTSmartPointer<BSScript::Object> &aspObject) {
    EventManager.Unregister(aspObject);
}

BSEventNotifyControl SleepEventHandler::ProcessEvent(const TESSleepStartEvent &arEvt, BSTEventSource<TESSleepStartEvent> *) {
    EventManager.Broadcast(*spVM, sOnPlayerSleepStartEventC,
                           [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
                               arArgs.SetSize(3);
                               arArgs[0] = BSScript::TypeTraits<float>::CreateVarFromValue(arEvt.fStartTime, *spVM);
                               arArgs[1] = BSScript::TypeTraits<float>::CreateVarFromValue(arEvt.fDesiredEndTime, *spVM);
                               arArgs[2] = BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(arEvt.hBed, *spVM);
                               return true;
                           },
                           BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    return Continue;
}

BSEventNotifyControl SleepEventHandler::ProcessEvent(const TESSleepStopEvent &arEvt, BSTEventSource<TESSleepStopEvent> *) {
    EventManager.Broadcast(*spVM, sOnPlayerSleepStopEventC,
                           [&arEvt, this](BSScrapArray<BSScript::Variable> &arArgs) -> bool {
                               arArgs.SetSize(2);
                               arArgs[0] = BSScript::TypeTraits<bool>::CreateVarFromValue(arEvt.bInterrupted, *spVM);
                               arArgs[1] = BSScript::TypeTraits<TESObjectREFR *>::CreateVarFromValue(arEvt.hBed, *spVM);
                               return true;
                           },
                           BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    return Continue;
}

void SleepEventHandler::DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                                BSScript::ErrorLogger &arLogger) const {
    BSStaticStringT<64> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);

    arLogger.PostError(
        [apLinePrefix](BSFixedString &arMessage) {
            BSStaticStringT<1024> buffer;
            buffer.SPrintF("%sSleep Events:", apLinePrefix);
            arMessage << buffer.QString();
        },
        BSScript::ErrorLogger::ERR_INFO);

    EventManager.DumpEventInformationToLog(indentedPrefix.QString(), "sleep", aObject, aScriptName, arLogger);
}

}  // namespace GameScript
