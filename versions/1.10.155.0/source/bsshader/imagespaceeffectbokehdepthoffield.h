#pragma once
#include "bsshader/imagespaceeffect.h"

class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectBokehDepthOfField : public ImageSpaceEffectOption {
public:
    enum EffectListEnum {
        EFFECT_BOKEH_DEPTH_OF_FIELD_PASS1,
        EFFECT_BOKEH_DEPTH_OF_FIELD_PASS2,
        EFFECT_BOKEH_DEPTH_OF_FIELD_PASS3,
        EFFECT_BOKEH_DEPTH_OF_FIELD_PASS4,
        EFFECT_BOKEH_DEPTH_OF_FIELD_PASS4_FOGGED,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_SRC2,
        TEXTURE_DEPTH,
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
    ImageSpaceEffectBokehDepthOfField();
    virtual ~ImageSpaceEffectBokehDepthOfField();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool IsActive() const;
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * apParam);
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectBokehDepthOfField"; }
#endif
};
