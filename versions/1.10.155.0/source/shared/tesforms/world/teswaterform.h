#pragma once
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
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    float MaxDepth;  // 0x0
    unsigned int ShallowWaterColor;  // 0x4
    unsigned int DeepWaterColor;  // 0x8
    float ShallowFogColorRange;  // 0xc
    float DeepFogColorRange;  // 0x10
    float ShallowAlpha;  // 0x14
    float DeepAlpha;  // 0x18
    float ShallowFogAlphaRange;  // 0x1c
    float DeepFogAlphaRange;  // 0x20
    unsigned int UnderwaterFogColor;  // 0x24
    float UnderwaterFogAmount;  // 0x28
    float UnderwaterFogDistNear;  // 0x2c
    float UnderwaterFogDistFar;  // 0x30
    float NormalMagnitude;  // 0x34
    float NormalFalloffShallow;  // 0x38
    float NormalFalloffDeep;  // 0x3c
    float ReflectionAmount;  // 0x40
    float FresnelAmount;  // 0x44
    float SurfaceEffectFalloff;  // 0x48
    float DisplacementForce;  // 0x4c
    float DisplacementVelocity;  // 0x50
    float DisplacementFalloff;  // 0x54
    float DisplacementDampener;  // 0x58
    float DisplacementSize;  // 0x5c
    unsigned int ReflectionWaterColor;  // 0x60
    float SunSpecularPower;  // 0x64
    float SunSpecularMagnitude;  // 0x68
    float SunSparklePower;  // 0x6c
    float SunSparkleMagnitude;  // 0x70
    float LightRadius;  // 0x74
    float LightBrightness;  // 0x78
    float Shininess;  // 0x7c
    float NoiseWindDirectionA[3];  // 0x80
    float NoiseWindSpeedA[3];  // 0x8c
    float AmplitudeA[3];  // 0x98
    float UVScaleA[3];  // 0xa4
    float NoiseFalloff[3];  // 0xb0
    float SiltAmount;  // 0xbc
    unsigned int LightSiltColor;  // 0xc0
    unsigned int DarkSiltColor;  // 0xc4
    bool SsrEnabled;  // 0xc8
};

class TESWaterForm : public TESForm, public TESFullName {
public:
    TESWaterForm();
    virtual ~TESWaterForm();
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    void InitSpellItem(SpellItem ** apSpell);
    virtual void InitItemImpl();
    virtual bool GetDangerous() const;
    void SetDangerous(bool abVal);
    bool GetSoundDirectional() const;
    void SetSoundDirectional(bool abVal);
    unsigned int GetNoiseTextureNameLength(unsigned int auiWhich);
    const char * GetNoiseTextureName(unsigned int auiWhich);
    void SetNoiseTextureName(unsigned int auiWhich, const char * apTexture);
    void GetNoiseTexture(unsigned int auiWhich, NiPointer<NiTexture> & aspTexture);
    void SetNoiseTexture(unsigned int auiWhich, NiTexture * apTexture);
    float GetAlpha() const;
    SpellItem * QConsumeSpell() const;
    SpellItem * QContactSpell() const;
    void SetConsumeSpell(SpellItem * apSpell);
    void SetContactSpell(SpellItem * apSpell);
    BGSMaterialType * GetMaterialType() const;
    void SetMaterialType(BGSMaterialType *);
    WaterShaderData * GetData();
    float QMaxDepth() const;
    float QShallowFogColorRange() const;
    float QDeepFogColorRange() const;
    float QShallowAlpha() const;
    float QDeepAlpha() const;
    float QShallowFogAlphaRange() const;
    float QDeepFogAlphaRange() const;
    unsigned int QShallowColor() const;
    void SetShallowColor(unsigned int, unsigned int, unsigned int);
    void SetShallowColor(unsigned int);
    unsigned int QDeepColor() const;
    void SetDeepColor(unsigned int, unsigned int, unsigned int);
    void SetDeepColor(unsigned int);
    unsigned int QUnderwaterFogColor() const;
    float QUnderwaterFogAmount() const;
    float QUnderwaterFogDistNear() const;
    float QUnderwaterFogDistFar() const;
    float QNormalMagnitude() const;
    float QNormalFalloffShallow() const;
    float QNormalFalloffDeep() const;
    float QReflectionAmount() const;
    float QFresnelAmount() const;
    float QSurfaceEffectFalloff() const;
    float QDisplacementForce() const;
    float QDisplacementVelocity() const;
    float QDisplacementFalloff() const;
    float QDisplacementDampener() const;
    float QDisplacementSize() const;
    unsigned int QReflectionColor() const;
    void SetReflectionColor(unsigned int, unsigned int, unsigned int);
    void SetReflectionColor(unsigned int);
    float QSunPower() const;
    float QSunSpecularMagnitude() const;
    float QSparklePower() const;
    float QSunSparkleMagnitude() const;
    float QLightRadius() const;
    float QLightBrightness() const;
    float QShininess() const;
    float QNoiseWindDirection0() const;
    float QNoiseWindDirection1() const;
    float QNoiseWindDirection2() const;
    float QNoiseWindSpeed0() const;
    float QNoiseWindSpeed1() const;
    float QNoiseWindSpeed2() const;
    float QAmplitude0() const;
    float QAmplitude1() const;
    float QAmplitude2() const;
    float QUVScale0() const;
    float QUVScale1() const;
    float QUVScale2() const;
    float QNoiseFalloff0() const;
    float QNoiseFalloff1() const;
    float QNoiseFalloff2() const;
    float QSiltAmount() const;
    unsigned int QLightSiltColor() const;
    void SetLightSiltColor(unsigned int, unsigned int, unsigned int);
    void SetLightSiltColor(unsigned int);
    unsigned int QDarkSiltColor() const;
    void SetDarkSiltColor(unsigned int, unsigned int, unsigned int);
    void SetDarkSiltColor(unsigned int);
    bool QSsrEnabled() const;
    void SetSsrEnabled(bool);
    void SetWaterSound(BGSSoundDescriptorForm * apSound);
    BGSSoundDescriptorForm * QWaterSound() const;
    void SetWaterWeatherControl(WATER_WEATHER_CONTROL, TESWaterForm *);
    TESWaterForm * QWaterWeatherControl(WATER_WEATHER_CONTROL) const;
    TESObjectACTI * GetProceduralWater();
    TESObjectACTI * GetPlaceableLODWater();
    bool QResetNoiseTextures() const;
    void SetResetNoiseTextures(bool abResetNoiseTextures);
    void UpdateWaterMaterial(BSWaterShaderMaterial * apMaterial) const;
    void SetWaterMaterial(BSWaterShaderMaterial * apMaterial);
    void TryReleaseWaterMaterial();
    BSWaterShaderMaterial * QWaterMaterial();
    TESImageSpace * QImageSpace() const;
    void SetImageSpace(TESImageSpace * apMod);
    NiPoint3 QAngularVelocity() const;
    NiPoint3 QLinearVelocity() const;
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    static SettingT<INISettingCollection> iWaterNoiseResolution;
protected:
    static const char * pWaterWeatherControlStrings[3];
    static const char * pWaterNoiseTypeStrings[3];
    static const char * pWaterTextureSelectStrings[4];
    static const char * pNoiseTextureSelectStrings[3];
    static const char * pFogPropertiesSelectStrings[2];
public:
    bool bNeedUpdate;  // 0x30
    NiColorA fTexScroll0;  // 0x34
    NiColorA fTexScroll1;  // 0x44
    NiColorA fTexScroll2;  // 0x54
protected:
    TESTexture NoiseTexture0;  // 0x68
    TESTexture NoiseTexture1;  // 0x78
    TESTexture NoiseTexture2;  // 0x88
    unsigned char cAlpha;  // 0x98
    unsigned char cFlags;  // 0x99
    BGSMaterialType * pMaterialType;  // 0xa0
    BGSSoundDescriptorForm * pWaterSound;  // 0xa8
    WaterShaderData Data;  // 0xb0
    TESWaterForm * pWaterWeatherControl[3];  // 0x180
    int iCurrentTextureSelect01;  // 0x198
    int iCurrentTextureSelect02;  // 0x19c
    unsigned int fFrequencyX;  // 0x1a0
    unsigned int fFrequencyY;  // 0x1a4
    int iOctaves;  // 0x1a8
    float fAmplitude;  // 0x1ac
    float fLacunarity;  // 0x1b0
    float fBias;  // 0x1b4
    float fGain;  // 0x1b8
    SpellItem * pConsumeSpell;  // 0x1c0
    SpellItem * pContactSpell;  // 0x1c8
    NiPointer<NiTexture> spNoiseTexture0;  // 0x1d0
    NiPointer<NiTexture> spNoiseTexture1;  // 0x1d8
    NiPointer<NiTexture> spNoiseTexture2;  // 0x1e0
    TESObjectACTI * pPlaceableAutoWater;  // 0x1e8
    TESObjectACTI * pPlaceableLODWater;  // 0x1f0
    BSWaterShaderMaterial * pWaterShaderMaterial;  // 0x1f8
    bool bResetNoiseTextures;  // 0x200
    TESImageSpace * pImageSpace;  // 0x208
    NiPoint3 kLinearVelocity;  // 0x210
    NiPoint3 kAngularVelocity;  // 0x21c
};
