#include "bsmain/xinisetting.h"
#include "bsshader/bsshaderaccumulator.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sky/sun.h"

SettingT<GameSettingCollection> Sun::fSunMinimumGlareScale("fSunMinimumGlareScale", 0.25f);
SettingT<GameSettingCollection> Sun::fSunReduceGlareSpeed("fSunReduceGlareSpeed", 4.0f);
SettingT<GameSettingCollection> Sun::fSunAlphaTransTime("fSunAlphaTransTime", 2.0f);
SettingT<GameSettingCollection> Sun::fSunXExtreme("fSunXExtreme", 400.0f);
SettingT<GameSettingCollection> Sun::fSunYExtreme("fSunYExtreme", 25.0f);
SettingT<GameSettingCollection> Sun::fSunZExtreme("fSunZExtreme", -100.0f);
SettingT<GameSettingCollection> Sun::fSunShadowMinAngle("fSunShadowMinAngle", 30.0f);
SettingT<GameSettingCollection> Sun::fSunShadowScale("fSunShadowScale", 0.0f);
SettingT<INISettingCollection> Sun::fSunBaseSize("fSunBaseSize:Weather", 425.0f);
SettingT<INISettingCollection> Sun::fSunGlareSize("fSunGlareSize:Weather", 600.0f);

void Sun::StartSunOcclusion() {
    bDoOcclusionTests = true;
    if (spSunAccumulator)
        spSunAccumulator->ResetSunOcclusion();
}

void Sun::StopSunOcclusion() {
    bDoOcclusionTests = false;
}
