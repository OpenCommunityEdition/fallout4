#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSStorage;
class GameVM;
class TESForm;
struct HolotapeChatterEvent;
struct HolotapePlayEvent;
struct TESContainerChangedEvent;
struct TESEquipEvent;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; }
namespace GameScript { class HandlePolicy; class InventoryEventHandler; }
namespace GameScript { namespace Internal { class InventoryFilter; }}

namespace GameScript {

class InventoryEventHandler : public BSTSingletonSDM<GameScript::InventoryEventHandler, BSTSingletonSDMOpStaticBuffer>, private BSTEventSink<HolotapeChatterEvent>, private BSTEventSink<HolotapePlayEvent>, private BSTEventSink<TESContainerChangedEvent>, private BSTEventSink<TESEquipEvent> {
    InventoryEventHandler(const GameScript::InventoryEventHandler & apGameVM);
public:
    InventoryEventHandler(GameVM * apGameVM);
    virtual ~InventoryEventHandler();
    void RegisterForAllGameEvents();
    void UnregisterForAllGameEvents();
    void DropAllRunningData();
    bool SaveGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, BSStorage & arStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface & aSaveLoadInterface, const BSStorage & aStorage, unsigned short aLoadVersion, bool & arDataValid);
    void AddInventoryEventFilter(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, const TESForm * apFilter);
    void RemoveInventoryEventFilter(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject, const TESForm * apFilter);
    void RemoveAllInventoryEventFilters(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> & apObject);
    bool ValidInventoryFilter(const TESForm * apFilter);
    virtual BSEventNotifyControl ProcessEvent(const TESEquipEvent &, BSTEventSource<TESEquipEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESContainerChangedEvent &, BSTEventSource<TESContainerChangedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const HolotapePlayEvent &, BSTEventSource<HolotapePlayEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const HolotapeChatterEvent &, BSTEventSource<HolotapeChatterEvent> *);
    void ForceReleaseObject(unsigned __int64);
    void HandleChanged(unsigned __int64, unsigned __int64);
    void DumpEventInformationToLog(const char * apLinePrefix, unsigned __int64 aObject, const BSFixedString & aScriptName, BSScript::ErrorLogger & arLogger) const;
private:
    GameScript::InventoryEventHandler & operator=(const GameScript::InventoryEventHandler &);
    GameVM & rGameVM;  // 0x28
    GameScript::HandlePolicy & rHandlePolicy;  // 0x30
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x38
    BSSpinLock InventoryFilterLock;  // 0x40
    BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::Internal::InventoryFilter, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> InventoryFilters;  // 0x48
};

}  // namespace GameScript
