#include "bscore/bstevent.h"
#include "bsmain/xinisetting.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/pipboymapmenu.h"
#include "game/interface/menus/pipboysubmenu.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "scaleform/gfx/gfx_player.h"

namespace nsPipboy_LocalMap { void CreateRenderer(); }
namespace LocalMapCameraUpdate { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace LocalMapRendered { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace LocalMapPostRendered { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace nsPipboy_LocalMap { void GetLoadedAreaExtents(NiPoint3 &, NiPoint3 &, bool); }
extern NiPointer<PlayerCharacter> pPlayer;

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

namespace LocalMapCameraUpdate {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void Notify() {
    QEventSource().Notify(Event());
}

}  // namespace LocalMapCameraUpdate

namespace LocalMapRendered {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void Notify() {
    QEventSource().Notify(Event());
}

}  // namespace LocalMapRendered

namespace LocalMapPostRendered {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace LocalMapPostRendered

namespace nsPipboy_LocalMap {

void GetLoadedAreaExtents(NiPoint3 &arMinExtent, NiPoint3 &arMaxExtent) {
    GetLoadedAreaExtents(arMinExtent, arMaxExtent, false);
}

}  // namespace nsPipboy_LocalMap

PipboyMapMenu::PipboyMapMenu(Scaleform::GFx::Value &arDataObj, Scaleform::GFx::Value &arMenuObj) : PipboySubMenu(arDataObj, arMenuObj),
                             CenteredQuestMarkerID(0), CenteredMapMarkerID(0), uiQueuedFastTravelId(0xFFFFFFFF),
                             bMapTexturesSentToMenu(false), bRequestedDelayedLocalMapRender(false) {
    nsPipboy_LocalMap::CreateRenderer();
}

void PipboyMapMenu::ClearPlayerMarker() {
    pPlayer->RemovePlayerMapMarker();
}
