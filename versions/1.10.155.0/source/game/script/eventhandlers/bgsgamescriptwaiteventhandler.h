#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/eventhandlers/bgsgamescriptbroadcasteventmgr.h"

class BSFixedString;
class BSStorage;
struct TESWaitStartEvent;
struct TESWaitStopEvent;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; }
namespace GameScript { class WaitEventHandler; }

namespace GameScript {

class WaitEventHandler : public BSTSingletonSDM<WaitEventHandler, BSTSingletonSDMOpStaticBuffer>, private BSTEventSink<TESWaitStartEvent>, private BSTEventSink<TESWaitStopEvent> {
    WaitEventHandler(const WaitEventHandler &);
public:
    WaitEventHandler();
    virtual ~WaitEventHandler();
    void RegisterForAllGameEvents();
    void UnregisterForAllGameEvents();
    void DropAllRunningData();
    bool SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, BSStorage &arStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, bool &arDataValid);
    void RegisterObjForEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &aspObject);
    void UnregisterObjForEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &aspObject);
    virtual BSEventNotifyControl ProcessEvent(const TESWaitStopEvent &, BSTEventSource<TESWaitStopEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESWaitStartEvent &, BSTEventSource<TESWaitStartEvent> *);
    void DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName, BSScript::ErrorLogger &arLogger) const;
private:
    WaitEventHandler &operator=(const WaitEventHandler &);
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
    Internal::BroadcastEventManager EventManager;
};

}  // namespace GameScript
