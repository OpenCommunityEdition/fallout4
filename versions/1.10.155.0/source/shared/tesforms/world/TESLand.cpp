#include "bsmain/xinisetting.h"
#include "shared/tesforms/world/tesland.h"

SettingT<INISettingCollection> bDisableLandTextureLoad("bDisableLandTextureLoad:Display", false);
SettingT<INISettingCollection> bCurrentCellOnly("bCurrentCellOnly:Landscape", false);

SettingT<INISettingCollection> TESObjectLAND::sDefaultLandDiffuseTexture("sDefaultLandDiffuseTexture:Landscape",
    "Ground\\CommonwealthDefault01_d.dds");

SettingT<INISettingCollection> TESObjectLAND::sDefaultLandNormalTexture("sDefaultLandNormalTexture:Landscape",
    "Ground\\CommonwealthDefault01_n.dds");

SettingT<INISettingCollection> TESObjectLAND::sDefaultLandSpecularTexture("sDefaultLandSpecularTexture:Landscape",
    "Ground\\CommonwealthDefault01_s.dds");
