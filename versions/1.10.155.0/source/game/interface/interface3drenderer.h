#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bsmenu/uidefs.h"
#include "bssystem/bsfixedstring.h"
#include "game/gameenums.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/oldscreeneffectcontrol.h"

class BSGeometry;
class BSShaderAccumulator;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiCamera;
class NiColor;
class NiDirectionalLight;
class NiLight;
class NiPoint2;
class ShadowSceneNode;
struct UIShaderFXInfo;
template <class T> class NiRect;
namespace Interface3D { class Renderer; }
namespace Scaleform { namespace GFx { class Movie; }}

namespace Interface3D {

class Renderer {
public:
    struct LightParams {
        Interface3D::LightType Type;  // 0x0
        float fSpotFOV;  // 0x4
        NiPoint3 LookAtPos;  // 0x8
        NiPointer<NiAVObject> spLookAtObject;  // 0x18
        NiPointer<NiLight> spLight;  // 0x20
    };
    static void InitSDM();
    static void KillSDM();
    static Interface3D::Renderer * Create(const BSFixedString & astrName, UI_DEPTH_PRIORITY aeDepth, float aFOV, bool aAlwaysRenderWhenEnabled);
    void Release();
    static void DisableAll(bool abDisable);
    void Enable(bool aUnhideGeometries);
    void Disable();
    bool QEnabled() const;
    const BSFixedString & QName();
    static Interface3D::Renderer * GetByName(const BSFixedString & astrName);
    static bool GetHasWorldAttached();
    bool QHasOffscreen3D() const;
    void SetUseFullPremultAlpha(bool aValue);
    static bool GetHasOffscreen3D();
    void MainScreen_SetBackgroundMode(Interface3D::BackgroundMode aeMode);
    void MainScreen_SetScreenAttached3D(NiAVObject * apRoot3D);
    void MainScreen_SetWorldAttached3D(NiAVObject * apRoot3D);
    void MainScreen_RegisterGeometryRequiringFullViewport(NiAVObject * apGeometry);
    void MainScreen_AddPointLight(NiPoint3 aTranslation, NiColor aDiffuse, float aRadius, float afDimmerVal);
    void MainScreen_AddSpotLight(NiPoint3 aTranslation, NiPoint3 aLookAtPosition, NiAVObject * apLookAtObject, float aFOV, NiColor aDiffuse, float aRadius, float afDimmerVal, bool abCastShadows);
    void MainScreen_ClearLights();
    void Mainscreen_SetHideScreenWhenDisabled(bool abValue);
    void MainScreen_SetMenuIntensity(float afDiffuse, float afEmit);
    void MainScreen_SetWorldAttachedMenuIntensity(float afDiffuse, float afEmit);
    void MainScreen_SetMenuBlendMode(Interface3D::OffscreenMenuBlendMode aeMode);
    void MainScreen_SetUsePremultAlpha(bool);
    void MainScreen_SetPostAA(bool abVal);
    void MainScreen_SetOpacityAlpha(float aOpacityAlpha);
    void MainScreen_SetClearDepthStencil(bool abClear);
    void MainScreen_SetUseDeferredRenderer(bool abValue);
    void MainScreen_EnableAO(bool abValue);
    void MainScreen_EnableScreenAttached3DMasking(const char * apMaskedGeomName, const char * apMaskedMaterialName);
    bool SupportsScreenAttached3DMasking() const;
    void Offscreen_SetRenderTargetSize(Interface3D::OffscreenMenuSize aeSize);
    unsigned int Offscreen_GetRenderTargetWidth() const;
    unsigned int Offscreen_GetRenderTargetHeight() const;
    void Offscreen_SetDisplayMode(Interface3D::ScreenMode aeMode, const char * apScreenGeomName, const char * apScreenMaterialName);
    void Offscreen_SetPostEffect(Interface3D::PostEffect aeEffect);
    void Offscreen_Set3D(NiAVObject * ap3D);
    void Offscreen_Clear3D();
    void Offscreen_Enable3D(bool aFlag);
    void Offscreen_AddLight(NiPoint3 aTranslation, NiColor aDiffuse, NiColor aSpecular, float afDimmerVal);
    void Offscreen_SetDirectionalLight(float fXYPlaneAngle, float fZAngle, NiColor aDiffuse, float afDimmerVal);
    void Offscreen_ClearLights();
    void Offscreen_SetBackgroundColor(const NiColorA & aColor);
    void Offscreen_SetClearRenderTarget(bool abClear);
    void Offscreen_SetClearDepthStencil(bool abClear);
    void Offscreen_SetUseLongRangeCamera(bool aUse);
    void Offscreen_UseCustomRenderTarget(const int & aiTarget, const int aiSwapTarget);
    OldScreenEffectControl & Offscreen_QPipboyEffectControl();
    void Highlight_SetElement(NiAVObject * ap3D, bool abOffscreen);
    void Highlight_SetEffect(Interface3D::HighlightEffect aeEffect);
    static bool Offscreen_QDebugMode();
    static void Offscreen_SetDebugMode(bool abOn, bool abSmall, unsigned int auiTarget);
    static void RenderPreAA(unsigned int auiDestTarget);
    static void RenderPostAA(unsigned int auiDestTarget);
    static bool Debug_SwapOrder(const BSFixedString & astrName0, const BSFixedString & astrName1);
    void SetViewport(Scaleform::GFx::Movie & arUI, const NiRect<float> & arRenderArea);
    void Debug_HighlightFirstObjectInOffscreen3D();
    void GetWorldPointFromScreenPoint(NiPoint3 & arWorldPoint, NiPoint2 & arScreenPoint, float afDistance, bool abAdjustForAspectRatio);
    bool GetUVFromScreenPoint(NiPoint2 & arOutUV, NiPoint2 & arScreenPoint, NiAVObject * apHitOnly);
    void TransferCachedShaderFXQuadsForRenderer(const BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> & arColorFXInfosA, const BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> & arBackgroundFXInfosA);
    NiCamera * QNativeAspectCamera() const;
    void SetUpDisplayAndMask(BSGeometry * apGeometry);
    static void Debug_EnablePreAA(bool abValue);
    static void Debug_EnablePostAA(bool abValue);
    static bool Debug_QEnablePreAA();
    static bool Debug_QEnablePostAA();
    bool Debug_QPostAA();
private:
    Renderer(const Interface3D::Renderer &);
    Renderer(const BSFixedString & astrName, float aFOV, bool aAlwaysRenderWhenEnabled);
    ~Renderer();
    Interface3D::Renderer & operator=(const Interface3D::Renderer &);
    void Reset();
    static void RenderAll(unsigned int auiDestTarget, bool abPostAA);
    void RenderPrepassesAndMenus();
    void RenderMain(unsigned int auiDestTarget);
    static void RenderDebugMode(unsigned int auiDestTarget);
    static void PresortRenderers();
    void DrawPostFX();
    void DrawModel(NiAVObject * apRoot, ShadowSceneNode * apSSN, NiCamera * apCamera, unsigned int auiTarget, bool abUseForwardRenderer, bool bClearDepthStencil, bool aCameraJitter);
    void DrawModelForward(NiAVObject * apRoot, ShadowSceneNode * apSSN, NiCamera * apCamera, unsigned int auiTarget);
    void SetupDisplay(BSGeometry * apDisplay);
    void SetupMask(BSGeometry * apMaskGeom, bool abEnable);
    void SetupDisplays(NiAVObject *);
    NiCamera * SetupCamera(float afFOV, float afAspect, float aNear, float aFar);
    void SetupObject(NiAVObject * apObj);
    unsigned int InitialOffscreenTarget();
    unsigned int FinalOffscreenTarget();
    NiCamera * PickCamera(unsigned int auiTarget);
    void DisableDisplays();
    bool QRequiresDeferredOffscreen();
    void ClearFXInfoArrays();
    static void CloseOffScreenDebugMode();
    void UpdateLights(BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator> & LightList, ShadowSceneNode * apSSN, bool & arNeedsSetup);
    BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> ColorFXInfosA;  // 0x0
    BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> BackgroundFXInfosA;  // 0x18
    BSReadWriteLock CachedQuadsLock;  // 0x30
    NiColorA ClearColor;  // 0x38
    float OpacityAlpha;  // 0x48
    bool bEnabled;  // 0x4c
    bool _Offscreen3DEnabled;  // 0x4d
    bool bHideScreenWhenDisabled;  // 0x4e
    bool bUsePremultAlpha;  // 0x4f
    bool bClearRenderTarget;  // 0x50
    bool bClearDepthStencilMainScreen;  // 0x51
    bool bClearDepthStencilOffscreen;  // 0x52
    bool bPostAA;  // 0x53
    bool bUseFullPremultAlpha;  // 0x54
    bool AlwaysRenderWhenEnabled;  // 0x55
    bool bDefRenderMainScreen;  // 0x56
    bool EnableAO;  // 0x57
    bool UseLongRangeCamera;  // 0x58
    bool NeedsLightSetup;  // 0x59
    bool NeedsLightSetupOffscreen;  // 0x5a
    Interface3D::BackgroundMode bgmode;  // 0x5c
    Interface3D::PostEffect postfx;  // 0x60
    Interface3D::HighlightEffect highlightfx;  // 0x64
    Interface3D::OffscreenMenuSize omsize;  // 0x68
    Interface3D::ScreenMode screenmode;  // 0x6c
    Interface3D::OffscreenMenuBlendMode eMenuBlend;  // 0x70
    UI_DEPTH_PRIORITY eDepth;  // 0x74
    NiPointer<NiAVObject> spWorldAttachedElementRoot;  // 0x78
    NiPointer<NiAVObject> spScreenAttachedElementRoot;  // 0x80
    NiPointer<NiAVObject> spOffscreenElement;  // 0x88
    BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator> spDisplayGeometryA;  // 0x90
    NiAVObject * pElementRequiringFullVieport;  // 0xa8
    NiAVObject * pHighlightedElement;  // 0xb0
    bool bHighlightOffscreen;  // 0xb8
    OldScreenEffectControl pipfx;  // 0xbc
    OldScreenEffectControl vatsfx;  // 0x12c
    NiPointer<BSShaderAccumulator> spAccum;  // 0x1a0
    NiPointer<NiCamera> spCamera_PipboyAspect;  // 0x1a8
    NiPointer<NiCamera> spCamera_NativeAspect;  // 0x1b0
    NiPointer<NiCamera> spCamera_NativeAspect_LongRange;  // 0x1b8
    int iCustomRenderTarget;  // 0x1c0
    int iCustomSwapTarget;  // 0x1c4
    BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator> MainLightsA;  // 0x1c8
    BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator> OffscreenLightsA;  // 0x1e0
    float fMenuDiffuseIntensity;  // 0x1f8
    float fMenuEmitIntensity;  // 0x1fc
    float fMenuDiffuseIntensityWA;  // 0x200
    float fMenuEmitIntensityWA;  // 0x204
    BSFixedString strName;  // 0x208
    BSFixedString strScreenGeomName;  // 0x210
    BSFixedString strScreenMaterialName;  // 0x218
    BSFixedString strMaskedGeomName;  // 0x220
    BSFixedString strMaskedMaterialName;  // 0x228
    NiDirectionalLight * pDirectionalLight;  // 0x230
    NiPointer<ShadowSceneNode> spScreenSSN;  // 0x238
    NiPointer<ShadowSceneNode> spOffscreenSSN;  // 0x240
};

}  // namespace Interface3D
