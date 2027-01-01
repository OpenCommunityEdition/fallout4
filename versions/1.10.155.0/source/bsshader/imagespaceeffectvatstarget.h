#pragma once
#include "bsshader/imagespaceeffect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;
class NiColor;
class NiTexture;

class ImageSpaceEffectVatsTarget : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_VATS_TARGET,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_MASK,
        TEXTURE_EFFECTS,
        TEXTURE_VSCAN,
        TEXTURE_COUNT,
    };
    ImageSpaceEffectVatsTarget();
    virtual ~ImageSpaceEffectVatsTarget();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    virtual void ReturnTextures();
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectVatsTarget"; }
#endif
    static void SetVatsEffectColor(const NiColor & arColor);
    static void SetOverrideColor(float aRed, float aGreen, float aBlue);
    static void ClearOverrideColor();
    static float fBurstAmount;
    static float fVScanState;
    static float fBrightness;
    static float fScanlineFrequency;
private:
    static NiColor VatsEffectColor_Linearized;
    static NiColor OverrideColor_Linearized;
    static bool UseOverrideColor;
public:
    NiPointer<NiTexture> spEffectsTexture;  // 0xb0
    NiPointer<NiTexture> spVScanTexture;  // 0xb8
};
