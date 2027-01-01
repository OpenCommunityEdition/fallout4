#pragma once
#include "bsshader/imagespaceeffect.h"

class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectTemporalAA : public ImageSpaceEffect {
public:
    enum EFFECT_LIST_ENUM {
        EFFECT_TEMPORAL_AA_1,
        EFFECT_TEMPORAL_AA_2,
        EFFECT_TEMPORAL_AA_MASKED_1,
        EFFECT_TEMPORAL_AA_MASKED_2,
        EFFECT_TEMPORAL_AA_POWER_ARMOR_1,
        EFFECT_TEMPORAL_AA_POWER_ARMOR_2,
        EFFECT_COPY_TEMPORAL_AA_1,
        EFFECT_COPY_TEMPORAL_AA_2,
        EFFECT_COUNT,
    };
    enum TEXTURE_LIST_ENUM {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_ACCUMULATION_1,
        TEXTURE_ACCUMULATION_2,
        TEXTURE_MOTION,
        TEXTURE_DEPTH,
        TEXTURE_MASK,
        TEXTURE_COUNT,
    };
    enum MASK_ENUM {
        MASK_NONE,
        MASK_PIPBOY,
        MASK_WATER,
        MASK_POWERARMOR,
        MASK_EXAMINE,
        MASK_COUNT,
    };
    ImageSpaceEffectTemporalAA();
    virtual ~ImageSpaceEffectTemporalAA();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    virtual bool IsActive() const;
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * apParam);
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectTemporalAA"; }
#endif
    static void SetMask(ImageSpaceEffectTemporalAA::MASK_ENUM aMask) { MaskS = aMask; }
private:
    int GetCurrentEffect();
public:
    static bool HandleSceneChangeS;
    static ImageSpaceEffectTemporalAA::MASK_ENUM MaskS;
    static float SharpnessS;
    static float LowFreqS;
    static float HighFreqS;
    static float PostSharpenS;
    static float PostOverlayS;
    float PreviousInvTexSizeX;  // 0xb0
    float PreviousInvTexSizeY;  // 0xb4
    float PreviousDynamicWidthRatio;  // 0xb8
    float PreviousDynamicHeightRatio;  // 0xbc
};
