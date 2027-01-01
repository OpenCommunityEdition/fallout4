#pragma once
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespacetexture.h"

class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;
class NiCamera;
class NiPoint3;

class ImageSpaceEffectBlur : public ImageSpaceEffect {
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
    virtual void SetComputeShader(bool abComputeShader) { bComputeShader = abComputeShader; }
    ImageSpaceEffectBlur();
    virtual ~ImageSpaceEffectBlur();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectBlur"; }
#endif
    static void SetBlurRadius(float);
    static int iBlurTexSize;
    static float fSpecularMult;
    static float fEmmisiveMult;
    static float fBrightPassThresh;
    static float fBrightPassOffset;
    static bool bForceBlurInComputeShaders;
    static float fBlurRadius;
protected:
    int iRadius;  // 0xb0
    bool bBrightPass;  // 0xb4
    bool bHDRPass;  // 0xb5
    bool bComputeShader;  // 0xb6
};

class ImageSpaceEffectFullScreenBlur : public ImageSpaceEffect {
public:
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_BLUR1,
        TEXTURE_BLUR2,
        TEXTURE_COUNT,
    };
    enum EffectListEnum {
        EFFECT_DOWNSAMPLE,
        EFFECT_BLUR3,
        EFFECT_BLUR5,
        EFFECT_BLUR7,
        EFFECT_BLUR9,
        EFFECT_BLUR11,
        EFFECT_BLUR13,
        EFFECT_BLUR15,
        EFFECT_BLUR_END,
        EFFECT_UPSAMPLE = 8,
        EFFECT_COPY,
        EFFECT_BLUR_CS_3,
        EFFECT_BLUR_CS_5,
        EFFECT_BLUR_CS_7,
        EFFECT_BLUR_CS_9,
        EFFECT_BLUR_CS_11,
        EFFECT_BLUR_CS_13,
        EFFECT_BLUR_CS_15,
        EFFECT_BLUR_CS_END,
        EFFECT_COUNT,
    };
    ImageSpaceEffectFullScreenBlur();
    virtual ~ImageSpaceEffectFullScreenBlur();
    virtual bool IsActive() const;
    static void SetEnabled(bool abEnabled) { bDisable = !abEnabled; }
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * apParam);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    virtual void BorrowTextures(ImageSpaceEffectParam *);
    virtual void ReturnTextures();
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectFullScreenBlur"; }
#endif
    static void CheckCamera(NiCamera * apCam);
    static NiPoint3 kCamDir;
    static NiPoint3 kCamLoc;
    static bool bMoving;
    static bool bActive;
    static bool bDisable;
    ImageSpaceTexture pBufferA[3];  // 0xb0
};
