#pragma once
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespacetexture.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectGetHit : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_COPY,
        EFFECT_BLUR1,
        EFFECT_BLUR2,
        EFFECT_DOUBLEVISION,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_BLUR1,
        TEXTURE_BLUR2,
        TEXTURE_COUNT,
    };
    ImageSpaceEffectGetHit();
    virtual ~ImageSpaceEffectGetHit();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual void BorrowTextures(ImageSpaceEffectParam *);
    virtual void ReturnTextures();
    virtual bool IsActive() const;
    static void SetEnabled(bool abEnabled) { bDisable = !abEnabled; }
    virtual bool UpdateParams(ImageSpaceEffectParam *);
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectGetHit"; }
#endif
    static const float DAMPING_CONST;
    static const float BLUR_DAMPING_CONSTANT;
    static const float GETHIT_BLURRADIUS;
    static float fBlurAmount;
    static float fTexOffsetHit;
    static float fTexOffsetBlocked;
    static float fTriggerValue;
protected:
    static bool bDisable;
    float * pfData;  // 0xb0
    ImageSpaceTexture pBufferA[2];  // 0xb8
};
