#include "bscore/bsassert.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bsscaleformexternaltexture.h"
#include "game/ai/camera/worldcameramode.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/pipboymapmenu.h"
#include "game/interface/menus/pipboysubmenu.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboydatamanager.h"
#include "game/interface/pipboymapdata.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "scaleform/gfx/gfx_player.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"

namespace nsPipboy_LocalMap { extern BSScaleformExternalTexture *LocalMapTexture; }
namespace nsPipboy_LocalMap { void DestroyRenderer(); }
#undef BS_FILE
#define BS_FILE "Interface\\Menus\\PipboyMapMenu.cpp"
namespace nsPipboy_LocalMap { void CreateRenderer(); }
namespace LocalMapCameraUpdate { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace LocalMapRendered { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace LocalMapPostRendered { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace nsPipboy_LocalMap { void GetLoadedAreaExtents(NiPoint3 &, NiPoint3 &, bool); }
extern NiPointer<PlayerCharacter> pPlayer;
#undef BS_FILE
#define BS_FILE "Interface\\Menus\\PipboyMapMenu.cpp"

namespace SendHUDMessage { void ShowHUDMessage(const char *apMessage, const char *apSound, bool abThrottle, bool abWarning); }
namespace UIUtils { void PlayMenuSound(const char *apSoundNameA); }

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

BSSpinLock RendererLock;

void GetLoadedAreaExtents(NiPoint3 &arMinExtent, NiPoint3 &arMaxExtent) {
    GetLoadedAreaExtents(arMinExtent, arMaxExtent, false);
}

}  // namespace nsPipboy_LocalMap

PipboyMapMenu::PipboyMapMenu(Scaleform::GFx::Value &arDataObj, Scaleform::GFx::Value &arMenuObj) : PipboySubMenu(arDataObj, arMenuObj),
                             CenteredQuestMarkerID(0), CenteredMapMarkerID(0), uiQueuedFastTravelId(0xFFFFFFFF),
                             bMapTexturesSentToMenu(false), bRequestedDelayedLocalMapRender(false) {
    nsPipboy_LocalMap::CreateRenderer();
}

PipboyMapMenu::~PipboyMapMenu() {
    nsPipboy_LocalMap::DestroyRenderer();
    WorldMapTexture.ReleaseTexture();
    if (nsPipboy_LocalMap::LocalMapTexture) {
        nsPipboy_LocalMap::LocalMapTexture->ReleaseTexture();
        BSScaleformExternalTexture *pDetached = nsPipboy_LocalMap::LocalMapTexture;
        delete pDetached;
        nsPipboy_LocalMap::LocalMapTexture = 0;
    }
}

void PipboyMapMenu::SetMapPageObj(Scaleform::GFx::Value &arObj) {
    AutoMemContext tempMemContext(MC_UI_SCALEFORM, false, BS_FILE, 384);
    MapPageObj = arObj;
    if (bMapTexturesSentToMenu)
        MapPageObj.Invoke("onMapTexturesLoaded", 0, 0, 0);
}

void PipboyMapMenu::ClearMapPageObj() {
    MapPageObj.SetNull();
}

void PipboyMapMenu::UpdateDoorMarkers(Scaleform::GFx::Value &arMarkerArray, Scaleform::GFx::Movie *apMovie) {
    Scaleform::GFx::Value sfDoorMarker;
    PipboyDataManager::QInstance().QMapData().ForEachDoorMarker([&](const PipboyObject *apDoorMarker) -> BSContainer::ForEachResult {
        if (*apDoorMarker->GetPrimitiveMember<bool>(PipboyMapData::MarkerVisibleKeySC)) {
            apMovie->CreateObject(&sfDoorMarker);
            UpdateMarker(sfDoorMarker, *apDoorMarker,
                         static_cast<BGSLocalizedString>(*apDoorMarker->GetPrimitiveMember<BGSLocalizedString>(PipboyMapData::MarkerNameKeySC)).QString(), MARKER_DOOR);
            arMarkerArray.PushBack(sfDoorMarker);
        }
        return BSContainer::Continue;
    });
}

void PipboyMapMenu::UpdateQuestMarkers(Scaleform::GFx::Value &arMarkerArray, Scaleform::GFx::Movie *apMovie, MapMarker::MARKER_SCOPE aeScope) {
    Scaleform::GFx::Value sfQuestMarker;
    PipboyDataManager::QInstance().QMapData().ForEachQuestMarker([&](const BSPointerHandle<TESObjectREFR> &, const PipboyObject *apQuestMarker) -> BSContainer::ForEachResult {
        apMovie->CreateObject(&sfQuestMarker);
        bool bisShared = *apQuestMarker->GetPrimitiveMember<bool>(PipboyMapData::QuestMarkerSharedFlagSC);
        MARKER_TYPE emarkerType;
        if (*apQuestMarker->GetPrimitiveMember<bool>(PipboyMapData::QuestMarkerOnDoorFlagSC))
            emarkerType = MARKER_QUEST_DOOR;
        else
            emarkerType = bisShared ? MARKER_QUEST_MULTIPLE : MARKER_QUEST;
        UpdateMarker(sfQuestMarker, *apQuestMarker, static_cast<BSString>(*apQuestMarker->GetPrimitiveMember<BSString>(PipboyMapData::MarkerNameKeySC)).QString(),
                     emarkerType);
        arMarkerArray.PushBack(sfQuestMarker);
        return BSContainer::Continue;
    }, aeScope);
}

void PipboyMapMenu::GetCenterMarker(bool abWorldMap) {
    unsigned int uiresult = 0xFFFFFFFF;
    MapMarker::MARKER_SCOPE escope = abWorldMap ? MapMarker::MS_WORLD : MapMarker::MS_LOCAL;
    const PipboyMapData &rmapData = PipboyDataManager::QInstance().QMapData();
    bool hasCenteredMarker = false;
    if (CenteredQuestMarkerID) {
        hasCenteredMarker = true;
        rmapData.ForEachQuestMarker([&](const BSPointerHandle<TESObjectREFR> &, const PipboyObject *apQuestMarker) -> BSContainer::ForEachResult {
            const PipboyArray *pquestIDArray = apQuestMarker->GetMember<PipboyArray>(PipboyMapData::QuestMarkerQuestIdSC);
            for (unsigned int questIdx = 0; pquestIDArray && uiresult == 0xFFFFFFFF && questIdx < pquestIDArray->GetSize(); questIdx++) {
                if (*pquestIDArray->GetElement<PipboyPrimitiveValue<unsigned int> >(questIdx) == CenteredQuestMarkerID)
                    uiresult = apQuestMarker->GetId();
            }
            return uiresult != 0xFFFFFFFF ? BSContainer::Stop : BSContainer::Continue;
        }, escope);
    } else if (CenteredMapMarkerID) {
        hasCenteredMarker = true;
        rmapData.ForEachTravelLocationMarker([&](const MapMarkerData *, PipboyObject *apTravelLocationMarker) -> BSContainer::ForEachResult {
            if (*apTravelLocationMarker->GetPrimitiveMember<unsigned int>(PipboyMapData::LocationMarkerFormIdKeySC) == CenteredMapMarkerID) {
                uiresult = apTravelLocationMarker->GetId();
                return BSContainer::Stop;
            }
            return BSContainer::Continue;
        });
    }
    if (hasCenteredMarker && uiresult == 0xFFFFFFFF)
        UIUtils::PlayMenuSound("UIMenuCancel");
    if (uiresult == 0xFFFFFFFF)
        uiresult = rmapData.GetPlayerMarker(escope).GetId();
    CenteredQuestMarkerID = 0;
    CenteredMapMarkerID = 0;

    Scaleform::GFx::Value markerId(static_cast<Scaleform::UInt32>(uiresult));
    AutoMemContext tempMemContext(MC_UI_SCALEFORM, false, BS_FILE, 930);
    MapPageObj.Invoke("SetCenterMarker", nullptr, &markerId, 1);
}

void PipboyMapMenu::SetPlayerMarker(float afMapX, float afMapY) {
    bool showingLocalMap = false;
    Scaleform::GFx::Value currTab;
    rDataObj.GetMember("CurrentTab", &currTab);
    if (currTab.IsUInt())
        showingLocalMap = currTab.GetInt() == 1;
    TESWorldSpace *area;
    if (showingLocalMap) {
        if (pPlayer->GetWorldSpace())
            area = pPlayer->GetWorldSpace();
        else
            area = reinterpret_cast<TESWorldSpace *>(pPlayer->GetParentCell());
    } else {
        area = WorldCameraMode::DetermineMapWorld();
    }
    if (area) {
        NiPoint3 markerMapCoord(afMapX, afMapY, 0.0f);
        if (!showingLocalMap && !area->GetFixedWorld())
            area->AdjustMapMarkerCoord(markerMapCoord, true);
        pPlayer->SetPlayerMapMarker(markerMapCoord, area);
    }
}

void PipboyMapMenu::ClearPlayerMarker() {
    pPlayer->RemovePlayerMapMarker();
}

bool PipboyMapMenu::CheckFastTravel(unsigned int auiMarkerId) {
    bool isTravelMarker = false;
    PipboyDataManager::QInstance().QMapData().ForEachTravelLocationMarker([&](const MapMarkerData *, const PipboyObject *apTravelLocationMarker) -> BSContainer::ForEachResult {
        if (apTravelLocationMarker->GetId() == auiMarkerId || auiMarkerId == 0xFFFFFFFF) {
            isTravelMarker = true;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    });
    bool canFastTravel = false;
    if (isTravelMarker) {
        BSString fastTravelFailureMessage;
        canFastTravel = pPlayer->CanFastTravel(auiMarkerId, fastTravelFailureMessage);
        if (!canFastTravel)
            SendHUDMessage::ShowHUDMessage(fastTravelFailureMessage.QString(), nullptr, true, true);
    }
    return canFastTravel;
}
