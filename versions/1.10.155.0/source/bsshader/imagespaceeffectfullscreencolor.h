#pragma once
#include "bsshader/imagespaceeffect.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectFullScreenColor : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_FULL_SCREEN_COLOR,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_COUNT,
    };
    ImageSpaceEffectFullScreenColor();
    virtual ~ImageSpaceEffectFullScreenColor();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    virtual void ReturnTextures();
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectFullScreenColor"; }
#endif
    static float FullScreenColorA[4];
};
