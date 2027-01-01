#pragma once
#include "bscore/bsstring.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/formcomponents/tesform.h"

class NiAVObject;
class NiColorInterpolator;
class NiFloatInterpolator;
class TESFile;
class TESImageSpaceModifier;
template <class T, int U> class DynamicMemoryManagementPol;

class TESImageSpaceModifier : public TESForm {
public:
    enum ImageSpaceModifierOperations {
        IMAOP_MULT,
        IMAOP_ADD,
        IMAOP_COUNT,
    };
    enum ImageSpaceOpParameterEnum {
        IMAGESPACEOPPARAM_HDR_FIRST,
        IMAGESPACEOPPARAM_HDR_EYE_ADAPT_SPEED = 0,
        IMAGESPACEOPPARAM_HDR_BLOOM_BLUR_RADIUS,
        IMAGESPACEOPPARAM_BLOOM_THRESHOLD,
        IMAGESPACEOPPARAM_BLOOM_SCALE,
        IMAGESPACEOPPARAM_TARGET_LUMINANCE_MIN,
        IMAGESPACEOPPARAM_TARGET_LUMINANCE_MAX,
        IMAGESPACEOPPARAM_SUNLIGHT_SCALE,
        IMAGESPACEOPPARAM_SKY_SCALE,
        IMAGESPACEOPPARAM_EMPTY08,
        IMAGESPACEOPPARAM_EMPTY09,
        IMAGESPACEOPPARAM_EMPTY10,
        IMAGESPACEOPPARAM_EMPTY11,
        IMAGESPACEOPPARAM_EMPTY12,
        IMAGESPACEOPPARAM_EMPTY13,
        IMAGESPACEOPPARAM_HDR_LAST = 13,
        IMAGESPACEOPPARAM_BLOOM_FIRST,
        IMAGESPACEOPPARAM_EMPTY14 = 14,
        IMAGESPACEOPPARAM_EMPTY15,
        IMAGESPACEOPPARAM_EMPTY16,
        IMAGESPACEOPPARAM_BLOOM_LAST = 16,
        IMAGESPACEOPPARAM_CINEMATIC_FIRST,
        IMAGESPACEOPPARAM_CINEMATIC_SATURATION = 17,
        IMAGESPACEOPPARAM_CINEMATIC_BRIGHTNESS,
        IMAGESPACEOPPARAM_CINEMATIC_CONTRAST,
        IMAGESPACEOPPARAM_EMPTY20,
        IMAGESPACEOPPARAM_CINEMATIC_LAST = 20,
        NUM_OP_PARAMS,
    };
    struct ImageSpaceModifierData {
        bool bAnimatable;  // 0x0
        float fDuration;  // 0x4
        unsigned int ppuiKeySize[21][2];  // 0x8
        unsigned int uiTintColorKeySize;  // 0xb0
        unsigned int uiBlurKeySize;  // 0xb4
        unsigned int uiDoubleKeySize;  // 0xb8
        unsigned int uiRadialBlurStrengthKeySize;  // 0xbc
        unsigned int uiRadialBlurRampupKeySize;  // 0xc0
        unsigned int uiRadialBlurStartKeySize;  // 0xc4
        bool bUseTargetForRadialBlur;  // 0xc8
        NiPoint2 RadialBlurCenter;  // 0xcc
        unsigned int uiDepthOfFieldStrengthKeySize;  // 0xd4
        unsigned int uiDepthOfFieldDistanceKeySize;  // 0xd8
        unsigned int uiDepthOfFieldRangeKeySize;  // 0xdc
        bool bUseTargetForDepthOfField;  // 0xe0
        unsigned char ucDepthOfFieldMode;  // 0xe1
        unsigned int uiRadialBlurRampDownKeySize;  // 0xe4
        unsigned int uiRadialBlurDownStartKeySize;  // 0xe8
        unsigned int uiFadeColorKeySize;  // 0xec
        unsigned int uiMotionBlurStrengthKeySize;  // 0xf0
        unsigned int uiDepthOfFieldVignetteRadiusKeySize;  // 0xf4
        unsigned int uiDepthOfFieldVignetteStrengthKeySize;  // 0xf8
    };
    static void ClearCachedModifiers();
    TESImageSpaceModifier();
    virtual ~TESImageSpaceModifier();
    virtual bool SetFormEditorID(const char *);
    virtual const char * GetFormEditorID() const;
    bool GetAnimatable() const;
    float GetDuration() const;
    void SetAnimatable(bool);
    void SetDuration(float);
    static void SetEnable(bool abEnable);
    static bool GetEnable();
    void Apply(float afAge, float afStrength, NiAVObject * apTarget);
    bool IsExpired(float afAge);
    virtual bool Load(TESFile * apFile);
    virtual void InitializeData();
    virtual void ClearData();
    void SetupDefaultInterpolators();
    void MakeDefaultGetHit();
    static void AllowGetHit(bool);
    static TESImageSpaceModifier * GetGetHit();
    static TESImageSpaceModifier * GetConcussion();
    static TESImageSpaceModifier * GetPowerArmorHudRain();
    static TESImageSpaceModifier * GetExplosionInFace();
    static TESImageSpaceModifier * GetDialogueIMod();
    static TESImageSpaceModifier * QDefault();
    static TESImageSpaceModifier * GetInspectIMod(const char * apMenuName);
protected:
    static const int NUM_START_KEYS;
    static float fDefaultKeyTimes[2];
    static float fOpDefault[2];
    static TESImageSpaceModifier * pGetHit;
    static TESImageSpaceModifier * pConcussion;
    static TESImageSpaceModifier * pPowerArmorHudRain;
    static TESImageSpaceModifier * pExplosionInFace;
    static TESImageSpaceModifier * pDialogueIMod;
    static TESImageSpaceModifier sDefault;
    static bool bEnable;
    static bool bAllowGetHit;
public:
    static const unsigned int uiTypeID;
protected:
    TESImageSpaceModifier::ImageSpaceModifierData Data;  // 0x20
    NiPointer<NiFloatInterpolator> ppInterpolator[21][2];  // 0x120
    NiPointer<NiFloatInterpolator> BlurInterpolator;  // 0x270
    NiPointer<NiFloatInterpolator> DoubleInterpolator;  // 0x278
    NiPointer<NiColorInterpolator> TintColorInterpolator;  // 0x280
    NiPointer<NiColorInterpolator> FadeColorInterpolator;  // 0x288
    NiPointer<NiFloatInterpolator> RadialBlurStrengthInterpolator;  // 0x290
    NiPointer<NiFloatInterpolator> RadialBlurRampupInterpolator;  // 0x298
    NiPointer<NiFloatInterpolator> RadialBlurStartInterpolator;  // 0x2a0
    NiPointer<NiFloatInterpolator> RadialBlurRampDownInterpolator;  // 0x2a8
    NiPointer<NiFloatInterpolator> RadialBlurDownStartInterpolator;  // 0x2b0
    NiPointer<NiFloatInterpolator> DepthOfFieldStrengthInterpolator;  // 0x2b8
    NiPointer<NiFloatInterpolator> DepthOfFieldDistanceInterpolator;  // 0x2c0
    NiPointer<NiFloatInterpolator> DepthOfFieldRangeInterpolator;  // 0x2c8
    NiPointer<NiFloatInterpolator> DepthOfFieldVignetteRadiusInterpolator;  // 0x2d0
    NiPointer<NiFloatInterpolator> DepthOfFieldVignetteStrengthInterpolator;  // 0x2d8
    NiPointer<NiFloatInterpolator> MotionBlurStrengthInterpolator;  // 0x2e0
private:
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;  // 0x2e8
};
