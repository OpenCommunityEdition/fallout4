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
template <class T> class BSTEventSource;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class ErrorLogger; class IVMSaveLoadInterface; class IVirtualMachine; class Object; }
namespace GameScript { class HandlePolicy; class InventoryEventHandler; }
namespace GameScript { namespace Internal { class InventoryFilter; }}

namespace GameScript {

class InventoryEventHandler : public BSTSingletonSDM<InventoryEventHandler, BSTSingletonSDMOpStaticBuffer>, private BSTEventSink<HolotapeChatterEvent>, private BSTEventSink<HolotapePlayEvent>, private BSTEventSink<TESContainerChangedEvent>, private BSTEventSink<TESEquipEvent> {
    InventoryEventHandler(const InventoryEventHandler &apGameVM);
public:
    InventoryEventHandler(GameVM *apGameVM);
    virtual ~InventoryEventHandler();
    void RegisterForAllGameEvents();
    void UnregisterForAllGameEvents();
    void DropAllRunningData();
    bool SaveGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, BSStorage &arStorage) const;
    bool LoadGame(const BSScript::IVMSaveLoadInterface &aSaveLoadInterface, const BSStorage &aStorage, unsigned short aLoadVersion, bool &arDataValid);
    void AddInventoryEventFilter(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject, const TESForm *apFilter);
    void RemoveInventoryEventFilter(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject, const TESForm *apFilter);
    void RemoveAllInventoryEventFilters(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &apObject);
    bool ValidInventoryFilter(const TESForm *apFilter);
    virtual BSEventNotifyControl ProcessEvent(const TESEquipEvent &, BSTEventSource<TESEquipEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESContainerChangedEvent &, BSTEventSource<TESContainerChangedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const HolotapePlayEvent &, BSTEventSource<HolotapePlayEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const HolotapeChatterEvent &, BSTEventSource<HolotapeChatterEvent> *);
    void ForceReleaseObject(unsigned __int64);
    void HandleChanged(unsigned __int64, unsigned __int64);
    void DumpEventInformationToLog(const char *apLinePrefix, unsigned __int64 aObject, const BSFixedString &aScriptName, BSScript::ErrorLogger &arLogger) const;
private:
    InventoryEventHandler &operator=(const InventoryEventHandler &);
    GameVM &rGameVM;
    HandlePolicy &rHandlePolicy;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    BSSpinLock InventoryFilterLock;
    BSTHashMap<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<Internal::InventoryFilter, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> InventoryFilters;
};

}  // namespace GameScript
