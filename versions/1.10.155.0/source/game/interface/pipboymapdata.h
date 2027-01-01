#pragma once
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bsmain/bspointerhandle.h"
#include "game/interface/mapmarker.h"
#include "game/interface/pipboydatagroup.h"
#include "game/interface/pipboyprimitivethrottledvalue.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\interface\\PipboyMapData.h"

class BGSInstancedQuestObjective;
class BSFixedString;
class BSTArrayHeapAllocator;
class MapMarkerData;
class NiPoint2;
class PipboyArray;
class PipboyMapData;
class PipboyObject;
class PipboyThrottleManager;
class TESObjectCELL;
class TESObjectREFR;
class TESQuestTarget;
struct BGSActorCellEvent;
struct PlayerUpdateEvent;
struct TESLocationClearedEvent;
template <class T, class U> class BSPointerHandle;
template <class T, template <class> class HashPolicy> class BSTSet;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapList;
template <class T> class BSTEventSource;
template <class T> class NiPointer;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <int T, int U> class BSUntypedPointerHandle;
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace CustomMarkerUpdate { struct Event; }
namespace LocalMapCameraUpdate { struct Event; }
namespace LocationMarkerArrayUpdate { struct Event; }
namespace PlayerCharacterQuestEvent { struct Event; }
namespace TESQuestEvent { struct Event; }
namespace TravelMarkerStateChange { struct Event; }

class PipboyMapData : public PipboyDataGroup, private BSTEventSink<TravelMarkerStateChange::Event>, private BSTEventSink<PlayerUpdateEvent>,
        private BSTEventSink<BGSActorCellEvent>, private BSTEventSink<TESQuestEvent::Event>,
        private BSTEventSink<PlayerCharacterQuestEvent::Event>, private BSTEventSink<CustomMarkerUpdate::Event>,
        private BSTEventSink<LocationMarkerArrayUpdate::Event>, private BSTEventSink<LocalMapCameraUpdate::Event>,
        private BSTEventSink<TESLocationClearedEvent>, private BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
public:
    enum HeightState : unsigned char {
        INVALID,
        SAME_LEVEL,
        ABOVE,
        BELOW,
    };
    class AddTravelLocationFunctor {
        AddTravelLocationFunctor(const PipboyMapData::AddTravelLocationFunctor &);
    public:
        AddTravelLocationFunctor(PipboyArray &arTravelMarkerArray,
                                 BSTHashMap<const MapMarkerData *, PipboyObject *, BSTDefaultScatterTable> &arTravelLocationMap,
                                 BSTHashMap<unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTDefaultScatterTable> &arTravelLocationRefrHandles);
        BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arMarker) const;
    private:
        PipboyMapData::AddTravelLocationFunctor &operator=(const PipboyMapData::AddTravelLocationFunctor &);
        PipboyArray &rTravelMarkerArray;
        BSTHashMap<const MapMarkerData *, PipboyObject *, BSTDefaultScatterTable> *pTravelLocationMap;
        BSTHashMap<unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTDefaultScatterTable> *pTravelLocationRefrHandles;
    };
    class AddDoorFunctor {
        AddDoorFunctor(const PipboyMapData::AddDoorFunctor &arDoorList);
    public:
        AddDoorFunctor(BSScrapList<NiPointer<TESObjectREFR> > &arDoorList);
        BSContainer::ForEachResult operator()(TESObjectCELL &arCell);
    private:
        PipboyMapData::AddDoorFunctor &operator=(const PipboyMapData::AddDoorFunctor &);
        BSScrapList<NiPointer<TESObjectREFR> > &rDoorList;
    };
    class UpdateQuestTargetFunctor {
        UpdateQuestTargetFunctor(const PipboyMapData::UpdateQuestTargetFunctor &);
    public:
        UpdateQuestTargetFunctor(
                                 BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, PipboyObject *, BSTDefaultScatterTable> &arQuestMarkerMap,
                                 PipboyArray &arQuestMarkers, const BGSInstancedQuestObjective &arObjective,
                                 BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> &arActiveMarkerHandles,
                                 const MapMarker::MARKER_SCOPE aeScope, float afHeightReference, PipboyThrottleManager &arThrottleManager);
        BSContainer::ForEachResult operator()(TESQuestTarget *apTarget);
    private:
        PipboyMapData::UpdateQuestTargetFunctor &operator=(const PipboyMapData::UpdateQuestTargetFunctor &);
        static const float QUEST_WORLD_UPDATE_DISTANCE_THRESOLD;
        static const float QUEST_LOCAL_UPDATE_DISTANCE_THRESOLD;
        static const float QUEST_UPDATE_DELAY_MS;
        BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, PipboyObject *, BSTDefaultScatterTable> &rQuestMarkerMap;
        PipboyArray &rQuestMarkers;
        BSTSet<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> &rActiveMarkerHandles;
        const BGSInstancedQuestObjective &rObjective;
        MapMarker::MARKER_SCOPE eScope;
        const float fHeightReference;
        PipboyThrottleManager &rThrottleManager;
        PipboyThrottleSettings<float> LocalPositionThrottleSettings;
        PipboyThrottleSettings<float> WorldPositionThrottleSettings;
        PipboyThrottleSettings<unsigned char> HeightThrottleSettings;
        PipboyThrottleSettings<bool> SharedFlagThrottleSettings;
    };
    typedef BSTHashMap<const MapMarkerData *, PipboyObject *, BSTDefaultScatterTable> MapMarkerMap;
    typedef BSTHashMap<unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTDefaultScatterTable> TravelLocationRefrMap;
    typedef BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, PipboyObject *, BSTDefaultScatterTable> QuestMarkerMap;
private:
    PipboyMapData(const PipboyMapData &);
public:
    PipboyMapData(PipboyThrottleManager &arThrottleManager, PipboyObject &arMapObject);
    const PipboyObject &GetPlayerMarker(MapMarker::MARKER_SCOPE aeScope) const;
    const PipboyObject &GetCustomMarker(MapMarker::MARKER_SCOPE aeScope) const;
    const PipboyObject &GetPowerArmorMarker(MapMarker::MARKER_SCOPE aeScope) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTravelLocationRefr(unsigned int auiMarkerId) const;
    const PipboyObject &GetWorldMapExtents() const { return *pWorldMapExtents; }
    const PipboyObject &GetLocalMapExtents() const { return *pLocalMapExtents; }
    const char *GetCurrWorldspaceName() const;
    const char *GetCurrCellName() const;
    const char *GetWorldMapTextureName() const;

    template <class Functor>
    void ForEachTravelLocationMarker(const Functor &arFunc) const {
        TravelLocationsMarkers.ForEach(arFunc);
    }

    template <class Functor>
    void ForEachDoorMarker(const Functor &arFunc) const {
        DoorMarkers.ForEach(arFunc);
    }

    template <class Functor>
    void ForEachQuestMarker(const Functor &arFunc, MapMarker::MARKER_SCOPE aeScope) const {
        switch (aeScope) {
        case MapMarker::MS_LOCAL:
            LocalQuestMarkers.ForEach(arFunc);
            break;
        case MapMarker::MS_WORLD:
            WorldQuestMarkers.ForEach(arFunc);
            break;
        default:
            BSASSERT(322, false, "Unsupported MARKER_SCOPE %d", aeScope);
            break;
        }
    }

    virtual void Populate(bool);
    virtual void DoClearData();
    virtual void DoClearSink();
protected:
    virtual BSEventNotifyControl ProcessEvent(const ActorValueEvents::ActorValueChangedEvent &,
                                              BSTEventSource<ActorValueEvents::ActorValueChangedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TESLocationClearedEvent &, BSTEventSource<TESLocationClearedEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const LocalMapCameraUpdate::Event &, BSTEventSource<LocalMapCameraUpdate::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const LocationMarkerArrayUpdate::Event &, BSTEventSource<LocationMarkerArrayUpdate::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const CustomMarkerUpdate::Event &, BSTEventSource<CustomMarkerUpdate::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const PlayerCharacterQuestEvent::Event &, BSTEventSource<PlayerCharacterQuestEvent::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const TESQuestEvent::Event &, BSTEventSource<TESQuestEvent::Event> *);
    virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent &, BSTEventSource<BGSActorCellEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const PlayerUpdateEvent &, BSTEventSource<PlayerUpdateEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const TravelMarkerStateChange::Event &, BSTEventSource<TravelMarkerStateChange::Event> *);
private:
    PipboyObject &CreatePlayerMarker(PipboyObject &arParent, float aDistanceThreshold);
    void UpdatePlayerMarkerPosition();
    void UpdatePlayerMarkerRotation();
    void UpdateCurrLocationNames();
    void PopulateTravelLocations(PipboyArray &arTravelLocationMarkers);
    void PopulateDoors(PipboyArray &arDoorMarkers);
    void AddDoorMarker(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aDoor, PipboyArray &arDoorMarkers);
    void UpdateDoorVisibility(PipboyObject &arDoorMarker, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aDoorRefrHandle);
    void UpdateQuestMarkers(PipboyArray &arQuestMarkers,
                            BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, PipboyObject *, BSTDefaultScatterTable> &arQuestMarkerMap,
                            MapMarker::MARKER_SCOPE aeScope, float afHeightReference);
    static void UpdateQuestTargetMarker(PipboyObject &arMarker, const BGSInstancedQuestObjective &arObjective,
                                        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aObjectRefr, bool abSharedMarker,
                                        MapMarker::MARKER_SCOPE aeScope, float afHeightReference);
    void UpdateQuestAndDoorMarkers();
    static PipboyObject &CreateCustomMarker(PipboyObject &arParent);
    void UpdateCustomMarker();
    static PipboyObject &CreatePowerArmorMarker(PipboyObject &arParent);
    void UpdatePowerArmorMarker();
    static void UpdateMarkerPositionFromRef(PipboyObject &rMarker,
                                            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aObjectRefr,
                                            MapMarker::MARKER_SCOPE aeScope, float afHeightReference);
    static void UpdateMarkerPosition(PipboyObject &rMarker, const NiPoint3 &rPosition, float afHeightReference);
    static NiPoint3 GetPositionFromRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aObjectRefr,
                                       MapMarker::MARKER_SCOPE aeScope);
    static PipboyObject &CreateMapExtents(PipboyObject &arParent);
    void UpdateWorldMapExtents();
    void UpdateLocalMapExtents();
    void UpdateMapExtents(PipboyObject &arExtents, const NiPoint2 &arNorthWest, const NiPoint2 &arNorthEast, const NiPoint2 &arSouthWest);
    PipboyMapData &operator=(const PipboyMapData &);
public:
    static const BSFixedString MarkerNameKeySC;
    static const BSFixedString MarkerIconTypeKeySC;
    static const BSFixedString MarkerPositionXKeySC;
    static const BSFixedString MarkerPositionYKeySC;
    static const BSFixedString MarkerHeightStateKeySC;
    static const BSFixedString MarkerRotationKeySC;
    static const BSFixedString MarkerVisibleKeySC;
    static const BSFixedString LocationFormIdKeySC;
    static const BSFixedString LocationMarkerFormIdKeySC;
    static const BSFixedString LocationDiscoveredFlagKeySC;
    static const BSFixedString QuestMarkerSharedFlagSC;
    static const BSFixedString QuestMarkerOnDoorFlagSC;
    static const BSFixedString QuestMarkerQuestIdSC;
    static const BSFixedString DungeonClearedStatusSC;
    static const BSFixedString WorkshopOwnedSC;
    static const BSFixedString WorkshopPopulationSC;
    static const BSFixedString WorkshopHappinessPctSC;
    static const BSFixedString WorkshopLinkedLocationsSC;
    static const BSFixedString MapExtentsKeySC;
    static const BSFixedString MapExtentsNorthWestXKeySC;
    static const BSFixedString MapExtentsNorthWestYKeySC;
    static const BSFixedString MapExtentsNorthEastXKeySC;
    static const BSFixedString MapExtentsNorthEastYKeySC;
    static const BSFixedString MapExtentsSouthWestXKeySC;
    static const BSFixedString MapExtentsSouthWestYKeySC;
private:
    static const float PLAYER_WORLD_UPDATE_DISTANCE_THRESHOLD;
    static const float PLAYER_LOCAL_UPDATE_DISTANCE_THRESHOLD;
    static const float PLAYER_ROTATION_UPDATE_THRESHOLD;
    static const float PLAYER_UPDATE_DELAY_MS;
    static const BSFixedString CurrWorldspaceNameKeySC;
    static const BSFixedString CurrCellNameKeySC;
    static const BSFixedString WorldMapTextureKeySC;
    static const BSFixedString LocalMarkerKeySC;
    static const BSFixedString WorldMarkerKeySC;
    static const BSFixedString PlayerMarkerKeySC;
    static const BSFixedString TravelLocationMarkersKeySC;
    static const BSFixedString DoorMarkersKeySC;
    static const BSFixedString QuestMarkersKeySC;
    static const BSFixedString CustomMarkerKeySC;
    static const BSFixedString PowerArmorMarkerKeySC;
    PipboyObject &rMapObject;
    BSTHashMap<const MapMarkerData *, PipboyObject *, BSTDefaultScatterTable> TravelLocationsMarkers;
    BSTHashMap<unsigned int, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTDefaultScatterTable> TravelLocationRefrHandles;
    BSTArray<PipboyObject *, BSTArrayHeapAllocator> DoorMarkers;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> DoorRefrHandles;
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, PipboyObject *, BSTDefaultScatterTable> LocalQuestMarkers;
    BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, PipboyObject *, BSTDefaultScatterTable> WorldQuestMarkers;
    NiPoint3 PlayerLastLocalPosition;
    NiPoint3 PlayerLastWorldPosition;
    PipboyObject *pLocalPlayerMarker;
    PipboyObject *pWorldPlayerMarker;
    PipboyObject *pLocalCustomMarker;
    PipboyObject *pWorldCustomMarker;
    PipboyObject *pLocalPowerArmorMarker;
    PipboyObject *pWorldPowerArmorMarker;
    PipboyObject *pWorldMapExtents;
    PipboyObject *pLocalMapExtents;
};
