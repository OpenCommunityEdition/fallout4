#include "bscore/bsrandom.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceid.h"
#include "shared/misc/bgsgrassmanager.h"
#include "shared/misc/bgsgrassmanager.local.h"

extern SettingT<INISettingCollection> bDrawShaderGrass;
extern SettingT<INIPrefSettingCollection> fGrassMinStartFadeDistance;
extern SettingT<INIPrefSettingCollection> fGrassStartFadeDistance;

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

BSResource::ID CellGrassDir("meshes\\landscape\\cellgrass\\");

}  // namespace

bool BGSGrassManager::CheckCreateFromDensity(float fgrassSizeInv, const float *apfDensityA, float afX, float afY) {
    float fdensx = afX * 2.0f * fgrassSizeInv;
    float fdensy = afY * 2.0f * fgrassSizeInv;
    int idensx = static_cast<int>(fdensx);
    int idensy = static_cast<int>(fdensy);
    fdensx -= idensx;
    fdensy -= idensy;
    float fdens = apfDensityA[idensy * 3 + idensx];
    float d = apfDensityA[idensy * 3 + idensx + 1];
    float fValue = apfDensityA[(idensy + 1) * 3 + idensx];
    float otherD = apfDensityA[(idensy + 1) * 3 + idensx + 1];
    float density = ((1.0f - fdensx) * fdens + fdensx * d) * (1.0f - fdensy) + ((1.0f - fdensx) * fValue + fdensx * otherD) * fdensy;
    int threshold = static_cast<__int64>(density * 32768.0f);
    return threshold && RandomInt(0, 32767) < threshold;
}

void BGSGrassManager::SetEnabled(bool abEnabled) {
    if (abEnabled && bDrawShaderGrass.Bool() && fGrassStartFadeDistance.Float() >= fGrassMinStartFadeDistance.Float() + 0.5f)
        bEnabled = true;
    else
        bEnabled = false;
}
