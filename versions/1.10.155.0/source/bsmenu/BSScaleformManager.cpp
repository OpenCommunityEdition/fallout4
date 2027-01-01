#include "bsgraphics/bsgraphicsrendertargetmanager.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsscaleformmanager.h"
#include "bsmenu/bsscaleformtranslator.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_player.h"

namespace BSGraphics { extern RenderTargetManager gRenderTargetManager; }

SettingT<INISettingCollection> sFontConfigFile("sFontConfigFile:Fonts", "Interface\\FontConfig.txt");
SettingT<INISettingCollection> fDebugFontSize("fDebugFontSize:Interface", 13.0f);
SettingT<INISettingCollection> sDebugTextFont("sDebugTextFont:Fonts", "$ConsoleFont");
SettingT<INISettingCollection> bFileUncacheOnMenuOpen("bFileUncacheOnMenuOpen:Interface", false);

namespace {

SettingT<INISettingCollection> fSafeZoneX("fSafeZoneX:Interface", 15.0f);
SettingT<INISettingCollection> fSafeZoneY("fSafeZoneY:Interface", 15.0f);
SettingT<INISettingCollection> fSafeZoneXWide("fSafeZoneXWide:Interface", 64.0f);
SettingT<INISettingCollection> fSafeZoneYWide("fSafeZoneYWide:Interface", 36.0f);
SettingT<INISettingCollection> fSafeZoneXWide16x10("fSafeZoneXWide16x10:Interface", 64.0f);
SettingT<INISettingCollection> fSafeZoneYWide16x10("fSafeZoneYWide16x10:Interface", 36.0f);

}  // namespace

void BSScaleformManager::ChangeMovieToDynamicViewport(Scaleform::GFx::Movie &arMovie) {
    InitMovieViewport(arMovie, BSGraphics::gRenderTargetManager.QGetDynamicWidthRatio(), BSGraphics::gRenderTargetManager.QGetDynamicHeightRatio());
}

void BSScaleformManager::SetTranslator(BSScaleformTranslator *apTranslator) {
    pLoader->SetState(Scaleform::GFx::State::State_Translator, apTranslator);
}
