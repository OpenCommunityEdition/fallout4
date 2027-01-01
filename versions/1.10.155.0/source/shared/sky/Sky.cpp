#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sky/sky.h"
#include "shared/sky/sky.local.h"
#include "shared/tesforms/objects/tesobject.h"

SettingT<GameSettingCollection> fMasserAngleFadeStart("fMasserAngleFadeStart", 5.0f);
SettingT<GameSettingCollection> fMasserAngleFadeEnd("fMasserAngleFadeEnd", 10.0f);
SettingT<GameSettingCollection> fMasserAngleShadowEarlyFade("fMasserAngleShadowEarlyFade", 0.5f);
SettingT<GameSettingCollection> fMasserSpeed("fMasserSpeed", 0.25f);
SettingT<GameSettingCollection> fMasserZOffset("fMasserZOffset", 35.0f);
SettingT<GameSettingCollection> iMasserSize("iMasserSize", 94);
SettingT<GameSettingCollection> fSecundaAngleFadeStart("fSecundaAngleFadeStart", 5.0f);
SettingT<GameSettingCollection> fSecundaAngleFadeEnd("fSecundaAngleFadeEnd", 10.0f);
SettingT<GameSettingCollection> fSecundaAngleShadowEarlyFade("fSecundaAngleShadowEarlyFade", 0.5f);
SettingT<GameSettingCollection> fSecundaSpeed("fSecundaSpeed", 0.3f);
SettingT<GameSettingCollection> fSecundaZOffset("fSecundaZOffset", 50.0f);
SettingT<GameSettingCollection> iSecundaSize("iSecundaSize", 40);
SettingT<GameSettingCollection> fWeatherTransMax("fWeatherTransMax", 1.0f);
SettingT<GameSettingCollection> fWeatherTransMin("fWeatherTransMin", 0.01f);
SettingT<GameSettingCollection> fWeatherTransAccel("fWeatherTransAccel", 4.0f);
SettingT<GameSettingCollection> fWeatherFlashDuration("fWeatherFlashDuration", 0.25f);
SettingT<GameSettingCollection> fWeatherFlashDirectional("fWeatherFlashDirectional", 1.0f);
SettingT<GameSettingCollection> fWeatherFlashAmbient("fWeatherFlashAmbient", 0.3f);
SettingT<GameSettingCollection> fSecondsBetweenWindowUpdate("fSecondsBetweenWindowUpdate", 10.0f);
SettingT<GameSettingCollection> fUnderwaterFullDepth("fUnderwaterFullDepth", 1000.0f);
SettingT<GameSettingCollection> Sky::fDaytimeColorExtension("fDaytimeColorExtension", 0.5f);
SettingT<GameSettingCollection> fLightingTransitionDuration("fRoomLightingTransitionDuration", 3.0f);
SettingT<INISettingCollection> bPrecipitation("bPrecipitation:Weather", true);
SettingT<INISettingCollection> bFogEnabled("bFogEnabled:Weather", true);
SettingT<INISettingCollection> fSkyStaticFadeStart("fSkyStaticFadeStart:Weather", 20000.0f);
SettingT<INISettingCollection> fSkyStaticFadeLength("fSkyStaticFadeLength:Weather", 1000.0f);
SettingT<INIPrefSettingCollection> bPrecipitationOcclusion("bPrecipitationOcclusion:Display", true);
SettingT<INISettingCollection> fWindLowestFrequency("fWindLowestFrequency:Weather", 0.5f);
SettingT<INISettingCollection> fWindHighestFrequency("fWindHighestFrequency:Weather", 4.0f);
SettingT<INISettingCollection> fWindSpeedHighestHighMultiplier("fWindSpeedHighestHighMultiplier:Weather", 1.5f);
SettingT<INISettingCollection> fWindSpeedLowestLowMultiplier("fWindSpeedLowestLowMultiplier:Weather", 0.0f);
SettingT<INISettingCollection> fWindInteriorCellSpeed("fWindInteriorCellSpeed:Weather", 0.1f);
SettingT<INISettingCollection> fWindInteriorCellTurbulence("fWindInteriorCellTurbulence:Weather", 0.1f);
SettingT<GameSettingCollection> fWeatherDurationMin("fWeatherDurationMin", 1.0f);
SettingT<GameSettingCollection> fWeatherDurationMax("fWeatherDurationMax", 23.0f);

SkyStaticFindFunctor::SkyStaticFindFunctor(const TESBoundObject &arTargetObj) : rTargetObj(arTargetObj), bFound(false) {}
