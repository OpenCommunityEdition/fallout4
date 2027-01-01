#pragma once
#include "bsshader/imagespaceeffect.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;
class NiBound;
class NiCamera;
class NiPoint2;

class ImageSpaceEffectRadialBlur : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_RADIAL_BLUR,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_COUNT,
    };
    ImageSpaceEffectRadialBlur();
    virtual ~ImageSpaceEffectRadialBlur();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool IsActive() const;
    static void SetEnabled(bool abEnabled) { bDisable = !abEnabled; }
    virtual bool UpdateParams(ImageSpaceEffectParam *);
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectRadialBlur"; }
#endif
    static void GetBoundParams(const NiBound & aBound, NiPoint2 & aCenter, float & afStartBias);
    static NiCamera * pWorldCamera;
    static bool bDisable;
};
