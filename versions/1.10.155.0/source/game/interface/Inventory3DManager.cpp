#include "bsmain/xinisetting.h"
#include "game/interface/inventory3dmanager.local.h"

SettingT<INISettingCollection> bShowInventory3D("bShowInventory3D:Interface", true);
SettingT<INISettingCollection> fModOffset("fModOffset:Interface", 5.0f);
SettingT<INISettingCollection> fModZoom("fModZoom:Interface", 0.8f);
SettingT<INISettingCollection> fInventory3DItemPosX("fInventory3DItemPosX:Interface", 0.0f);
SettingT<INISettingCollection> fInventory3DItemPosY("fInventory3DItemPosY:Interface", 120.0f);
SettingT<INISettingCollection> fInventory3DItemPosZ("fInventory3DItemPosZ:Interface", 0.0f);
SettingT<INISettingCollection> fInventory3DItemScale("fInventory3DItemPosScale:Interface", 1.87f);
SettingT<INISettingCollection> fInventory3DItemPosYOffset("fInventory3DItemPosYOffset:Interface", -40.0f);
SettingT<INISettingCollection> fInventory3DItemPosZOffset("fInventory3DItemPosZOffset:Interface", 40.0f);
SettingT<INISettingCollection> fInventory3DTransitionTime("fInventory3DTransitionTime:Interface", 0.0f);
SettingT<INISettingCollection> fInventory3DMinScreenThreshold("fInventory3DMinScreenThreshold:Interface", 0.25f);
SettingT<INISettingCollection> fInventory3DMaxScreenThreshold("fInventory3DMaxScreenThreshold:Interface", 0.7f);
SettingT<INISettingCollection> fInventory3DItemPosXWide("fInventory3DItemPosXWide:Interface", 0.0f);
SettingT<INISettingCollection> fInventory3DItemPosYWide("fInventory3DItemPosYWide:Interface", 45.0f);
SettingT<INISettingCollection> fInventory3DItemPosZWide("fInventory3DItemPosZWide:Interface", 0.0f);
SettingT<INISettingCollection> fInventory3DItemScaleWide("fInventory3DItemPosScaleWide:Interface", 1.5f);
SettingT<INISettingCollection> fInventory3DItemScreenPosX("fInventory3DItemScreenPosX:Interface", 0.5f);
SettingT<INISettingCollection> fInventory3DItemScreenPosY("fInventory3DItemScreenPosY:Interface", 0.5f);
SettingT<INISettingCollection> fInventory3DItemZoomSpeed("fInventory3DItemZoomSpeed:Interface", 1.5f);
SettingT<INISettingCollection> fInventory3DItemZoomX("fInventory3DItemZoomX:Interface", 0.0f);
SettingT<INISettingCollection> fInventory3DItemZoomY("fInventory3DItemZoomY:Interface", -500.0f);
SettingT<INISettingCollection> fInventory3DItemZoomZ("fInventory3DItemZoomZ:Interface", 0.0f);
SettingT<INISettingCollection> fInventory3DItemZoomScale("fInventory3DItemZoomScale:Interface", 2.25f);
SettingT<INISettingCollection> fInventory3DItemRotSpeed("fInventory3DItemRotSpeed:Interface", 1.5f);
SettingT<INISettingCollection> fInventory3DItemRotMouseSpeed("fInventory3DItemRotMouseSpeed:Interface", 5.0f);
SettingT<INISettingCollection> fInventory3DBoundRadiusScale("fInventory3DBoundRadiusScale:Interface", 12.5f);
SettingT<INISettingCollection> fInventoryMenuLightX("fInventoryMenuLightX:Interface", -300.0f);
SettingT<INISettingCollection> fInventoryMenuLightY("fInventoryMenuLightY:Interface", 600.0f);
SettingT<INISettingCollection> fInventoryMenuLightZ("fInventoryMenuLightZ:Interface", 460.0f);
SettingT<INISettingCollection> fInventoryLightDiffuseColorR("fInventoryLightDiffuseColorR:Interface", 0.641f);
SettingT<INISettingCollection> fInventoryLightDiffuseColorG("fInventoryLightDiffuseColorG:Interface", 0.758f);
SettingT<INISettingCollection> fInventoryLightDiffuseColorB("fInventoryLightDiffuseColorB:Interface", 0.785f);
SettingT<INISettingCollection> fInventoryLightRadius("fInventoryLightRadius:Interface", 2400.0f);
SettingT<INISettingCollection> fInventoryLightDimmerValue("fInventoryLightDimmerValue:Interface", 7.0f);
SettingT<INISettingCollection> fInventoryMenuLight2X("fInventoryMenuLight2X:Interface", 500.0f);
SettingT<INISettingCollection> fInventoryMenuLight2Y("fInventoryMenuLight2Y:Interface", -250.0f);
SettingT<INISettingCollection> fInventoryMenuLight2Z("fInventoryMenuLight2Z:Interface", 400.0f);
SettingT<INISettingCollection> fInventoryLight2DiffuseColorR("fInventoryLight2DiffuseColorR:Interface", 1.0f);
SettingT<INISettingCollection> fInventoryLight2DiffuseColorG("fInventoryLight2DiffuseColorG:Interface", 1.0f);
SettingT<INISettingCollection> fInventoryLight2DiffuseColorB("fInventoryLight2DiffuseColorB:Interface", 1.0f);
SettingT<INISettingCollection> fInventoryLight2Radius("fInventoryLight2Radius:Interface", 2000.0f);
SettingT<INISettingCollection> fInventoryLight2DimmerValue("fInventoryLight2DimmerValue:Interface", 2.25f);
SettingT<INISettingCollection> fInventoryMenuLight3X("fInventoryMenuLight3X:Interface", -650.0f);
SettingT<INISettingCollection> fInventoryMenuLight3Y("fInventoryMenuLight3Y:Interface", -512.0f);
SettingT<INISettingCollection> fInventoryMenuLight3Z("fInventoryMenuLight3Z:Interface", -300.0f);
SettingT<INISettingCollection> fInventoryLight3DiffuseColorR("fInventoryLight3DiffuseColorR:Interface", 0.71f);
SettingT<INISettingCollection> fInventoryLight3DiffuseColorG("fInventoryLight3DiffuseColorG:Interface", 0.67f);
SettingT<INISettingCollection> fInventoryLight3DiffuseColorB("fInventoryLight3DiffuseColorB:Interface", 0.63f);
SettingT<INISettingCollection> fInventoryLight3Radius("fInventoryLight3Radius:Interface", 1800.0f);
SettingT<INISettingCollection> fInventoryLight3DimmerValue("fInventoryLight3DimmerValue:Interface", 2.5f);

namespace {

ModelSearchFunctor::ModelSearchFunctor(unsigned __int64 aHash) {
    ItemHash = aHash;
}

}  // namespace

SettingT<INISettingCollection> fInventory3DBoundRadiusMult("fInventory3DBoundRadiusMult:Interface", 0.01f);
