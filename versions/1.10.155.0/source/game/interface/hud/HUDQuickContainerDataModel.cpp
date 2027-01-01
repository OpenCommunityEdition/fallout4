#include "bscore/bscoremath.inl"
#include "bscore/bscoremessage.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/newoverloads.inl"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/controlmap.h"
#include "bsdevices/usereventdefines.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessagequeue.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/ai/powerarmor.h"
#include "game/ai/processlists.h"
#include "game/ai/viewcaster.h"
#include "game/debug/overlay/hudmenuoverlay.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/hud/hudmodes.h"
#include "game/interface/hud/hudquickcontainerdatamodel.h"
#include "game/interface/hud/hudquickcontainerdatamodel.local.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "game/interface/menus/containermenu.h"
#include "game/interface/menus/containermenubase.h"
#include "game/interface/menus/multiactivatemenu.h"
#include "game/interface/uiutils.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/formcomponents/bgsopencloseform.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/workshop.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

extern SettingT<INISettingCollection> fKeyboardRepeatRate_G;
extern SettingT<INISettingCollection> fKeyboardRepeatDelay_G;
extern BGSDefaultObject CompanionDisableMenuTradeDO_SC;
extern SettingT<INISettingCollection> uQCInventorySortThreshold;
namespace ChestLooted { void NotifyOfChestLooted(BSPointerHandle<TESObjectREFR> ahContainer); }
namespace ItemSteal { void NotifyOfItemSteal(unsigned int auiCount); }
namespace HUDMode { const HUDModeType &QActivateTypeMode(); }
namespace InterfaceStrings { const BSFixedString &QContainerMenu(); }
namespace InterfaceStrings { const BSFixedString &QCookingMenu(); }
namespace InterfaceStrings { const BSFixedString &QCraftingMenu(); }
namespace InterfaceStrings { const BSFixedString &QExamineMenu(); }
namespace InterfaceStrings { const BSFixedString &QFavoritesMenu(); }
namespace InterfaceStrings { const BSFixedString &QPipboyMenu(); }
namespace InterfaceStrings { const BSFixedString &QPowerArmorModMenu(); }
namespace InterfaceStrings { const BSFixedString &QSitWaitMenu(); }
namespace InterfaceStrings { const BSFixedString &QSleepWaitMenu(); }
namespace PowerArmor { BGSKeyword *GetFurnitureKeyword(); }
namespace PowerArmor { bool ReferenceHasBattery(TESObjectREFR &arRef); }
namespace PowerArmor { bool QActorInPowerArmor(const Actor &arActor); }
namespace SendHUDMessage { void PopHudMode(const HUDModeType &arMode); }
namespace SendHUDMessage { void PushHudMode(const HUDModeType &arMode); }
namespace TESAudio { BGSSoundDescriptorForm *GetNoActivationSound(); }
namespace TESObjectREFR_Events { void RegisterForContainerChanged(BSTEventSink<TESContainerChangedEvent> *apSink); }
namespace TESObjectREFR_Events { void UnregisterForContainerChanged(BSTEventSink<TESContainerChangedEvent> *apSink); }
namespace UIUtils { void PlayMenuSound(const BGSSoundDescriptorForm *apSound, bool abPlay); }
namespace UIUtils { bool HasRequiredInventoryForCraftingMenu(TESObjectREFR *apWorkbench); }
namespace InventoryUserUIUtils { bool FindDroppedItemReference(TESObjectREFR &arContainer, const InventoryUserUIInterfaceEntry &arEntry, NiPointer<TESObjectREFR> &aspDroppedRef); }
namespace InventoryUserUIUtils { bool IsValidItem(const BGSInventoryItem &arItem, unsigned int auiStackID); }
namespace Workshop { TESObjectREFR *GetWorkshop(TESObjectREFR &arRef); }
namespace Workshop { void ToggleWorkshopMode(const Workshop::ContextData &arContext, TESObjectREFR *apWorkshop); }
namespace Workshop { bool IsWorkshopActi(const TESObjectREFR &arRef); }
void DisablePlayerInputForPowerArmor();
Actor *GetAsActor(TESForm *apForm);
const Actor *GetAsActor(const TESForm *apForm);
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;
namespace  { extern const BSFixedStringCS craft_SC; }
namespace  { extern const BSFixedStringCS enter_SC; }
namespace  { extern const BSFixedStringCS steal_SC; }
namespace  { extern const BSFixedStringCS take_SC; }
namespace  { extern const BSFixedStringCS talk_SC; }
namespace  { extern const BSFixedStringCS workshop_SC; }

SettingT<INISettingCollection> uQCInventorySortThreshold("uQCInventorySortThreshold:Interface", 15u);

QuickContainerStateData::QuickContainerStateData()
    : hContainerRef(BSUntypedPointerHandle<>::hNull), hInventoryRef(BSUntypedPointerHandle<>::hNull), SelectedClipIndex(-1),
      eMode(QuickContainerMode::LOOT), PerkButtonEnabled(false), IsNewContainer(false), AddedDroppedItems(false), IsLocked(false),
      ButtonAEnabled(false), ButtonXEnabled(false), RefreshContainerSize(false), ContainerActivated(false) {}

QuickContainerStateData::QuickContainerStateData(const QuickContainerStateData &arRHS)
    : ItemDataA(arRHS.ItemDataA), hContainerRef(arRHS.hContainerRef), hInventoryRef(arRHS.hInventoryRef), AButtonText(arRHS.AButtonText),
      ContainerName(arRHS.ContainerName), PerkButtonText(arRHS.PerkButtonText), SelectedClipIndex(arRHS.SelectedClipIndex), eMode(arRHS.eMode),
      PerkButtonEnabled(arRHS.PerkButtonEnabled), IsNewContainer(arRHS.IsNewContainer), AddedDroppedItems(arRHS.AddedDroppedItems),
      IsLocked(arRHS.IsLocked), ButtonAEnabled(arRHS.ButtonAEnabled), ButtonXEnabled(arRHS.ButtonXEnabled),
      RefreshContainerSize(arRHS.RefreshContainerSize), ContainerActivated(arRHS.ContainerActivated) {}

QuickContainerStateData &QuickContainerStateData::operator=(const QuickContainerStateData &arRHS) {
    if (this != &arRHS) {
        arRHS.ItemDataA.CopyTo(ItemDataA);
        hContainerRef = arRHS.hContainerRef;
        hInventoryRef = arRHS.hInventoryRef;
        AButtonText = arRHS.AButtonText;
        ContainerName = arRHS.ContainerName;
        PerkButtonText = arRHS.PerkButtonText;
        SelectedClipIndex = arRHS.SelectedClipIndex;
        eMode = arRHS.eMode;
        PerkButtonEnabled = arRHS.PerkButtonEnabled;
        IsNewContainer = arRHS.IsNewContainer;
        AddedDroppedItems = arRHS.AddedDroppedItems;
        IsLocked = arRHS.IsLocked;
        ButtonAEnabled = arRHS.ButtonAEnabled;
        ButtonXEnabled = arRHS.ButtonXEnabled;
        RefreshContainerSize = arRHS.RefreshContainerSize;
        ContainerActivated = arRHS.ContainerActivated;
    }
    return *this;
}

bool QuickContainerStateData::operator==(const QuickContainerStateData &arRHS) const {
    return hContainerRef == arRHS.hContainerRef && hInventoryRef == arRHS.hInventoryRef && AButtonText == arRHS.AButtonText &&
           ContainerName == arRHS.ContainerName && PerkButtonText == arRHS.PerkButtonText && SelectedClipIndex == arRHS.SelectedClipIndex &&
           eMode == arRHS.eMode && PerkButtonEnabled == arRHS.PerkButtonEnabled && IsNewContainer == arRHS.IsNewContainer &&
           AddedDroppedItems == arRHS.AddedDroppedItems && IsLocked == arRHS.IsLocked && ButtonAEnabled == arRHS.ButtonAEnabled &&
           ButtonXEnabled == arRHS.ButtonXEnabled && RefreshContainerSize == arRHS.RefreshContainerSize &&
           ContainerActivated == arRHS.ContainerActivated && UIUtils::ArraysEqual(ItemDataA, arRHS.ItemDataA);
}

bool QuickContainerStateData::IsPowerArmorMode() const {
    return eMode == QuickContainerMode::POWER_ARMOR || eMode == QuickContainerMode::STEALING_POWER_ARMOR;
}

bool QuickContainerStateData::IsStealingMode() const {
    return eMode == QuickContainerMode::STEALING || eMode == QuickContainerMode::STEALING_POWER_ARMOR;
}

bool QuickContainerStateData::CanNavigateList() const {
    return !ItemDataA.QEmpty();
}

bool QuickContainerStateData::IsBasicContainer() const {
    return eMode == QuickContainerMode::STEALING || eMode == QuickContainerMode::LOOT;
}

bool QuickContainerStateData::ShouldHideItemList() const {
    return eMode == QuickContainerMode::WORKSHOP || eMode == QuickContainerMode::CRAFTING;
}

namespace {

bool IsContainerLocked(const TESObjectREFR &arContainerRef) {
    const REFR_LOCK *plock = arContainerRef.GetExtraLock() ? arContainerRef.GetExtraLock()->pLock : arContainerRef.GetLock();
    return plock && plock->IsLocked();
}

const BSFixedStringCS &GetAButtonText(QuickContainerMode aeMode) {
    const BSFixedStringCS *preturn = nullptr;
    switch (aeMode) {
    case QuickContainerMode::LOOT:
        preturn = &take_SC;
        break;
    case QuickContainerMode::POWER_ARMOR:
    case QuickContainerMode::TURRET:
        preturn = &enter_SC;
        break;
    case QuickContainerMode::TEAMMATE:
        preturn = &talk_SC;
        break;
    case QuickContainerMode::WORKSHOP:
        preturn = &workshop_SC;
        break;
    case QuickContainerMode::CRAFTING:
        preturn = &craft_SC;
        break;
    case QuickContainerMode::STEALING:
    case QuickContainerMode::STEALING_POWER_ARMOR:
        preturn = &steal_SC;
        break;
    }
    return mustDeref(preturn);
}

void OpenContainer(TESObjectREFR &arContainer) {
    if (arContainer.GetObjectReference()->GetFormType() == CONT_ID) {
        BGSOpenCloseForm::OPEN_STATE currentOpenState = BGSOpenCloseForm::GetOpenState(&arContainer);
        switch (currentOpenState) {
        case BGSOpenCloseForm::OBJECT_CLOSING:
            arContainer.QExtra().SetOpenCloseActivateRef(arContainer.GetHandle());
            break;
        case BGSOpenCloseForm::OBJECT_CLOSED:
            BGSOpenCloseForm::SetOpenState(&arContainer, true, false);
            break;
        }
    }
}

void CloseContainer(TESObjectREFR &arContainer) {
    TESFurniture *pfurn = arContainer.IsFurniture() ? static_cast<TESFurniture *>(arContainer.GetObjectReference()) : nullptr;
    if (arContainer.GetObjectReference()->GetFormType() == CONT_ID) {
        BGSOpenCloseForm::OPEN_STATE currentOpenState = BGSOpenCloseForm::GetOpenState(&arContainer);
        switch (currentOpenState) {
        case BGSOpenCloseForm::OBJECT_OPENING:
            arContainer.QExtra().SetOpenCloseActivateRef(arContainer.GetHandle());
            break;
        case BGSOpenCloseForm::OBJECT_OPEN:
            BGSOpenCloseForm::SetOpenState(&arContainer, false, false);
            break;
        }
    } else if (pfurn && (pfurn->HasKeyword(PowerArmor::GetFurnitureKeyword(), nullptr) ||
                         (pfurn->IsWorkbench(nullptr) && pfurn->QWorkbenchType() == WorkbenchData::POWER_ARMOR_MOD))) {
        pPlayer->ReenableInputForPlayer();
    }
}

// Looks for the battery with the most charge, and stops when it has found a full one.
HealthiestBatteryCollector::HealthiestBatteryCollector()
    : pBestObj(nullptr), uiBestStackID(0), pCurrItem(nullptr), fBestHealth(0.0f), uiStackID(0) {}

BSContainer::ForEachResult HealthiestBatteryCollector::operator()(const BGSInventoryItem &arItem) {
    pCurrItem = &arItem;
    uiStackID = 0;
    arItem.ForEachStack(*this);
    if (fBestHealth < PowerArmor::fNewBatteryCapacity.Float())
        return BSContainer::Continue;
    return BSContainer::Stop;
}

BSContainer::ForEachResult HealthiestBatteryCollector::operator()(const BGSInventoryItem::Stack &arStack) {
    if (PowerArmor::IsPowerArmorBattery(pCurrItem->QObject())) {
        float fcurHealth = arStack.QExtra().GetHealthPerc();
        if (fcurHealth < 0.0f)
            fcurHealth = PowerArmor::fNewBatteryCapacity.Float();
        if (fcurHealth > fBestHealth) {
            pBestObj = pCurrItem->QObject();
            fBestHealth = fcurHealth;
            uiBestStackID = uiStackID;
        }
    }
    ++uiStackID;
    if (fBestHealth < PowerArmor::fNewBatteryCapacity.Float())
        return BSContainer::Continue;
    return BSContainer::Stop;
}

}  // namespace

HUDQuickContainerDataModel::HUDQuickContainerDataModel()
    : RolloverSuppressed(false), BlockPipboyOpening(false), ValidHUDModes(nsHUDModes::QActivatePromptModesA()), TopItemIndex(0),
      SelectedItemIndex(0), TotalItemCount(0), ExcludingMenusOpenCounter(0), RefreshContainerSize(false), ReceivedActivatePress(false),
      NextContainerActivated(false) {
    UI::QInstance().BSTEventSource<MenuOpenCloseEvent>::RegisterSink(this);
    BSTGlobalEvent::RegisterSink<HUDModeEvent>(this);
    BSTGlobalEvent::RegisterSink<OpenContainerMenuEventData>(this);
    TESObjectREFR_Events::RegisterForContainerChanged(this);
    BSTGlobalEvent::RegisterSink<ClearQuickContainerEvent>(this);
    UI::QInstance().BSTEventSource<MenuModeChangeEvent>::RegisterSink(this);

    OverridingMenusA.Add(InterfaceStrings::QContainerMenu());
    OverridingMenusA.Add(InterfaceStrings::QExamineMenu());
    OverridingMenusA.Add(InterfaceStrings::QCraftingMenu());
    OverridingMenusA.Add(InterfaceStrings::QPowerArmorModMenu());
    OverridingMenusA.Add(InterfaceStrings::QCookingMenu());
    OverridingMenusA.Add(InterfaceStrings::QFavoritesMenu());
    OverridingMenusA.Add(InterfaceStrings::QPipboyMenu());
    OverridingMenusA.Add(InterfaceStrings::QSleepWaitMenu());
}

HUDQuickContainerDataModel::~HUDQuickContainerDataModel() {
    if (ControlMap::QInitialized() && QuickContainerState.QHasValue()) {
        ControlMap::QInstance().PopInputContext(UserEvents::ICI_QUICKCONTAINERMENU);
        if (QuickContainerState.QValue().HasPerkButton())
            ControlMap::QInstance().PopInputContext(UserEvents::ICI_QUICKCONTAINERMENU_PERK);
    }

    UI::QInstance().BSTEventSource<MenuModeChangeEvent>::UnregisterSink(this);
    BSTGlobalEvent::UnregisterSink<ClearQuickContainerEvent>(this);
    TESObjectREFR_Events::UnregisterForContainerChanged(this);
    BSTGlobalEvent::UnregisterSink<OpenContainerMenuEventData>(this);
    BSTGlobalEvent::UnregisterSink<HUDModeEvent>(this);
    UI::QInstance().BSTEventSource<MenuOpenCloseEvent>::UnregisterSink(this);
}

void HUDQuickContainerDataModel::UpdateHUDModel() {
    AutoMemContext tempMemContext35(MC_UI_SYSTEM, true, BS_FILE, 420);

    UI_DEBUG_CALCULATION(userEventActivationEnabled, [&]() {
        return BSInputEnableManager::QInstance().UserEventEnabled(UserEvents::UEF_ACTIVATE | UserEvents::UEF_MENU);
    });

    auto copyPickRefEvent = ViewCasterEvent.CopyEventData(CopyEventDataAction::CLEAR_EVENT_RECEIVED_FLAG);
    UI_DEBUG_CALCULATION(hviewCasterActivateRef, [&]() {
        return copyPickRefEvent.QHasValue() ? copyPickRefEvent.QValue().QCurrentVCData().hActivatePickRef : BSUntypedPointerHandle<>::hNull;
    });

    // The container of an ash pile is the actor that it was.
    auto getNextContainerRef = [&]() -> BSPointerHandle<TESObjectREFR> {
        BSPointerHandle<TESObjectREFR> hnextRef(hviewCasterActivateRef());
        TESObjectREFRPtr spcontainer(hnextRef);
        if (!spcontainer)
            hnextRef = BSUntypedPointerHandle<>::hNull;
        else if (TESObjectREFR::IsAshPile(*spcontainer) && spcontainer->QExtra().GetAshPileRef() != 0)
            hnextRef = spcontainer->QExtra().GetAshPileRef();
        return hnextRef;
    };
    UI_DEBUG_CALCULATION(nextContainerRef, [&]() { return getNextContainerRef(); });

    // A workbench shows what is in its workshop.
    auto getNextInventoryRef = [&]() -> BSPointerHandle<TESObjectREFR> {
        BSPointerHandle<TESObjectREFR> hnextRef(nextContainerRef());
        TESObjectREFRPtr spcontainer(hnextRef);
        if (spcontainer->GetObjectReference()->GetFormType() == FURN_ID) {
            TESObjectREFR *pworkshop = Workshop::GetWorkshop(*spcontainer);
            if (pworkshop && !pworkshop->IsActivationBlocked()) {
                const TESFurniture *pfurn = static_cast<const TESFurniture *>(spcontainer->GetObjectReference());
                if (pfurn && pfurn->IsWorkbench(nullptr))
                    hnextRef = pworkshop->GetHandle();
            }
        }
        return hnextRef;
    };
    UI_DEBUG_CALCULATION(nextInventoryRef, [&]() { return getNextInventoryRef(); });

    UI_DEBUG_CALCULATION(spnextContainer, [&]() { return TESObjectREFRPtr(nextContainerRef()); });
    UI_DEBUG_CALCULATION(rolloverSuppressed, [&]() -> bool { return RolloverSuppressed.QValue(); });
    UI_DEBUG_CALCULATION(nextShowQuickContainer, [&]() {
        return spnextContainer() != nullptr && !rolloverSuppressed() && ShouldOpenQuickContainer(nextContainerRef());
    });
    UI_DEBUG_CALCULATION(showingQuickContainer, [&]() { return QuickContainerState.QHasValue(); });
    UI_DEBUG_CALCULATION(currentState, [&]() { return QuickContainerState.QValue(); });
    UI_DEBUG_CALCULATION(currentContainerRef, [&]() { return currentState().hContainerRef; });
    UI_DEBUG_CALCULATION(containerRefChanged, [&]() { return currentContainerRef() != nextContainerRef(); });
    UI_DEBUG_CALCULATION(currentInventoryRef, [&]() { return currentState().hInventoryRef; });
    UI_DEBUG_CALCULATION(inventoryRefChanged, [&]() { return nextInventoryRef() != currentInventoryRef(); });
    UI_DEBUG_CALCULATION(spcurrentContainer, [&]() { return TESObjectREFRPtr(currentContainerRef()); });
    UI_DEBUG_CALCULATION(currentShowPerkButton, [&]() { return showingQuickContainer() && currentState().HasPerkButton(); });
    UI_DEBUG_CALCULATION(showQuickContainerChanged, [&]() { return showingQuickContainer() != nextShowQuickContainer(); });

    MultiActivateManager::ButtonsDataArray multiActivateButtonsA;
    MultiActivateManager::QInstance().CopyOutButtonDataArray(multiActivateButtonsA);
    UI_DEBUG_CALCULATION(numMultiActivateButtons, [&]() { return multiActivateButtonsA.QSize(); });
    UI_DEBUG_CALCULATION(sitWaitMenuOpen, [&]() { return UI::QInstance().GetMenuOpen(InterfaceStrings::QSitWaitMenu()); });
    UI_DEBUG_CALCULATION(nextShowPerkButton, [&]() { return nextShowQuickContainer() && numMultiActivateButtons() == 2 && !sitWaitMenuOpen(); });
    UI_DEBUG_CALCULATION(perkButtonInfo, [&]() { return multiActivateButtonsA[MultiActivateManager::BTN_SECONDARYACTIVATE]; });
    UI_DEBUG_CALCULATION(perkButtonText, [&]() { return perkButtonInfo().TextStr.QString(); });
    UI_DEBUG_CALCULATION(perkButtonEnabled, [&]() { return userEventActivationEnabled() && perkButtonInfo().IsEnabled; });

    UI_DEBUG_CALCULATION(refreshQuickContainer, [&]() {
        return showQuickContainerChanged() ||
               (showingQuickContainer() && nextShowQuickContainer() && (containerRefChanged() || inventoryRefChanged()));
    });

    if (refreshQuickContainer())
        ResetQuickContainerModelData();

    if (refreshQuickContainer() && showingQuickContainer() && spcurrentContainer() != nullptr)
        CloseContainer(*spcurrentContainer());

    if (refreshQuickContainer() && nextShowQuickContainer()) {
        SendHUDMessage::PushHudMode(HUDMode::QActivateTypeMode());
        ControlMap::QInstance().PushInputContext(UserEvents::ICI_QUICKCONTAINERMENU);
        UI::QInstance().OnEnterExitItemMenu(true);
    }

    UI_DEBUG_CALCULATION(showPerkButtonChanged, [&]() { return currentShowPerkButton() != nextShowPerkButton(); });
    UI_DEBUG_CALCULATION(updatePerkButtonInput, [&]() { return refreshQuickContainer() ? nextShowPerkButton() : showPerkButtonChanged(); });
    if (updatePerkButtonInput())
        ControlMap::QInstance().SetInputContext(UserEvents::ICI_QUICKCONTAINERMENU_PERK, nextShowPerkButton());

    bool stateChanged = false;
    if (nextShowQuickContainer()) {
        QuickContainerStateData nextQuickContainerData;

        UI_DEBUG_CALCULATION(nextQuickContainerMode, [&]() { return CalculateMode(*spnextContainer()); });
        UI_DEBUG_CALCULATION(AButtonText, [&]() { return BSFixedStringCS(GetAButtonText(nextQuickContainerMode())); });
        UI_DEBUG_CALCULATION(isLocked, [&]() { return IsContainerLocked(*spnextContainer()); });
        UI_DEBUG_CALCULATION(nextContainerName, [&]() { return spnextContainer()->GetDisplayFullName(); });
        UI_DEBUG_CALCULATION(addedToNextContainer, [&]() { return AddTempDroppedItems(*spnextContainer()); });
        UI_DEBUG_CALCULATION(addedDroppedItems, [&]() { return currentState().AddedDroppedItems; });
        UI_DEBUG_CALCULATION(nextAddedDroppedItems, [&]() {
            return refreshQuickContainer() ? addedToNextContainer() : showingQuickContainer() && addedDroppedItems();
        });

        auto getCannotUseDueToCombat = [&]() -> bool {
            UI_DEBUG_CALCULATION(playerInCombat, [&]() { return pPlayer->IsInCombat(); });
            UI_DEBUG_CALCULATION(isFurniture, [&]() { return spnextContainer() != nullptr && spnextContainer()->IsFurniture(); });
            return playerInCombat() && isFurniture() && !TESFurniture::CanUseForCombat(*spnextContainer());
        };
        UI_DEBUG_CALCULATION(cannotUseDueToCombat, [&]() { return getCannotUseDueToCombat(); });

        auto getAButtonEnabled = [&userEventActivationEnabled, &spnextContainer, &cannotUseDueToCombat, &nextQuickContainerMode,
                                  &nextQuickContainerData]() -> bool {
            bool enabled = userEventActivationEnabled();
            if (enabled) {
                switch (nextQuickContainerMode()) {
                case QuickContainerMode::LOOT:
                case QuickContainerMode::STEALING:
                    enabled = !nextQuickContainerData.ItemDataA.QEmpty();
                    break;
                case QuickContainerMode::CRAFTING:
                    enabled = UIUtils::HasRequiredInventoryForCraftingMenu(spnextContainer()) && !PowerArmor::QActorInPowerArmor(*pPlayer) &&
                              !cannotUseDueToCombat();
                    break;
                case QuickContainerMode::POWER_ARMOR:
                case QuickContainerMode::TURRET:
                case QuickContainerMode::WORKSHOP:
                case QuickContainerMode::STEALING_POWER_ARMOR:
                    enabled = !spnextContainer()->IsActivationBlocked();
                    break;
                }
            }
            return enabled;
        };
        UI_DEBUG_CALCULATION(nextAButtonEnabled, [&]() { return getAButtonEnabled(); });

        nextQuickContainerData.hContainerRef = nextContainerRef();
        nextQuickContainerData.hInventoryRef = nextInventoryRef();
        nextQuickContainerData.AddedDroppedItems = nextAddedDroppedItems();
        nextQuickContainerData.eMode = nextQuickContainerMode();
        UpdateInventoryInterface(nextQuickContainerData.hInventoryRef, nextQuickContainerData.ShouldHideItemList());
        PopulateItemList(nextQuickContainerData.ItemDataA);
        nextQuickContainerData.ContainerName << nextContainerName();
        nextQuickContainerData.AButtonText = AButtonText();
        nextQuickContainerData.IsNewContainer = refreshQuickContainer();
        nextQuickContainerData.IsLocked = isLocked();
        if (nextShowPerkButton()) {
            nextQuickContainerData.PerkButtonText << perkButtonText();
            nextQuickContainerData.PerkButtonEnabled = perkButtonEnabled();
        }
        nextQuickContainerData.ButtonAEnabled = nextAButtonEnabled();
        nextQuickContainerData.ButtonXEnabled = userEventActivationEnabled();
        UI_DEBUG_CALCULATION(nextSelectedClipIndex, [&]() {
            return nextQuickContainerData.CanNavigateList() && userEventActivationEnabled() ? SelectedItemIndex - TopItemIndex : -1;
        });
        nextQuickContainerData.SelectedClipIndex = nextSelectedClipIndex();

        auto getNextContainerActivated = [&]() -> bool {
            const bool activated = !refreshQuickContainer() && ((showingQuickContainer() && currentState().ContainerActivated) || NextContainerActivated);
            NextContainerActivated = false;
            return activated;
        };
        UI_DEBUG_CALCULATION(nextContainerActivated, [&]() { return getNextContainerActivated(); });
        nextQuickContainerData.ContainerActivated = nextContainerActivated();

        UI_DEBUG_CALCULATION(containerSizeGrew, [&]() {
            return showingQuickContainer() && currentState().ItemDataA.QSize() < nextQuickContainerData.ItemDataA.QSize();
        });
        UI_DEBUG_CALCULATION(refreshContainerSize, [&]() { return RefreshContainerSize || containerSizeGrew(); });
        nextQuickContainerData.RefreshContainerSize = refreshContainerSize();
        RefreshContainerSize = false;

        stateChanged = ConditionalSetValue(QuickContainerState, nextQuickContainerData, SET_VALUE_IF_DIFFERENT);
    } else {
        stateChanged = ConditionalClearValue(QuickContainerState, CLEAR_VALUE_IF_HAS_VALUE);
    }

    if (stateChanged || spnextContainer() != nullptr)
        SendDebugLogEvent();
}

void HUDQuickContainerDataModel::UpdateInventoryInterface(BSPointerHandle<TESObjectREFR> ahContainerRef, bool aShouldHideList) {
    if (InvInterface.QInventoryRef() != ahContainerRef) {
        InvInterface.SetInventoryRef(ahContainerRef);
        InvInterface.QueueListUpdate();
    }

    if (InvInterface.QNeedsUpdate() && !aShouldHideList) {
        // Many items are not sorted by category: that would take too long.
        TESObjectREFRPtr spcontainerRef(ahContainerRef);
        InventoryUserUIUtils::ItemSorter sorter(spcontainerRef && spcontainerRef->GetInventoryItemCount() < uQCInventorySortThreshold.UInt());
        auto validationFunctor = [](const BGSInventoryItem &arItem, unsigned int auiStackID) -> bool {
            return InventoryUserUIUtils::IsValidItem(arItem, auiStackID) || TESContainer::IsGold(arItem.QObject());
        };
        InvInterface.UpdateInventory_Full(validationFunctor, sorter);
    }
}

void HUDQuickContainerDataModel::PopulateItemList(BSTSmallArray<InventoryItemDisplayData, 5> &arDataA) {
    TESObjectREFRPtr spcontainer(InvInterface.QInventoryRef());
    if (spcontainer) {
        if (IsContainerLocked(*spcontainer)) {
            arDataA.Add(InventoryItemDisplayData("$LockedContainer"));
        } else {
            BSScrapArray<const InventoryUserUIInterfaceEntry *> entriesA;
            auto addEntryFunctor = [&](const InventoryUserUIInterfaceEntry &arEntry) -> BSContainer::ForEachResult {
                if (BGSInventoryInterface::IsValidHandle(arEntry.QInvHandle()))
                    entriesA.Add(&arEntry);
                return BSContainer::Continue;
            };
            InvInterface.ForEachEntry(addEntryFunctor);

            TotalItemCount = entriesA.QSize();
            if (TotalItemCount > 5)
                BSClamp(TopItemIndex, 0, TotalItemCount - 5);
            else
                TopItemIndex = 0;

            const int numEntriesToDisplay = GetMaxItemsToShow();
            BSClamp(SelectedItemIndex, 0, BottomIndex());

            for (int i = 0; i < numEntriesToDisplay; ++i) {
                InventoryUserUIInterfaceEntry rentry = *entriesA[TopItemIndex + i];
                arDataA.Add(InventoryItemDisplayData(InvInterface.QInventoryRef(), rentry));
            }

            if (ShowElipses())
                arDataA.Add(InventoryItemDisplayData("..."));
        }
    }
}

bool HUDQuickContainerDataModel::AddTempDroppedItems(TESObjectREFR &arContainer) const {
    bool addedTempItem = false;
    auto addTempItemsFunctor = [&](TESObjectREFR &arRef) -> BSContainer::ForEachResult {
        if (ExtraDataList::GetIsPlayableDroppedWeapon(arRef) && !arRef.GetDisabledOrDeleted()) {
            BGSInventoryItem newItem(arRef.GetObjectReference(), &arRef.QExtra(), 1);
            arContainer.AddTemporaryInventoryItem(newItem);
            addedTempItem = true;
        }
        return BSContainer::Continue;
    };
    arContainer.QExtra().ForEachDroppedItem(addTempItemsFunctor);
    return addedTempItem;
}

void HUDQuickContainerDataModel::RemoveTempDroppedItems(TESObjectREFR &arContainer) const {
    arContainer.RemoveTemporaryInventoryItems();
}

QuickContainerMode HUDQuickContainerDataModel::CalculateMode(const TESObjectREFR &arContainer) const {
    QuickContainerMode outMode = QuickContainerMode::LOOT;
    const Actor *pactor = GetAsActor(&arContainer);
    if (Workshop::IsWorkshopActi(arContainer)) {
        outMode = QuickContainerMode::WORKSHOP;
    } else if (arContainer.IsFurniture()) {
        TESFurniture *pfurn = static_cast<TESFurniture *>(arContainer.GetObjectReference());
        if (pfurn->HasKeyword(PowerArmor::GetFurnitureKeyword(), nullptr)) {
            outMode = !arContainer.IsAnOwner(pPlayer, true, false) ? QuickContainerMode::STEALING_POWER_ARMOR : QuickContainerMode::POWER_ARMOR;
        } else {
            if (pfurn->IsWorkbench(nullptr) || pfurn->QWorkbenchType() == WorkbenchData::POWER_ARMOR_MOD)
                outMode = QuickContainerMode::CRAFTING;
            else
                outMode = QuickContainerMode::TURRET;
        }
    } else if (pactor) {
        if (pactor->IsPlayerTeammate())
            outMode = QuickContainerMode::TEAMMATE;
    } else if (!arContainer.IsAnOwner(pPlayer, true, false) && !arContainer.QExtra().GetOwnedNoCrime()) {
        outMode = QuickContainerMode::STEALING;
    }
    return outMode;
}

BSEventNotifyControl HUDQuickContainerDataModel::ProcessEvent(const MenuOpenCloseEvent &arEvent, BSTEventSource<MenuOpenCloseEvent> *) {
    if (Find(OverridingMenusA, arEvent.QMenuName()) != 0xFFFFFFFF) {
        if (arEvent.QMenuClosing()) {
            --ExcludingMenusOpenCounter;
            RefreshContainerSize = true;
        } else {
            ++ExcludingMenusOpenCounter;
        }
        UpdateRolloverSuppressed();
    }
    return Continue;
}

BSEventNotifyControl HUDQuickContainerDataModel::ProcessEvent(const HUDModeEvent &arEvent, BSTEventSource<HUDModeEvent> *) {
    ValidHUDModes.OnHUDModesChanged(mustDeref(arEvent.pCurrentHUDModes));
    UpdateRolloverSuppressed();
    return Continue;
}

BSEventNotifyControl HUDQuickContainerDataModel::ProcessEvent(const OpenContainerMenuEventData &arEvent,
                                                              BSTEventSource<OpenContainerMenuEventData> *) {
    const bool canOpenMenu = !GetPipboyActive() && !GetContainerMenuSuppressed(arEvent.hContainerRef) &&
                             !UIMessageQueue::QInstance().HasMessage(InterfaceStrings::QContainerMenu(), UIMT_SHOW);
    if (canOpenMenu) {
        AutoMemContext tempMemContext37(MC_UI_SYSTEM, true, BS_FILE, 883);
        if (UIMessageQueue::QInitialized()) {
            std::unique_ptr<OpenContainerMenuMessage> pdata(new OpenContainerMenuMessage(arEvent));
            UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QContainerMenu(), UIMT_SHOW, pdata);
        }
    }
    return Continue;
}

BSEventNotifyControl HUDQuickContainerDataModel::ProcessEvent(const TESContainerChangedEvent &arEvent, BSTEventSource<TESContainerChangedEvent> *) {
    BSAutoLock<BSSpinLock> lock(QuickContainerState.QDataLock());
    if (QuickContainerState.QHasValue()) {
        TESObjectREFRPtr spinventory(InvInterface.QInventoryRef());
        if (spinventory) {
            const unsigned int inventoryFormID = spinventory->GetFormID();
            const unsigned int playerFormID = pPlayer->GetFormID();
            if (arEvent.uiOldContainerFormID == inventoryFormID || arEvent.uiNewContainerFormID == inventoryFormID ||
                arEvent.uiOldContainerFormID == playerFormID || arEvent.uiNewContainerFormID == playerFormID)
                InvInterface.QueueListUpdate();
        }
    }
    return Continue;
}

BSEventNotifyControl HUDQuickContainerDataModel::ProcessEvent(const ClearQuickContainerEvent &, BSTEventSource<ClearQuickContainerEvent> *) {
    BSAutoLock<BSSpinLock> lock(QuickContainerState.QDataLock());
    ResetQuickContainerModelData();
    QuickContainerState.ClearValue();
    return Continue;
}

BSEventNotifyControl HUDQuickContainerDataModel::ProcessEvent(const MenuModeChangeEvent &arEvent, BSTEventSource<MenuModeChangeEvent> *) {
    if (arEvent.QExitingMenuMode())
        BSTGlobalEvent::Notify(QuickContainerStateRequiresUpdate());
    return Continue;
}

void HUDQuickContainerDataModel::UpdateRolloverSuppressed() {
    RolloverSuppressed.SetValueIfDifferent(ExcludingMenusOpenCounter > 0 || !ValidHUDModes.QCanBeVisible());
}

bool HUDQuickContainerDataModel::ShouldOpenQuickContainer(BSPointerHandle<TESObjectREFR> ahPickRef) {
    UI_DEBUG_CALCULATION(sppickRef, [&]() { return TESObjectREFRPtr(ahPickRef); });
    UI_DEBUG_CALCULATION(playerIsGrabbing, [&]() { return pPlayer->QGrabType() == PlayerCharacter::GRAB_NORMAL; });
    UI_DEBUG_CALCULATION(canBeVisible, [&]() { return ValidHUDModes.QCanBeVisible(); });
    UI_DEBUG_CALCULATION(hasContainer, [&]() { return sppickRef()->HasContainer() != nullptr; });
    UI_DEBUG_CALCULATION(inIronSights, [&]() { return pPlayer->GetInIronSights(); });
    UI_DEBUG_CALCULATION(useCommandModeInstead, [&]() {
        return pPlayer->GetActorDoingPlayerCommand() != nullptr && !pPlayer->CloseEnoughForPlayerToActivate(sppickRef());
    });
    UI_DEBUG_CALCULATION(isBusyPowerArmor, [&]() {
        return sppickRef()->HasKeyword(PowerArmor::GetFurnitureKeyword(), nullptr) && sppickRef()->HasUsersOtherThan(pPlayer, false);
    });
    UI_DEBUG_CALCULATION(rolloverSuppressed, [&]() -> bool { return RolloverSuppressed.QValue(); });

    // Workbenches for power armor open even when their activation is blocked.
    UI_DEBUG_CALCULATION(isFurniture, [&]() { return sppickRef()->IsFurniture(); });
    auto getIsPowerArmorWorkBench = [&]() -> bool {
        TESFurniture &rfurn = mustDeref(static_cast<TESFurniture *>(sppickRef()->GetObjectReference()));
        return rfurn.IsWorkbench(nullptr) && rfurn.QWorkbenchType() == WorkbenchData::POWER_ARMOR_MOD;
    };
    UI_DEBUG_CALCULATION(isPowerArmorWorkbench, [&]() { return isFurniture() && getIsPowerArmorWorkBench(); });
    UI_DEBUG_CALCULATION(isActivationBlocked, [&]() { return sppickRef()->IsActivationBlocked() && !isPowerArmorWorkbench(); });
    UI_DEBUG_CALCULATION(isDestroyed, [&]() { return sppickRef()->GetDestroyed(); });
    UI_DEBUG_CALCULATION(isActivateParentOnly, [&]() { return sppickRef()->QExtra().IsActivateParentOnly(); });

    UI_DEBUG_CALCULATION(pipboyActive, [&]() { return GetPipboyActive(); });
    UI_DEBUG_CALCULATION(excludingMenuGoingToShow, [&]() { return UIMessageQueue::QInstance().HasMessage(OverridingMenusA, UIMT_SHOW); });

    // The perk button needs exactly two choices.
    UI_DEBUG_CALCULATION(multiActivateMenuActive, [&]() { return MultiActivateManager::QInstance().QActive(); });
    UI_DEBUG_CALCULATION(usePerkButton, [&]() { return MultiActivateManager::QInstance().QActiveButtons() == 2; });

    UI_DEBUG_CALCULATION(suppressQuickContainer, [&]() {
        return inIronSights() || playerIsGrabbing() || useCommandModeInstead() || isBusyPowerArmor() || rolloverSuppressed() ||
               isActivationBlocked() || isDestroyed() || isActivateParentOnly() || pipboyActive() || excludingMenuGoingToShow();
    });

    UI_DEBUG_CALCULATION(etype, [&]() { return sppickRef()->GetObjectReference()->GetFormType(); });
    auto getPassesFormTypeTest = [&]() -> bool {
        bool passes = true;
        switch (etype()) {
        case CONT_ID:
            passes = !IsContainerLocked(*sppickRef());
            break;
        case NPC__ID: {
            Actor *pactor = sppickRef()->IsActor();
            BGSKeyword *pdisableTradeKeyword = BSBetaDyncast<BGSKeyword *>(CompanionDisableMenuTradeDO_SC.QForm());
            UI_DEBUG_CALCULATION(actorIsDead, [&]() { return pactor->IsDead(true); });
            UI_DEBUG_CALCULATION(bdisableTrade, [&]() {
                return pactor != nullptr && pdisableTradeKeyword != nullptr && pactor->HasKeyword(pdisableTradeKeyword, pactor->GetInstanceData());
            });
            passes = !bdisableTrade() && (pactor == nullptr || actorIsDead());
            break;
        }
        case TERM_ID:
            passes = false;
            break;
        }
        return passes;
    };
    UI_DEBUG_CALCULATION(passesFormTypeTest, [&]() { return getPassesFormTypeTest(); });

    UI_DEBUG_CALCULATION(showQuickContainer, [&]() {
        return sppickRef() != nullptr && canBeVisible() && hasContainer() && !suppressQuickContainer() &&
               (!multiActivateMenuActive() || usePerkButton()) && passesFormTypeTest();
    });
    return showQuickContainer();
}

void HUDQuickContainerDataModel::TakeSelectedItem() {
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);

    const QuickContainerStateData &rstate = QuickContainerState.QValue();
    TESObjectREFRPtr spcontainer(rstate.hContainerRef);
    if (spcontainer && InvInterface.QNumEntries() > 0 && SelectedItemIndex >= 0) {
        const bool isStealingMode = rstate.IsStealingMode();
        Actor *pcontActor = spcontainer->IsActor();
        TESForm *powner = pcontActor ? spcontainer->GetObjectReference() : spcontainer->GetOwner();
        InventoryUserUIInterfaceEntry &rselItem = InvInterface.GetEntry(SelectedItemIndex);
        TESBoundObject *pobj = BGSInventoryInterface::QInstance().GetObjectA(rselItem.QInvHandle());

        if (!rstate.ContainerActivated && !NextContainerActivated) {
            pPlayer->ActivateReference(spcontainer);
            NextContainerActivated = true;
        }

        if (pobj) {
            const bool isFeaturedItem = rselItem.GetIsFeaturedItem();
            unsigned int uiValueStolenFromContainer = 0;
            NiPointer<TESObjectREFR> spdroppedRef;
            if (rstate.AddedDroppedItems && InventoryUserUIUtils::FindDroppedItemReference(*spcontainer, rselItem, spdroppedRef)) {
                TESObjectREFR::RemoveItemData data(pobj, 1, IRR_NONE, UINT_MAX, nullptr, nullptr, nullptr);
                unsigned int uicount = 0;
                rselItem.ForEachEntryStack([&](const BGSInventoryItem::Stack &arStack, unsigned int auiStackID) -> BSContainer::ForEachResult {
                    uicount += arStack.QCount();
                    data.StackDataA.Add(auiStackID);
                    return BSContainer::Continue;
                });
                if (uicount) {
                    pPlayer->PickUpObject(spdroppedRef, uicount, true);
                    data.iNumber = uicount;
                    spcontainer->RemoveItem(data);
                }
            } else {
                AQUIRE_TYPE etype = AQUIRE_TYPE_CONTAINER;
                if (isStealingMode)
                    etype = AQUIRE_TYPE_STEAL;
                else if (pcontActor)
                    etype = AQUIRE_TYPE_DEADBODY;
                pPlayer->AddPlayerAddItemEvent(pobj, powner, spcontainer, etype);
                ChestLooted::NotifyOfChestLooted(spcontainer->GetHandle());

                TESObjectREFR::RemoveItemData data(pobj, rselItem.GetEntryCount(), IRR_STORE_IN_CONTAINER, UINT_MAX, pPlayer, nullptr, nullptr);
                rselItem.ForEachEntryStack([&](const BGSInventoryItem::Stack &, unsigned int auiStackID) -> BSContainer::ForEachResult {
                    data.StackDataA.Add(auiStackID);
                    return BSContainer::Continue;
                });
                if (isStealingMode) {
                    uiValueStolenFromContainer =
                        BSMAX(BGSInventoryInterface::QInstance().GetStealValue(rselItem.QInvHandle(), rselItem.QStackID(0), spcontainer,
                                                                               data.iNumber, pcontActor != nullptr), 1u);
                    ItemSteal::NotifyOfItemSteal(data.iNumber);
                }
                spcontainer->RemoveItem(data);
                pobj->HandleRemoveItemFromContainer(spcontainer);
                pPlayer->PlayPickUpSound(pobj, true, false);
            }

            if (isStealingMode && uiValueStolenFromContainer)
                pPlayer->StealAlarm(spcontainer, nullptr, 0, uiValueStolenFromContainer, spcontainer->GetOwner(), true);
        }

        if (InvInterface.QNumEntries() <= 1)
            CloseContainer(*spcontainer);
    }
}

void DisablePlayerInputForPowerArmor() {
    pPlayer->DisableInputForPlayer("PowerArmorQuickContainerMenu", 0x924);
}

void HUDQuickContainerDataModel::TransferBestPowerArmorBattery(TESObjectREFR &arContainer) {
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);

    HealthiestBatteryCollector collectBatteries;
    pPlayer->ForEachInventoryItem(collectBatteries, true);
    if (collectBatteries.pBestObj) {
        pPlayer->AddPlayerRemoveItemEvent(collectBatteries.pBestObj, pPlayer, &arContainer, REMOVE_TYPE_PUT_IN_CONTAINER);

        TESObjectREFR::RemoveItemData data(collectBatteries.pBestObj, 1, IRR_STORE_IN_CONTAINER, collectBatteries.uiBestStackID, &arContainer,
                                           nullptr, nullptr);
        pPlayer->RemoveItem(data);
        collectBatteries.pBestObj->HandleRemoveItemFromContainer(pPlayer);

        BSTSmartPointer<const ExtraDataList> spemptyExtra;
        PowerArmor::HandleItemTransfer(arContainer, *collectBatteries.pBestObj, false, spemptyExtra);
        DisablePlayerInputForPowerArmor();
    }
}

void HUDQuickContainerDataModel::ProcessInputEventQueue(const InputEvent *apQueueHead) {
    BlockPipboyOpening.SetValueIfDifferent(false);

    for (const InputEvent *pcurrEvent = apQueueHead; pcurrEvent; pcurrEvent = pcurrEvent->QNext())
        HandleInputEvent(pcurrEvent);
}

bool HUDQuickContainerDataModel::ShouldHandleEvent(const InputEvent *apEvent) {
    return QuickContainerState.QHasValue() && !GetPipboyActive() &&
           BSInputEnableManager::QInstance().UserEventEnabled(UserEvents::UEF_ACTIVATE) && !UI::QInstance().QMenuMode() &&
           (apEvent->QUserEvent() == UserEvents::QQCTakeItem() || apEvent->QUserEvent() == UserEvents::QQCOpenTransferMenu() ||
            (QuickContainerState.QValue().CanNavigateList() && apEvent->QUserEvent() == UserEvents::QQuickContainerUp()) ||
            (QuickContainerState.QValue().CanNavigateList() && apEvent->QUserEvent() == UserEvents::QQuickContainerDown()) ||
            apEvent->QUserEvent() == UserEvents::QQuickContainerPerk());
}

void HUDQuickContainerDataModel::HandleEvent(const ButtonEvent *apEvent) {
    if (apEvent->QUserEvent() == UserEvents::QQCTakeItem()) {
        if (pPlayer->QGrabType() != PlayerCharacter::GRAB_NONE) {
            ReceivedActivatePress = false;
            apEvent->SetHandled_Continue();
        } else if (apEvent->QJustPressed()) {
            ReceivedActivatePress = true;
            apEvent->SetHandled_Continue();
        } else if (ReceivedActivatePress && apEvent->QReleased(0.0f)) {
            if (BSInputEnableManager::QInstance().OtherEventEnabled(OtherInputEvents::OEF_ACTIVATION))
                OnActivate();
            ReceivedActivatePress = false;
            apEvent->SetHandled_Continue();
        }
    } else if (apEvent->QUserEvent() == UserEvents::QQuickContainerUp()) {
        if (apEvent->QJustPressed()) {
            LastRepeatTime.ClearValue();
        } else if (apEvent->QHeldDown(GetHoldDownTime())) {
            NavigateUp();
            LastRepeatTime.SetValue(apEvent->QHeldDownSecs());
        } else if (apEvent->QReleased(0.0f)) {
            if (!LastRepeatTime.QHasValue())
                NavigateUp();
            LastRepeatTime.ClearValue();
        }
        apEvent->SetHandled_Continue();
    } else if (apEvent->QUserEvent() == UserEvents::QQuickContainerDown()) {
        if (apEvent->QJustPressed())
            LastRepeatTime.ClearValue();
        if (apEvent->QHeldDown(GetHoldDownTime())) {
            NavigateDown();
            LastRepeatTime.SetValue(apEvent->QHeldDownSecs());
        } else if (apEvent->QReleased(0.0f)) {
            if (!LastRepeatTime.QHasValue())
                NavigateDown();
            LastRepeatTime.ClearValue();
        }
        apEvent->SetHandled_Continue();
    } else if (apEvent->QUserEvent() == UserEvents::QQCOpenTransferMenu()) {
        if (apEvent->QReleased(0.0f))
            OnTransfer();
        apEvent->SetHandled_Continue();
    } else if (apEvent->QUserEvent() == UserEvents::QQuickContainerPerk()) {
        if (apEvent->QReleased(0.0f)) {
            MultiActivateManager::QInstance().OnButtonRelease(MultiActivateManager::BTN_SECONDARYACTIVATE);
            BSTGlobalEvent::Notify(QuickContainerStateRequiresUpdate());
        }
        apEvent->SetHandled_Continue();
    }
}

float HUDQuickContainerDataModel::GetHoldDownTime() const {
    if (LastRepeatTime.QHasValue())
        return LastRepeatTime.QValue() + fKeyboardRepeatRate_G.Float();
    return fKeyboardRepeatDelay_G.Float();
}

void HUDQuickContainerDataModel::NavigateDown() {
    if (SelectedItemIndex < BottomIndex()) {
        ++SelectedItemIndex;
        const int maxToShow = GetMaxItemsToShow();
        const int newTop = SelectedItemIndex - maxToShow + 1;
        if (TopItemIndex < newTop)
            TopItemIndex = newTop;
        BSTGlobalEvent::Notify(QuickContainerStateRequiresUpdate());
    }
}

int HUDQuickContainerDataModel::GetMaxItemsToShow() const {
    return TotalItemCount < (TopItemIndex + 4 >= TotalItemCount - 1 ? 5 : 4) ? TotalItemCount : TopItemIndex + 4 >= TotalItemCount - 1 ?
        5 : 4;
}

bool HUDQuickContainerDataModel::ShowElipses() const {
    return TopItemIndex + 4 < TotalItemCount - 1;
}

bool HUDQuickContainerDataModel::GetRolloverSuppressed() const {
    BSAutoLock<BSSpinLock> lock(RolloverSuppressed.QDataLock());
    return RolloverSuppressed.QValue();
}

bool HUDQuickContainerDataModel::GetContainerMenuSuppressed(BSPointerHandle<TESObjectREFR> ahContainerRef) const {
    BSAutoLock<BSSpinLock> lock(QuickContainerState.QDataLock());
    return QuickContainerState.QHasValue() && QuickContainerState.QValue().hContainerRef == ahContainerRef;
}

bool HUDQuickContainerDataModel::GetPipboyActive() const {
    return IsPipboyActive.HasValueAndValueIs(true);
}

int HUDQuickContainerDataModel::BottomIndex() const {
    return TotalItemCount - 1;
}

void HUDQuickContainerDataModel::NavigateUp() {
    if (SelectedItemIndex > 0) {
        --SelectedItemIndex;
        if (SelectedItemIndex < TopItemIndex)
            TopItemIndex = SelectedItemIndex;
        BSTGlobalEvent::Notify(QuickContainerStateRequiresUpdate());
    }
}

void HUDQuickContainerDataModel::OnActivate() {
    const QuickContainerStateData &rstate = QuickContainerState.QValue();
    TESObjectREFRPtr spcontainerRef(rstate.hContainerRef);
    switch (rstate.eMode) {
    case QuickContainerMode::LOOT:
    case QuickContainerMode::STEALING:
        if (spcontainerRef && spcontainerRef->GetInventoryCount(true, false) > 0)
            TakeSelectedItem();
        else
            UIUtils::PlayMenuSound(TESAudio::GetNoActivationSound(), true);
        break;
    case QuickContainerMode::WORKSHOP: {
        BeforeOpeningAnotherMenu();
        Workshop::ContextData workshopContext(*pPlayer);
        Workshop::ToggleWorkshopMode(workshopContext, spcontainerRef);
        break;
    }
    case QuickContainerMode::TEAMMATE:
    case QuickContainerMode::TURRET:
    case QuickContainerMode::CRAFTING:
        BeforeOpeningAnotherMenu();
        if (rstate.ButtonAEnabled) {
            TESFurniture *pfurn =
                spcontainerRef && spcontainerRef->IsFurniture() ? static_cast<TESFurniture *>(spcontainerRef->GetObjectReference()) : nullptr;
            if (pfurn && pfurn->IsWorkbench(nullptr) && pfurn->QWorkbenchType() == WorkbenchData::POWER_ARMOR_MOD)
                DisablePlayerInputForPowerArmor();
        }
        pPlayer->ActivatePickRef();
        break;
    case QuickContainerMode::POWER_ARMOR:
    case QuickContainerMode::STEALING_POWER_ARMOR:
        if (spcontainerRef && !spcontainerRef->IsActivationBlocked()) {
            // Without a battery in the frame, the best one that the player has goes in first.
            if (!PowerArmor::ReferenceHasBattery(*spcontainerRef) && PowerArmor::ReferenceHasBattery(*pPlayer)) {
                TransferBestPowerArmorBattery(*spcontainerRef);
            } else {
                BeforeOpeningAnotherMenu();
                pPlayer->ActivatePickRef();
            }
        }
        break;
    }
}

void HUDQuickContainerDataModel::OnTransfer() {
    const QuickContainerStateData &rstate = QuickContainerState.QValue();
    TESObjectREFRPtr spinventoryRef(rstate.hInventoryRef);
    if (spinventoryRef) {
        BeforeOpeningAnotherMenu();
        switch (rstate.eMode) {
        case QuickContainerMode::LOOT:
            pPlayer->ActivatePickRef();
            break;
        case QuickContainerMode::TEAMMATE:
            ContainerMenu::OpenContainerMenu(*spinventoryRef, ContainerMenuMode::TEAMMATE, false);
            break;
        case QuickContainerMode::TURRET:
            ContainerMenu::OpenContainerMenu(*spinventoryRef, ContainerMenuMode::LOOT, false);
            break;
        case QuickContainerMode::WORKSHOP:
        case QuickContainerMode::CRAFTING:
            ContainerMenu::OpenContainerMenu(*spinventoryRef, ContainerMenuMode::WORKBENCH, false);
            break;
        case QuickContainerMode::STEALING:
            ContainerMenu::OpenContainerMenu(*spinventoryRef, ContainerMenuMode::STEALING_FROM_CONTAINER, false);
            break;
        case QuickContainerMode::POWER_ARMOR:
        case QuickContainerMode::STEALING_POWER_ARMOR: {
            ContainerMenuMode powerArmorContainerMode = ContainerMenuMode::POWER_ARMOR;
            if (rstate.eMode == QuickContainerMode::STEALING_POWER_ARMOR)
                powerArmorContainerMode = ContainerMenuMode::STEALING_FROM_POWER_ARMOR;
            ContainerMenu::OpenContainerMenu(*spinventoryRef, powerArmorContainerMode, false);
            break;
        }
        }
    }
}

void HUDQuickContainerDataModel::BeforeOpeningAnotherMenu() {
    BlockPipboyOpening.SetValueIfDifferent(true);
    ResetQuickContainerModelData();
    QuickContainerState.ClearValue();
}

void HUDQuickContainerDataModel::ResetQuickContainerModelData() {
    BSAutoLock<BSSpinLock> lock(QuickContainerState.QDataLock());
    if (QuickContainerState.QHasValue()) {
        const QuickContainerStateData &rstate = QuickContainerState.QValue();
        if (rstate.AddedDroppedItems) {
            TESObjectREFRPtr spcontainerRef(rstate.hContainerRef);
            if (spcontainerRef)
                RemoveTempDroppedItems(*spcontainerRef);
        }
        SendHUDMessage::PopHudMode(HUDMode::QActivateTypeMode());
        ControlMap::QInstance().PopInputContext(UserEvents::ICI_QUICKCONTAINERMENU);
        UI::QInstance().OnEnterExitItemMenu(false);
        if (rstate.HasPerkButton())
            ControlMap::QInstance().PopInputContext(UserEvents::ICI_QUICKCONTAINERMENU_PERK);
    }
    TopItemIndex = 0;
    SelectedItemIndex = 0;
    TotalItemCount = 0;
    NextContainerActivated = false;
    InvInterface.Reset();
}
