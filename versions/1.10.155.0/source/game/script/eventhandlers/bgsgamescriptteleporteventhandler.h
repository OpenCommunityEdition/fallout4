#pragma once
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/eventhandlers/bgsgamescriptbroadcasteventmgr.h"

class BSFixedString;
class BSStorage;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; }
namespace GameScript { class TeleportEventHandler; }

namespace GameScript {

class TeleportEventHandler : public BSTSingletonSDM<GameScript::TeleportEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    virtual ~TeleportEventHandler();
private:
    TeleportEventHandler(const GameScript::TeleportEventHandler &);
public:
    TeleportEventHandler();
    void DropAllRunningData();
    bool SaveGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, BSStorage & arStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSStorage & aStorage, bool & arDataValid);
    void RegisterObjForEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & aspObject);
    void UnregisterObjForEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & aspObject);
    void PlayerTeleported() const;
    void DumpEventInformationToLog(const char * apLinePrefix, unsigned __int64 aObject, const BSFixedString & aScriptName, BSScript::ErrorLogger & arLogger) const;
private:
    GameScript::TeleportEventHandler & operator=(const GameScript::TeleportEventHandler &);
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;  // 0x10
    GameScript::Internal::BroadcastEventManager EventManager;  // 0x18
};

}  // namespace GameScript
