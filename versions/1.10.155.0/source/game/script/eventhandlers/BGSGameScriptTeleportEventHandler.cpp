#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstscrapfunction.h"
#include "bsscript/bsscripterrorlogger.h"
#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bsscript/bsscriptstack.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamevm.h"
#include "game/script/eventhandlers/bgsgamescriptteleporteventhandler.h"

namespace {

const BSFixedString sOnPlayerTeleportEventC("OnPlayerTeleport");

}  // namespace

namespace GameScript {

TeleportEventHandler::TeleportEventHandler() {
    QGlobalScriptVM(spVM);
}

TeleportEventHandler::~TeleportEventHandler() {}

void TeleportEventHandler::DropAllRunningData() {
    EventManager.DropAllRunningData();
}

bool TeleportEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, BSStorage &arStorage) const {
    return EventManager.SaveGame(aSaveLoadInterface, arStorage);
}

bool TeleportEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage,
                                    bool &arDataValid) {
    return EventManager.LoadGame(aSaveLoadInterface, aStorage, arDataValid, "wait", *spVM);
}

void TeleportEventHandler::RegisterObjForEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &aspObject) {
    EventManager.Register(aspObject);
}

void TeleportEventHandler::UnregisterObjForEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &aspObject) {
    EventManager.Unregister(aspObject);
}

void TeleportEventHandler::PlayerTeleported() const {
    EventManager.Broadcast(*spVM, sOnPlayerTeleportEventC, BSScript::ZeroFunctionArguments,
                           BSTSmartPointer<BSScript::IStackCallbackFunctor>());
}

void TeleportEventHandler::DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName,
                                                     BSScript::ErrorLogger &arLogger) const {
    BSStaticStringT<64> indentedPrefix;
    indentedPrefix.SPrintF("%s\t", apLinePrefix);

    arLogger.PostError(
        [apLinePrefix](BSFixedString &arMessage) {
            BSStaticStringT<1024> buffer;
            buffer.SPrintF("%sTeleport Events:", apLinePrefix);
            arMessage << buffer.QString();
        },
        BSScript::ErrorLogger::ERR_INFO);

    EventManager.DumpEventInformationToLog(indentedPrefix.QString(), "teleport", aObject, aScriptName, arLogger);
}

}  // namespace GameScript
