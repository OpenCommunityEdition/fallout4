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
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; struct IHandleReaderWriter; }
namespace GameScript { class MenuEventHandler; }
namespace GameScript { namespace Internal { class EventRegistrationObjectList; }}

namespace GameScript {

class MenuEventHandler : public BSTSingletonSDM<MenuEventHandler, BSTSingletonSDMOpStaticBuffer>, private BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<LooksMenuEvent>, public BSTEventSink<TutorialEvent> {
    MenuEventHandler(const MenuEventHandler &);
public:
    MenuEventHandler();
    virtual ~MenuEventHandler();
    void RegisterForAllGameEvents();
    void UnregisterForAllGameEvents();
    void DropAllRunningData();
    bool SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSScript::IHandleReaderWriter &aHandleReaderWriter, BSStorage &arStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSScript::IHandleReaderWriter &aHandleReaderWriter, const BSStorage &aStorage, unsigned short aLoadedVersion, bool &arDataValid);
    void RegisterForMenuOpenCloseEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject, const BSFixedString &arMenuName);
    void UnregisterForMenuOpenCloseEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject, const BSFixedString &arMenuName);
    void UnregisterForAllMenuOpenCloseEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject);
    void RegisterForLooksMenuEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject);
    void UnregisterForLooksMenuEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject);
    void RegisterForTutorialEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject, const BSFixedString &arEventName);
    void UnregisterForTutorialEvent(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject, const BSFixedString &arEventName);
    void UnregisterForAllTutorialEvents(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject);
    bool ValidMenuName(const BSFixedString &arMenuName);
    virtual BSEventNotifyControl ProcessEvent(const TutorialEvent &, BSTEventSource<TutorialEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const LooksMenuEvent &, BSTEventSource<LooksMenuEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    void DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName, BSScript::ErrorLogger &arLogger) const;
private:
    MenuEventHandler &operator=(const MenuEventHandler &);
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    BSSpinLock MenuOpenCloseLock;
    BSTHashMap<BSFixedString, BSTSmartPointer<Internal::EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> MenuOpenCloseEvents;
    BSSpinLock LooksMenuEventLock;
    BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> LooksMenuEventListeners;
    BSSpinLock TutorialEventLock;
    BSTHashMap<BSFixedString, BSTSmartPointer<Internal::EventRegistrationObjectList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> TutorialEventListeners;
};

}  // namespace GameScript
