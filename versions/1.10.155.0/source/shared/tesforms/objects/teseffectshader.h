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
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    static const unsigned int uiNUM_COLOR_KEYS = 3;
    _D3DBLEND eTextureBlendModeSource;
    _D3DBLENDOP eTextureBlendOperation;
    _D3DCMPFUNC eTextureZTestFunction;
    unsigned int uiFillColor1;
    float fFillAlphaFadeInTime;
    float fFillAlphaFullTime;
    float fFillAlphaFadeOutTime;
    float fFillAlphaPersistentPercent;
    float fFillAlphaPulseAmplitude;
    float fFillAlphaPulseFrequency;
    float fFillTextureUAnimSpeed;
    float fFillTextureVAnimSpeed;
    float fEdgeExponentValue;
    unsigned int uiEdgeColor;
    float fEdgeAlphaFadeInTime;
    float fEdgeAlphaFullTime;
    float fEdgeAlphaFadeOutTime;
    float fEdgeAlphaPersistentPercent;
    float fEdgeAlphaPulseAmplitude;
    float fEdgeAlphaPulseFrequency;
    float fFillAlphaFullPercent;
    float fEdgeAlphaFullPercent;
    _D3DBLEND eTextureBlendModeDest;
    float fAlphaTestStartTime;
    float fAlphaTestEndTime;
    float fAlphaTestStartValue;
    float fAlphaTestEndValue;
    BGSSoundDescriptorForm *pAmbientSound;
    unsigned int uiFillColor2;
    unsigned int uiFillColor3;
    float fFillColorScaleA[3];
    float fFillColorTimeA[3];
    unsigned int uiFlags;
    float fFillTextureUScale;
    float fFillTextureVScale;
    unsigned char ucBoneDepth;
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
    EffectShaderData *GetData();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    _D3DBLEND GetTextureBlendModeSource() const { return Data.eTextureBlendModeSource; }
    void SetTextureBlendModeSource(_D3DBLEND);
    _D3DBLEND GetTextureBlendModeDest() const { return Data.eTextureBlendModeDest; }
    void SetTextureBlendModeDest(_D3DBLEND);
    _D3DBLENDOP GetTextureBlendOperation() const;
    void SetTextureBlendOperation(_D3DBLENDOP);
    _D3DCMPFUNC GetTextureZTestFunction() const { return Data.eTextureZTestFunction; }
    void SetTextureZTestFunction(_D3DCMPFUNC);
    TESTexture *GetTextureShaderTexture() { return &TextureShaderTexture; }
    TESTexture *GetPaletteTexture() { return &PaletteTexture; }
    unsigned int GetFillColor1() const { return Data.uiFillColor1; }
    void SetFillColor1(unsigned int);
    unsigned int GetFillColor2() const { return Data.uiFillColor2; }
    void SetFillColor2(unsigned int);
    unsigned int GetFillColor3() const { return Data.uiFillColor3; }
    void SetFillColor3(unsigned int);
    float GetFillColorScale(unsigned int) const;
    void SetFillColorScale(unsigned int, float);
    float GetFillColorTime(unsigned int) const;
    void SetFillColorTime(unsigned int, float);
    float GetFillAlphaFadeInTime() const { return Data.fFillAlphaFadeInTime; }
    void SetFillAlphaFadeInTime(float);
    float GetFillAlphaFullTime() const { return Data.fFillAlphaFullTime; }
    void SetFillAlphaFullTime(float);
    float GetFillAlphaFadeOutTime() const { return Data.fFillAlphaFadeOutTime; }
    void SetFillAlphaFadeOutTime(float);
    float GetFillAlphaFullPercent() const { return Data.fFillAlphaFullPercent; }
    void SetFillAlphaFullPercent(float);
    float GetFillAlphaPersistentPercent() const { return Data.fFillAlphaPersistentPercent; }
    void SetFillAlphaPersistentPercent(float);
    float GetFillAlphaPulseAmplitude() const { return Data.fFillAlphaPulseAmplitude; }
    void SetFillAlphaPulseAmplitude(float);
    float GetFillAlphaPulseFrequency() const { return Data.fFillAlphaPulseFrequency; }
    void SetFillAlphaPulseFrequency(float);
    float GetFillTextureUAnimSpeed() const { return Data.fFillTextureUAnimSpeed; }
    void SetFillTextureUAnimSpeed(float);
    float GetFillTextureVAnimSpeed() const { return Data.fFillTextureVAnimSpeed; }
    void SetFillTextureVAnimSpeed(float);
    float GetEdgeExponentValue() const { return Data.fEdgeExponentValue; }
    void SetEdgeExponentValue(float);
    unsigned int GetEdgeColor() const { return Data.uiEdgeColor; }
    void SetEdgeColor(unsigned int);
    float GetEdgeAlphaFadeInTime() const { return Data.fEdgeAlphaFadeInTime; }
    void SetEdgeAlphaFadeInTime(float);
    float GetEdgeAlphaFullTime() const { return Data.fEdgeAlphaFullTime; }
    void SetEdgeAlphaFullTime(float);
    float GetEdgeAlphaFadeOutTime() const { return Data.fEdgeAlphaFadeOutTime; }
    void SetEdgeAlphaFadeOutTime(float);
    float GetEdgeAlphaFullPercent() const { return Data.fEdgeAlphaFullPercent; }
    void SetEdgeAlphaFullPercent(float);
    float GetEdgeAlphaPersistentPercent() const { return Data.fEdgeAlphaPersistentPercent; }
    void SetEdgeAlphaPersistentPercent(float);
    float GetEdgeAlphaPulseAmplitude() const { return Data.fEdgeAlphaPulseAmplitude; }
    void SetEdgeAlphaPulseAmplitude(float);
    float GetEdgeAlphaPulseFrequency() const { return Data.fEdgeAlphaPulseFrequency; }
    void SetEdgeAlphaPulseFrequency(float);
    TESTexture *GetBlockOutTexture() { return &BlockOutTexture; }
    float GetAlphaTestStartTime() const { return Data.fAlphaTestStartTime; }
    void SetAlphaTestStartTime(float);
    float GetAlphaTestEndTime() const { return Data.fAlphaTestEndTime; }
    void SetAlphaTestEndTime(float);
    float GetAlphaTestStartValue() const { return Data.fAlphaTestStartValue; }
    void SetAlphaTestStartValue(float);
    float GetAlphaTestEndValue() const { return Data.fAlphaTestEndValue; }
    void SetAlphaTestEndValue(float);
    BGSSoundDescriptorForm *QAmbientSound() const { return Data.pAmbientSound; }
    void SetAmbientSound(BGSSoundDescriptorForm *);
    unsigned char QBoneDepth() const { return Data.ucBoneDepth; }
    void SetBoneDepth(unsigned char);
    BSEffectShaderData *CreateEffectShaderData(NiAVObject *apObject, NiTexture *apTex, NiTexture *apBlockOutTex, NiTexture *apPaletteTex);
    void ResetEffectShaderData(BSEffectShaderData &arData, NiAVObject *apObject, NiTexture *apTex, NiTexture *apBlockOutTex,
                               NiTexture *apPaletteTex);
    unsigned int StartEffectShader(NiAVObject *apObject, BSEffectShaderData *apEffectShaderData, bool abBloodGeometry);
    void StopEffectShader(NiAVObject *apObject, BSEffectShaderData *apEffectShaderData);
    void AnimateEffectShader(BSEffectShaderData *apData, float afTimeDelta, float afAlphaTime, float afTime, bool abFade);
    float AnimateFillEffectAlpha(float afCurrentAlpha, float afTimeDelta, float afTime, bool abFade);
    float AnimateEdgeEffectAlpha(float afCurrentAlpha, float afTimeDelta, float afTime, bool abFade);
    float AnimateValue(float afCurrentValue, float afTimeDelta, float afTime, bool abFade, float afFadeIn, float afFadeOut,
                       float afFullTime, float afFullValue, float afPersistentValue, float afMinFadeRate);
    float CalculateEdgeEffectPulse(float afTime) const;
    float CalculateFillEffectPulse(float afTime) const;
    float GetFullEffectTime() const;
    float GetFadeInTime() const;
    bool IsFlagSet(TESEffectShader::Flags aeFlag) const { return (Data.uiFlags & aeFlag) != 0; }
    void SetFlag(TESEffectShader::Flags, bool);
    static const unsigned int uiTypeID = EFSH_ID;
private:
    EffectShaderData Data;
    TESTexture TextureShaderTexture;
    TESTexture BlockOutTexture;
    TESTexture PaletteTexture;
    NiPointer<BSGeometry> spShareableGeometry;
};
