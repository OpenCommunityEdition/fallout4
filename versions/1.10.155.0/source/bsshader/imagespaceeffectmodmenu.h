#pragma once
#include "bsshader/imagespaceeffect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;
class NiTexture;

class ImageSpaceEffectModMenu : public ImageSpaceEffect {
public:
    enum EffectListEnum {
        EFFECT_MOD_MENU_FX,
        EFFECT_MOD_MENU_GLOW_COMPOSITE,
        EFFECT_COUNT,
    };
    enum TextureListEnum {
        TEXTURE_DEST,
        TEXTURE_ALBEDO,
        TEXTURE_MASK,
        TEXTURE_NORMALS,
        TEXTURE_IMAGE,
        TEXTURE_SWAP,
        TEXTURE_COUNT,
    };
    ImageSpaceEffectModMenu();
    virtual ~ImageSpaceEffectModMenu();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    virtual void ReturnTextures();
#ifdef BETAVERSION
    virtual const char *GetEffectName() { return "ImageSpaceEffectModMenu"; }
#endif
    static float fTime;
    static bool bHighlightAll;
    static bool bPulse;
    static bool bScanlines;
    static bool UsePowerArmorColor;
    static bool LoadingMenu;
    NiPointer<NiTexture> spEffectsTexture;  // 0xb0
    NiPointer<NiTexture> spVScanTexture;  // 0xb8
};
