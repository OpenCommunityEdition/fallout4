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
    static bool bEnable;
    static float fThreshold;
};
