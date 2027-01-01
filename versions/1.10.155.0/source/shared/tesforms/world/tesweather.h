#pragma once
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formcomponents/testexture1024.h"
#include "shared/misc/bgsdirectionalambientlightingcolors.h"
#include "shared/tesforms/world/tesimagespace.h"
#ifdef BETAVERSION
#include "bscore/bsstring.h"
#endif
#ifdef BETAVERSION
#include "shared/misc/bgsjsonutil.h"

namespace Json { class Value; }
#endif

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\sky\\../TESForms/World/TESWeather.h"

class BGSGodRays;
class BGSLensFlare;
class BGSReferenceEffect;
class BGSShaderParticleGeometryData;
class BGSSoundDescriptorForm;
class MagicItem;
class NiPoint2;
class TESFile;
class TESObjectSTAT;
class TESTexture;
struct ImageSpaceBaseData;
struct ImageSpaceLUTData;
namespace BSStreamer { class ScrapStreamer; }

class TESWeather : public TESForm {
public:
#ifdef BETAVERSION
    class WeatherSerializer : public JSONSerializerBase<TESWeather::WeatherSerializer, TESWeather, (ENUM_FORM_ID)57> {
    public:
        void DoApplyValues(TESWeather *pWeather, const Json::Value &arRoot);
        void DoCollectValues(const TESWeather *pWeather, Json::Value &arRoot);
    };
#endif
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
        WeatherSound() : pSoundForm(0), eType(TESWeather::WST_DEFAULT) {}
        WeatherSound(BGSSoundDescriptorForm *, TESWeather::SoundType);
        void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
        BGSSoundDescriptorForm *pSoundForm;
        TESWeather::SoundType eType;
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
        SpellData() : pSpell(0), fThreshold(0.0f) {}
        void Clear() {
            pSpell = 0;
            fThreshold = 0;
        }
        bool operator==(const TESWeather::SpellData &) const;
        bool operator!=(const TESWeather::SpellData &) const;
        TESWeather::SpellData &operator=(const TESWeather::SpellData &);
        void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
        MagicItem *pSpell;
        float fThreshold;
    };
    struct SkyStaticFunctor {
        virtual BSContainer::ForEachResult operator()(TESObjectSTAT *) = 0;
    };
    static TESWeather::WeatherDataFlag GetWeatherDataFlag(unsigned int auiFlagNum) {
        return static_cast<WeatherDataFlag>(1 << auiFlagNum);
    }
    bool QPermanentAurora() const { return (ucWeatherData[11] >> 4) & 1; }
    bool QAuroraFollowsSun() const;
    void SetPermanentAurora(bool);
    void SetAuroraFollowsSun(bool);
    MagicItem *CheckApplySpell(TESWeather::SpellContext aeContext, float afData) const;
    MagicItem *GetSpell(TESWeather::SpellContext aeContext) const { return aeContext < 2 ? WeatherSpellData[aeContext].pSpell : 0; }
    TESWeather();
    virtual ~TESWeather();
    unsigned int QNumCloudLayers() const;
    void SetNumCloudLayers(unsigned int);
    const TESTexture *GetCloudTexture(int aiLayer) const { return &cloudTexture[aiLayer]; }
    float GetFogData(TESWeather::FogData aType) const { return fFogData[aType]; }
    const TESWeather::WeatherSoundList *GetSoundList() const { return &soundList; }
    bool GetCloudLayerEnabled(unsigned int auiLayer) const { return (uiCloudLayerDisabledBits & (1 << auiLayer)) == 0; }
    void SetCloudLayerEnabled(unsigned int, bool);
    void ForEachSkyStatic(TESWeather::SkyStaticFunctor &arFunctor) const {
        SkyStaticsA.ForEach<struct TESWeather::SkyStaticFunctor>(arFunctor);
    }
    TESImageSpace *GetImageSpace(unsigned int auiTime) const {
        BSASSERT(317, auiTime < 8, "Array out of bounds.");
        return pImageSpace[auiTime] ? pImageSpace[auiTime] : dynamic_cast<TESImageSpace *>(TESForm::GetFormByNumericID(0x167));
    }
    void SetImageSpace(unsigned int auiTime, TESImageSpace *apImageSpace) { pImageSpace[auiTime] = apImageSpace; }
    BGSGodRays *GetGodRays(unsigned int auiTime) const {
        BSASSERT(329, auiTime < 8, "Array out of bounds.");
        return auiTime < 8 ? pGodRaysA[auiTime] : 0;
    }
    void SetGodRays(unsigned int, BGSGodRays *);
    float GetWeatherData(TESWeather::WeatherData aeType, float fMax, float fMin) const {
        return ucWeatherData[aeType] / 255.0f * (fMax - fMin) + fMin;
    }
    unsigned char GetWeatherDataRaw(TESWeather::WeatherData aeType) const { return ucWeatherData[aeType]; }
    void GetCloudLayerSpeed(unsigned int auiLayer, NiPoint2 *apOut, float fMax, float fMin) const {
        unsigned char ucspeedY = 51;
        unsigned char ucspeedX = 51;
        if (uiNumCloudLayers) {
            if (auiLayer >= uiNumCloudLayers)
                auiLayer = 0;
            ucspeedY = ucCloudLayerSpeedY[auiLayer];
            ucspeedX = ucCloudLayerSpeedX[auiLayer];
        }
        apOut->x = ucspeedX / 254.0f * (fMax - fMin) + fMin;
        apOut->y = ucspeedY / 254.0f * (fMax - fMin) + fMin;
    }
    unsigned int GetColor(TESWeather::ColorType aeColorType, TESWeather::ColorTime aeColorTime) const {
        return uiColorData[aeColorType][aeColorTime];
    }
    void SetColor(TESWeather::ColorType, TESWeather::ColorTime, unsigned int);
    float GetFogColorScale(TESWeather::ColorType aeColorType, TESWeather::ColorTime aeColorTime) {
        unsigned int uiindex = 0;
        switch (aeColorType) {
        case FOG_NEAR:
            break;
        case FOG_FAR:
            uiindex = 1;
            break;
        case FOG_HIGH_NEAR:
            uiindex = 2;
            break;
        case FOG_HIGH_FAR:
            uiindex = 3;
            break;
        default:
            uiindex = 4;
            break;
        }
        if (uiindex < 4)
            return FogColorScales[uiindex][aeColorTime];
        return 1.0f;
    }
    void SetFogColorScale(TESWeather::ColorType, TESWeather::ColorTime, float);
    unsigned int GetCloudColor(unsigned int auiLayer, TESWeather::ColorTime aeColorTime) const;
    void SetCloudColor(unsigned int auiLayer, TESWeather::ColorTime aeColorTime, unsigned int auiColor);
    float GetCloudAlpha(unsigned int auiLayer, TESWeather::ColorTime aeColorTime) const;
    unsigned int GetDirectionalAmbientLightingColor(TESWeather::ColorTime aeColorTime,
                                                    BGSDirectionalAmbientLightingColors::ColorIndex aeAxis) const {
        return DirectionalAmbientLightingColors[aeColorTime].QColor(aeAxis);
    }
    void SetDirectionalAmbientLightingColor(TESWeather::ColorTime, BGSDirectionalAmbientLightingColors::ColorIndex, unsigned int);
    float GetAmbientFresnelPower(TESWeather::ColorTime aeColorTime) const {
        return DirectionalAmbientLightingColors[aeColorTime].QFresnel();
    }
    const BGSShaderParticleGeometryData *QPrecipitationData() const { return pPrecipitationData; }
    BGSReferenceEffect *QReferenceEffect() const { return pReferenceEffect; }
    bool IsPleasant() const { return ucWeatherData[11] & 1; }
    bool IsCloudy() const { return (ucWeatherData[11] >> 1) & 1; }
    bool IsRain() const { return (ucWeatherData[11] >> 2) & 1; }
    bool IsSnow() const { return (ucWeatherData[11] >> 3) & 1; }
    bool QEnableRainOcclusion() const { return (ucWeatherData[11] >> 6) & 1; }
    bool QEnableHUDRain() const { return (ucWeatherData[11] & 0x80) != 0; }
    bool QAurora() const { return Aurora.GetModelLength() != 0; }
    const char *QAuroraModel() const { return Aurora.GetModel(); }
    BGSLensFlare *QLensFlare() const { return pSunGlareLensFlare; }
    float QVolatilityMult() const { return fVolatilityMult; }
    float QVisibilityMult() const { return fVisibilityMult; }
private:
    void SetFlag(TESWeather::WeatherDataFlag, bool);
public:
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void InitializeData();
    virtual void ClearData();
    void MakeDefault();
    static const int MAX_CLOUD_LAYERS = 32;
    static const unsigned int uiTypeID = WTHR_ID;
    static ImageSpaceBaseData kImageSpaceBaseData;
    static ImageSpaceLUTData kImageSpaceLUTData;
    TESWeather::SpellContext eContext;
protected:
    TESTexture1024 cloudTexture[32];
    unsigned char ucCloudLayerSpeedY[32];
    unsigned char ucCloudLayerSpeedX[32];
    unsigned int uiCloudColorData[32][8];
    float fCloudAlpha[32][8];
    unsigned int uiCloudLayerDisabledBits;
    unsigned char ucWeatherData[20];
    float fFogData[18];
    unsigned int uiColorData[19][8];
    float FogColorScales[4][8];
    TESWeather::SpellData WeatherSpellData[2];
    TESWeather::WeatherSoundList soundList;
    BSTArray<TESObjectSTAT *> SkyStaticsA;
    unsigned int uiNumCloudLayers;
    TESImageSpace *pImageSpace[8];
    BGSGodRays *pGodRaysA[8];
    BGSDirectionalAmbientLightingColors DirectionalAmbientLightingColors[8];
    TESModel Aurora;
    BGSLensFlare *pSunGlareLensFlare;
    float fVolatilityMult;
    float fVisibilityMult;
    BGSShaderParticleGeometryData *pPrecipitationData;
    BGSReferenceEffect *pReferenceEffect;
#ifdef BETAVERSION
    BSString strName;
#endif
};
