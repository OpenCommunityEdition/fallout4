#pragma once
#include <directxmath.h>
#include <xmmintrin.h>
#include "bscore/bstarray.h"
#include "bsshader/imagespaceeffect.h"

class BSTArrayHeapAllocator;
class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectRainSplash : public ImageSpaceEffectOption {
public:
    enum EffectListEnum {
        EFFECT_RAINSPLASH_SPAWN,
        EFFECT_RAINSPLASH_UPDATE,
        EFFECT_RAINSPLASH_DRAW,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_DEPTH,
        TEXTURE_COUNT,
    };
    struct SplashSize {
        float fWidth;  // 0x0
        float fHeight;  // 0x4
    };
    ImageSpaceEffectRainSplash();
    virtual ~ImageSpaceEffectRainSplash();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
#ifdef BETAVERSION
    virtual const char *GetEffectName();
#endif
    static DirectX::XMMATRIX XmOcclusionS;
    BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize, BSTArrayHeapAllocator>, BSTArrayHeapAllocator> SplashSizes;  // 0xc8
    __m128 RainDir;  // 0xe0
    unsigned int NextSlot;  // 0xf0
};
