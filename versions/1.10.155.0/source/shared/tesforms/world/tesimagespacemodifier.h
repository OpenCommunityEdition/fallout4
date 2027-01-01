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
        bool bAnimatable;
        float fDuration;
        unsigned int ppuiKeySize[21][2];
        unsigned int uiTintColorKeySize;
        unsigned int uiBlurKeySize;
        unsigned int uiDoubleKeySize;
        unsigned int uiRadialBlurStrengthKeySize;
        unsigned int uiRadialBlurRampupKeySize;
        unsigned int uiRadialBlurStartKeySize;
        bool bUseTargetForRadialBlur;
        NiPoint2 RadialBlurCenter;
        unsigned int uiDepthOfFieldStrengthKeySize;
        unsigned int uiDepthOfFieldDistanceKeySize;
        unsigned int uiDepthOfFieldRangeKeySize;
        bool bUseTargetForDepthOfField;
        unsigned char ucDepthOfFieldMode;
        unsigned int uiRadialBlurRampDownKeySize;
        unsigned int uiRadialBlurDownStartKeySize;
        unsigned int uiFadeColorKeySize;
        unsigned int uiMotionBlurStrengthKeySize;
        unsigned int uiDepthOfFieldVignetteRadiusKeySize;
        unsigned int uiDepthOfFieldVignetteStrengthKeySize;
    };
    static void ClearCachedModifiers();
    TESImageSpaceModifier();
    virtual ~TESImageSpaceModifier();
#ifndef BETAVERSION
    virtual bool SetFormEditorID(const char *apEditorID) {
        cFormEditorID.Set(apEditorID);
        return true;
    }
    virtual const char *GetFormEditorID() const { return cFormEditorID.QString() ? cFormEditorID.QString() : ""; }
#endif
    bool GetAnimatable() const { return Data.bAnimatable; }
    float GetDuration() const;
    void SetAnimatable(bool);
    void SetDuration(float);
    static void SetEnable(bool abEnable) { bEnable = abEnable; }
    static bool GetEnable() { return bEnable; }
    void Apply(float afAge, float afStrength, NiAVObject *apTarget);
    bool IsExpired(float afAge);
    virtual bool Load(TESFile *apFile);
    virtual void InitializeData();
    virtual void ClearData();
    void SetupDefaultInterpolators();
    void MakeDefaultGetHit();
    static void AllowGetHit(bool);
    static TESImageSpaceModifier *GetGetHit() {
        if (!bAllowGetHit)
            return 0;
        if (!pGetHit)
            pGetHit = dynamic_cast<TESImageSpaceModifier *>(GetFormByNumericID(0x162));
        return pGetHit;
    }
    static TESImageSpaceModifier *GetConcussion();
    static TESImageSpaceModifier *GetPowerArmorHudRain();
    static TESImageSpaceModifier *GetExplosionInFace() {
        if (!pExplosionInFace)
            pExplosionInFace = dynamic_cast<TESImageSpaceModifier *>(GetFormByNumericID(0x166));
        return pExplosionInFace;
    }
    static TESImageSpaceModifier *GetDialogueIMod();
    static TESImageSpaceModifier *QDefault();
    static TESImageSpaceModifier *GetInspectIMod(const char *apMenuName);
protected:
    static const int NUM_START_KEYS = 2;
    static float fDefaultKeyTimes[2];
    static float fOpDefault[2];
    static TESImageSpaceModifier *pGetHit;
    static TESImageSpaceModifier *pConcussion;
    static TESImageSpaceModifier *pPowerArmorHudRain;
    static TESImageSpaceModifier *pExplosionInFace;
    static TESImageSpaceModifier *pDialogueIMod;
    static TESImageSpaceModifier sDefault;
    static bool bEnable;
    static bool bAllowGetHit;
public:
    static const unsigned int uiTypeID = IMAD_ID;
protected:
    TESImageSpaceModifier::ImageSpaceModifierData Data;
    NiPointer<NiFloatInterpolator> ppInterpolator[21][2];
    NiPointer<NiFloatInterpolator> BlurInterpolator;
    NiPointer<NiFloatInterpolator> DoubleInterpolator;
    NiPointer<NiColorInterpolator> TintColorInterpolator;
    NiPointer<NiColorInterpolator> FadeColorInterpolator;
    NiPointer<NiFloatInterpolator> RadialBlurStrengthInterpolator;
    NiPointer<NiFloatInterpolator> RadialBlurRampupInterpolator;
    NiPointer<NiFloatInterpolator> RadialBlurStartInterpolator;
    NiPointer<NiFloatInterpolator> RadialBlurRampDownInterpolator;
    NiPointer<NiFloatInterpolator> RadialBlurDownStartInterpolator;
    NiPointer<NiFloatInterpolator> DepthOfFieldStrengthInterpolator;
    NiPointer<NiFloatInterpolator> DepthOfFieldDistanceInterpolator;
    NiPointer<NiFloatInterpolator> DepthOfFieldRangeInterpolator;
    NiPointer<NiFloatInterpolator> DepthOfFieldVignetteRadiusInterpolator;
    NiPointer<NiFloatInterpolator> DepthOfFieldVignetteStrengthInterpolator;
    NiPointer<NiFloatInterpolator> MotionBlurStrengthInterpolator;
#ifdef BETAVERSION
    BSStringT<char, -1, DynamicMemoryManagementPol> strName;
#endif
private:
#ifndef BETAVERSION
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
#endif
};
