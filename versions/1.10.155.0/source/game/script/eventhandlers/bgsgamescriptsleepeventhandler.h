#pragma once
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/eventhandlers/bgsgamescriptbroadcasteventmgr.h"

class BSFixedString;
class BSStorage;
struct TESSleepStartEvent;
struct TESSleepStopEvent;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; }
namespace GameScript { class SleepEventHandler; }

namespace GameScript {

class SleepEventHandler : public BSTSingletonSDM<GameScript::SleepEventHandler, BSTSingletonSDMOpStaticBuffer>, private BSTEventSink<TESSleepStartEvent>, private BSTEventSink<TESSleepStopEvent> {
    SleepEventHandler(const GameScript::SleepEventHandler &);
public:
    SleepEventHandler();
    virtual ~SleepEventHandler();
    void RegisterForAllGameEvents();
    void UnregisterForAllGameEvents();
    void DropAllRunningData();
    bool SaveGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, BSStorage & arStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSStorage & aStorage, bool & arDataValid);
    void RegisterObjForEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & aspObject);
    void UnregisterObjForEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & aspObject);
    virtual BSEventNotifyControl ProcessEvent(const TESSleepStopEvent &, BSTEventSource<TESSleepStopEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESSleepStartEvent &, BSTEventSource<TESSleepStartEvent> *);
    void DumpEventInformationToLog(const char * apLinePrefix, unsigned __int64 aObject, const BSFixedString & aScriptName, BSScript::ErrorLogger & arLogger) const;
private:
    GameScript::SleepEventHandler & operator=(const GameScript::SleepEventHandler &);
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;  // 0x18
    GameScript::Internal::BroadcastEventManager EventManager;  // 0x20
};

}  // namespace GameScript
