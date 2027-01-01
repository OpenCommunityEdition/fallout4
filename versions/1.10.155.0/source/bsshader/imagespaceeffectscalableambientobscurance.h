#pragma once
#include "bsshader/imagespaceeffect.h"

class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectScalableAmbientObscurance : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_CAMERA_Z,
        EFFECT_CAMERA_Z_MIPS_1,
        EFFECT_CAMERA_Z_MIPS_2,
        EFFECT_CAMERA_Z_MIPS_3,
        EFFECT_CAMERA_Z_MIPS_4,
        EFFECT_RAWAO,
        EFFECT_RAWAO2,
        EFFECT_AO_BLUR_H,
        EFFECT_AO_BLUR_H2,
        EFFECT_AO_BLUR_V,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_DEPTH,
        TEXTURE_NORMALS,
        TEXTURE_MOTIONVECTORS,
        TEXTURE_CAMERAZ,
        TEXTURE_CAMERAZ_MIP0,
        TEXTURE_CAMERAZ_MIP1,
        TEXTURE_CAMERAZ_MIP2,
        TEXTURE_CAMERAZ_MIP3,
        TEXTURE_CAMERAZ_MIP4,
        TEXTURE_RAW_AO,
        TEXTURE_RAW_AO_2,
        TEXTURE_TEMP_BLUR,
        TEXTURE_COUNT,
    };
    ImageSpaceEffectScalableAmbientObscurance();
    virtual ~ImageSpaceEffectScalableAmbientObscurance();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    virtual bool IsActive() const;
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * apParam);
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectScalableAmbientObscurance"; }
#endif
    void ActivateEditorMode();
    static float fRadius;
    static float fIntensity;
    static float fBias;
    static bool fEnable;
    int m_CurrentFrame;  // 0xb0
    bool EditorMode;  // 0xb4
};
