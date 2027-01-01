#pragma once
#include "bsshader/imagespaceeffect.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;
class NiColor;
class NiPoint2;

class ImageSpaceEffectSunbeams : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_DOWNSAMPLE,
        EFFECT_SUNBEAMS,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_DEPTH,
        TEXTURE_DEPTH_DOWNSAMPLED,
        TEXTURE_COUNT,
    };
    ImageSpaceEffectSunbeams();
    virtual ~ImageSpaceEffectSunbeams();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool IsActive() const { return bIsActive && bEnabled; }
    bool IsEnabled() { return bEnabled; }
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    virtual void ReturnTextures();
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectSunbeams"; }
#endif
    static float fIntensity;
    static NiPoint2 SunPos;
    static NiColor GlareColor;
    static bool bEnabled;
};
