#pragma once
#include "bsshader/imagespaceeffect.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectBlurCS : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_BLURY,
        EFFECT_BLURX,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_BLUR,
        TEXTURE_LIGHT_ADAPT,
        TEXTURE_COUNT,
    };
    virtual void SetRadius(int aiRadius) { iRadius = aiRadius; }
    virtual void SetBrightPass(bool abBrightPass) { bBrightPass = abBrightPass; }
    virtual void SetHDRPass(bool abHDRPass) { bHDRPass = abHDRPass; }
    virtual void SetBlurWidth(int aiWidth) { iBlurWidth = aiWidth; }
    virtual void SetBlurHeight(int aiHeight) { iBlurHeight = aiHeight; }
    ImageSpaceEffectBlurCS();
    virtual ~ImageSpaceEffectBlurCS();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectBlurCS"; }
#endif
    static void SetBlurRadius(float);
    static int iBlurTexSize;
    static float fSpecularMult;
    static float fEmmisiveMult;
    static float fBrightPassThresh;
    static float fBrightPassOffset;
    static int iMinWidthperGroup;
    static int iMinHeightperGroup;
    static float fBlurRadius;
protected:
    int iRadius;  // 0xb0
    bool bBrightPass;  // 0xb4
    bool bHDRPass;  // 0xb5
    int iBlurWidth;  // 0xb8
    int iBlurHeight;  // 0xbc
};
