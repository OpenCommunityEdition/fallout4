#include "bscore/bsscraplist.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bspointerhandle.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboymapdata.h"
#include "game/interface/pipboyobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/extradata/mapmarkerdata.h"
#include "shared/tesforms/world/tesobjectrefr.h"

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
