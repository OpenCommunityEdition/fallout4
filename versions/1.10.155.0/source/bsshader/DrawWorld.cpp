#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"

SettingT<INIPrefSettingCollection> bSinglePassDirShadow("bSinglePassDirShadow:Display", true);
SettingT<INIPrefSettingCollection> fBlendSplitDirShadow("fBlendSplitDirShadow:Display", 100.0f);
SettingT<INIPrefSettingCollection> bForceIgnoreSmoothness("bForceIgnoreSmoothness:Display", false);
SettingT<INIPrefSettingCollection> iMaxFocusShadows("iMaxFocusShadows:Display", 1);
SettingT<INIPrefSettingCollection> iMaxFocusShadowsDialogue("iMaxFocusShadowsDialogue:Display", 4);
SettingT<INIPrefSettingCollection> bComputeShaderDeferredTiledLighting("bComputeShaderDeferredTiledLighting:Display", true);
SettingT<INIPrefSettingCollection> iTiledLightingMinLights("iTiledLightingMinLights:Display", 40);
SettingT<INISettingCollection> bZPrePass("bZPrePass:Display", true);
SettingT<INIPrefSettingCollection> bNVGodrays_ForceCasters("bVolumetricLightingForceCasters:Display", false);
SettingT<INISettingCollection> bUseAutoDynamicResolution("bUseAutoDynamicResolution:Display", false);
