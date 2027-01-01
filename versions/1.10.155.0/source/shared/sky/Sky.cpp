#include <math.h>
#include <windows.h>
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoretypes.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/ui.h"
#include "bsshader/bsfogproperty.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playerregionstate.h"
#include "game/ai/processlists.h"
#include "game/magic/referenceeffect.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nifogproperty.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/regions/tesregion.h"
#include "shared/sky/atmosphere.h"
#include "shared/sky/clouds.h"
#include "shared/sky/moon.h"
#include "shared/sky/precipitation.h"
#include "shared/sky/sky.h"
#include "shared/sky/sky.local.h"
#include "shared/sky/skyobject.h"
#include "shared/sky/stars.h"
#include "shared/sky/sun.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/bgslightingtemplate.h"
#include "shared/tesforms/world/bgsreferenceeffect.h"
#include "shared/tesforms/world/tesclimate.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesweather.h"
#include "shared/tesforms/world/tesweatherlist.h"
#include "shared/water/teswater.h"

extern SettingT<GameSettingCollection> fWeatherDurationMax;
extern SettingT<GameSettingCollection> fWeatherDurationMin;
#undef BS_FILE
#define BS_FILE "..\\Shared\\Sky\\Sky.cpp"
extern SettingT<GameSettingCollection> fSecondsBetweenWindowUpdate;
namespace BSGraphics { extern BSGraphics::Renderer gRenderer; }
static bool bdoneUpdating = false;
extern TES *tes;
extern SettingT<GameSettingCollection> fUnderwaterFullDepth;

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

#ifdef BETAVERSION
SettingT<INISettingCollection> fTestWindTurbulence("fTestWindTurbulence:Weather", 0.2f);

SettingT<INISettingCollection> fTestWindSpeed("fTestWindSpeed:Weather", 0.5f);

SettingT<INISettingCollection> fTestWindAngle("fTestWindAngle:Weather", 9e+01f);

SettingT<INISettingCollection> bWindDebug("bWindDebug:Weather", false);
#endif

BGSDefaultObject VertibirdWeather_DO("VertibirdWeather_DO", 57, "Weather override for when the player is riding a Vertibird.");
const float fFullDepthReciprocal = 1.0f / fUnderwaterFullDepth.Float();

SkySound::SkySound(const BSSoundHandle &arSndHandle, const TESWeather *apWeather, TESWeather::SoundType aeSoundType,
                   const BGSSoundDescriptorForm *apSoundForm) : SndHandle(arSndHandle), pWeather(apWeather), pSoundForm(apSoundForm),
                   eSoundType(aeSoundType), uiData(0) {}

bool SkySound::HandleCheckTime(unsigned int aiInterval) {
    unsigned __int64 tick = GetTickCount64();
    unsigned int uiWhen = uiData;
    unsigned int r8d = GetNextCheck();
    if (static_cast<unsigned int>(tick) > r8d) {
        unsigned int eax = static_cast<unsigned int>(tick) + aiInterval;
        eax ^= uiWhen;
        eax &= ~0x80000000;
        eax ^= uiWhen;
        uiData = eax;
        return true;
    }
    return false;
}

NiFogProperty *Sky::GetFog() const {
    if (pAtmosphere)
        return pAtmosphere->GetFog();
    return 0;
}

void Sky::GetColorsFromTemplate(BGSLightingTemplate *apTemplate, NiColor &arDirColor, NiColor &arAmbientColor, NiColor &arFogColorNear,
    NiColor &arFogColorFar, NiColor &arFogColorHighNear, NiColor &arFogColorHighFar) {
    if (apTemplate) {
        apTemplate->GetDataDirectionalColor(arDirColor);
        apTemplate->GetDataAmbientColor(arAmbientColor);
        apTemplate->GetDataFogColorNear(arFogColorNear);
        apTemplate->GetDataFogColorFar(arFogColorFar);
        apTemplate->GetDataFogColorHighNear(arFogColorHighNear);
        apTemplate->GetDataFogColorHighFar(arFogColorHighFar);
    } else {
        TESObjectCELL *cell = tes->GetInterior();
        if (cell) {
            cell->GetDataDirectionalColor(arDirColor);
            tes->GetInterior()->GetDataAmbientColor(arAmbientColor);
            tes->GetInterior()->GetDataFogNearColor(arFogColorNear);
            tes->GetInterior()->GetDataFogFarColor(arFogColorFar);
            tes->GetInterior()->GetDataFogHighNearColor(arFogColorHighNear);
            tes->GetInterior()->GetDataFogHighFarColor(arFogColorHighFar);
        } else if (pExtLightingOverride) {
            pExtLightingOverride->GetDataDirectionalColor(arDirColor);
            pExtLightingOverride->GetDataAmbientColor(arAmbientColor);
            pExtLightingOverride->GetDataFogColorNear(arFogColorNear);
            pExtLightingOverride->GetDataFogColorFar(arFogColorFar);
            pExtLightingOverride->GetDataFogColorHighNear(arFogColorHighNear);
            pExtLightingOverride->GetDataFogColorHighFar(arFogColorHighFar);
        } else {
            arDirColor = GetInstance()->SkyColor[4];
            arAmbientColor = GetInstance()->SkyColor[3];
            arFogColorNear = GetInstance()->SkyColor[1];
            arFogColorFar = GetInstance()->SkyColor[12];
            arFogColorHighNear = GetInstance()->SkyColor[17];
            arFogColorHighFar = GetInstance()->SkyColor[18];
        }
    }
}

void Sky::GetFogValuesFromTemplate(BGSLightingTemplate *apTemplate, float &afFogNear, float &afFogFar, float &afFogHeightMid,
    float &afFogHeightRange, float &afFogFarHeightMid, float &afFogFarHeightRange, float &afFogPower, float &afFogClamp,
    float &afFogHighDensityScale) {
    if (apTemplate) {
        afFogNear = apTemplate->GetDataFogNearPlane();
        afFogFar = apTemplate->GetDataFogFarPlane();
        afFogHeightMid = apTemplate->GetDataFogHeightMid();
        afFogHeightRange = apTemplate->GetDataFogHeightRange();
        afFogFarHeightMid = apTemplate->GetDataFogFarHeightMid();
        afFogFarHeightRange = apTemplate->GetDataFogFarHeightRange();
        afFogPower = apTemplate->GetDataFogPower();
        afFogClamp = apTemplate->GetDataFogClamp();
        afFogHighDensityScale = apTemplate->GetDataFogHighDensityScale();
    } else {
        TESObjectCELL *pInteriorCell = tes->GetInterior();
        if (pInteriorCell) {
            afFogNear = pInteriorCell->GetDataFogNearPlane();
            afFogFar = tes->GetInterior()->GetDataFogFarPlane();
            afFogHeightMid = tes->GetInterior()->GetDataFogHeightMid();
            afFogHeightRange = tes->GetInterior()->GetDataFogHeightRange();
            afFogFarHeightMid = tes->GetInterior()->GetDataFogFarHeightMid();
            afFogFarHeightRange = tes->GetInterior()->GetDataFogFarHeightRange();
            afFogPower = tes->GetInterior()->GetDataFogPower();
            afFogClamp = tes->GetInterior()->GetDataFogClamp();
            afFogHighDensityScale = tes->GetInterior()->GetDataFogHighDensityScale();
        } else if (pExtLightingOverride) {
            afFogNear = pExtLightingOverride->GetDataFogNearPlane();
            afFogFar = pExtLightingOverride->GetDataFogFarPlane();
            afFogHeightMid = pExtLightingOverride->GetDataFogHeightMid();
            afFogHeightRange = pExtLightingOverride->GetDataFogHeightRange();
            afFogFarHeightMid = pExtLightingOverride->GetDataFogFarHeightMid();
            afFogFarHeightRange = pExtLightingOverride->GetDataFogFarHeightRange();
            afFogPower = pExtLightingOverride->GetDataFogPower();
            afFogClamp = pExtLightingOverride->GetDataFogClamp();
            afFogHighDensityScale = pExtLightingOverride->GetDataFogHighDensityScale();
        } else {
            const float *ffogDistancesA = GetInstance()->GetFogDistances();
            afFogNear = *ffogDistancesA;
            afFogFar = ffogDistancesA[1];
            afFogHeightMid = ffogDistancesA[4];
            afFogHeightRange = ffogDistancesA[5];
            afFogFarHeightMid = ffogDistancesA[6];
            afFogFarHeightRange = ffogDistancesA[7];
            afFogPower = GetInstance()->fFogPower;
            afFogClamp = GetInstance()->fFogClamp;
            afFogHighDensityScale = GetInstance()->fFogHighDensityScale;
        }
    }
    if (afFogFar <= 0.0f || afFogFar > 163840.0f)
        afFogFar = 163840.0f;
    if (afFogNear <= 0.0f || afFogNear > afFogFar)
        afFogNear = afFogFar * 0.17000002f;
}

void Sky::FillCloudColorBlendColors(Sky::COLOR_BLEND &aColorBlend, float &afAlpha, TESWeather *apCurrentWeather,
    TESWeather *apLastWeather, int aiLayer, TESWeather::ColorTime &aeTime1, TESWeather::ColorTime &aeTime2) {
    if (apCurrentWeather) {
        unsigned int uiValue = apCurrentWeather->GetCloudColor(aiLayer, aeTime1);
        aColorBlend.uiRGBVal[0] = uiValue;
        uiValue = apCurrentWeather->GetCloudColor(aiLayer, aeTime2);
        aColorBlend.uiRGBVal[1] = uiValue;
        float fValue = apCurrentWeather->GetCloudAlpha(aiLayer, aeTime1);
        afAlpha = fValue * aColorBlend.fBlend[0];
        fValue = apCurrentWeather->GetCloudAlpha(aiLayer, aeTime2);
        afAlpha = fValue * aColorBlend.fBlend[1] + afAlpha;
        if (apLastWeather) {
            uiValue = apLastWeather->GetCloudColor(aiLayer, aeTime1);
            aColorBlend.uiRGBVal[2] = uiValue;
            uiValue = apLastWeather->GetCloudColor(aiLayer, aeTime2);
            aColorBlend.uiRGBVal[3] = uiValue;
            fValue = apLastWeather->GetCloudAlpha(aiLayer, aeTime1);
            afAlpha = fValue * aColorBlend.fBlend[2] + afAlpha;
            fValue = apLastWeather->GetCloudAlpha(aiLayer, aeTime2);
            afAlpha = fValue * aColorBlend.fBlend[3] + afAlpha;
            if (!aColorBlend.uiRGBVal[0])
                aColorBlend.uiRGBVal[0] = aColorBlend.uiRGBVal[2];
            if (!aColorBlend.uiRGBVal[1])
                aColorBlend.uiRGBVal[1] = aColorBlend.uiRGBVal[3];
            if (!aColorBlend.uiRGBVal[2])
                aColorBlend.uiRGBVal[2] = aColorBlend.uiRGBVal[0];
            if (!aColorBlend.uiRGBVal[3])
                aColorBlend.uiRGBVal[3] = aColorBlend.uiRGBVal[1];
        } else {
            aColorBlend.uiRGBVal[2] = 0;
            aColorBlend.uiRGBVal[3] = 0;
        }
    }
}

float Sky::GetVisibilityMult() const {
    float fresult = 1.0f;
    if (eMode == SM_FULL) {
        float fpercent;
        if (pCurrentWeather)
            fpercent = pCurrentWeather->QVisibilityMult();
        else
            fpercent = 1.0f;
        if (!pCurrentWeather || !pLastWeather)
            return fpercent;
        float t;
        if (pCurrentWeather->QVisibilityMult() > pLastWeather->QVisibilityMult())
            t = fCurrentWeatherPct * 2.0f - fCurrentWeatherPct * fCurrentWeatherPct;
        else
            t = fCurrentWeatherPct * fCurrentWeatherPct;
        fresult = (1.0f - t) * pLastWeather->QVisibilityMult() + pCurrentWeather->QVisibilityMult() * t;
    }
    return fresult;
}

void ColorRGBtoCIELab(const NiColor &rgb, NiColor &aOut) {
    float G = rgb.r;
    float X = rgb.g;
    float CIEb = rgb.b;
    G = G > 0.04045f ? powf((G + 0.055f) / 1.055f, 2.4f) : G / 12.92f;
    X = X > 0.04045f ? powf((X + 0.055f) / 1.055f, 2.4f) : X / 12.92f;
    CIEb = CIEb > 0.04045f ? powf((CIEb + 0.055f) / 1.055f, 2.4f) : CIEb / 12.92f;
    G *= 100.0f;
    X *= 100.0f;
    CIEb *= 100.0f;
    float Y = (G * 0.4124f + X * 0.3576f + CIEb * 0.1805f) / 95.047f;
    float var_Y = (G * 0.2126f + X * 0.7152f + CIEb * 0.0722f) / 100.0f;
    float R = (G * 0.0193f + X * 0.1192f + CIEb * 0.9505f) / 108.883f;
    Y = Y > 0.008856f ? powf(Y, 1.0f / 3.0f) : 7.787f * Y + 16.0f / 116.0f;
    var_Y = var_Y > 0.008856f ? powf(var_Y, 1.0f / 3.0f) : 7.787f * var_Y + 16.0f / 116.0f;
    R = R > 0.008856f ? powf(R, 1.0f / 3.0f) : 7.787f * R + 16.0f / 116.0f;
    aOut.r = 116.0f * var_Y - 16.0f;
    aOut.g = 500.0f * (Y - var_Y);
    aOut.b = 200.0f * (var_Y - R);
}

void Sky::SetWeatherExternal(TESWeather *apWeather, bool abOverride, bool abAccelerate) {
    if (pCurrentWeather) {
        if (abOverride) {
            pOverrideWeather = apWeather;
        } else {
            pDefaultWeather = apWeather;
            PlayerRegionState::QInstance().ClearLastKnownWeatherRegion();
            pCurrentRegion = 0;
        }
        if (!abAccelerate)
            return;
        if (pLastWeather && !(uiFlags & 8)) {
            uiFlags |= 8;
            fAccelBeginPct = fCurrentWeatherPct;
            return;
        }
        if (pLastWeather)
            return;
        uiFlags &= ~0x8;
        fAccelBeginPct = 0.0f;
        return;
    }
    ForceWeather(apWeather, abOverride);
}

TESWeather *Sky::DetermineDefaultWeather(bool abNew) {
    if (!pDefaultWeather || abNew)
        pDefaultWeather = pCurrentClimate->GetRandomWeather();
    if (!pDefaultWeather)
        pDefaultWeather = static_cast<TESWeather *>(TESForm::GetFormByNumericID(350));
    return pDefaultWeather;
}

SettingT<GameSettingCollection> fWeatherDurationMin("fWeatherDurationMin", 1.0f);
SettingT<GameSettingCollection> fWeatherDurationMax("fWeatherDurationMax", 23.0f);

float Sky::GetCurrentWeatherDuration() const {
    float fduration = 0.1f;
    bool bResult = pCurrentClimate && pCurrentWeather;
    if (bResult) {
        float fweatherDurationRange = pCurrentClimate->GetVolatilityIndex() * pCurrentWeather->QVolatilityMult();
        if (fweatherDurationRange > 255.0f) {
            fweatherDurationRange = 255.0f;
        } else if (fweatherDurationRange < 0.0f)
            fweatherDurationRange = 0.0f;
        fduration = (fWeatherDurationMax.uValue.f - fWeatherDurationMin.uValue.f) * (255.0f - fweatherDurationRange) * 0.003921569f + fWeatherDurationMin.uValue.f;
    }
    if (fduration < 0.1f)
        return 0.1f;
    return fduration;
}

void Sky::StopPlayingAllWeatherSounds() {
    for (BSSimpleList<SkySound *> *pSkySoundList2 = pSkySoundList; pSkySoundList2; pSkySoundList2 = pSkySoundList2->GetNext()) {
        if (!pSkySoundList2->GetItem())
            return;
        pSkySoundList2->GetItem()->SndHandle.Stop();
    }
}

void SkySound::Play(float afVol) {
    if (UI::QInstance().QMenuMode() || TES::QLoadingMenuOpen())
        return;
    bool blooped = eSoundType != TESWeather::WST_THUNDER;
    if (pSoundForm && !SndHandle.IsValid())
        BSAudioManager::QInstance().GetSoundHandle(SndHandle, *pSoundForm, 0.0f, blooped ? 2048 : 0, 0);
    if (!blooped || HandleCheckTime(1000)) {
        if (!SndHandle.IsPlaying())
            SndHandle.Play();
    }
    if (fabsf(SndHandle.GetVolume() - afVol) > 0.01f)
        SndHandle.SetVolume(afVol);
}

void Sky::UnloadAllTextures() {
    if (pClouds) {
        pClouds->RemoveTextures();
        pClouds->ClearTransTextures();
    }
    if (pMasser)
        pMasser->RemoveTextures();
    if (pSecunda)
        pSecunda->RemoveTextures();
    if (pSun)
        pSun->RemoveTextures();
    if (pStars)
        pStars->UnloadGeometry();
}

void Sky::Preload(TESObjectCELL *apCell, const NiPoint3 &arLoc) {
    if (pClouds && !pCurrentWeather) {
        TESWeather *puseWeather = pOverrideWeather;
        if (!puseWeather) {
            if (apCell) {
                PlayerRegionState::Data regionData;
                PlayerRegionState::DetermineRegionStateFromLocation(*apCell, arLoc, regionData);
                if (regionData.pLastKnownWeatherRegion)
                    puseWeather = regionData.pLastKnownWeatherRegion->SelectWeather();
            }
            if (!puseWeather && pCurrentClimate) {
                if (!pDefaultWeather) {
                    pDefaultWeather = pCurrentClimate->GetRandomWeather();
                    if (!pDefaultWeather)
                        pDefaultWeather = static_cast<TESWeather *>(TESForm::GetFormByNumericID(350));
                }
                puseWeather = pDefaultWeather;
            }
        }
        if (puseWeather)
            pClouds->SetBaseTexturesFromWeather(*puseWeather);
    }
    InitMoons();
    ReloadAllTextures();
}

void Sky::SetFastTravel(bool abOn) {
    if (abOn)
        uiFlags |= 0x10;
    else
        uiFlags &= ~0x10;
}

void Sky::FinishLoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    if (spCurrentReferenceEffect) {
        spCurrentReferenceEffect->FinishLoadGame(apLoadGameBuffer);
        ProcessLists::QInstance().AddTempEffect(spCurrentReferenceEffect);
    }
    if (spLastReferenceEffect) {
        spLastReferenceEffect->FinishLoadGame(apLoadGameBuffer);
        ProcessLists::QInstance().AddTempEffect(spLastReferenceEffect);
    }
    if (pClouds && eMode >= SM_SKYDOME_ONLY && eMode <= SM_FULL) {
        pClouds->ForceTransTextureUpdate();
        if (!pLastWeather) {
            if (pCurrentWeather)
                pClouds->SetBaseTexturesFromWeather(*pCurrentWeather);
        } else {
            pClouds->SetBaseTexturesFromWeather(*pLastWeather);
        }
    }
    uiFlags &= ~0x400000;
    Update(0.0f);
}

void Sky::Revert(BGSLoadGameBuffer *apLoadGameBuffer) {
    ResetWeather();
    ClearSavedWeatherState();
}

void Sky::ClearReferenceEffects() {
    if (spCurrentReferenceEffect) {
        spCurrentReferenceEffect->SetController(0);
        spCurrentReferenceEffect = 0;
    }
    if (spLastReferenceEffect) {
        spLastReferenceEffect->SetController(0);
        spLastReferenceEffect = 0;
    }
}

void Sky::ClearReferenceEffect(NiPointer<ReferenceEffect> &arspRefEffect) {
    if (arspRefEffect) {
        arspRefEffect->SetController(0);
        arspRefEffect = 0;
    }
}

void Sky::UpdateWindowReflections(float afSecondsPassed) {
    AutoMemContext tempMemContext(MC_GAME_SKY, true, BS_FILE, 3584);
    bool bcullMoons = false;
    if (!TESWaterSystem::QInstance().GetPlayerUnderwater()) {
        if (fWindowReflectionTimer >= fSecondsBetweenWindowUpdate.uValue.f || !bdoneUpdating) {
            fWindowReflectionTimer = 0.0f;
            SKY_MODE oldmode = eMode;
            if (tes && tes->GetInterior()) {
                eMode = SM_FULL;
                UpdateColors();
                UpdateFog();
                if (GetAtmosphere())
                    GetAtmosphere()->Update(this, afSecondsPassed);
                if (GetClouds())
                    GetClouds()->Update(this, afSecondsPassed);
                if (GetMoonsRoot()) {
                    bcullMoons = GetMoonsRoot()->GetAppCulled();
                    GetMoonsRoot()->SetAppCulled(true);
                }
                NiColor horizon;
                horizon.r = SkyColor[8].r * 0.5f;
                horizon.g = SkyColor[8].g * 0.5f;
                horizon.b = SkyColor[8].b * 0.5f;
                NiColor kClearColor = horizon;
                BSGraphics::gRenderer.SetClearColor(kClearColor.r, kClearColor.g, kClearColor.b, 1.0f);
            }
            if (tes && tes->GetInterior()) {
                eMode = oldmode;
                Update(0.0f);
                if (GetMoonsRoot())
                    GetMoonsRoot()->SetAppCulled(bcullMoons);
                BSGraphics::gRenderer.RestorePreviousClearColor();
            }
        } else {
            fWindowReflectionTimer += afSecondsPassed;
        }
    }
}

void Sky::UpdateLightFadeFromTemplate() {}

void Sky::RemoveReferenceEffect(ReferenceEffect *apEffect) {
    if (pInstance) {
        if (pInstance->spCurrentReferenceEffect == apEffect)
            pInstance->spCurrentReferenceEffect = 0;
        else if (pInstance->spLastReferenceEffect == apEffect)
            pInstance->spLastReferenceEffect = 0;
    }
}

BGSArtObject *Sky::GetCurrentEffectArt() {
    return pInstance && pInstance->pCurrentWeather && pInstance->pCurrentWeather->QReferenceEffect() ?
        pInstance->pCurrentWeather->QReferenceEffect()->QArtObject() : 0;
}

TESRegion *Sky::GetRegionForWeather() {
    if (tes->GetInterior()) {
        TESRegion *pSkyRegion = tes->GetInterior()->GetSkyRegion();
        if (!pSkyRegion)
            return PlayerRegionState::QInstance().QLastKnownWeatherRegion();
        return pSkyRegion;
    }
    return PlayerRegionState::QInstance().QLastKnownWeatherRegion();
}

TESWeather *Sky::FindWeatherOfType(unsigned int auiFlagNum) const {
    TESRegion *pskyregion = 0;
    TESObjectCELL *source = tes->GetInterior();
    if (source)
        pskyregion = source->GetSkyRegion();
    if (!pskyregion)
        pskyregion = PlayerRegionState::QInstance().QLastKnownWeatherRegion();
    if (pskyregion)
        return pskyregion->GetWeatherOfType(auiFlagNum);
    TESClimate *component = pCurrentClimate;
    if (component)
        return component->GetWeatherOfType(auiFlagNum);
    return 0;
}

SkyStaticFindFunctor::SkyStaticFindFunctor(const TESBoundObject &arTargetObj) : rTargetObj(arTargetObj), bFound(false) {}

BSContainer::ForEachResult SkyStaticFindFunctor::operator()(TESObjectSTAT *apSkyStaticBase) {
    if (apSkyStaticBase && apSkyStaticBase->GetFormID() == rTargetObj.GetFormID()) {
        bFound = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

void Sky::AddSkyStaticReference(BSPointerHandle<TESObjectREFR> ahRef) {
    NiPointer<TESObjectREFR> reference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, reference);
    if (reference && reference->GetObjectReference()->GetFormTypeAsChar() == STAT_ID) {
        unsigned int uiindex = SkyStaticRefDataA.Add<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<>>>(ahRef);
        bool previous = uiFlags & 0x400000 ? true : false;
        uiFlags &= ~0x400000;
        UpdateSkyStaticReference(SkyStaticRefDataA[uiindex]);
        SetUseCachedSkyStaticData(previous);
    }
}

void Sky::ReleaseWeatherOverride() {
    if (pOverrideWeather) {
        uiFlags |= 0x200000;
        pOverrideWeather = 0;
    }
}

void Sky::SetWetnessEnvMap(const BSFixedString &arName) const {
    if (pPrecip)
        pPrecip->SetWetnessEnvMap(arName);
}

unsigned char TempLoadGameBuffer::GetVersion() {
    return 255;
}
