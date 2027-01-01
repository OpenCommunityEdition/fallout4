#pragma once
#include "bsshader/imagespaceeffect.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectMotionBlur : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_MOTION_BLUR,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_MOTIONVECTORS,
        TEXTURE_COUNT,
    };
    ImageSpaceEffectMotionBlur();
    virtual ~ImageSpaceEffectMotionBlur();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    virtual bool IsActive() const;
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectMotionBlur"; }
#endif
    static bool bEnable;
    static float fThreshold;
};
