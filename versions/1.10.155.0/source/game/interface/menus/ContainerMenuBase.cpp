#include <float.h>
#include "bscore/bstevent.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/imenu.h"
#include "bsmenu/ui.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/inventoryuseruiinterface.h"
#include "game/interface/menus/containermenubase.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace nsContainerMenuUtils { extern unsigned int ContainerFilterTabCount_G; }
namespace nsContainerMenuUtils { extern const char *ppSortButtonLabelsA[7]; }
extern SettingT<INISettingCollection> fPipboyItemRotateSpeed;
namespace nsContainerMenuBase { extern float FrameTimeDelta; }
namespace nsContainerMenuBase { extern float CurrentZoom; }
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

SettingT<INISettingCollection> fContainerMenu_ThumbstickToZoomSpeed("fContainerMenu_ThumbstickToZoomSpeed:Interface", 35.0f);
SettingT<INISettingCollection> fContainerMenu_MaxZoomDistance("fContainerMenu_MaxZoomDistance:Interface", 40.0f);
SettingT<INISettingCollection> fContainerMenu_MinZoomDistance("fContainerMenu_MinZoomDistance:Interface", -40.0f);
SettingT<INISettingCollection> fContainerMenu_ThumbstickAxisMin("fContainerMenu_ThumbstickMin:Interface", 0.35f);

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

BSEventNotifyControl ContainerMenuBase::ProcessEvent(const MenuOpenCloseEvent &arEvent, BSTEventSource<MenuOpenCloseEvent> *apSource) {
    if (arEvent.QMenuName() == InterfaceStrings::QExamineMenu() && !arEvent.QMenuOpening())
        SetMenuSuppressed(false);
    return Continue;
}
