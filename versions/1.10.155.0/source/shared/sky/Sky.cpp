#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoretypes.h"
#include "bscore/bssimplelist.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsfogproperty.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playerregionstate.h"
#include "game/ai/processlists.h"
#include "game/magic/referenceeffect.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/nifogproperty.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/regions/tesregion.h"
#include "shared/sky/atmosphere.h"
#include "shared/sky/clouds.h"
#include "shared/sky/moon.h"
#include "shared/sky/precipitation.h"
#include "shared/sky/sky.h"
#include "shared/sky/sky.local.h"
#include "shared/sky/stars.h"
#include "shared/sky/sun.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/bgsreferenceeffect.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesweather.h"

extern TES *tes;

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

SkySound::SkySound(const BSSoundHandle &arSndHandle, const TESWeather *apWeather, TESWeather::SoundType aeSoundType,
                   const BGSSoundDescriptorForm *apSoundForm) : SndHandle(arSndHandle), pWeather(apWeather), pSoundForm(apSoundForm),
                   eSoundType(aeSoundType), uiData(0) {}

NiFogProperty *Sky::GetFog() const {
    if (pAtmosphere)
        return pAtmosphere->GetFog();
    return 0;
}

SettingT<GameSettingCollection> fWeatherDurationMin("fWeatherDurationMin", 1.0f);
SettingT<GameSettingCollection> fWeatherDurationMax("fWeatherDurationMax", 23.0f);

void Sky::StopPlayingAllWeatherSounds() {
    for (BSSimpleList<SkySound *> *pSkySoundList2 = pSkySoundList; pSkySoundList2; pSkySoundList2 = pSkySoundList2->GetNext()) {
        if (!pSkySoundList2->GetItem())
            return;
        pSkySoundList2->GetItem()->SndHandle.Stop();
    }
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

SkyStaticFindFunctor::SkyStaticFindFunctor(const TESBoundObject &arTargetObj) : rTargetObj(arTargetObj), bFound(false) {}

BSContainer::ForEachResult SkyStaticFindFunctor::operator()(TESObjectSTAT *apSkyStaticBase) {
    if (apSkyStaticBase && apSkyStaticBase->GetFormID() == rTargetObj.GetFormID()) {
        bFound = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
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
