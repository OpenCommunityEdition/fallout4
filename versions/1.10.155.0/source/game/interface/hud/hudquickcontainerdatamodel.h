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
#include "game/ai/viewcaster.h"
#include "game/gameenums.h"
#include "game/interface/hud/hudevents.h"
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
    QuickContainerStateData(const QuickContainerStateData &arRHS);
    QuickContainerStateData();
    QuickContainerStateData &operator=(const QuickContainerStateData & arRHS);
    bool HasPerkButton() const { return !PerkButtonText.QEmpty(); }
    bool operator==(const QuickContainerStateData &arRHS) const;
    bool IsPowerArmorMode() const;
    bool IsStealingMode() const;
    bool CanNavigateList() const;
    bool IsBasicContainer() const;
    bool ShouldHideItemList() const;
    BSTSmallArray<InventoryItemDisplayData, 5> ItemDataA;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainerRef;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hInventoryRef;
    BSFixedStringCS AButtonText;
    BSFixedString ContainerName;
    BSFixedStringCS PerkButtonText;
    int SelectedClipIndex;
    QuickContainerMode eMode;
    bool PerkButtonEnabled;
    bool IsNewContainer;
    bool AddedDroppedItems;
    bool IsLocked;
    bool ButtonAEnabled;
    bool ButtonXEnabled;
    bool RefreshContainerSize;
    bool ContainerActivated;
};

class QuickContainerStateEvent : public BSTValueEvent<QuickContainerStateData> {
public:
    QuickContainerStateEvent(const QuickContainerStateData &arValue) : BSTValueEvent(arValue) {}
    QuickContainerStateEvent(BSTValueEventFlag) {}
};

class InventoryUpdateEvent : public BSTValueEvent<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > {
public:
    InventoryUpdateEvent(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aValue) : BSTValueEvent(aValue) {}
    InventoryUpdateEvent(BSTValueEventFlag) {}
};

class RolloverSuppressedEvent : public BSTValueEvent<bool> {
public:
    RolloverSuppressedEvent(bool aValue) : BSTValueEvent(aValue) {}
    RolloverSuppressedEvent(BSTValueEventFlag) {}
};

class QuickContainerStateRequiresUpdate : public BSTValueEvent<bool> {
public:
    QuickContainerStateRequiresUpdate() : BSTValueEvent(true) {}
};

class HUDQuickContainerDataModel : public BSInputEventUser, public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<HUDModeEvent>,
        public BSTEventSink<OpenContainerMenuEventData>, public BSTEventSink<TESContainerChangedEvent>,
        public BSTEventSink<ClearQuickContainerEvent>, public BSTEventSink<MenuModeChangeEvent>, public nsUIDebug::UIDebugLogger_NoOp {
public:
    HUDQuickContainerDataModel();
    virtual ~HUDQuickContainerDataModel();
    void UpdateHUDModel();
    void ProcessInputEventQueue(const InputEvent *apQueueHead);
private:
    virtual bool ShouldHandleEvent(const InputEvent *apEvent);
    virtual void HandleEvent(const ButtonEvent *apEvent);
    virtual BSEventNotifyControl ProcessEvent(const MenuModeChangeEvent &, BSTEventSource<MenuModeChangeEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const ClearQuickContainerEvent &, BSTEventSource<ClearQuickContainerEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESContainerChangedEvent &, BSTEventSource<TESContainerChangedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const OpenContainerMenuEventData &, BSTEventSource<OpenContainerMenuEventData> *);
    virtual BSEventNotifyControl ProcessEvent(const HUDModeEvent &, BSTEventSource<HUDModeEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    void UpdateRolloverSuppressed();
    float GetHoldDownTime() const;
    bool ShouldOpenQuickContainer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahPickRef);
    QuickContainerMode CalculateMode(const TESObjectREFR &arContainer) const;
    void UpdateInventoryInterface(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahContainerRef, bool aShouldHideList);
    void PopulateItemList(BSTSmallArray<InventoryItemDisplayData, 5> &arDataA);
    bool AddTempDroppedItems(TESObjectREFR &arContainer) const;
    void RemoveTempDroppedItems(TESObjectREFR &arContainer) const;
    void OnActivate();
    void OnTransfer();
    void BeforeOpeningAnotherMenu();
    void ResetQuickContainerModelData();
    void TakeSelectedItem();
    void TransferBestPowerArmorBattery(TESObjectREFR &arContainer);
    void NavigateUp();
    void NavigateDown();
    int GetMaxItemsToShow() const;
    int BottomIndex() const;
    bool ShowElipses() const;
    bool GetRolloverSuppressed() const;
    bool GetContainerMenuSuppressed(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahContainerRef) const;
    bool GetPipboyActive() const;
    BSTValueEventSource<QuickContainerStateEvent> QuickContainerState;
    BSTValueEventSource<RolloverSuppressedEvent> RolloverSuppressed;
    BSTValueEventSource<BlockPipboyOpeningEvent> BlockPipboyOpening;
    BSTValueEventSink<ViewCasterUpdateEvent> ViewCasterEvent;
    BSTValueEventSink<IsPipboyActiveEvent> IsPipboyActive;
    InventoryUserUIInterface InvInterface;
    HUDModes ValidHUDModes;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> OverridingMenusA;
    BSTOptional<float> LastRepeatTime;
    int TopItemIndex;
    int SelectedItemIndex;
    int TotalItemCount;
    int ExcludingMenusOpenCounter;
    bool RefreshContainerSize;
    bool ReceivedActivatePress;
    bool NextContainerActivated;
};
