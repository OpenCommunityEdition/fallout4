#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraplist.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/playercharacter.h"
#include "game/interface/menus/pipboymapmenu.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboymapdata.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivethrottledvalue.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboythrottlemanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/extradata/mapmarkerdata.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

const float PipboyMapData::UpdateQuestTargetFunctor::QUEST_WORLD_UPDATE_DISTANCE_THRESOLD = 150.0f;
const float PipboyMapData::UpdateQuestTargetFunctor::QUEST_LOCAL_UPDATE_DISTANCE_THRESOLD = 15.0f;
const float PipboyMapData::UpdateQuestTargetFunctor::QUEST_UPDATE_DELAY_MS = 500.0f;
const float PipboyMapData::PLAYER_ROTATION_UPDATE_THRESHOLD = 5.0f;
const float PipboyMapData::PLAYER_UPDATE_DELAY_MS = 333.33f;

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
