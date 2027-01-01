#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bspointerhandle.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesclimate.h"
#include "shared/tesforms/world/tesweather.h"

class Atmosphere;
class BGSArtObject;
class BGSLightingTemplate;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSSoundDescriptorForm;
class BSFixedString;
class BSFogProperty;
class BSMultiBoundNode;
class BSTArrayHeapAllocator;
class Clouds;
class ImageSpaceModifierInstanceForm;
class Moon;
class NiFogProperty;
class NiNode;
class NiPoint3;
class NiTexture;
class Precipitation;
class ReferenceEffect;
class Sky;
class SkySound;
class Stars;
class Sun;
class TESClimate;
class TESImageSpace;
class TESObjectCELL;
class TESObjectREFR;
class TESRegion;
struct WindUpdateData;
template <class T> class BSSimpleList;
template <class T> class SettingT;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace NVGodrays { struct MediumSettings; struct PostprocessSettings; }

class SkySound {
    SkySound();
public:
    SkySound(const BSSoundHandle & arSndHandle, const TESWeather * apWeather, TESWeather::SoundType aeSoundType, const BGSSoundDescriptorForm * apSoundForm);
    bool HandleCheckTime(unsigned int aiInterval);
    bool IsFlaggedToBeKilled() const { return (uiData & 0x80000000) > 0; }
    unsigned int GetNextCheck() const { return uiData & 0x7fffffff; }
    void FlagToKill() { uiData |= 0x80000000; }
    void SetNextCheck(unsigned int uiWhen) { uiData = (uiData & 0x80000000) | (uiWhen & 0x7fffffff); }
    void Play(float afVol);
private:
    static const unsigned int uiKillMask;
public:
    static unsigned char ucThunderCount;
    BSSoundHandle SndHandle;  // 0x0
    const TESWeather * pWeather;  // 0x8
    const BGSSoundDescriptorForm * pSoundForm;  // 0x10
    TESWeather::SoundType eSoundType;  // 0x18
private:
    unsigned int uiData;  // 0x1c
};

class Sky {
public:
    enum SKY_MODE {
        SM_NONE,
        SM_INTERIOR,
        SM_SKYDOME_ONLY,
        SM_FULL,
        SM_COUNT,
    };
    struct COLOR_BLEND {
        unsigned int uiRGBVal[4];  // 0x0
        float fBlend[4];  // 0x10
    };
    enum FogDistance {
        FOG_NEAR,
        FOG_FAR,
        FOG_WATER_NEAR,
        FOG_WATER_FAR,
        FOG_HEIGHT_MID,
        FOG_HEIGHT_RANGE,
        FOG_FAR_HEIGHT_MID,
        FOG_FAR_HEIGHT_RANGE,
        FOG_NUM_DISTANCES,
    };
    enum WeatherStateOperation {
        WSO_SAVE,
        WSO_RESTORE,
        WSO_CLEAR,
    };
    class SkyStaticRefData {
    public:
        SkyStaticRefData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {
            Data.First = ahRef;
            Data.Second = 0;
        }
        bool operator==(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const { return Data.First == ahRef; }
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QRefrHandle() const { return Data.First; }
        bool IsValidForCurrentWeather() const { return Data.Second & 1; }
        bool IsValidForLastWeather() const { return (Data.Second >> 1) & 1; }
        void SetValidForCurrentWeather(bool abSetting) {
            if (abSetting)
                Data.Second |= 1;
            else
                Data.Second &= ~1;
        }
        void SetValidForLastWeather(bool abSetting) {
            if (abSetting)
                Data.Second |= 2;
            else
                Data.Second &= ~2;
        }
    private:
        BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, unsigned char> Data;  // 0x0
    };
private:
    virtual ~Sky();
protected:
    BGSLightingTemplate * GetCurrentRoomLightingTemplate() const;
    BGSLightingTemplate * GetPreviousRoomLightingTemplate() const;
    void PerformWeatherStateOp(Sky::WeatherStateOperation aeOperation);
private:
    Sky();
public:
    static Sky * GetInstance();
    void DeleteInstance() {
        delete pInstance;
        pInstance = 0;
    }
    void SetWetnessEnvMap(const BSFixedString & arName) const;
    NiNode *GetRoot() const { return spRoot; }
    NiNode *GetMoonsRoot() const { return spMoonsRoot; }
    Atmosphere *GetAtmosphere() const { return pAtmosphere; }
    Stars *GetStars() const { return pStars; }
    Sun *GetSun() const { return pSun; }
    Clouds *GetClouds() const { return pClouds; }
    Moon * GetMasser() const;
    Moon * GetSecunda() const;
    Precipitation *GetPrecip() const { return pPrecip; }
    float GetCurrentGameHour() const { return fCurrentGameHour; }
    Sky::SKY_MODE GetMode() const { return eMode; }
    NiFogProperty * GetFog() const;
    TESClimate *GetCurrentClimate() const { return pCurrentClimate; }
    TESWeather *GetCurrentWeather() const { return pCurrentWeather; }
    TESWeather *GetLastWeather() const { return pLastWeather; }
    TESWeather * QOverrideWeather() const;
    bool GetWeatherUpdateFlag() const { return (uiFlags & 3) > 0; }
    float GetCurrentWeatherPct() const { return fCurrentWeatherPct; }
    bool GetIsUnderwater() const { return (uiFlags & 4) > 0; }
    bool GetWindUpdateFlag() const { return (uiFlags & 0x100000) > 0; }
    const NiColor &GetUpperSkyColor() const { return SkyColor[TESWeather::SKY_UPPER]; }
    const NiColor &GetLowerSkyColor() const { return SkyColor[TESWeather::SKY_LOWER]; }
    const NiColor &GetFogColorNear() const { return SkyColor[TESWeather::FOG_NEAR]; }
    const NiColor &GetFogColorFar() const { return SkyColor[TESWeather::FOG_FAR]; }
    const NiColor &GetFogColorHighNear() const { return SkyColor[TESWeather::FOG_HIGH_NEAR]; }
    const NiColor &GetFogColorHighFar() const { return SkyColor[TESWeather::FOG_HIGH_FAR]; }
    const NiColor &GetWaterFogColor() const { return WaterFogColor; }
    const NiColor &GetAmbientLightColor() const { return SkyColor[TESWeather::AMBIENT]; }
    const NiColor &GetSunLightColor() const { return SkyColor[TESWeather::SUNLIGHT]; }
    const NiColor &GetEffectLightColor() const { return SkyColor[TESWeather::EFFECT_LIGHTING]; }
    const NiColor &GetSunLightSpecularColor() const { return SunSpecularColor; }
    const NiColor &GetSunColor() const { return SkyColor[TESWeather::SUN]; }
    const NiColor &GetStarsColor() const { return SkyColor[TESWeather::STARS]; }
    const NiColor &GetHorizonColor() const { return SkyColor[TESWeather::HORIZON]; }
    const NiColor &GetCloudLODColor() const { return SkyColor[TESWeather::CLOUD_LOD]; }
    const NiColor &GetCloudLODAmbientColor() const { return SkyColor[TESWeather::CLOUD_LOD_AMBIENT]; }
    const NiColor &GetWaterMultiplierColor() const { return SkyColor[TESWeather::WATER_MULT]; }
    const NiColor &GetSunglareColor() const { return SkyColor[TESWeather::SUN_GLARE]; }
    const NiColor &GetMoonglareColor() const { return SkyColor[TESWeather::MOON_GLARE]; }
    const NiColor &GetSkyStaticColor() const { return SkyColor[TESWeather::SKY_STATICS]; }
    float GetWindSpeed() const { return fWindSpeed; }
    float GetWindAngle() const { return fWindAngle; }
    float GetWindTurbulence() const { return fWindTurbulence; }
    const float *GetFogDistances() const { return fFogDistances; }
    const float GetFogPower() const { return fFogPower; }
    const float GetFogClamp() const { return fFogClamp; }
    const float GetFogHeight() const { return fFogHeight; }
    const float GetFogHighDensityScale() const { return fFogHighDensityScale; }
    void GetWindUpdateData(WindUpdateData & arUpdateData) const;
    float GetVisibilityMult() const;
    void GetGodraysSettings(NVGodrays::MediumSettings * apMedium, NVGodrays::PostprocessSettings * apPost);
    float GetSunsetBegin();
    float GetSunsetEnd();
    float GetSunriseBegin();
    float GetSunriseEnd();
    float GetBeginSunriseColors();
    float GetEndSunsetColors();
    bool GetHideSky() const { return (uiFlags >> 7) & 1; }
    void SetHideSky(bool abVal) {
        if (abVal)
            uiFlags |= 0x80;
        else
            uiFlags &= ~0x80;
    }
    void ForceNextRoom() { uiFlags |= 0x100; }
    void StartSkyBlend();
    bool QIsSkyBlending() const { return (uiFlags & 0x800000) ? true : false; }
    BGSLightingTemplate *QExtLightingTemplate() const { return pExtLightingOverride; }
    void SetExtLightingTemplate(BGSLightingTemplate *apVal) { pExtLightingOverride = apVal; }
    void SkipWeatherTransition() { uiFlags |= 0x1000000; }
    float GetFlash() const { return fFlash; }
    void SetCurrentGameHour(float);
    void SetMode(Sky::SKY_MODE aeNewMode);
    void InvalidateCachedValues() { uiFlags |= 0x7E00; }
    void SetAcceleration(bool abOn);
    void SetFastTravel(bool abOn);
    void Initialize(BSMultiBoundNode * apRoot, BSFogProperty * apFog);
    void Update(float afSecondsPassed);
    void UpdateInterior(float afSecondsPassed);
    void UpdateWeather();
    void UpdateColors();
    void UpdateFog();
    void UpdateWind();
    void UpdateSound();
    void UpdateAurora();
    void UpdateWindowReflections(float afSecondsPassed);
    void SetColor(NiColor & aColor, Sky::COLOR_BLEND * apColorBlend, float afAddFlash) const;
    void SetCurrentClimate(TESClimate * apClimate, bool abForce);
    void HandleClimateChange();
    void InitMoons();
    void SetWeatherExternal(TESWeather * apWeather, bool abOverride, bool abAccelerate);
    void ResetWeather();
    void ForceWeather(TESWeather * apWeather, bool abOverride);
    void ReleaseWeatherOverride();
    TESWeather * DetermineDefaultWeather(bool abNew);
    void UpdateHDRValues();
    void UpdateColorsFromTemplate();
    void UpdateFogFromTemplate();
    void UpdateLightFadeFromTemplate();
    void SetDirectionalAmbientBlend(Sky::COLOR_BLEND * apColorBlend, TESWeather * apCurrentWeather, TESWeather * apLastWeather, TESWeather::ColorTime aeTime1, TESWeather::ColorTime aeTime2);
    void FillColorBlend(Sky::COLOR_BLEND & aColorBlend, TESWeather::ColorTime & aeTime1, TESWeather::ColorTime & aeTime2, float aWeatherPct);
    void FillColorBlend(Sky::COLOR_BLEND & aColorBlend, TESWeather::ColorTime & aeTime1, TESWeather::ColorTime & aeTime2);
    void FillColorBlendColors(Sky::COLOR_BLEND & aColorBlend, TESWeather * apCurrentWeather, TESWeather * apLastWeather, TESWeather::ColorType aeColorType, TESWeather::ColorTime & aeTime1, TESWeather::ColorTime & aeTime2);
    void FillCloudColorBlendColors(Sky::COLOR_BLEND & aColorBlend, float & afAlpha, TESWeather * apCurrentWeather, TESWeather * apLastWeather, int aiLayer, TESWeather::ColorTime & aeTime1, TESWeather::ColorTime & aeTime2);
    bool IsRaining() const;
    bool IsSnowing() const;
    TESWeather * FindWeatherOfType(unsigned int auiFlagNum) const;
    void GetColorsFromTemplate(BGSLightingTemplate * apTemplate, NiColor & arDirColor, NiColor & arAmbientColor, NiColor & arFogColorNear, NiColor & arFogColorFar, NiColor & arFogColorHighNear, NiColor & arFogColorHighFar);
    void GetFogValuesFromTemplate(BGSLightingTemplate * apTemplate, float & afFogNear, float & afFogFar, float & afFogHeightMid, float & afFogHeightRange, float & afFogFarHeightMid, float & afFogFarHeightRange, float & afFogPower, float & afFogClamp, float & afFogHighDensityScale);
    void GetDirectionalAmbientColorsFromTemplate(BGSLightingTemplate * apTemplate0, BGSLightingTemplate * apTemplate1, float afBlend, NiColor (*aColors)[2], NiColor & arSpecularTint, float & arSpecularFresnel);
    static TESRegion * GetRegionForWeather();
    void UnloadAllTextures();
    void ReloadAllTextures();
    void Preload(TESObjectCELL * apCell, const NiPoint3 & arLoc);
    void UpdateMoonPhase(bool abUpdate) {
        if (abUpdate)
            uiFlags |= 0x20;
        else
            uiFlags &= ~0x20;
    }
    void ActivateWeatherSounds(const TESWeather * apWeather);
    void StopPlayingAllWeatherSounds();
    bool FindSkySound(const BGSSoundDescriptorForm * apSoundForm, const TESWeather * apWeather) const;
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void FinishLoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void Revert(BGSLoadGameBuffer *);
    void UpdateEffects();
    static void RemoveReferenceEffect(ReferenceEffect * apEffect);
    static BGSArtObject * GetCurrentEffectArt();
    static bool ReferenceEffectRotatesWithCamera();
    void ClearReferenceEffects();
    static void ClearReferenceEffect(NiPointer<ReferenceEffect> & arspRefEffect);
    static void SetEffectsEnabled(bool aEnabled) { EffectsEnabled = aEnabled; }
    void SaveWeatherState() { PerformWeatherStateOp(WSO_SAVE); }
    void RestoreSavedWeatherState() { PerformWeatherStateOp(WSO_RESTORE); }
    void ClearSavedWeatherState();
    void StoreCloudTextures();
    void ClearStoredCloudTextures();
    void PreloadWorldMapSkyTextures();
    void ClearWorldMapSkyTextures();
    void ClearSounds(bool abDestruct);
    void AddSkyStaticReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void RemoveSkyStaticReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    void UpdateSkyStaticReferences();
    bool UpdateSkyStaticReference(Sky::SkyStaticRefData & arData);
    bool GetUseCachedSkyStaticData() const { return (uiFlags >> 22) & 1; }
    void SetUseCachedSkyStaticData(bool abSetting) {
        if (abSetting)
            uiFlags |= 0x400000;
        else
            uiFlags &= ~0x400000;
    }
    float GetCurrentWeatherDuration() const;
    float GetCurrentWeatherTimeElapsed() const;
    static float QDaytimeColorExtension();
private:
    static Sky * pInstance;
    static SettingT<GameSettingCollection> fDaytimeColorExtension;
    static bool EffectsEnabled;
protected:
    NiPointer<BSMultiBoundNode> spRoot;  // 0x8
    NiPointer<NiNode> spMoonsRoot;  // 0x10
    NiPointer<NiNode> spAuroraRoot;  // 0x18
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hAurora3d;  // 0x20
    BGSLightingTemplate * pExtLightingOverride;  // 0x28
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentRoom;  // 0x30
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPreviousRoom;  // 0x34
    float fLightingTransition;  // 0x38
    float fLightingTransitionTimer;  // 0x3c
    TESClimate * pCurrentClimate;  // 0x40
    TESWeather * pCurrentWeather;  // 0x48
    TESWeather * pLastWeather;  // 0x50
    TESWeather * pDefaultWeather;  // 0x58
    TESWeather * pOverrideWeather;  // 0x60
    TESRegion * pCurrentRegion;  // 0x68
    Atmosphere * pAtmosphere;  // 0x70
    Stars * pStars;  // 0x78
    Sun * pSun;  // 0x80
    Clouds * pClouds;  // 0x88
    Moon * pMasser;  // 0x90
    Moon * pSecunda;  // 0x98
    Precipitation * pPrecip;  // 0xa0
    NiColor SkyColor[19];  // 0xa8
    NiColor PrevSkyColorA[19];  // 0x18c
    NiColor PrevDirAmbColorsA[3][2];  // 0x270
    NiColorA PrevSpecTintFres;  // 0x2b8
    TESImageSpace * pPrevImageSpace;  // 0x2c8
    float fPrevFogDistancesA[8];  // 0x2d0
    float fPrevFogHeight;  // 0x2f0
    float fPrevFogPower;  // 0x2f4
    float fPrevFogClamp;  // 0x2f8
    float fPrevFogHighDensityScale;  // 0x2fc
    float fLastExtWetness;  // 0x300
    NiColor WaterFogColor;  // 0x304
    NiColor SunSpecularColor;  // 0x310
    float fWindSpeed;  // 0x31c
    float fWindAngle;  // 0x320
    float fWindTurbulence;  // 0x324
    float fFogDistances[8];  // 0x328
    float fFogHeight;  // 0x348
    float fFogPower;  // 0x34c
    float fFogClamp;  // 0x350
    float fFogHighDensityScale;  // 0x354
    float fCurrentGameHour;  // 0x358
    float fLastWeatherUpdate;  // 0x35c
    float fCurrentWeatherPct;  // 0x360
    float fLastWindDirection;  // 0x364
    float fLastWindDirectionRange;  // 0x368
    Sky::SKY_MODE eMode;  // 0x36c
    BSSimpleList<SkySound *> * pSkySoundList;  // 0x370
    float fFlash;  // 0x378
    unsigned __int64 uiFlashTime;  // 0x380
    unsigned int uiLastMoonPhaseUpdate;  // 0x388
    float fWindowReflectionTimer;  // 0x38c
    float fAccelBeginPct;  // 0x390
    unsigned int uiFlags;  // 0x394
    ImageSpaceModifierInstanceForm * pCurrentWeatherImageSpaceMod;  // 0x398
    ImageSpaceModifierInstanceForm * pCurrentWeatherImageSpaceMod2;  // 0x3a0
    ImageSpaceModifierInstanceForm * pLastWeatherImageSpaceMod;  // 0x3a8
    ImageSpaceModifierInstanceForm * pLastWeatherImageSpaceMod2;  // 0x3b0
    NiColor DirectionalAmbientColorsA[3][2];  // 0x3b8
    NiColor AmbientSpecularTint;  // 0x400
    float fAmbientSpecularFresnel;  // 0x40c
    float fAuroraInStart;  // 0x410
    float fAuroraIn;  // 0x414
    float fAuroraOutStart;  // 0x418
    float fAuroraOut;  // 0x41c
    NiPointer<ReferenceEffect> spCurrentReferenceEffect;  // 0x420
    NiPointer<ReferenceEffect> spLastReferenceEffect;  // 0x428
    SkyEffectController EffectController;  // 0x430
    BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator> StoredCloudTexturesA;  // 0x438
    BSTArray<NiPointer<NiTexture>, BSTArrayHeapAllocator> StoredWorldMapCloudTexturesA;  // 0x450
    BSTArray<Sky::SkyStaticRefData, BSTArrayHeapAllocator> SkyStaticRefDataA;  // 0x468
};
