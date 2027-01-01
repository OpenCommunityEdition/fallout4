#include "bsmain/xinisetting.h"
#include "game/gameenums.h"
#include "game/interface/interface3drenderer.h"
#include "gamebryo/corelibs/nimain/nicolor.h"

SettingT<INISettingCollection> fUICameraNearDistance("fUICameraNearDistance:Interface", 15.0f);
SettingT<INISettingCollection> fUICameraFarDistance("fUICameraFarDistance:Interface", 15000.0f);
SettingT<INISettingCollection> fLongRangeUICameraNearDistance("fLongRangeUICameraNearDistance:Interface", 100.0f);
SettingT<INISettingCollection> fLongRangeUICameraFarDistance("fLongRangeUICameraFarDistance:Interface", 25000.0f);

namespace Interface3D { namespace {

SettingT<INISettingCollection> fUIMaskRectEdgeSharpness("fUIMaskRectEdgeSharpness:Interface", 800.0f);

}}  // namespace Interface3D

namespace Interface3D {

void Renderer::Highlight_SetEffect(HighlightEffect aeEffect) {
    highlightfx = aeEffect;
}

void Renderer::Offscreen_SetBackgroundColor(const NiColorA &aColor) {
    ClearColor = aColor;
}

void Renderer::RenderDebugMode(unsigned int auiDestTarget) {}

bool Renderer::QRequiresDeferredOffscreen() {
    return static_cast<unsigned int>(postfx - 4) <= 2 || postfx == PE_HUD_GLASS_WITH_MOD;
}

bool Renderer::QHasOffscreen3D() const {
    return _Offscreen3DEnabled && (spOffscreenElement != 0 || (pHighlightedElement != 0 &&bHighlightOffscreen));
}

}  // namespace Interface3D
