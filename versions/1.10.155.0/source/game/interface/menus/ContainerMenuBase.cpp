#include <float.h>
#include <math.h>
#include "bscore/bstevent.h"
#include "bsdevices/bsinputevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/imenu.h"
#include "bsmenu/swftocodefunctionhandler.h"
#include "bsmenu/ui.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playercharacter.h"
#include "game/interface/inventory3dmanager.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "game/interface/menus/containermenubase.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<INISettingCollection> fContainerMenu_MaxZoomDistance;
extern SettingT<INISettingCollection> fContainerMenu_MinZoomDistance;
extern SettingT<INISettingCollection> fContainerMenu_ThumbstickAxisMin;
extern SettingT<INISettingCollection> fContainerMenu_ThumbstickToZoomSpeed;
namespace nsContainerMenuBase { extern float CurrentZoom; }
namespace nsContainerMenuBase { extern float FrameTimeDelta; }
namespace nsContainerMenuUtils { extern unsigned int ContainerFilterTabCount_G; }
namespace nsContainerMenuUtils { extern const char *ppSortButtonLabelsA[7]; }
extern SettingT<INISettingCollection> fPipboyItemRotateSpeed;
namespace InterfaceStrings { const BSFixedString &QExamineMenu(); }

SettingT<INISettingCollection> fContainer3DItemScreenPosX("fContainer3DItemScreenPosX:Interface", 0.5f);
SettingT<INISettingCollection> fContainer3DItemScreenPosY("fContainer3DItemScreenPosY:Interface", 0.35f);
SettingT<INISettingCollection> sHUDGlassNif("sHUDGlassNif:Interface", "Interface/Objects/HUDGlassFlat.nif");
SettingT<INISettingCollection> sHUDGlassMesh_Shadow("sHUDGlassMesh_Shadow:Interface", "HUDShadow");
SettingT<INISettingCollection> fUIHUDGlass_TranslateX("fUIHUDGlass_TranslateX:Interface", 0.0f);
SettingT<INISettingCollection> fUIHUDGlass_TranslateY("fUIHUDGlass_TranslateY:Interface", 350.0f);
SettingT<INISettingCollection> fUIHUDGlass_TranslateZ("fUIHUDGlass_TranslateZ:Interface", 0.0f);

DisableHeavyItemsFunc::DisableHeavyItemsFunc() : fPlayerCurrEncumbrance(0.0f), fPlayerMaxEncumbrance(FLT_MAX),
                                             fContainerCurrEncumbrance(0.0f), fContainerMaxEncumbrance(FLT_MAX) {}

void DisableHeavyItemsFunc::SetContainerRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > arContainerRef) {
    FindEncumbrance(arContainerRef);
}

ContainerMenuBase::ItemSorter::ItemSorter() : CurrentTab(0) {
    for (unsigned int i = 0; i < nsContainerMenuUtils::ContainerFilterTabCount_G; ++i)
        CurrentSortA[i] = SOF_ALPHABETICALLY;
}

void ContainerMenuBase::ItemSorter::Reset() {
    CurrentTab = 0;
    for (unsigned int i = 0; i < nsContainerMenuUtils::ContainerFilterTabCount_G; ++i)
        CurrentSortA[i] = SOF_ALPHABETICALLY;
}

void ContainerMenuBase::ItemSorter::SetTab(unsigned int aTab) {
    CurrentTab = aTab;
}

const char *ContainerMenuBase::ItemSorter::GetSortButtonLabel() {
    return nsContainerMenuUtils::ppSortButtonLabelsA[CurrentSortA[CurrentTab]];
}

bool ContainerMenuBase::ItemSorter::GetIsSortFieldValidForFilter(SORT_ON_FIELD aField, unsigned int aFilter) {
    unsigned int validFilters = 0;
    switch (aField) {
    case SOF_ALPHABETICALLY:
    case SOF_VALUE:
    case SOF_WEIGHT:
        validFilters = 0xFFFFFFFF;
        break;
    case SOF_DAMAGE:
        validFilters = 6;  // weapons and armor
        break;
    case SOF_ROF:
    case SOF_ACCURACY:
        validFilters = 2;  // weapons
        break;
    }
    return (aFilter & validFilters) > 0;
}

namespace nsContainerMenuBase {

BSFixedString strContainer3D("Container3D");

}  // namespace nsContainerMenuBase

void ContainerMenuBase::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime) {
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
    float fFloat = fPipboyItemRotateSpeed.Float();
    nsContainerMenuBase::FrameTimeDelta = afTimeDelta;
    NiPoint2 kPoint2(fFloat * afTimeDelta, 0.0f);
    _3DModelManager.RotateModel(kPoint2);
}

void ContainerMenuBase::PreDisplay() {
    _3DModelManager.Display();
}

void ContainerMenuBase::MapCodeObjectFunctions() {
    MapCodeMethodToASFunction("PlaySound", 0);
    MapCodeMethodToASFunction("transferItem", 1);
    MapCodeMethodToASFunction("onIntroAnimComplete", 2);
    MapCodeMethodToASFunction("show3D", 3);
    MapCodeMethodToASFunction("exitMenu", 4);
    MapCodeMethodToASFunction("takeAllItems", 5);
    MapCodeMethodToASFunction("getItemValue", 6);
    MapCodeMethodToASFunction("updateItemPickpocketInfo", 7);
    MapCodeMethodToASFunction("getSelectedItemEquippable", 8);
    MapCodeMethodToASFunction("getSelectedItemEquipped", 9);
    MapCodeMethodToASFunction("toggleSelectedItemEquipped", 10);
    MapCodeMethodToASFunction("confirmInvest", 11);
    MapCodeMethodToASFunction("sendXButton", 12);
    MapCodeMethodToASFunction("sendYButton", 13);
    MapCodeMethodToASFunction("updateSortButtonLabel", 15);
    MapCodeMethodToASFunction("sortItems", 16);
    MapCodeMethodToASFunction("inspectItem", 17);
}

SettingT<INISettingCollection> fContainerMenu_ThumbstickToZoomSpeed("fContainerMenu_ThumbstickToZoomSpeed:Interface", 35.0f);
SettingT<INISettingCollection> fContainerMenu_MaxZoomDistance("fContainerMenu_MaxZoomDistance:Interface", 40.0f);
SettingT<INISettingCollection> fContainerMenu_MinZoomDistance("fContainerMenu_MinZoomDistance:Interface", -40.0f);
SettingT<INISettingCollection> fContainerMenu_ThumbstickAxisMin("fContainerMenu_ThumbstickMin:Interface", 0.35f);

void ContainerMenuBase::HandleEvent(const ThumbstickEvent *apEvent) {
    if (apEvent->QIDCode() == 12 && _3DModelManager.GetModelAvailable()) {
        float dy = apEvent->QYValue();
        if (fabsf(dy) > fContainerMenu_ThumbstickAxisMin.uValue.f) {
            float delta = nsContainerMenuBase::CurrentZoom - nsContainerMenuBase::FrameTimeDelta * dy * fContainerMenu_ThumbstickToZoomSpeed.uValue.f;
            if (delta > fContainerMenu_MaxZoomDistance.uValue.f) {
                delta = fContainerMenu_MaxZoomDistance.uValue.f;
            } else if (delta < fContainerMenu_MinZoomDistance.uValue.f)
                delta = fContainerMenu_MinZoomDistance.uValue.f;
            float realDelta = delta - nsContainerMenuBase::CurrentZoom;
            if (fabsf(realDelta) > 0.0f) {
                nsContainerMenuBase::CurrentZoom = delta;
                _3DModelManager.Zoom(realDelta);
            }
            apEvent->SetHandled_Stop();
        }
    }
}

bool ContainerMenuBase::ClampItemAmountByWeight(const BGSInventoryItem &arItem, unsigned int auiStackID, unsigned int auiAmount,
                                                unsigned int &auiValidAmount, bool abIsDestPlayer) const {
    return DisableHeavyFunc.IsItemTooHeavy(arItem, auiStackID, auiAmount, auiValidAmount, abIsDestPlayer);
}

void ContainerMenuBase::UpdateItemPickpocketInfo(int aiValue, bool abValue, int aiValue2) {}

void ContainerMenuBase::ShowCurrent3D(int aiSelectedIndex, bool abInContainer) {
    const InventoryUserUIInterfaceEntry *pInventoryUserUIInterfaceEntry = aiSelectedIndex != -1 ?
        GetInventoryItemByListIndex(abInContainer, aiSelectedIndex) : 0;
    _3DModelManager.StoreModelXRotation();
    if (pInventoryUserUIInterfaceEntry)
        _3DModelManager.LoadInventoryItem(*pInventoryUserUIInterfaceEntry);
    nsContainerMenuBase::CurrentZoom = 0.0f;
}

void ContainerMenuBase::ConfirmInvestment() {}

bool ContainerMenuBase::GetDisplayBarterValues() const {
    return false;
}

bool ContainerMenuBase::GetCanEquipItem(int aiValue, bool abValue) {
    return false;
}

bool ContainerMenuBase::GetIsItemEquipped(int aiValue, bool abValue) {
    return false;
}

void ContainerMenuBase::ToggleItemEquipped(int aiValue, bool abValue) {}

bool ContainerMenuBase::GetPlayerOwnsItem(const BGSInventoryItem &arTestItem) {
    bool bplayerOwned = false;
    pPlayer->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        if (&arItem == &arTestItem)
            bplayerOwned = true;
        return bplayerOwned ? BSContainer::Stop : BSContainer::Continue;
    });
    return bplayerOwned;
}

BSEventNotifyControl ContainerMenuBase::ProcessEvent(const MenuOpenCloseEvent &arEvent, BSTEventSource<MenuOpenCloseEvent> *apSource) {
    if (arEvent.QMenuName() == InterfaceStrings::QExamineMenu() && !arEvent.QMenuOpening())
        SetMenuSuppressed(false);
    return Continue;
}
