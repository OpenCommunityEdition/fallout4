#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "game/interface/hud/hudmarkerdata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSTArrayHeapAllocator;
class CalculateCompassMarkersFunctor;
class CompassLocationComparator;
class HUDMarkerData;
class QuestTargetArray;
class TESObjectREFR;
class TESQuest;
struct BSTObjectArenaHeapAlloc;
struct BSTObjectArenaScrapAlloc;
template <class T, class U> class BSPointerHandle;
template <class T> class BSScrapArray;
template <int T, int U> class BSUntypedPointerHandle;

class CompassLocationComparator {
    CompassLocationComparator(const CompassLocationComparator &);
public:
    CompassLocationComparator(const BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > &arMarkers,
                              const NiPoint3 &arPlayerLocation);
    int operator()(unsigned int auiIndex1, unsigned int auiIndex2) const;
private:
    CompassLocationComparator & operator=(const CompassLocationComparator &);
    const BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > &rMarkers;
    NiPoint3 PlayerLocation;
};

class CalculateCompassMarkersFunctor {
public:
    typedef BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48> HUDMarkerDataArena;
    typedef BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48> HUDMarkerDataArena_Scrap;
private:
    CalculateCompassMarkersFunctor(const CalculateCompassMarkersFunctor &);
public:
    CalculateCompassMarkersFunctor();
    void CalculateCompassAngle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahCompassRef, MarkerIconTypes auiMarkerFrame,
                               bool abShowFloatingQuestMarker, bool abHostile);
    BSContainer::ForEachResult operator()(TESQuest *const &arQuest, QuestTargetArray *apTargetList);
    void UpdateLocationMarkers();
    void UpdateEnemyMarkers();
    void ClearParamList();

    template <class MarkerArena>
    void CopyOutHUDMarkerData(MarkerArena &arDestination) const {
        HUDMarkerDataA.CopyTo(arDestination);
    }

private:
    CalculateCompassMarkersFunctor & operator=(const CalculateCompassMarkersFunctor &);
protected:
    BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48> HUDMarkerDataA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> CompassLocationIndices;
    unsigned int uiLocationUpdateIndex;
};
