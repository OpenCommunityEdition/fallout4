#include <float.h>
#include "bsmain/xinisetting.h"
#include "game/interface/menus/containermenubase.h"

namespace nsContainerMenuUtils { extern unsigned int ContainerFilterTabCount_G; }
namespace nsContainerMenuUtils { extern const char *ppSortButtonLabelsA[7]; }

SettingT<INISettingCollection> fContainer3DItemScreenPosX("fContainer3DItemScreenPosX:Interface", 0.5f);
SettingT<INISettingCollection> fContainer3DItemScreenPosY("fContainer3DItemScreenPosY:Interface", 0.35f);
SettingT<INISettingCollection> sHUDGlassNif("sHUDGlassNif:Interface", "Interface/Objects/HUDGlassFlat.nif");
SettingT<INISettingCollection> sHUDGlassMesh_Shadow("sHUDGlassMesh_Shadow:Interface", "HUDShadow");
SettingT<INISettingCollection> fUIHUDGlass_TranslateX("fUIHUDGlass_TranslateX:Interface", 0.0f);
SettingT<INISettingCollection> fUIHUDGlass_TranslateY("fUIHUDGlass_TranslateY:Interface", 350.0f);
SettingT<INISettingCollection> fUIHUDGlass_TranslateZ("fUIHUDGlass_TranslateZ:Interface", 0.0f);

DisableHeavyItemsFunc::DisableHeavyItemsFunc() : fPlayerCurrEncumbrance(0.0f), fPlayerMaxEncumbrance(FLT_MAX),
                                             fContainerCurrEncumbrance(0.0f), fContainerMaxEncumbrance(FLT_MAX) {}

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

SettingT<INISettingCollection> fContainerMenu_ThumbstickToZoomSpeed("fContainerMenu_ThumbstickToZoomSpeed:Interface", 35.0f);
SettingT<INISettingCollection> fContainerMenu_MaxZoomDistance("fContainerMenu_MaxZoomDistance:Interface", 40.0f);
SettingT<INISettingCollection> fContainerMenu_MinZoomDistance("fContainerMenu_MinZoomDistance:Interface", -40.0f);
SettingT<INISettingCollection> fContainerMenu_ThumbstickAxisMin("fContainerMenu_ThumbstickMin:Interface", 0.35f);
