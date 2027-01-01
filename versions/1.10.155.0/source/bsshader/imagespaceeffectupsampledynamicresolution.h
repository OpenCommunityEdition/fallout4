#pragma once
#include "bsshader/imagespaceeffect.h"

class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectUpsampleDynamicResolution : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_UPSAMPLE,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_COUNT,
    };
    ImageSpaceEffectUpsampleDynamicResolution();
    virtual ~ImageSpaceEffectUpsampleDynamicResolution();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    virtual bool IsActive() const;
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * apParam);
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectUpsampleDynamicResolution"; }
#endif
};
