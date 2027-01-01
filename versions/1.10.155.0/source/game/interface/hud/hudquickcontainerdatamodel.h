#pragma once
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bstvalueevent.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmenu/uidebug.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/inventoryuseruiinterface.h"

class BSFixedString;
class BSTArrayHeapAllocator;
class BlockPipboyOpeningEvent;
class ButtonEvent;
class InputEvent;
class InventoryItemDisplayData;
class IsPipboyActiveEvent;
class MenuModeChangeEvent;
class MenuOpenCloseEvent;
class QuickContainerStateEvent;
class RolloverSuppressedEvent;
class TESObjectREFR;
class ViewCasterUpdateEvent;
struct ClearQuickContainerEvent;
struct HUDModeEvent;
struct OpenContainerMenuEventData;
struct QuickContainerStateData;
struct TESContainerChangedEvent;
template <class T, class U> class BSPointerHandle;
template <class T, int U> class BSTSmallArray;
template <class T> class BSTEventSource;
template <int T, int U> class BSUntypedPointerHandle;

struct QuickContainerStateData {
    typedef BSTSmallArray<InventoryItemDisplayData, 5> ItemDataArray;
    QuickContainerStateData(const QuickContainerStateData & arRHS);
    QuickContainerStateData();
    QuickContainerStateData & operator=(const QuickContainerStateData & arRHS);
    bool HasPerkButton() const;
    bool operator==(const QuickContainerStateData & arRHS) const;
    bool IsPowerArmorMode() const;
    bool IsStealingMode() const;
    bool CanNavigateList() const;
    bool IsBasicContainer() const;
    bool ShouldHideItemList() const;
    BSTSmallArray<InventoryItemDisplayData, 5> ItemDataA;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainerRef;  // 0x88
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hInventoryRef;  // 0x8c
    BSFixedStringCS AButtonText;  // 0x90
    BSFixedString ContainerName;  // 0x98
    BSFixedStringCS PerkButtonText;  // 0xa0
    int SelectedClipIndex;  // 0xa8
    QuickContainerMode eMode;  // 0xac
    bool PerkButtonEnabled;  // 0xb0
    bool IsNewContainer;  // 0xb1
    bool AddedDroppedItems;  // 0xb2
    bool IsLocked;  // 0xb3
    bool ButtonAEnabled;  // 0xb4
    bool ButtonXEnabled;  // 0xb5
    bool RefreshContainerSize;  // 0xb6
    bool ContainerActivated;  // 0xb7
};

class QuickContainerStateEvent : public BSTValueEvent<QuickContainerStateData> {
public:
    QuickContainerStateEvent(const QuickContainerStateData & arValue);
    QuickContainerStateEvent(BSTValueEventFlag arValue);
};

class InventoryUpdateEvent : public BSTValueEvent<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > {
public:
    InventoryUpdateEvent(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aValue);
    InventoryUpdateEvent(BSTValueEventFlag aValue);
};

class RolloverSuppressedEvent : public BSTValueEvent<bool> {
public:
    RolloverSuppressedEvent(bool aValue);
    RolloverSuppressedEvent(BSTValueEventFlag aValue);
};

class QuickContainerStateRequiresUpdate : public BSTValueEvent<bool> {
public:
    QuickContainerStateRequiresUpdate();
};

class HUDQuickContainerDataModel : public BSInputEventUser, public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<HUDModeEvent>, public BSTEventSink<OpenContainerMenuEventData>, public BSTEventSink<TESContainerChangedEvent>, public BSTEventSink<ClearQuickContainerEvent>, public BSTEventSink<MenuModeChangeEvent>, public nsUIDebug::UIDebugLogger_NoOp {
public:
    HUDQuickContainerDataModel();
    virtual ~HUDQuickContainerDataModel();
    void UpdateHUDModel();
    void ProcessInputEventQueue(const InputEvent * apQueueHead);
private:
    virtual bool ShouldHandleEvent(const InputEvent * apEvent);
    virtual void HandleEvent(const ButtonEvent * apEvent);
    virtual BSEventNotifyControl ProcessEvent(const MenuModeChangeEvent &, BSTEventSource<MenuModeChangeEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const ClearQuickContainerEvent &, BSTEventSource<ClearQuickContainerEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESContainerChangedEvent &, BSTEventSource<TESContainerChangedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const OpenContainerMenuEventData &, BSTEventSource<OpenContainerMenuEventData> *);
    virtual BSEventNotifyControl ProcessEvent(const HUDModeEvent &, BSTEventSource<HUDModeEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    void UpdateRolloverSuppressed();
    float GetHoldDownTime() const;
    bool ShouldOpenQuickContainer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahPickRef);
    QuickContainerMode CalculateMode(const TESObjectREFR & arContainer) const;
    void UpdateInventoryInterface(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahContainerRef, bool aShouldHideList);
    void PopulateItemList(BSTSmallArray<InventoryItemDisplayData, 5> & arDataA);
    bool AddTempDroppedItems(TESObjectREFR & arContainer) const;
    void RemoveTempDroppedItems(TESObjectREFR & arContainer) const;
    void OnActivate();
    void OnTransfer();
    void BeforeOpeningAnotherMenu();
    void ResetQuickContainerModelData();
    void TakeSelectedItem();
    void TransferBestPowerArmorBattery(TESObjectREFR & arContainer);
    void NavigateUp();
    void NavigateDown();
    int GetMaxItemsToShow() const;
    int BottomIndex() const;
    bool ShowElipses() const;
    bool GetRolloverSuppressed() const;
    bool GetContainerMenuSuppressed(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahContainerRef) const;
    bool GetPipboyActive() const;
    BSTValueEventSource<QuickContainerStateEvent> QuickContainerState;  // 0x40
    BSTValueEventSource<RolloverSuppressedEvent> RolloverSuppressed;  // 0x110
    BSTValueEventSource<BlockPipboyOpeningEvent> BlockPipboyOpening;  // 0x128
    BSTValueEventSink<ViewCasterUpdateEvent> ViewCasterEvent;  // 0x140
    BSTValueEventSink<IsPipboyActiveEvent> IsPipboyActive;  // 0x198
    InventoryUserUIInterface InvInterface;  // 0x1b0
    HUDModes ValidHUDModes;  // 0x230
    BSTArray<BSFixedString, BSTArrayHeapAllocator> OverridingMenusA;  // 0x250
    BSTOptional<float> LastRepeatTime;  // 0x268
    int TopItemIndex;  // 0x270
    int SelectedItemIndex;  // 0x274
    int TotalItemCount;  // 0x278
    int ExcludingMenusOpenCounter;  // 0x27c
    bool RefreshContainerSize;  // 0x280
    bool ReceivedActivatePress;  // 0x281
    bool NextContainerActivated;  // 0x282
};
