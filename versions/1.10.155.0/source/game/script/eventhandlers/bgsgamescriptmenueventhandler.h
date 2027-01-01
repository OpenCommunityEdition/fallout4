#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
class BSTArrayHeapAllocator;
class LooksMenuEvent;
class MenuOpenCloseEvent;
class TutorialEvent;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; struct IHandleReaderWriter; }
namespace GameScript { class MenuEventHandler; }
namespace GameScript { namespace Internal { class EventRegistrationObjectList; }}

namespace GameScript {

class MenuEventHandler : public BSTSingletonSDM<GameScript::MenuEventHandler, BSTSingletonSDMOpStaticBuffer>, private BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<LooksMenuEvent>, public BSTEventSink<TutorialEvent> {
    MenuEventHandler(const GameScript::MenuEventHandler &);
public:
    MenuEventHandler();
    virtual ~MenuEventHandler();
    void RegisterForAllGameEvents();
    void UnregisterForAllGameEvents();
    void DropAllRunningData();
    bool SaveGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter, BSStorage & arStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSScript::IHandleReaderWriter & aHandleReaderWriter, const BSStorage & aStorage, unsigned short aLoadedVersion, bool & arDataValid);
    void RegisterForMenuOpenCloseEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, const BSFixedString & arMenuName);
    void UnregisterForMenuOpenCloseEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, const BSFixedString & arMenuName);
    void UnregisterForAllMenuOpenCloseEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject);
    void RegisterForLooksMenuEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject);
    void UnregisterForLooksMenuEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject);
    void RegisterForTutorialEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, const BSFixedString & arEventName);
    void UnregisterForTutorialEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, const BSFixedString & arEventName);
    void UnregisterForAllTutorialEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject);
    bool ValidMenuName(const BSFixedString & arMenuName);
    virtual BSEventNotifyControl ProcessEvent(const TutorialEvent &, BSTEventSource<TutorialEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const LooksMenuEvent &, BSTEventSource<LooksMenuEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    void DumpEventInformationToLog(const char * apLinePrefix, unsigned __int64 aObject, const BSFixedString & aScriptName, BSScript::ErrorLogger & arLogger) const;
private:
    GameScript::MenuEventHandler & operator=(const GameScript::MenuEventHandler &);
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x20
    BSSpinLock MenuOpenCloseLock;  // 0x28
    BSTHashMap<BSFixedString, BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> MenuOpenCloseEvents;  // 0x30
    BSSpinLock LooksMenuEventLock;  // 0x60
    BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> LooksMenuEventListeners;  // 0x68
    BSSpinLock TutorialEventLock;  // 0x80
    BSTHashMap<BSFixedString, BSTSmartPointer<GameScript::Internal::EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> TutorialEventListeners;  // 0x88
};

}  // namespace GameScript
