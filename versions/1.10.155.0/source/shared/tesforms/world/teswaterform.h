#pragma once
#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/testexture.h"

class BGSMaterialType;
class BGSSoundDescriptorForm;
class BSWaterShaderMaterial;
class INISettingCollection;
class NiTexture;
class SpellItem;
class TESBoundObject;
class TESFile;
class TESImageSpace;
class TESObjectACTI;
class TESObjectREFR;
class TESWaterForm;
struct WaterShaderData;
template <class T> class SettingT;
namespace BSStreamer { class ScrapStreamer; }

enum WATER_WEATHER_CONTROL {
    WATER_WEATHER_CONTROL_DAY,
    WATER_WEATHER_CONTROL_NIGHT,
    WATER_WEATHER_CONTROL_UNDERWATER,
    WATER_WEATHER_CONTROL_COUNT,
};

enum WATER_NOISE_TYPES {
    WATER_NOISE_TYPES_PERLIN,
    WATER_NOISE_TYPES_FRACTAL_BROWNIAN_MOTION,
    WATER_NOISE_TYPES_RIDGED_MULTIFRACTAL,
    WATER_NOISE_TYPES_COUNT,
};

enum WATER_TEXTURE_SELECT {
    WATER_TEXTURE_SELECT_REFLECTION,
    WATER_TEXTURE_SELECT_NOISE_NORMALMAP_ONE,
    WATER_TEXTURE_SELECT_NOISE_NORMALMAP_TWO,
    WATER_TEXTURE_SELECT_NOISE_NORMALMAP_THREE,
    WATER_TEXTURE_SELECT_COUNT,
};

enum NOISE_TEXTURE_SELECT {
    NOISE_TEXTURE_SELECT_LAYER_ONE,
    NOISE_TEXTURE_SELECT_LAYER_TWO,
    NOISE_TEXTURE_SELECT_LAYER_THREE,
    NOISE_TEXTURE_SELECT_COUNT,
};

enum FOG_PROPERTIES_SELECT {
    FOG_PROPERTIES_SELECT_ABOVE_WATER,
    FOG_PROPERTIES_SELECT_UNDER_WATER,
    FOG_PROPERTIES_SELECT_COUNT,
};

struct WaterShaderData {
    WaterShaderData();
    void Initialize();
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    float MaxDepth;
    unsigned int ShallowWaterColor;
    unsigned int DeepWaterColor;
    float ShallowFogColorRange;
    float DeepFogColorRange;
    float ShallowAlpha;
    float DeepAlpha;
    float ShallowFogAlphaRange;
    float DeepFogAlphaRange;
    unsigned int UnderwaterFogColor;
    float UnderwaterFogAmount;
    float UnderwaterFogDistNear;
    float UnderwaterFogDistFar;
    float NormalMagnitude;
    float NormalFalloffShallow;
    float NormalFalloffDeep;
    float ReflectionAmount;
    float FresnelAmount;
    float SurfaceEffectFalloff;
    float DisplacementForce;
    float DisplacementVelocity;
    float DisplacementFalloff;
    float DisplacementDampener;
    float DisplacementSize;
    unsigned int ReflectionWaterColor;
    float SunSpecularPower;
    float SunSpecularMagnitude;
    float SunSparklePower;
    float SunSparkleMagnitude;
    float LightRadius;
    float LightBrightness;
    float Shininess;
    float NoiseWindDirectionA[3];
    float NoiseWindSpeedA[3];
    float AmplitudeA[3];
    float UVScaleA[3];
    float NoiseFalloff[3];
    float SiltAmount;
    unsigned int LightSiltColor;
    unsigned int DarkSiltColor;
    bool SsrEnabled;
};

class TESWaterForm : public TESForm, public TESFullName {
public:
    TESWaterForm();
    virtual ~TESWaterForm();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    void InitSpellItem(SpellItem **apSpell);
    virtual void InitItemImpl();
    virtual bool GetDangerous() const;
    void SetDangerous(bool abVal);
    bool GetSoundDirectional() const;
    void SetSoundDirectional(bool abVal);
    unsigned int GetNoiseTextureNameLength(unsigned int auiWhich);
    const char *GetNoiseTextureName(unsigned int auiWhich);
    void SetNoiseTextureName(unsigned int auiWhich, const char *apTexture);
    void GetNoiseTexture(unsigned int auiWhich, NiPointer<NiTexture> &aspTexture);
    void SetNoiseTexture(unsigned int auiWhich, NiTexture *apTexture);
    float GetAlpha() const;
    SpellItem *QConsumeSpell() const { return pConsumeSpell; }
    SpellItem *QContactSpell() const { return pContactSpell; }
    void SetConsumeSpell(SpellItem *apSpell) { pConsumeSpell = apSpell; }
    void SetContactSpell(SpellItem *apSpell) { pContactSpell = apSpell; }
    BGSMaterialType *GetMaterialType() const { return pMaterialType; }
    void SetMaterialType(BGSMaterialType *);
    WaterShaderData *GetData();
    float QMaxDepth() const { return Data.MaxDepth; }
    float QShallowFogColorRange() const { return Data.ShallowFogColorRange; }
    float QDeepFogColorRange() const { return Data.DeepFogColorRange; }
    float QShallowAlpha() const { return Data.ShallowAlpha; }
    float QDeepAlpha() const { return Data.DeepAlpha; }
    float QShallowFogAlphaRange() const { return Data.ShallowFogAlphaRange; }
    float QDeepFogAlphaRange() const { return Data.DeepFogAlphaRange; }
    unsigned int QShallowColor() const { return Data.ShallowWaterColor; }
    void SetShallowColor(unsigned int, unsigned int, unsigned int);
    void SetShallowColor(unsigned int);
    unsigned int QDeepColor() const { return Data.DeepWaterColor; }
    void SetDeepColor(unsigned int, unsigned int, unsigned int);
    void SetDeepColor(unsigned int);
    unsigned int QUnderwaterFogColor() const { return Data.UnderwaterFogColor; }
    float QUnderwaterFogAmount() const { return Data.UnderwaterFogAmount; }
    float QUnderwaterFogDistNear() const { return Data.UnderwaterFogDistNear; }
    float QUnderwaterFogDistFar() const { return Data.UnderwaterFogDistFar; }
    float QNormalMagnitude() const { return Data.NormalMagnitude; }
    float QNormalFalloffShallow() const { return Data.NormalFalloffShallow; }
    float QNormalFalloffDeep() const { return Data.NormalFalloffDeep; }
    float QReflectionAmount() const { return Data.ReflectionAmount; }
    float QFresnelAmount() const { return Data.FresnelAmount; }
    float QSurfaceEffectFalloff() const { return Data.SurfaceEffectFalloff; }
    float QDisplacementForce() const { return Data.DisplacementForce; }
    float QDisplacementVelocity() const { return Data.DisplacementVelocity; }
    float QDisplacementFalloff() const { return Data.DisplacementFalloff; }
    float QDisplacementDampener() const { return Data.DisplacementDampener; }
    float QDisplacementSize() const { return Data.DisplacementSize; }
    unsigned int QReflectionColor() const { return Data.ReflectionWaterColor; }
    void SetReflectionColor(unsigned int, unsigned int, unsigned int);
    void SetReflectionColor(unsigned int);
    float QSunPower() const { return Data.SunSpecularPower; }
    float QSunSpecularMagnitude() const { return Data.SunSpecularMagnitude; }
    float QSparklePower() const { return Data.SunSparklePower; }
    float QSunSparkleMagnitude() const { return Data.SunSparkleMagnitude; }
    float QLightRadius() const { return Data.LightRadius; }
    float QLightBrightness() const { return Data.LightBrightness; }
    float QShininess() const { return Data.Shininess; }
    float QNoiseWindDirection0() const { return Data.NoiseWindDirectionA[0]; }
    float QNoiseWindDirection1() const { return Data.NoiseWindDirectionA[1]; }
    float QNoiseWindDirection2() const { return Data.NoiseWindDirectionA[2]; }
    float QNoiseWindSpeed0() const { return Data.NoiseWindSpeedA[0]; }
    float QNoiseWindSpeed1() const { return Data.NoiseWindSpeedA[1]; }
    float QNoiseWindSpeed2() const { return Data.NoiseWindSpeedA[2]; }
    float QAmplitude0() const { return Data.AmplitudeA[0]; }
    float QAmplitude1() const { return Data.AmplitudeA[1]; }
    float QAmplitude2() const { return Data.AmplitudeA[2]; }
    float QUVScale0() const { return Data.UVScaleA[0]; }
    float QUVScale1() const { return Data.UVScaleA[1]; }
    float QUVScale2() const { return Data.UVScaleA[2]; }
    float QNoiseFalloff0() const { return Data.NoiseFalloff[0]; }
    float QNoiseFalloff1() const { return Data.NoiseFalloff[1]; }
    float QNoiseFalloff2() const { return Data.NoiseFalloff[2]; }
    float QSiltAmount() const { return Data.SiltAmount; }
    unsigned int QLightSiltColor() const { return Data.LightSiltColor; }
    void SetLightSiltColor(unsigned int, unsigned int, unsigned int);
    void SetLightSiltColor(unsigned int);
    unsigned int QDarkSiltColor() const { return Data.DarkSiltColor; }
    void SetDarkSiltColor(unsigned int, unsigned int, unsigned int);
    void SetDarkSiltColor(unsigned int);
    bool QSsrEnabled() const { return Data.SsrEnabled; }
    void SetSsrEnabled(bool);
    void SetWaterSound(BGSSoundDescriptorForm *apSound) { pWaterSound = apSound; }
    BGSSoundDescriptorForm *QWaterSound() const { return pWaterSound; }
    void SetWaterWeatherControl(WATER_WEATHER_CONTROL, TESWaterForm *);
    TESWaterForm *QWaterWeatherControl(WATER_WEATHER_CONTROL) const;
    TESObjectACTI *GetProceduralWater();
    TESObjectACTI *GetPlaceableLODWater();
    bool QResetNoiseTextures() const { return bResetNoiseTextures; }
    void SetResetNoiseTextures(bool abResetNoiseTextures) { bResetNoiseTextures = abResetNoiseTextures; }
    void UpdateWaterMaterial(BSWaterShaderMaterial *apMaterial) const;
    void SetWaterMaterial(BSWaterShaderMaterial *apMaterial);
    void TryReleaseWaterMaterial();
    BSWaterShaderMaterial *QWaterMaterial() { return pWaterShaderMaterial; }
    TESImageSpace *QImageSpace() const { return pImageSpace; }
    void SetImageSpace(TESImageSpace *apMod) { pImageSpace = apMod; }
    NiPoint3 QAngularVelocity() const { return kAngularVelocity; }
    NiPoint3 QLinearVelocity() const { return kLinearVelocity; }
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    static SettingT<INISettingCollection> iWaterNoiseResolution;
protected:
    static const char *pWaterWeatherControlStrings[3];
    static const char *pWaterNoiseTypeStrings[3];
    static const char *pWaterTextureSelectStrings[4];
    static const char *pNoiseTextureSelectStrings[3];
    static const char *pFogPropertiesSelectStrings[2];
public:
    bool bNeedUpdate;
    NiColorA fTexScroll0;
    NiColorA fTexScroll1;
    NiColorA fTexScroll2;
protected:
    TESTexture NoiseTexture0;
    TESTexture NoiseTexture1;
    TESTexture NoiseTexture2;
    unsigned char cAlpha;
    unsigned char cFlags;
    BGSMaterialType *pMaterialType;
    BGSSoundDescriptorForm *pWaterSound;
    WaterShaderData Data;
    TESWaterForm *pWaterWeatherControl[3];
    int iCurrentTextureSelect01;
    int iCurrentTextureSelect02;
    unsigned int fFrequencyX;
    unsigned int fFrequencyY;
    int iOctaves;
    float fAmplitude;
    float fLacunarity;
    float fBias;
    float fGain;
    SpellItem *pConsumeSpell;
    SpellItem *pContactSpell;
    NiPointer<NiTexture> spNoiseTexture0;
    NiPointer<NiTexture> spNoiseTexture1;
    NiPointer<NiTexture> spNoiseTexture2;
    TESObjectACTI *pPlaceableAutoWater;
    TESObjectACTI *pPlaceableLODWater;
    BSWaterShaderMaterial *pWaterShaderMaterial;
    bool bResetNoiseTextures;
    TESImageSpace *pImageSpace;
    NiPoint3 kLinearVelocity;
    NiPoint3 kAngularVelocity;
};
