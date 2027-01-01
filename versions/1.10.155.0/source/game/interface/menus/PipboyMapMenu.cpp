#include "bsmain/xinisetting.h"
#include "game/interface/menus/pipboymapmenu.h"
#include "game/interface/menus/pipboysubmenu.h"
#include "scaleform/gfx/gfx_player.h"

namespace nsPipboy_LocalMap { void CreateRenderer(); }

SettingT<INISettingCollection> fLocalMapLoadedAreaRadius("fLocalMapLoadedAreaRadius:MapMenu", 4096.0f);
SettingT<INISettingCollection> fLocalMapLoadedAreaRadius_Interior("fLocalMapLoadedAreaRadius_Interior:MapMenu", 4096.0f);
SettingT<INISettingCollection> fLocalMapMinFrustumWidth_G("fLocalMapMinFrustumWidth:MapMenu", 4096.0f);
SettingT<INISettingCollection> fLocalMapMinFrustumWidth_Interior_G("fLocalMapMinFrustumWidth_Interior:MapMenu", 4096.0f);
SettingT<INISettingCollection> fLocalCompanionMapRatio("fLocalCompanionMapRatio:MapMenu", 0.63f);
SettingT<INISettingCollection> fLocalCompanionMapLoadedAreaRadius("fLocalCompanionMapLoadedAreaRadius:MapMenu", 4096.0f);
SettingT<INISettingCollection> fLocalCompanionMapLoadedAreaRadius_Interior("fLocalCompanionMapLoadedAreaRadius_Interior:MapMenu", 4096.0f);
SettingT<INISettingCollection> fLocalCompanionMapMinFrustumWidth_G("fLocalCompanionMapMinFrustumWidth:MapMenu", 4096.0f);
SettingT<INISettingCollection> fLocalCompanionMapMinFrustumWidth_Interior_G("fLocalCompanionMapMinFrustumWidth_Interior:MapMenu", 4096.0f);
SettingT<INISettingCollection> fMapMoveSpeedMult_G("fMapMoveSpeedMult_G:MapMenu", 65.0f);
SettingT<INISettingCollection> uiLocalMapRenderDelay("uiLocalMapRenderDelay:MapMenu", 4u);

PipboyMapMenu::PipboyMapMenu(Scaleform::GFx::Value &arDataObj, Scaleform::GFx::Value &arMenuObj) : PipboySubMenu(arDataObj, arMenuObj),
                             CenteredQuestMarkerID(0), CenteredMapMarkerID(0), uiQueuedFastTravelId(0xFFFFFFFF),
                             bMapTexturesSentToMenu(false), bRequestedDelayedLocalMapRender(false) {
    nsPipboy_LocalMap::CreateRenderer();
}
