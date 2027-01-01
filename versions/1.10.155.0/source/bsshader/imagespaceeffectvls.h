#pragma once
#include "bsshader/imagespaceeffect.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSShadowFrustumLight;
class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;
class NiTexture;

class ImageSpaceEffectVLSLight : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_SLICE_COORD,
        EFFECT_SLICE_INTERP,
        EFFECT_SLICE_STENCIL,
        EFFECT_SLICE_SCATTER_RAY,
        EFFECT_SLICE_SCATTER_INTERP,
        EFFECT_SCATTER_ACCUM,
        EFFECT_SCATTER_UPSAMPLE,
        EFFECT_SPOTLIGHT,
        EFFECT_APPLICATION,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_INTERLEAVENOISE,
        TEXTURE_SHADOWMAP,
        TEXTURE_DEPTH,
        TEXTURE_VLS_ACCUM,
        TEXTURE_SLICE_COORD,
        TEXTURE_SLICE_INTERP,
        TEXTURE_SLICE_STENCIL,
        TEXTURE_SLICE_SCATTER,
        TEXTURE_SCATTER_ACCUM,
        TEXTURE_COUNT,
    };
    ImageSpaceEffectVLSLight();
    virtual ~ImageSpaceEffectVLSLight();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * apParam);
#ifdef BETAVERSION
    virtual const char *GetEffectName();
#endif
    void SetShadowLight(BSShadowFrustumLight * light);
    static void SetNewFrame();
    static bool bNewFrame;
protected:
    NiPointer<NiTexture> spNoiseLUT;  // 0xb0
    BSShadowFrustumLight * pLight;  // 0xb8
    NiPoint4 LightCenter;  // 0xc0
    NiPoint4 LightPosition;  // 0xd0
    NiPoint4 GlobalViewOrigin;  // 0xe0
    NiPoint4 LightRightDir;  // 0xf0
    NiPoint4 LightSpecularScale;  // 0x100
    NiPoint4 LightSpotDir;  // 0x110
    NiPoint4 VLSNumSamplesZFarZNearZScale;  // 0x120
    NiPoint4 LocalToLightS;  // 0x130
    NiPoint4 LocalToLightT;  // 0x140
    NiPoint4 LocalToLightR;  // 0x150
    NiPoint4 LocalToLightQ;  // 0x160
    NiPoint4 VLSAttenuationScale;  // 0x170
    NiPoint4 WorldToLightS;  // 0x180
    NiPoint4 WorldToLightT;  // 0x190
    NiPoint4 WorldToLightR;  // 0x1a0
    NiPoint4 WorldToLightQ;  // 0x1b0
    NiPoint4 LightColor;  // 0x1c0
    NiPoint4 LightScreenPos_NumSlices_NumSamplesPerSlice;  // 0x1d0
    NiPoint4 IsLightOnScreen;  // 0x1e0
};

class ImageSpaceEffectVLS : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_COMPOSITE,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_DEPTH,
        TEXTURE_COUNT,
    };
    ImageSpaceEffectVLS();
    virtual ~ImageSpaceEffectVLS();
    virtual bool IsActive() const;
    static bool SetEnabled(bool abEnabled);
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * apParam);
#ifdef BETAVERSION
    virtual const char *GetEffectName();
#endif
    static bool bEnable;
};
