#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsshader/imagespaceshaderparam.h"
#include "bsshader/imagespacetexture.h"
#include "bsshader/shaders/bsimagespaceshader.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSImagespaceShaderLensFlare;
class BSLensFlareRenderData;
class BSLensFlareSpriteRenderData;
class BSLight;
class BSRenderPass;
class BSTArrayHeapAllocator;
class BSTriShape;
class ImageSpaceEffectParam;
class NiCamera;
class NiColor;
class NiColorA;
class NiPoint3;
class NiTexture;
struct BSLensFlareSpriteData;
template <class T, class U> class BSTArray;
template <class T> class NiPointer;
namespace BSGraphics { struct ShaderMacro; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }

struct BSLensFlareSpriteData {
    enum Flags : unsigned int {
        ROTATES = 1,
        SHRINKS,
    };
    BSLensFlareSpriteData() {
        Color.r = 1.0f;
        Color.g = 1.0f;
        Color.b = 1.0f;
        fWidth = 0.1f;
        fHeight = 0.1f;
        fPosition = 1.0f;
        fAngularFade = 0.0f;
        fOpacity = 1.0f;
        uiFlags = ROTATES;
    }
    NiColor Color;  // 0x0
    float fWidth;  // 0xc
    float fHeight;  // 0x10
    float fPosition;  // 0x14
    float fAngularFade;  // 0x18
    float fOpacity;  // 0x1c
    BSLensFlareSpriteData::Flags uiFlags;  // 0x20
};

class BSLensFlareSpriteRenderData : public NiRefObject {
public:
    virtual void StartTextureLoad();
    void SetTextureName(const BSFixedString & name) { TextureName = name; }
    NiPointer<NiTexture> & GetLoadedTexture();
    void FinishTextureLoad();
    void ClearTexture();
    bool IsFlagSet(BSLensFlareSpriteData::Flags) const;
    void SetFlag(BSLensFlareSpriteData::Flags aeFlag, bool abValue);
    BSLensFlareSpriteData * GetData();
    const BSLensFlareSpriteData & QData() const { return Data; }
protected:
    BSLensFlareSpriteData Data;  // 0x10
    BSFixedString TextureName;  // 0x38
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > hTexture;  // 0x40
    NiPointer<NiTexture> spLoadedTexture;  // 0x48
};

class BSLensFlareRenderData {
public:
    BSLensFlareRenderData() : uiRefCount(0) {}
    const BSLensFlareSpriteRenderData * QSprite(int) const;
    BSTArray<NiPointer<BSLensFlareSpriteRenderData>, BSTArrayHeapAllocator> & QSprites() { return Sprites; }
    void LoadTextures();
    void ClearTextures();
    float FadeDistRadiusScale;  // 0x0
    float ColorInfluence;  // 0x4
protected:
    BSTArray<NiPointer<BSLensFlareSpriteRenderData>, BSTArrayHeapAllocator> Sprites;  // 0x8
    BSSpinLock Lock;  // 0x20
    unsigned int uiRefCount;  // 0x28
};

class BSImagespaceShaderLensFlare : public BSImagespaceShader {
public:
    enum VertexShaderConstants {
        VS_UV,
        VS_SCREEN_SPACE_LIGHT_POS,
        NUM_VS_CONSTANTS,
    };
    enum PixelShaderConstants {
        PS_COLOR,
        PS_LIGHTINDEX,
        PS_VISSCALE,
        NUM_PS_CONSTANTS,
    };
    enum Textures {
        TEX_RENDER_TARGET,
        TEX_LENS_FLARE_SPRITE,
        TEX_DEPTH,
        NUM_TEXTURES,
    };
    BSImagespaceShaderLensFlare();
    static void BeginScene();
    static void QueueLight(BSLight * apLight);
    static void RenderLensFlare(const NiCamera & arCamera);
    static void SetupVisLightData(const NiCamera & arCamera);
    static void InitLensFlare();
    static void ShutdownLensFlare();
    static void SetSolarLensFlareDO(BSLensFlareRenderData * apSolarLensFlare_DO) {
        if (apSolarLensFlare_DO != pSolarLensFlare_DO) {
            if (pSolarLensFlare_DO)
                pSolarLensFlare_DO->ClearTextures();
            pSolarLensFlare_DO = apSolarLensFlare_DO;
            if (apSolarLensFlare_DO)
                apSolarLensFlare_DO->LoadTextures();
        }
    }
    static void SetWeatherColor(const NiColor & aColor) { WeatherColor = aColor; }
private:
    void SetupStaticParameters();
    bool SetupLensFlare(const NiCamera & arCamera, const BSLight * apLight);
    void SetupLensFlareSprite(const BSLensFlareSpriteData & arSpriteData, const NiPointer<NiTexture> arSpriteTexture, bool aUseWeatherColor, unsigned int aFrameCount, unsigned int aIndex);
    static void RenderLensFlareSprite(const NiCamera & arCamera, BSImagespaceShaderLensFlare * pshader, const BSLight * apLight);
    static void SetupRenderState();
    static void RestoreRenderState();
public:
    static NiPoint3 SunPos;
    static NiColorA SunColor;
    static NiColor WeatherColor;
private:
    static BSLensFlareRenderData * pSolarLensFlare_DO;
    static BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> SceneLights;
public:
    ImageSpaceShaderParam Param;  // 0x240
private:
    ImageSpaceTexture RenderTarget;  // 0x2d0
    ImageSpaceTexture LensFlareSampler;  // 0x2f8
    ImageSpaceTexture DepthSampler;  // 0x320
    float fAngle;  // 0x348
    float fLensFlareAlignment;  // 0x34c
};

class BSImagespaceShaderLensFlareVisibility : public BSImagespaceShader {
public:
    BSImagespaceShaderLensFlareVisibility() : BSImagespaceShader("LensFlareVis") {
        uiVersion = 1;
        pTechniqueName = "BSLensFlareVis";
        pFXFilename = "LensFlare";
        Initialize();
    }
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros) {
        apMacros->Name = "VISIBILITY";
        apMacros->Definition = "";
        apMacros[1].Name = 0;
        apMacros[1].Definition = 0;
        return apMacros;
    }
};
