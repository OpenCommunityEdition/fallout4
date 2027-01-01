#pragma once
#include "bsshader/imagespaceeffect.h"
#include "bsshader/imagespacetexture.h"

class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;
class NiPoint3;

class ImageSpaceEffectRefraction : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_REFRACTION,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_NORMALS,
        TEXTURE_COUNT,
    };
    ImageSpaceEffectRefraction();
    virtual ~ImageSpaceEffectRefraction();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    static void SetActive() { bActive = 1; }
    virtual bool IsActive() const { return bActive; }
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * apParam);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectRefraction"; }
#endif
    static NiPoint3 kRenderNormalScreenSpaceBoundMin;
    static NiPoint3 kRenderNormalScreenSpaceBoundMax;
    static bool bClearedNormalsTexture;
protected:
    static bool bActive;
    ImageSpaceTexture spRefractionNormalBuffer;  // 0xb0
};
