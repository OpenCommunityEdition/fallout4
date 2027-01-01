#pragma once
#include "bsshader/imagespaceeffect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;
class NiTexture;

class ImageSpaceEffectPipboyScreen : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_PIPBOY_SCREEN,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_SRC,
        TEXTURE_SCANLINES,
        TEXTURE_VSCAN,
        TEXTURE_COUNT,
    };
    ImageSpaceEffectPipboyScreen();
    virtual ~ImageSpaceEffectPipboyScreen();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    virtual void ReturnTextures();
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectPipboyScreen"; }
#endif
    static float fBurstAmount;
    static float fVHoldAmount;
    static float fVScanState;
    static float fBrightness;
    static float fFlickerAmount;
    static float fScanlineFrequency;
    static bool bPowerArmorPipboy;
private:
    NiPointer<NiTexture> spScanlineTexture;  // 0xb0
    NiPointer<NiTexture> spVScanTexture;  // 0xb8
};
