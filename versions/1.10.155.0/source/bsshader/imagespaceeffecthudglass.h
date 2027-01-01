#pragma once
#include "bscore/bstalignedheaparrayallocator.h"
#include "bsshader/imagespaceeffect.h"

class BSDynamicTriShape;
class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;
class ImageSpaceShaderParam;
struct UIShaderFXInfo;
template <class T, class U> class BSTArray;

class ImageSpaceEffectHUDGlass : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_DROP_SHADOW,
        EFFECT_DOWNSAMPLE,
        EFFECT_BLURY,
        EFFECT_BLURX,
        EFFECT_UPSAMPLE,
        EFFECT_COPY,
        EFFECT_MARKERS,
        EFFECT_CLEAR,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_BLUR1,
        TEXTURE_BLUR2,
        TEXTURE_COUNT,
    };
    static void KillSDM();
    ImageSpaceEffectHUDGlass();
    virtual ~ImageSpaceEffectHUDGlass();
    ImageSpaceShaderParam * SetupHelper(ImageSpaceManager * apManager, unsigned int auiIndex, unsigned int auiEffectIndex, unsigned int auiDestTarget, unsigned int auiInputTarget1, unsigned int auiInputTarget2);
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual void Render(BSTriShape * apGeometry, ImageSpaceEffectParam * apParam);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectHUDGlass"; }
#endif
    bool UpdateGeometry(BSDynamicTriShape * apGeom);
    BSDynamicTriShape * QGeometry() {
        if (UsedQuads)
            return pGeometry[uiCurrentGeoemtry];
        return 0;
    }
    void SetUIFXInfoArrays(const BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> * apShaderArray) {
        pUIShaderFXInfoArray = apShaderArray;
    }
protected:
    static const unsigned int NUM_GEOMETRY;
public:
    bool bClearMode;  // 0xb0
protected:
    unsigned int uiCurrentGeoemtry;  // 0xb4
    BSDynamicTriShape * pGeometry[5];  // 0xb8
    BSDynamicTriShape * pClearGeometry[5];  // 0xe0
    const BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> * pUIShaderFXInfoArray;  // 0x108
    bool UsedQuads;  // 0x110
};
