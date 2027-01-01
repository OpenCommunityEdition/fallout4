#pragma once
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespacetexture.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectDepthOfFieldSplitScreen : public ImageSpaceEffectOption {
public:
    enum EffectListEnum {
        EFFECT_DOWNSAMPLE,
        EFFECT_BLUR_ABOVE_WATER,
        EFFECT_BLUR_BELOW_WATER,
        EFFECT_DEPTH_OF_FIELD_ABOVE_WATER,
        EFFECT_DEPTH_OF_FIELD_BELOW_WATER,
        EFFECT_COPY_ABOVE_WATER,
        EFFECT_COPY_BELOW_WATER,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_DOWNSAMPLE,
        TEXTURE_BLUR_ABOVE_WATER,
        TEXTURE_BLUR_BELOW_WATER,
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
    ImageSpaceEffectDepthOfFieldSplitScreen();
    virtual ~ImageSpaceEffectDepthOfFieldSplitScreen();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool IsActive() const;
    bool DoDepth() const;
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    virtual bool SetRenderStates(ImageSpaceEffectParam * apParam);
    virtual bool RestoreRenderStates(ImageSpaceEffectParam * apParam);
    virtual void BorrowTextures(ImageSpaceEffectParam *);
    virtual void ReturnTextures();
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectDepthOfFieldSplitScreen"; }
#endif
    void DoStandard();
protected:
    ImageSpaceTexture MaskBuffer;  // 0xc8
    ImageSpaceTexture pBufferA[5];  // 0xf0
};
