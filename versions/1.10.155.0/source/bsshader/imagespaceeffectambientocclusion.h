#pragma once
#include "bsshader/imagespaceeffect.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectAmbientOcclusion : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_AO,
        EFFECT_UPSAMPLE,
        EFFECT_AO_BLUR_X,
        EFFECT_AO_BLUR_Y,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_DEPTH,
        TEXTURE_AO_TARGET,
        TEXTURE_SWAP_FULLSIZE_0,
        TEXTURE_SWAP_FULLSIZE_1,
        TEXTURE_NORMALS,
        TEXTURE_COUNT,
    };
    ImageSpaceEffectAmbientOcclusion();
    virtual ~ImageSpaceEffectAmbientOcclusion();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectAmbientOcclusion"; }
#endif
    static bool SetBlurSigma(float afValue);
    static float QBlurSigma() { return fBlurSigma; }
    static float fLightingStrength;
    static float fSceneStrength;
    static float fRadius;
    static bool bBlurEnabled;
private:
    static float fBlurSigma;
};
