#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraplist.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/bgsactorevents.h"
#include "game/ai/playercharacter.h"
#include "game/interface/mapmarker.h"
#include "game/interface/menus/pipboymapmenu.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboymapdata.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivethrottledvalue.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboythrottlemanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/extradata/mapmarkerdata.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/handletypes.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

const float PipboyMapData::UpdateQuestTargetFunctor::QUEST_WORLD_UPDATE_DISTANCE_THRESOLD = 150.0f;
const float PipboyMapData::UpdateQuestTargetFunctor::QUEST_LOCAL_UPDATE_DISTANCE_THRESOLD = 15.0f;
const float PipboyMapData::UpdateQuestTargetFunctor::QUEST_UPDATE_DELAY_MS = 500.0f;
const float PipboyMapData::PLAYER_ROTATION_UPDATE_THRESHOLD = 5.0f;
const float PipboyMapData::PLAYER_UPDATE_DELAY_MS = 333.33f;

const BSFixedString PipboyMapData::CurrWorldspaceNameKeySC("CurrWorldspace");
const BSFixedString PipboyMapData::CurrCellNameKeySC("CurrCell");
const BSFixedString PipboyMapData::WorldMapTextureKeySC("WorldMapTexture");
const BSFixedString PipboyMapData::LocalMarkerKeySC("Local");
const BSFixedString PipboyMapData::WorldMarkerKeySC("World");
const BSFixedString PipboyMapData::PlayerMarkerKeySC("Player");
const BSFixedString PipboyMapData::TravelLocationMarkersKeySC("Locations");
const BSFixedString PipboyMapData::DoorMarkersKeySC("Doors");
const BSFixedString PipboyMapData::QuestMarkersKeySC("Quests");
const BSFixedString PipboyMapData::CustomMarkerKeySC("Custom");
const BSFixedString PipboyMapData::PowerArmorMarkerKeySC("PowerArmor");
const BSFixedString PipboyMapData::MarkerNameKeySC("Name");
const BSFixedString PipboyMapData::MarkerIconTypeKeySC("Type");
const BSFixedString PipboyMapData::MarkerPositionXKeySC("X");
const BSFixedString PipboyMapData::MarkerPositionYKeySC("Y");
const BSFixedString PipboyMapData::MarkerHeightStateKeySC("Height");
const BSFixedString PipboyMapData::MarkerRotationKeySC("Rotation");
const BSFixedString PipboyMapData::MarkerVisibleKeySC("Visible");
const BSFixedString PipboyMapData::LocationFormIdKeySC("LocationFormId");
const BSFixedString PipboyMapData::LocationMarkerFormIdKeySC("LocationMarkerFormId");
const BSFixedString PipboyMapData::LocationDiscoveredFlagKeySC("Discovered");
const BSFixedString PipboyMapData::QuestMarkerSharedFlagSC("Shared");
const BSFixedString PipboyMapData::QuestMarkerOnDoorFlagSC("OnDoor");
const BSFixedString PipboyMapData::QuestMarkerQuestIdSC("QuestId");
const BSFixedString PipboyMapData::DungeonClearedStatusSC("ClearedStatus");
const BSFixedString PipboyMapData::WorkshopOwnedSC("WorkshopOwned");
const BSFixedString PipboyMapData::WorkshopPopulationSC("WorkshopPopulation");
const BSFixedString PipboyMapData::WorkshopHappinessPctSC("WorkshopHappinessPct");
const BSFixedString PipboyMapData::WorkshopLinkedLocationsSC("WorkshopLinkedLocations");
const BSFixedString PipboyMapData::MapExtentsKeySC("Extents");
const BSFixedString PipboyMapData::MapExtentsNorthWestXKeySC("NWX");
const BSFixedString PipboyMapData::MapExtentsNorthWestYKeySC("NWY");
const BSFixedString PipboyMapData::MapExtentsNorthEastXKeySC("NEX");
const BSFixedString PipboyMapData::MapExtentsNorthEastYKeySC("NEY");
const BSFixedString PipboyMapData::MapExtentsSouthWestXKeySC("SWX");
const BSFixedString PipboyMapData::MapExtentsSouthWestYKeySC("SWY");

const PipboyObject &PipboyMapData::GetPlayerMarker(MapMarker::MARKER_SCOPE aeScope) const {
    PipboyObject *pPipboyObject = 0;
    switch (aeScope) {
    case MapMarker::MS_WORLD:
        pPipboyObject = pWorldPlayerMarker;
        break;
    case MapMarker::MS_LOCAL:
        pPipboyObject = pLocalPlayerMarker;
        break;
    }
    return *pPipboyObject;
}

const PipboyObject &PipboyMapData::GetCustomMarker(MapMarker::MARKER_SCOPE aeScope) const {
    PipboyObject *uResult = 0;
    switch (aeScope) {
    case MapMarker::MS_WORLD:
        uResult = pWorldCustomMarker;
        break;
    case MapMarker::MS_LOCAL:
        uResult = pLocalCustomMarker;
        break;
    }
    return *uResult;
}

const PipboyObject &PipboyMapData::GetPowerArmorMarker(MapMarker::MARKER_SCOPE aeScope) const {
    PipboyObject *pPipboyObject = 0;
    switch (aeScope) {
    case MapMarker::MS_WORLD:
        pPipboyObject = pWorldPowerArmorMarker;
        break;
    case MapMarker::MS_LOCAL:
        pPipboyObject = pLocalPowerArmorMarker;
        break;
    }
    return *pPipboyObject;
}

BSPointerHandle<TESObjectREFR> PipboyMapData::GetTravelLocationRefr(unsigned int auiMarkerId) const {
    BSPointerHandle<TESObjectREFR> hlocationRefr(BSUntypedPointerHandle<21, 5>::hNull);
    TravelLocationRefrHandles.GetAt(auiMarkerId, hlocationRefr);
    return hlocationRefr;
}

PipboyObject &PipboyMapData::CreatePlayerMarker(PipboyObject &arParent, float aDistanceThreshold) {
    PipboyObject &rplayerMarker = arParent.CreateMember<PipboyObject>(PlayerMarkerKeySC);

    PipboyThrottleSettings<float> throttleSettingsPosition;
    throttleSettingsPosition.Predicate = [aDistanceThreshold](float aLastCleanValue, float aNewValue) {
        return BSAbs(aNewValue - aLastCleanValue) > aDistanceThreshold;
    };
    throttleSettingsPosition.DelayMs = PLAYER_UPDATE_DELAY_MS;
    rplayerMarker.CreateMember(MarkerPositionXKeySC, 0.0f, rThrottleManager, throttleSettingsPosition);
    rplayerMarker.CreateMember(MarkerPositionYKeySC, 0.0f, rThrottleManager, throttleSettingsPosition);

    PipboyThrottleSettings<float> throttleSettingsRotation;
    throttleSettingsRotation.Predicate = [](float aLastCleanValue, float aNewValue) {
        return BSAbs(aNewValue - aLastCleanValue) > PLAYER_ROTATION_UPDATE_THRESHOLD;
    };
    throttleSettingsRotation.DelayMs = PLAYER_UPDATE_DELAY_MS;
    rplayerMarker.CreateMember(MarkerRotationKeySC, 0.0f, rThrottleManager, throttleSettingsRotation);

    return rplayerMarker;
}

PipboyObject &PipboyMapData::CreateCustomMarker(PipboyObject &arParent) {
    PipboyObject &rcustomMarker = arParent.CreateMember<PipboyObject>(CustomMarkerKeySC);
    rcustomMarker.CreateMember(MarkerPositionXKeySC, 0.0f);
    rcustomMarker.CreateMember(MarkerPositionYKeySC, 0.0f);
    rcustomMarker.CreateMember<unsigned char>(MarkerHeightStateKeySC, 0);
    rcustomMarker.CreateMember(MarkerVisibleKeySC, false);
    return rcustomMarker;
}

PipboyObject &PipboyMapData::CreatePowerArmorMarker(PipboyObject &arParent) {
    PipboyObject &rpowerArmorMarker = arParent.CreateMember<PipboyObject>(PowerArmorMarkerKeySC);
    rpowerArmorMarker.CreateMember(MarkerPositionXKeySC, 0.0f);
    rpowerArmorMarker.CreateMember(MarkerPositionYKeySC, 0.0f);
    rpowerArmorMarker.CreateMember<unsigned char>(MarkerHeightStateKeySC, 0);
    rpowerArmorMarker.CreateMember(MarkerVisibleKeySC, false);
    return rpowerArmorMarker;
}

PipboyObject &PipboyMapData::CreateMapExtents(PipboyObject &arParent) {
    PipboyObject &rmapExtents = arParent.CreateMember<PipboyObject>(MapExtentsKeySC);
    rmapExtents.CreateMember(MapExtentsNorthWestXKeySC, 0.0f);
    rmapExtents.CreateMember(MapExtentsNorthWestYKeySC, 0.0f);
    rmapExtents.CreateMember(MapExtentsNorthEastXKeySC, 0.0f);
    rmapExtents.CreateMember(MapExtentsNorthEastYKeySC, 0.0f);
    rmapExtents.CreateMember(MapExtentsSouthWestXKeySC, 0.0f);
    rmapExtents.CreateMember(MapExtentsSouthWestYKeySC, 0.0f);
    return rmapExtents;
}

BSEventNotifyControl PipboyMapData::ProcessEvent(const BGSActorCellEvent &evt, BSTEventSource<BGSActorCellEvent> *) {
    if (!evt.eType)
        PopulateDoors(*rMapObject.GetMember<PipboyObject>(LocalMarkerKeySC)->GetMember<PipboyArray>(DoorMarkersKeySC));
    return Continue;
}

BSEventNotifyControl PipboyMapData::ProcessEvent(const TESQuestEvent::Event &arEvent,
                                                 BSTEventSource<TESQuestEvent::Event> *apTEventSource) {
    if (arEvent.ChangeType == TESQuestEvent::UpdateQuestActiveStatus || arEvent.ChangeType == TESQuestEvent::UpdateMiscQuestVisibility)
        UpdateQuestAndDoorMarkers();
    return Continue;
}

BSEventNotifyControl PipboyMapData::ProcessEvent(const PlayerCharacterQuestEvent::Event &arEvent,
                                                 BSTEventSource<PlayerCharacterQuestEvent::Event> *apTEventSource) {
    UpdateQuestAndDoorMarkers();
    return Continue;
}

BSEventNotifyControl PipboyMapData::ProcessEvent(const CustomMarkerUpdate::Event &arEvent,
                                                 BSTEventSource<CustomMarkerUpdate::Event> *apTEventSource) {
    UpdateCustomMarker();
    UpdatePowerArmorMarker();
    return Continue;
}

BSEventNotifyControl PipboyMapData::ProcessEvent(const LocalMapCameraUpdate::Event &arEvent,
                                                 BSTEventSource<LocalMapCameraUpdate::Event> *apTEventSource) {
    UpdateLocalMapExtents();
    return Continue;
}

BSEventNotifyControl PipboyMapData::ProcessEvent(const TESLocationClearedEvent &arEvt, BSTEventSource<TESLocationClearedEvent> *) {
    BGSKeyword *pclearableKeyword = static_cast<BGSKeyword *>(BGSDefaultObjectManager::GetDefaultObject(DO_CLEARABLELOC_KEYWORD));
    if (pclearableKeyword && arEvt.pLoc->HasKeyword(pclearableKeyword, nullptr)) {
        LockDataGroup();
        TravelLocationsMarkers.ForEach([&](const MapMarkerData *, PipboyObject *apTravelLocationMarker) -> BSContainer::ForEachResult {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spmarkerRef(
                GetTravelLocationRefr(apTravelLocationMarker->GetId()));
            if (spmarkerRef && spmarkerRef->GetEditorLocation() == arEvt.pLoc)
                *apTravelLocationMarker->GetPrimitiveMember<bool>(DungeonClearedStatusSC) = arEvt.pLoc->QLocationCleared();
            return BSContainer::Continue;
        });
        UnlockDataGroup();
    }
    return Continue;
}

PipboyMapData::AddTravelLocationFunctor::AddTravelLocationFunctor(PipboyArray &arTravelMarkerArray,
                                                                  BSTHashMap<const MapMarkerData *, PipboyObject *,
                                                                  BSTDefaultScatterTable> &arTravelLocationMap,
                                                                  BSTHashMap<unsigned int,
                                                                  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >,
                                                                  BSTDefaultScatterTable> &arTravelLocationRefrHandles) :
                                                                  rTravelMarkerArray(arTravelMarkerArray),
                                                                  pTravelLocationMap(&arTravelLocationMap),
                                                                  pTravelLocationRefrHandles(&arTravelLocationRefrHandles) {}

PipboyMapData::AddDoorFunctor::AddDoorFunctor(BSScrapList<NiPointer<TESObjectREFR> > &arDoorList) : rDoorList(arDoorList) {}

BSContainer::ForEachResult PipboyMapData::AddDoorFunctor::operator()(TESObjectCELL &arCell) {
    arCell.BuildLocalMapDoorList(rDoorList);
    return BSContainer::Continue;
}

PipboyMapData::UpdateQuestTargetFunctor::UpdateQuestTargetFunctor(BSTHashMap<BSPointerHandle<TESObjectREFR>, PipboyObject *> &arQuestMarkerMap,
                                                                  PipboyArray &arQuestMarkers,
                                                                  const BGSInstancedQuestObjective &arObjective,
                                                                  BSTSet<BSPointerHandle<TESObjectREFR> > &arActiveMarkerHandles,
                                                                  const MapMarker::MARKER_SCOPE aeScope, float afHeightReference,
                                                                  PipboyThrottleManager &arThrottleManager)
    : rQuestMarkerMap(arQuestMarkerMap), rQuestMarkers(arQuestMarkers), rActiveMarkerHandles(arActiveMarkerHandles),
      rObjective(arObjective), eScope(aeScope), fHeightReference(afHeightReference), rThrottleManager(arThrottleManager) {
    LocalPositionThrottleSettings.Predicate = [](float aLastCleanValue, float aNewValue) {
        return BSAbs(aNewValue - aLastCleanValue) > QUEST_LOCAL_UPDATE_DISTANCE_THRESOLD;
    };
    LocalPositionThrottleSettings.DelayMs = QUEST_UPDATE_DELAY_MS;
    WorldPositionThrottleSettings.Predicate = [](float aLastCleanValue, float aNewValue) {
        return BSAbs(aNewValue - aLastCleanValue) > QUEST_WORLD_UPDATE_DISTANCE_THRESOLD;
    };
    WorldPositionThrottleSettings.DelayMs = QUEST_UPDATE_DELAY_MS;
    HeightThrottleSettings.DelayMs = QUEST_UPDATE_DELAY_MS;
    SharedFlagThrottleSettings.Predicate = [](bool aLastCleanValue, bool aNewValue) { return aLastCleanValue != aNewValue; };
}
