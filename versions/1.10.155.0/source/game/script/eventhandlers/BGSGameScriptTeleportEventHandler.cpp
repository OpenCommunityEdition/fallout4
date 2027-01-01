#include "bsscript/bsscriptivirtualmachine.h"
#include "bsscript/bsscriptobject.h"
#include "bssystem/bsstorage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/eventhandlers/bgsgamescriptteleporteventhandler.h"

namespace GameScript {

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

}  // namespace GameScript
