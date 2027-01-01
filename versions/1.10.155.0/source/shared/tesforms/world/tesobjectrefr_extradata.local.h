#pragma once
#include "bscore/bscoretypes.h"

class Actor;
class ExtraReservedMarkers;
class TESObjectREFR;

namespace {

class CalculateFirstFreeMarkerFunctor {
    CalculateFirstFreeMarkerFunctor(const CalculateFirstFreeMarkerFunctor &);
public:
    CalculateFirstFreeMarkerFunctor(TESObjectREFR &, const Actor *, ExtraReservedMarkers *);
    BSContainer::ForEachResult operator()(unsigned int);
    unsigned int QFoundMarker() const;
private:
    CalculateFirstFreeMarkerFunctor &operator=(const CalculateFirstFreeMarkerFunctor &);
    const Actor *pActorC;
    TESObjectREFR &rFurRef;
    unsigned int uiMarkerid;
    ExtraReservedMarkers *pReservedMarkerExtraData;
};

class CheckFurnitureInteractingStateFunctor {
    CheckFurnitureInteractingStateFunctor(const CheckFurnitureInteractingStateFunctor &);
public:
    CheckFurnitureInteractingStateFunctor(TESObjectREFR &);
    BSContainer::ForEachResult operator()(unsigned int);
    bool QAllActorsReadyAndMarkersFull() const;
private:
    CheckFurnitureInteractingStateFunctor &operator=(const CheckFurnitureInteractingStateFunctor &);
    TESObjectREFR &rFurRef;
    bool AllActorsReadyAndMarkersFull;
};

}
