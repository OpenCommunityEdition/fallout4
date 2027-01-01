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
        Interface3D::LightType Type;
        float fSpotFOV;
        NiPoint3 LookAtPos;
        NiPointer<NiAVObject> spLookAtObject;
        NiPointer<NiLight> spLight;
    };
    static void InitSDM();
    static void KillSDM();
    static Interface3D::Renderer *Create(const BSFixedString &astrName, UI_DEPTH_PRIORITY aeDepth, float aFOV, bool aAlwaysRenderWhenEnabled);
    void Release();
    static void DisableAll(bool abDisable);
    void Enable(bool aUnhideGeometries);
    void Disable();
    bool QEnabled() const { return bEnabled; }
    const BSFixedString &QName() { return strName; }
    static Interface3D::Renderer *GetByName(const BSFixedString &astrName);
    static bool GetHasWorldAttached();
    bool QHasOffscreen3D() const;
    void SetUseFullPremultAlpha(bool aValue) { bUseFullPremultAlpha = aValue; }
    static bool GetHasOffscreen3D();
    void MainScreen_SetBackgroundMode(Interface3D::BackgroundMode aeMode);
    void MainScreen_SetScreenAttached3D(NiAVObject *apRoot3D);
    void MainScreen_SetWorldAttached3D(NiAVObject *apRoot3D);
    void MainScreen_RegisterGeometryRequiringFullViewport(NiAVObject *apGeometry);
    void MainScreen_AddPointLight(NiPoint3 aTranslation, NiColor aDiffuse, float aRadius, float afDimmerVal);
    void MainScreen_AddSpotLight(NiPoint3 aTranslation, NiPoint3 aLookAtPosition, NiAVObject *apLookAtObject, float aFOV, NiColor aDiffuse,
                                 float aRadius, float afDimmerVal, bool abCastShadows);
    void MainScreen_ClearLights();
    void Mainscreen_SetHideScreenWhenDisabled(bool abValue) { bHideScreenWhenDisabled = abValue; }

    void MainScreen_SetMenuIntensity(float afDiffuse, float afEmit) {
        fMenuDiffuseIntensity = afDiffuse;
        fMenuEmitIntensity = afEmit;
    }

    void MainScreen_SetWorldAttachedMenuIntensity(float afDiffuse, float afEmit) {
        fMenuDiffuseIntensityWA = afDiffuse;
        fMenuEmitIntensityWA = afEmit;
    }

    void MainScreen_SetMenuBlendMode(Interface3D::OffscreenMenuBlendMode aeMode) { eMenuBlend = aeMode; }
    void MainScreen_SetUsePremultAlpha(bool);
    void MainScreen_SetPostAA(bool abVal) { bPostAA = abVal; }
    void MainScreen_SetOpacityAlpha(float aOpacityAlpha) { OpacityAlpha = aOpacityAlpha; }
    void MainScreen_SetClearDepthStencil(bool abClear) { bClearDepthStencilMainScreen = abClear; }
    void MainScreen_SetUseDeferredRenderer(bool abValue) { bDefRenderMainScreen = abValue; }
    void MainScreen_EnableAO(bool abValue) { EnableAO = abValue; }
    void MainScreen_EnableScreenAttached3DMasking(const char *apMaskedGeomName, const char *apMaskedMaterialName);
    bool SupportsScreenAttached3DMasking() const;
    void Offscreen_SetRenderTargetSize(Interface3D::OffscreenMenuSize aeSize);
    unsigned int Offscreen_GetRenderTargetWidth() const;
    unsigned int Offscreen_GetRenderTargetHeight() const;
    void Offscreen_SetDisplayMode(Interface3D::ScreenMode aeMode, const char *apScreenGeomName, const char *apScreenMaterialName);
    void Offscreen_SetPostEffect(Interface3D::PostEffect aeEffect);
    void Offscreen_Set3D(NiAVObject *ap3D);
    void Offscreen_Clear3D();
    void Offscreen_Enable3D(bool aFlag) { _Offscreen3DEnabled = aFlag; }
    void Offscreen_AddLight(NiPoint3 aTranslation, NiColor aDiffuse, NiColor aSpecular, float afDimmerVal);
    void Offscreen_SetDirectionalLight(float fXYPlaneAngle, float fZAngle, NiColor aDiffuse, float afDimmerVal);
    void Offscreen_ClearLights();
    void Offscreen_SetBackgroundColor(const NiColorA &aColor);
    void Offscreen_SetClearRenderTarget(bool abClear) { bClearRenderTarget = abClear; }
    void Offscreen_SetClearDepthStencil(bool abClear) { bClearDepthStencilOffscreen = abClear; }
    void Offscreen_SetUseLongRangeCamera(bool aUse) { UseLongRangeCamera = aUse; }

    void Offscreen_UseCustomRenderTarget(const int &aiTarget, const int aiSwapTarget) {
        iCustomRenderTarget = aiTarget;
        iCustomSwapTarget = aiSwapTarget;
    }

    OldScreenEffectControl &Offscreen_QPipboyEffectControl();
    void Highlight_SetElement(NiAVObject *ap3D, bool abOffscreen);
    void Highlight_SetEffect(Interface3D::HighlightEffect aeEffect);
    static bool Offscreen_QDebugMode();
    static void Offscreen_SetDebugMode(bool abOn, bool abSmall, unsigned int auiTarget);
    static void RenderPreAA(unsigned int auiDestTarget);
    static void RenderPostAA(unsigned int auiDestTarget);
    static bool Debug_SwapOrder(const BSFixedString &astrName0, const BSFixedString &astrName1);
    void SetViewport(Scaleform::GFx::Movie &arUI, const NiRect<float> &arRenderArea);
    void Debug_HighlightFirstObjectInOffscreen3D();
    void GetWorldPointFromScreenPoint(NiPoint3 &arWorldPoint, NiPoint2 &arScreenPoint, float afDistance, bool abAdjustForAspectRatio);
    bool GetUVFromScreenPoint(NiPoint2 &arOutUV, NiPoint2 &arScreenPoint, NiAVObject *apHitOnly);
    void TransferCachedShaderFXQuadsForRenderer(
                                                const BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> &arColorFXInfosA,
                                                const BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> &arBackgroundFXInfosA);
    NiCamera *QNativeAspectCamera() const { return spCamera_NativeAspect; }
    void SetUpDisplayAndMask(BSGeometry *apGeometry);
    static void Debug_EnablePreAA(bool abValue);
    static void Debug_EnablePostAA(bool abValue);
    static bool Debug_QEnablePreAA();
    static bool Debug_QEnablePostAA();
    bool Debug_QPostAA() { return bPostAA; }
private:
    Renderer(const Interface3D::Renderer &);
    Renderer(const BSFixedString &astrName, float aFOV, bool aAlwaysRenderWhenEnabled);
    ~Renderer();
    Interface3D::Renderer &operator=(const Interface3D::Renderer &);
    void Reset();
    static void RenderAll(unsigned int auiDestTarget, bool abPostAA);
    void RenderPrepassesAndMenus();
    void RenderMain(unsigned int auiDestTarget);
    static void RenderDebugMode(unsigned int auiDestTarget);
    static void PresortRenderers();
    void DrawPostFX();
    void DrawModel(NiAVObject *apRoot, ShadowSceneNode *apSSN, NiCamera *apCamera, unsigned int auiTarget, bool abUseForwardRenderer,
                   bool bClearDepthStencil, bool aCameraJitter);
    void DrawModelForward(NiAVObject *apRoot, ShadowSceneNode *apSSN, NiCamera *apCamera, unsigned int auiTarget);
    void SetupDisplay(BSGeometry *apDisplay);
    void SetupMask(BSGeometry *apMaskGeom, bool abEnable);
    void SetupDisplays(NiAVObject *);
    NiCamera *SetupCamera(float afFOV, float afAspect, float aNear, float aFar);
    void SetupObject(NiAVObject *apObj);
    unsigned int InitialOffscreenTarget();
    unsigned int FinalOffscreenTarget();
    NiCamera *PickCamera(unsigned int auiTarget);
    void DisableDisplays();
    bool QRequiresDeferredOffscreen();
    void ClearFXInfoArrays();
    static void CloseOffScreenDebugMode();
    void UpdateLights(BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator> &LightList, ShadowSceneNode *apSSN,
                      bool &arNeedsSetup);
    BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> ColorFXInfosA;
    BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> BackgroundFXInfosA;
    BSReadWriteLock CachedQuadsLock;
    NiColorA ClearColor;
    float OpacityAlpha;
    bool bEnabled;
    bool _Offscreen3DEnabled;
    bool bHideScreenWhenDisabled;
    bool bUsePremultAlpha;
    bool bClearRenderTarget;
    bool bClearDepthStencilMainScreen;
    bool bClearDepthStencilOffscreen;
    bool bPostAA;
    bool bUseFullPremultAlpha;
    bool AlwaysRenderWhenEnabled;
    bool bDefRenderMainScreen;
    bool EnableAO;
    bool UseLongRangeCamera;
    bool NeedsLightSetup;
    bool NeedsLightSetupOffscreen;
    Interface3D::BackgroundMode bgmode;
    Interface3D::PostEffect postfx;
    Interface3D::HighlightEffect highlightfx;
    Interface3D::OffscreenMenuSize omsize;
    Interface3D::ScreenMode screenmode;
    Interface3D::OffscreenMenuBlendMode eMenuBlend;
    UI_DEPTH_PRIORITY eDepth;
    NiPointer<NiAVObject> spWorldAttachedElementRoot;
    NiPointer<NiAVObject> spScreenAttachedElementRoot;
    NiPointer<NiAVObject> spOffscreenElement;
    BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator> spDisplayGeometryA;
    NiAVObject *pElementRequiringFullVieport;
    NiAVObject *pHighlightedElement;
    bool bHighlightOffscreen;
    OldScreenEffectControl pipfx;
    OldScreenEffectControl vatsfx;
    NiPointer<BSShaderAccumulator> spAccum;
    NiPointer<NiCamera> spCamera_PipboyAspect;
    NiPointer<NiCamera> spCamera_NativeAspect;
    NiPointer<NiCamera> spCamera_NativeAspect_LongRange;
    int iCustomRenderTarget;
    int iCustomSwapTarget;
    BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator> MainLightsA;
    BSTArray<Interface3D::Renderer::LightParams, BSTArrayHeapAllocator> OffscreenLightsA;
    float fMenuDiffuseIntensity;
    float fMenuEmitIntensity;
    float fMenuDiffuseIntensityWA;
    float fMenuEmitIntensityWA;
    BSFixedString strName;
    BSFixedString strScreenGeomName;
    BSFixedString strScreenMaterialName;
    BSFixedString strMaskedGeomName;
    BSFixedString strMaskedMaterialName;
    NiDirectionalLight *pDirectionalLight;
    NiPointer<ShadowSceneNode> spScreenSSN;
    NiPointer<ShadowSceneNode> spOffscreenSSN;
};

}  // namespace Interface3D
