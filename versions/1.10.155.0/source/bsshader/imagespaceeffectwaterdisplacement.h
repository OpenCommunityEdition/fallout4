#pragma once
#include "bsshader/imagespaceeffect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSTArrayHeapAllocator;
class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceEffectWaterDisplacement;
class ImageSpaceManager;
class NiColorA;
class NiPoint2;
template <class T, class U> class BSTArray;

class ImageSpaceEffectWaterDisplacement : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_CLEAR_SIMULATION,
        EFFECT_TEX_OFFSET,
        EFFECT_WADING_RIPPLE,
        EFFECT_RAIN_RIPPLE,
        EFFECT_WADING_HEIGHTMAP,
        EFFECT_RAIN_HEIGHTMAP,
        EFFECT_BLEND_HEIGHTMAPS,
        EFFECT_SMOOTH_HEIGHTMAP,
        EFFECT_NORMALS,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_COUNT,
    };
    ImageSpaceEffectWaterDisplacement();
    virtual ~ImageSpaceEffectWaterDisplacement();
    static ImageSpaceEffectWaterDisplacement * GetInstance();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual void Shutdown() {}
    virtual bool IsActive() const { return true; }
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectWaterDisplacement"; }
#endif
    static float fBlendAmount;
    static float fDamp;
    static bool bWadingWater;
    static bool bClearSimulation;
    static NiPoint2 fTextureOffset;
    static BSTArray<NiPoint2, BSTArrayHeapAllocator> fDisplaceOffset;
    static BSTArray<NiPoint2, BSTArrayHeapAllocator> fLastDisplaceOffset;
    static int iNumRipplesPerSecond;
    static int iNumRipplesThisFrame;
    static unsigned int uiCurrDestRenderTarget;
    static unsigned int uiCurrSwapRenderTarget;
    static bool bRanSimulationThisFrame;
    static NiColorA RainVariables;
    static NiColorA WadingVariables;
    static NiColorA TransMatrixRowOne;
    static NiColorA TransMatrixRowTwo;
private:
    static ImageSpaceEffectWaterDisplacement * pInstance;
public:
    NiPointer<BSTriShape> spPartialScreenTriShape;  // 0xb0
private:
    float fTime;  // 0xb8
    float fLastTime;  // 0xbc
    float fTimeBetweenRipples;  // 0xc0
    float fTimeFromLastRipple;  // 0xc4
    float fTimeBetweenSimulations;  // 0xc8
    float fTimeFromLastSimulation;  // 0xcc
};
