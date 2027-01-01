#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "shared/misc/bgsgrassmanager.local.h"

SettingT<INISettingCollection> bDrawShaderGrass("bDrawShaderGrass:Grass", true);
SettingT<INIPrefSettingCollection> fGrassMinStartFadeDistance("fGrassMinStartFadeDistance:Grass", 1000.0f);
SettingT<INIPrefSettingCollection> fGrassMaxStartFadeDistance("fGrassMaxStartFadeDistance:Grass", 7000.0f);
SettingT<INISettingCollection> fGrassDefaultStartFadeDistance("fGrassDefaultStartFadeDistance:Grass", 3500.0f);
SettingT<INISettingCollection> fGrassFadeRange("fGrassFadeRange:Grass", 1000.0f);
SettingT<INIPrefSettingCollection> fGrassStartFadeDistance("fGrassStartFadeDistance:Grass", 0.0f);
SettingT<INISettingCollection> bGrassPointLighting("bGrassPointLighting:Grass", false);
SettingT<INISettingCollection> iMinGrassSize("iMinGrassSize:Grass", 20);
SettingT<INISettingCollection> fGrassWindMagnitudeMax("fGrassWindMagnitudeMax:Grass", 125.0f);
SettingT<INISettingCollection> fGrassWindMagnitudeMin("fGrassWindMagnitudeMin:Grass", 5.0f);
SettingT<INISettingCollection> iGrassCellRadiusINI("iGrassCellRadius:Grass", 2);
SettingT<INISettingCollection> bGenerateGrassDataFiles("bGenerateGrassDataFiles:Grass", false);
SettingT<INISettingCollection> bAllowCreateGrass("bAllowCreateGrass:Grass", true);
SettingT<INISettingCollection> bAllowLoadGrass("bAllowLoadGrass:Grass", false);

namespace {

NameContext::~NameContext() {}

}  // namespace
