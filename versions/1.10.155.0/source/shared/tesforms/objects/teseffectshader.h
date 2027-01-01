#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "sdk/directx/include/d3d9types.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formcomponents/testexture.h"

class BGSSoundDescriptorForm;
class BSEffectShaderData;
class BSGeometry;
class NiAVObject;
class NiTexture;
class TESFile;
struct EffectShaderData;
namespace BSStreamer { class ScrapStreamer; }

struct EffectShaderData {
    EffectShaderData();
    void Initialize();
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    static const unsigned int uiNUM_COLOR_KEYS;
    _D3DBLEND eTextureBlendModeSource;  // 0x0
    _D3DBLENDOP eTextureBlendOperation;  // 0x4
    _D3DCMPFUNC eTextureZTestFunction;  // 0x8
    unsigned int uiFillColor1;  // 0xc
    float fFillAlphaFadeInTime;  // 0x10
    float fFillAlphaFullTime;  // 0x14
    float fFillAlphaFadeOutTime;  // 0x18
    float fFillAlphaPersistentPercent;  // 0x1c
    float fFillAlphaPulseAmplitude;  // 0x20
    float fFillAlphaPulseFrequency;  // 0x24
    float fFillTextureUAnimSpeed;  // 0x28
    float fFillTextureVAnimSpeed;  // 0x2c
    float fEdgeExponentValue;  // 0x30
    unsigned int uiEdgeColor;  // 0x34
    float fEdgeAlphaFadeInTime;  // 0x38
    float fEdgeAlphaFullTime;  // 0x3c
    float fEdgeAlphaFadeOutTime;  // 0x40
    float fEdgeAlphaPersistentPercent;  // 0x44
    float fEdgeAlphaPulseAmplitude;  // 0x48
    float fEdgeAlphaPulseFrequency;  // 0x4c
    float fFillAlphaFullPercent;  // 0x50
    float fEdgeAlphaFullPercent;  // 0x54
    _D3DBLEND eTextureBlendModeDest;  // 0x58
    float fAlphaTestStartTime;  // 0x5c
    float fAlphaTestEndTime;  // 0x60
    float fAlphaTestStartValue;  // 0x64
    float fAlphaTestEndValue;  // 0x68
    BGSSoundDescriptorForm * pAmbientSound;  // 0x70
    unsigned int uiFillColor2;  // 0x78
    unsigned int uiFillColor3;  // 0x7c
    float fFillColorScaleA[3];  // 0x80
    float fFillColorTimeA[3];  // 0x8c
    unsigned int uiFlags;  // 0x98
    float fFillTextureUScale;  // 0x9c
    float fFillTextureVScale;  // 0xa0
    unsigned char ucBoneDepth;  // 0xa4
};

class TESEffectShader : public TESForm, public TESModel {
public:
    enum Flags {
        SF_DISABLE_TEXTURE_SHADER = 1,
        SF_GRAYSCALE_TO_COLOR,
        SF_GRAYSCALE_TO_ALPHA = 4,
        SF_DISABLE_PARTICLE_SHADER = 8,
        SF_EDGECOLOR_SUBTRACTIVE = 16,
        SF_SKIN_ONLY = 32,
        SF_IGNORE_TEX_ALPHA = 64,
        SF_FILL_TEX_PROJECTED_UV = 128,
        SF_IGNORE_BASE_GEOM_TEX_ALPHA = 256,
        SF_LIGHTING = 512,
        SF_IGNORE_WEAPONS = 0x400,
        SF_ALPHA = 0x800,
        SF_PREFER_DISMEMBERED_LIMB = 0x1000,
        SF_UNUSED1 = 0x8000,
        SF_UNUSED2 = 0x8000,
        SF_UNUSED3 = 0x8000,
        F_USE_BLOOD_GEOMETRY = 0x1000000,
    };
    TESEffectShader();
    virtual ~TESEffectShader();
    EffectShaderData * GetData();
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    _D3DBLEND GetTextureBlendModeSource() const;
    void SetTextureBlendModeSource(_D3DBLEND);
    _D3DBLEND GetTextureBlendModeDest() const;
    void SetTextureBlendModeDest(_D3DBLEND);
    _D3DBLENDOP GetTextureBlendOperation() const;
    void SetTextureBlendOperation(_D3DBLENDOP);
    _D3DCMPFUNC GetTextureZTestFunction() const;
    void SetTextureZTestFunction(_D3DCMPFUNC);
    TESTexture * GetTextureShaderTexture();
    TESTexture * GetPaletteTexture();
    unsigned int GetFillColor1() const;
    void SetFillColor1(unsigned int);
    unsigned int GetFillColor2() const;
    void SetFillColor2(unsigned int);
    unsigned int GetFillColor3() const;
    void SetFillColor3(unsigned int);
    float GetFillColorScale(unsigned int) const;
    void SetFillColorScale(unsigned int, float);
    float GetFillColorTime(unsigned int) const;
    void SetFillColorTime(unsigned int, float);
    float GetFillAlphaFadeInTime() const;
    void SetFillAlphaFadeInTime(float);
    float GetFillAlphaFullTime() const;
    void SetFillAlphaFullTime(float);
    float GetFillAlphaFadeOutTime() const;
    void SetFillAlphaFadeOutTime(float);
    float GetFillAlphaFullPercent() const;
    void SetFillAlphaFullPercent(float);
    float GetFillAlphaPersistentPercent() const;
    void SetFillAlphaPersistentPercent(float);
    float GetFillAlphaPulseAmplitude() const;
    void SetFillAlphaPulseAmplitude(float);
    float GetFillAlphaPulseFrequency() const;
    void SetFillAlphaPulseFrequency(float);
    float GetFillTextureUAnimSpeed() const;
    void SetFillTextureUAnimSpeed(float);
    float GetFillTextureVAnimSpeed() const;
    void SetFillTextureVAnimSpeed(float);
    float GetEdgeExponentValue() const;
    void SetEdgeExponentValue(float);
    unsigned int GetEdgeColor() const;
    void SetEdgeColor(unsigned int);
    float GetEdgeAlphaFadeInTime() const;
    void SetEdgeAlphaFadeInTime(float);
    float GetEdgeAlphaFullTime() const;
    void SetEdgeAlphaFullTime(float);
    float GetEdgeAlphaFadeOutTime() const;
    void SetEdgeAlphaFadeOutTime(float);
    float GetEdgeAlphaFullPercent() const;
    void SetEdgeAlphaFullPercent(float);
    float GetEdgeAlphaPersistentPercent() const;
    void SetEdgeAlphaPersistentPercent(float);
    float GetEdgeAlphaPulseAmplitude() const;
    void SetEdgeAlphaPulseAmplitude(float);
    float GetEdgeAlphaPulseFrequency() const;
    void SetEdgeAlphaPulseFrequency(float);
    TESTexture * GetBlockOutTexture();
    float GetAlphaTestStartTime() const;
    void SetAlphaTestStartTime(float);
    float GetAlphaTestEndTime() const;
    void SetAlphaTestEndTime(float);
    float GetAlphaTestStartValue() const;
    void SetAlphaTestStartValue(float);
    float GetAlphaTestEndValue() const;
    void SetAlphaTestEndValue(float);
    BGSSoundDescriptorForm * QAmbientSound() const;
    void SetAmbientSound(BGSSoundDescriptorForm *);
    unsigned char QBoneDepth() const;
    void SetBoneDepth(unsigned char);
    BSEffectShaderData * CreateEffectShaderData(NiAVObject * apObject, NiTexture * apTex, NiTexture * apBlockOutTex, NiTexture * apPaletteTex);
    void ResetEffectShaderData(BSEffectShaderData & arData, NiAVObject * apObject, NiTexture * apTex, NiTexture * apBlockOutTex, NiTexture * apPaletteTex);
    unsigned int StartEffectShader(NiAVObject * apObject, BSEffectShaderData * apEffectShaderData, bool abBloodGeometry);
    void StopEffectShader(NiAVObject * apObject, BSEffectShaderData * apEffectShaderData);
    void AnimateEffectShader(BSEffectShaderData * apData, float afTimeDelta, float afAlphaTime, float afTime, bool abFade);
    float AnimateFillEffectAlpha(float afCurrentAlpha, float afTimeDelta, float afTime, bool abFade);
    float AnimateEdgeEffectAlpha(float afCurrentAlpha, float afTimeDelta, float afTime, bool abFade);
    float AnimateValue(float afCurrentValue, float afTimeDelta, float afTime, bool abFade, float afFadeIn, float afFadeOut, float afFullTime, float afFullValue, float afPersistentValue, float afMinFadeRate);
    float CalculateEdgeEffectPulse(float afTime) const;
    float CalculateFillEffectPulse(float afTime) const;
    float GetFullEffectTime() const;
    float GetFadeInTime() const;
    bool IsFlagSet(TESEffectShader::Flags aeFlag) const;
    void SetFlag(TESEffectShader::Flags, bool);
    static const unsigned int uiTypeID;
private:
    EffectShaderData Data;  // 0x50
    TESTexture TextureShaderTexture;  // 0xf8
    TESTexture BlockOutTexture;  // 0x108
    TESTexture PaletteTexture;  // 0x118
    NiPointer<BSGeometry> spShareableGeometry;  // 0x128
};
