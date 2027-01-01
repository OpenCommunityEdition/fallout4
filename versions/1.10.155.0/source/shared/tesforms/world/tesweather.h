#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formcomponents/testexture1024.h"
#include "shared/misc/bgsdirectionalambientlightingcolors.h"

class BGSGodRays;
class BGSLensFlare;
class BGSReferenceEffect;
class BGSShaderParticleGeometryData;
class BGSSoundDescriptorForm;
class BSTArrayHeapAllocator;
class MagicItem;
class NiPoint2;
class TESFile;
class TESImageSpace;
class TESObjectSTAT;
class TESTexture;
struct ImageSpaceBaseData;
struct ImageSpaceLUTData;
namespace BSStreamer { class ScrapStreamer; }

class TESWeather : public TESForm {
public:
    enum WeatherData {
        WD_WIND_SPEED,
        WD_CLOUD_SPEEDY,
        WD_CLOUD_SPEEDX,
        WD_TRANS_DELTA,
        WD_SUN_GLARE,
        WD_SUN_DAMAGE,
        WD_BEGIN_PRECIP,
        WD_END_PRECIP,
        WD_BEGIN_THUNDER,
        WD_END_THUNDER,
        WD_THUNDER_FREQ,
        WD_FLAGS,
        WD_LIGHTNING_R,
        WD_LIGHTNING_G,
        WD_LIGHTNING_B,
        WD_BEGIN_EFFECT,
        WD_END_EFFECT,
        WD_WIND_DIR,
        WD_WIND_DIR_RANGE,
        WD_WIND_TURBULENCE,
        WD_COUNT,
    };
    enum FogData {
        NEAR_DIST_DAY,
        FAR_DIST_DAY,
        NEAR_DIST_NIGHT,
        FAR_DIST_NIGHT,
        FOG_POWER_DAY,
        FOG_POWER_NIGHT,
        FOG_CLAMP_DAY,
        FOG_CLAMP_NIGHT,
        HEIGHT_MID_DAY,
        HEIGHT_RANGE_DAY,
        HEIGHT_MID_NIGHT,
        HEIGHT_RANGE_NIGHT,
        FOG_HIGH_DENSITY_SCALE_DAY,
        FOG_HIGH_DENSITY_SCALE_NIGHT,
        FAR_HEIGHT_MID_DAY,
        FAR_HEIGHT_RANGE_DAY,
        FAR_HEIGHT_MID_NIGHT,
        FAR_HEIGHT_RANGE_NIGHT,
        FD_COUNT,
    };
    enum ColorType {
        SKY_UPPER,
        FOG_NEAR,
        UNUSED,
        AMBIENT,
        SUNLIGHT,
        SUN,
        STARS,
        SKY_LOWER,
        HORIZON,
        EFFECT_LIGHTING,
        CLOUD_LOD,
        CLOUD_LOD_AMBIENT,
        FOG_FAR,
        SKY_STATICS,
        WATER_MULT,
        SUN_GLARE,
        MOON_GLARE,
        FOG_HIGH_NEAR,
        FOG_HIGH_FAR,
        NUM_TYPES,
    };
    enum ColorTime {
        SUNRISE,
        DAY,
        SUNSET,
        NIGHT,
        EARLY_SUNRISE,
        LATE_SUNRISE,
        EARLY_SUNSET,
        LATE_SUNSET,
        NUM_TIMES,
        OLD_NUM_TIMES = 4,
    };
    enum SoundType {
        WST_DEFAULT,
        WST_PRECIP,
        WST_WIND,
        WST_THUNDER,
        WST_COUNT,
    };
    enum WeatherDataFlag {
        WDF_PLEASANT = 1,
        WDF_CLOUDY,
        WDF_RAINY = 4,
        WDF_SNOW = 8,
        WDF_PERM_AURORA = 16,
        WDF_AURORA_FOLLOWS_SUN = 32,
        WDF_RAIN_OCCLUSION = 64,
        WDF_HUD_RAIN = 128,
    };
    struct WeatherSound {
        WeatherSound();
        WeatherSound(BGSSoundDescriptorForm *, TESWeather::SoundType);
        void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
        BGSSoundDescriptorForm * pSoundForm;  // 0x0
        TESWeather::SoundType eType;  // 0x8
    };
    class WeatherSoundList : public BSSimpleList<TESWeather::WeatherSound *> {
    public:
        void FlushList();
    };
    enum SpellContext {
        TWSC_APPLY_ON_LIGHTNING,
        TWSC_APPLY_WHEN_ACTIVE,
        TWSC_COUNT,
    };
    struct SpellData {
        static unsigned int GetSaveSize();
        SpellData();
        void Clear();
        bool operator==(const TESWeather::SpellData &) const;
        bool operator!=(const TESWeather::SpellData &) const;
        TESWeather::SpellData & operator=(const TESWeather::SpellData &);
        void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
        MagicItem * pSpell;  // 0x0
        float fThreshold;  // 0x8
    };
    struct SkyStaticFunctor {
        virtual BSContainer::ForEachResult operator()(TESObjectSTAT *) = 0;
    };
    static TESWeather::WeatherDataFlag GetWeatherDataFlag(unsigned int auiFlagNum);
    bool QPermanentAurora() const;
    bool QAuroraFollowsSun() const;
    void SetPermanentAurora(bool);
    void SetAuroraFollowsSun(bool);
    MagicItem * CheckApplySpell(TESWeather::SpellContext aeContext, float afData) const;
    MagicItem * GetSpell(TESWeather::SpellContext aeContext) const;
    TESWeather();
    virtual ~TESWeather();
    unsigned int QNumCloudLayers() const;
    void SetNumCloudLayers(unsigned int);
    const TESTexture * GetCloudTexture(int aiLayer) const;
    float GetFogData(TESWeather::FogData aType) const;
    const TESWeather::WeatherSoundList * GetSoundList() const;
    bool GetCloudLayerEnabled(unsigned int auiLayer) const;
    void SetCloudLayerEnabled(unsigned int, bool);
    void ForEachSkyStatic(TESWeather::SkyStaticFunctor & arFunctor) const;
    TESImageSpace * GetImageSpace(unsigned int auiTime) const;
    void SetImageSpace(unsigned int auiTime, TESImageSpace * apImageSpace);
    BGSGodRays * GetGodRays(unsigned int auiTime) const;
    void SetGodRays(unsigned int, BGSGodRays *);
    float GetWeatherData(TESWeather::WeatherData aeType, float fMax, float fMin) const;
    unsigned char GetWeatherDataRaw(TESWeather::WeatherData aeType) const;
    void GetCloudLayerSpeed(unsigned int auiLayer, NiPoint2 * apOut, float fMax, float fMin) const;
    unsigned int GetColor(TESWeather::ColorType aeColorType, TESWeather::ColorTime aeColorTime) const;
    void SetColor(TESWeather::ColorType, TESWeather::ColorTime, unsigned int);
    float GetFogColorScale(TESWeather::ColorType aeColorType, TESWeather::ColorTime aeColorTime);
    void SetFogColorScale(TESWeather::ColorType, TESWeather::ColorTime, float);
    unsigned int GetCloudColor(unsigned int auiLayer, TESWeather::ColorTime aeColorTime) const;
    void SetCloudColor(unsigned int auiLayer, TESWeather::ColorTime aeColorTime, unsigned int auiColor);
    float GetCloudAlpha(unsigned int auiLayer, TESWeather::ColorTime aeColorTime) const;
    unsigned int GetDirectionalAmbientLightingColor(TESWeather::ColorTime aeColorTime, BGSDirectionalAmbientLightingColors::ColorIndex aeAxis) const;
    void SetDirectionalAmbientLightingColor(TESWeather::ColorTime, BGSDirectionalAmbientLightingColors::ColorIndex, unsigned int);
    float GetAmbientFresnelPower(TESWeather::ColorTime aeColorTime) const;
    const BGSShaderParticleGeometryData * QPrecipitationData() const;
    BGSReferenceEffect * QReferenceEffect() const;
    bool IsPleasant() const;
    bool IsCloudy() const;
    bool IsRain() const;
    bool IsSnow() const;
    bool QEnableRainOcclusion() const;
    bool QEnableHUDRain() const;
    bool QAurora() const;
    const char * QAuroraModel() const;
    BGSLensFlare * QLensFlare() const;
    float QVolatilityMult() const;
    float QVisibilityMult() const;
private:
    void SetFlag(TESWeather::WeatherDataFlag, bool);
public:
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void InitializeData();
    virtual void ClearData();
    void MakeDefault();
    static const int MAX_CLOUD_LAYERS;
    static const unsigned int uiTypeID;
    static ImageSpaceBaseData kImageSpaceBaseData;
    static ImageSpaceLUTData kImageSpaceLUTData;
    TESWeather::SpellContext eContext;  // 0x20
protected:
    TESTexture1024 cloudTexture[32];  // 0x28
    unsigned char ucCloudLayerSpeedY[32];  // 0x228
    unsigned char ucCloudLayerSpeedX[32];  // 0x248
    unsigned int uiCloudColorData[32][8];  // 0x268
    float fCloudAlpha[32][8];  // 0x668
    unsigned int uiCloudLayerDisabledBits;  // 0xa68
    unsigned char ucWeatherData[20];  // 0xa6c
    float fFogData[18];  // 0xa80
    unsigned int uiColorData[19][8];  // 0xac8
    float FogColorScales[4][8];  // 0xd28
    TESWeather::SpellData WeatherSpellData[2];  // 0xda8
    TESWeather::WeatherSoundList soundList;  // 0xdc8
    BSTArray<TESObjectSTAT *, BSTArrayHeapAllocator> SkyStaticsA;  // 0xdd8
    unsigned int uiNumCloudLayers;  // 0xdf0
    TESImageSpace * pImageSpace[8];  // 0xdf8
    BGSGodRays * pGodRaysA[8];  // 0xe38
    BGSDirectionalAmbientLightingColors DirectionalAmbientLightingColors[8];  // 0xe78
    TESModel Aurora;  // 0xf78
    BGSLensFlare * pSunGlareLensFlare;  // 0xfa8
    float fVolatilityMult;  // 0xfb0
    float fVisibilityMult;  // 0xfb4
    BGSShaderParticleGeometryData * pPrecipitationData;  // 0xfb8
    BGSReferenceEffect * pReferenceEffect;  // 0xfc0
};
