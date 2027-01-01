#include "bsdevices/xprefsettings.h"
#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsgraphics/bsgraphicsstate.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshaderproperty.h"
#include "game/gameenums.h"
#include "game/interface/interface3drenderer.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/oldscreeneffectcontrol.h"

namespace Interface3D { namespace { extern bool bSystemDisabled; } }
namespace Interface3D { namespace { extern bool bPreAAEnabled; } }
namespace Interface3D { namespace { extern bool bPostAAEnabled; } }
namespace Interface3D { namespace { extern NiPointer<BSTriShape> spOffscreenMenuDebugModeGeom; } }
namespace Interface3D { namespace { extern unsigned int uiDebugModeTarget; } }
namespace BSGraphics { extern RenderTargetManager gRenderTargetManager; }
namespace BSGraphics { extern State gState; }
extern SettingT<INIPrefSettingCollection> uPipboyTargetWidth;
extern SettingT<INIPrefSettingCollection> uPipboyTargetHeight;

SettingT<INISettingCollection> fUICameraNearDistance("fUICameraNearDistance:Interface", 15.0f);
SettingT<INISettingCollection> fUICameraFarDistance("fUICameraFarDistance:Interface", 15000.0f);
SettingT<INISettingCollection> fLongRangeUICameraNearDistance("fLongRangeUICameraNearDistance:Interface", 100.0f);
SettingT<INISettingCollection> fLongRangeUICameraFarDistance("fLongRangeUICameraFarDistance:Interface", 25000.0f);

namespace Interface3D { namespace {

SettingT<INISettingCollection> fUIMaskRectEdgeSharpness("fUIMaskRectEdgeSharpness:Interface", 800.0f);

bool IsModMenuEffect(PostEffect aPE) {
    return aPE >= PE_MOD_MENU && aPE <= PE_MOD_MENU_HIGHLIGHT_ALL_NO_PULSE_OR_SCANLINES;
}

bool IsModMenuHighlightAllEffect(PostEffect aPE) {
    return aPE >= PE_MOD_MENU_HIGHLIGHT_ALL && aPE <= PE_MOD_MENU_HIGHLIGHT_ALL_NO_PULSE_OR_SCANLINES;
}

bool IsHUDGlassEffect(PostEffect aPE) {
    return aPE >= PE_HUD_GLASS && aPE <= PE_HUD_GLASS_WITH_MOD;
}

}}  // namespace Interface3D

namespace Interface3D {

void Renderer::MainScreen_SetBackgroundMode(BackgroundMode aeMode) {
    bgmode = aeMode;
}

void Renderer::Highlight_SetEffect(HighlightEffect aeEffect) {
    highlightfx = aeEffect;
}

void Renderer::Offscreen_SetRenderTargetSize(OffscreenMenuSize aeSize) {
    omsize = aeSize;
}

unsigned int Renderer::Offscreen_GetRenderTargetWidth() const {
    return omsize == OM_PIPBOY ? uPipboyTargetWidth.UInt() : BSGraphics::gState.uiScreenWidth;
}

unsigned int Renderer::Offscreen_GetRenderTargetHeight() const {
    return omsize == OM_PIPBOY ? uPipboyTargetHeight.UInt() : BSGraphics::gState.uiScreenHeight;
}

void Renderer::Offscreen_SetDisplayMode(ScreenMode aeMode, const char *apScreenGeomName, const char *apScreenMaterialName) {
    screenmode = aeMode;
    strScreenGeomName << apScreenGeomName;
    strScreenMaterialName << apScreenMaterialName;
}

void Renderer::Offscreen_SetPostEffect(PostEffect aeEffect) {
    postfx = aeEffect;
}

OldScreenEffectControl &Renderer::Offscreen_QPipboyEffectControl() {
    return pipfx;
}

void Renderer::Debug_EnablePreAA(bool abValue) {
    bPreAAEnabled = abValue;
}

void Renderer::Debug_EnablePostAA(bool abValue) {
    bPostAAEnabled = abValue;
}

bool Renderer::Debug_QEnablePreAA() {
    return bPreAAEnabled;
}

bool Renderer::Debug_QEnablePostAA() {
    return bPostAAEnabled;
}

void Renderer::DisableAll(bool abDisable) {
    bSystemDisabled = abDisable;
}

void Renderer::MainScreen_SetWorldAttached3D(NiAVObject *apRoot3D) {
    spWorldAttachedElementRoot = apRoot3D;
}

void Renderer::MainScreen_RegisterGeometryRequiringFullViewport(NiAVObject *apGeometry) {
    pElementRequiringFullVieport = apGeometry;
}

void Renderer::Offscreen_Clear3D() {
    spOffscreenElement = 0;
}

void Renderer::Offscreen_SetBackgroundColor(const NiColorA &aColor) {
    ClearColor = aColor;
}

void Renderer::SetupMask(BSGeometry *apMaskGeom, bool abEnable) {
    apMaskGeom->QShaderProperty()->SetFlag(11, abEnable);
}

void Renderer::RenderDebugMode(unsigned int auiDestTarget) {}

void Renderer::RenderPreAA(unsigned int auiDestTarget) {
    RenderAll(auiDestTarget, false);
}

void Renderer::RenderPostAA(unsigned int auiDestTarget) {
    RenderAll(auiDestTarget, true);
}

bool Renderer::QRequiresDeferredOffscreen() {
    return static_cast<unsigned int>(postfx - 4) <= 2 || postfx == PE_HUD_GLASS_WITH_MOD;
}

void Renderer::MainScreen_EnableScreenAttached3DMasking(const char *apMaskedGeomName, const char *apMaskedMaterialName) {
    strMaskedGeomName << apMaskedGeomName;
    strMaskedMaterialName << apMaskedMaterialName;
}

bool Renderer::SupportsScreenAttached3DMasking() const {
    return strMaskedGeomName.QLength() != 0 || strMaskedMaterialName.QLength() != 0;
}

bool Renderer::QHasOffscreen3D() const {
    return _Offscreen3DEnabled && (spOffscreenElement != 0 || (pHighlightedElement != 0 && bHighlightOffscreen));
}

void Renderer::CloseOffScreenDebugMode() {
    if (spOffscreenMenuDebugModeGeom) {
        BSGraphics::gRenderTargetManager.SetRenderTargetPersistency(uiDebugModeTarget, false);
        spOffscreenMenuDebugModeGeom = 0;
    }
}

}  // namespace Interface3D
