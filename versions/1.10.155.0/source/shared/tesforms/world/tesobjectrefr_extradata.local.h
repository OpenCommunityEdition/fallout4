#pragma once
#include "bscore/bscoretypes.h"

class Actor;
class ExtraReservedMarkers;
class TESObjectREFR;

namespace `anonymous-namespace' {

class CalculateFirstFreeMarkerFunctor {
    CalculateFirstFreeMarkerFunctor(const `anonymous-namespace'::CalculateFirstFreeMarkerFunctor &);
public:
    CalculateFirstFreeMarkerFunctor(TESObjectREFR &, const Actor *, ExtraReservedMarkers *);
    BSContainer::ForEachResult operator()(unsigned int);
    unsigned int QFoundMarker() const;
private:
    `anonymous-namespace'::CalculateFirstFreeMarkerFunctor & operator=(const `anonymous-namespace'::CalculateFirstFreeMarkerFunctor &);
    const Actor * pActorC;  // 0x0
    TESObjectREFR & rFurRef;  // 0x8
    unsigned int uiMarkerid;  // 0x10
    ExtraReservedMarkers * pReservedMarkerExtraData;  // 0x18
};

class CheckFurnitureInteractingStateFunctor {
    CheckFurnitureInteractingStateFunctor(const `anonymous-namespace'::CheckFurnitureInteractingStateFunctor &);
public:
    CheckFurnitureInteractingStateFunctor(TESObjectREFR &);
    BSContainer::ForEachResult operator()(unsigned int);
    bool QAllActorsReadyAndMarkersFull() const;
private:
    `anonymous-namespace'::CheckFurnitureInteractingStateFunctor & operator=(const `anonymous-namespace'::CheckFurnitureInteractingStateFunctor &);
    TESObjectREFR & rFurRef;  // 0x0
    bool AllActorsReadyAndMarkersFull;  // 0x8
};

}  // namespace `anonymous-namespace'
