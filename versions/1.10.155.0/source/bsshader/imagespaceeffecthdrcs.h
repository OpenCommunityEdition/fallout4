#pragma once
#include "bsshader/imagespaceeffect.h"

class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;
class ImageSpaceTexture;
namespace BSGraphics { class Texture; }

class ImageSpaceEffectHDRCS : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_BLUR_X,
        EFFECT_BLUR_Y,
        EFFECT_BLENDINSHADER_CINEMATIC,
        EFFECT_BLENDINSHADER_CINEMATIC_FADE,
        EFFECT_DOWNSAMPLE,
        EFFECT_DOWNSAMPLE_RGB2LUM64,
        EFFECT_DOWNSAMPLE_LUM4,
        EFFECT_BRIGHTPASSFILTER,
        EFFECT_DOWNSAMPLE_LIGHTADAPT,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_LIGHT_ADAPT,
        TEXTURE_COUNT,
    };
    ImageSpaceEffectHDRCS();
    virtual ~ImageSpaceEffectHDRCS();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * apParam);
    virtual void Shutdown();
    static void ClearAdaptedLight();
    static void ClearAdaptedLightNextRender();
    static void SetUsePipboyScreenMask(bool);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectHDRCS"; }
#endif
    static bool bShowDebugTextures;
    static bool bEditor;
    static float fAlpha;
    static bool UsePipboyScreenMask;
    static float fBlendW[4];
    static float fBlurScale[4];
    static ImageSpaceTexture spAdaptedLight;
    static bool bClearAdaptedLight;
    static BSGraphics::Texture * pColorLUTMap;
};
