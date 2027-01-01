#pragma once
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespacetexture.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectDepthOfField : public ImageSpaceEffectOption {
public:
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_BLUR,
        TEXTURE_BLUR_SWAP,
        TEXTURE_DEPTH,
        TEXTURE_MASK,
        TEXTURE_COUNT,
    };
    enum DepthOfFieldMode {
        DOF_FRONT_BACK,
        DOF_FRONT,
        DOF_BACK,
        DOF_NONE,
        DOF_MODE_MASK = 3,
        DOF_NO_SKY_MASK,
        DOF_RADIUS_MASK = 120,
        DOF_RADIUS_SHIFT = 3,
    };
    enum EffectListEnum {
        EFFECT_DOWNSAMPLE,
        EFFECT_BLUR,
        EFFECT_DEPTH_OF_FIELD,
        EFFECT_DEPTH_OF_FIELD_MASK_BLUR,
        EFFECT_DEPTH_OF_FIELD_FOGGED,
        EFFECT_COUNT,
    };
    ImageSpaceEffectDepthOfField();
    virtual ~ImageSpaceEffectDepthOfField();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool IsActive() const;
    bool DoDepth() const;
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    virtual void BorrowTextures(ImageSpaceEffectParam *);
    virtual void ReturnTextures();
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectDepthOfField"; }
#endif
    void DoStandard();
    void DoFog();
    bool QUseFog() const;
protected:
    ImageSpaceTexture MaskBuffer;  // 0xc8
    ImageSpaceTexture pBufferA[3];  // 0xf0
    bool UseFog;  // 0x168
};
