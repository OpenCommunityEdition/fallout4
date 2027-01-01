#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> bRainSplash("bRainSplash", false);
SettingT<INISettingCollection> uMaxRainSplashPerFrame("uMaxRainSplashPerFrame", 32u);
SettingT<INISettingCollection> uRainSplashBufferSize("uRainSplashBufferSize", 16u);
SettingT<INISettingCollection> fMinSplashSize("fMinSplashSize", 3.0f);
SettingT<INISettingCollection> fMaxSplashSize("fMaxSplashSize", 8.0f);
SettingT<INISettingCollection> fDensityDistModifier("fDensityDistModifier", 0.089f);
