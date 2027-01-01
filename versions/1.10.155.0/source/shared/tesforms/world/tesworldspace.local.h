#pragma once
#include "bscore/bscoretypes.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BGSLargeRefData;
class BSTArrayHeapAllocator;
class GameSettingCollection;
class NiPoint3;
class TESForm;
class TESObjectREFR;
class TESWorldSpace;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSTArray;
template <class T> class BSScrapArray;
template <class T> class SettingT;
template <class T> struct CallFunctorForEachDragonMarkerInRefPtrArray;
template <class T> struct CallFunctorForEachPerchInRefPtrArray;
template <int T, int U> class BSUntypedPointerHandle;

namespace {

class FlightAvoidAreaCheckFunctor {
    FlightAvoidAreaCheckFunctor(const FlightAvoidAreaCheckFunctor &);
public:
    FlightAvoidAreaCheckFunctor(const NiPoint3 &, const float, float &);
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &) const;
private:
    FlightAvoidAreaCheckFunctor &operator=(const FlightAvoidAreaCheckFunctor &);
    const NiPoint3 &rPos;
    const float Radius;
    float &rMaxHeight;
};

struct WorldSkyCellSaveData {
    WorldSkyCellSaveData();
    TESWorldSpace *pWorld;
    unsigned int uiSkyCellID;
};

struct PutWorldFullLODRefsInSkyFunc {
    BSContainer::ForEachResult operator()(TESForm *);
};

struct AddSkyCellDataToArrayFunctor {
private:
    AddSkyCellDataToArrayFunctor(const AddSkyCellDataToArrayFunctor &);
public:
    AddSkyCellDataToArrayFunctor(BSScrapArray<WorldSkyCellSaveData> &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    AddSkyCellDataToArrayFunctor &operator=(const AddSkyCellDataToArrayFunctor &);
public:
    BSScrapArray<WorldSkyCellSaveData> &rSaveDataA;
};

}

class LargeRefDataUpdateFunc {
public:
    LargeRefDataUpdateFunc(BGSLargeRefData *apData);
    BSContainer::ForEachResult operator()(TESObjectREFR *apRef) const;
private:
    BGSLargeRefData *pData;
};

template <class T>
struct CallFunctorForEachDragonMarkerInRefPtrArray {
    // TODO CallFunctorForEachDragonMarkerInRefPtrArray: DEPENDENT CallFunctorForEachDragonMarkerInRefPtrArray(T &)
    CallFunctorForEachDragonMarkerInRefPtrArray<T> &operator=(CallFunctorForEachDragonMarkerInRefPtrArray<T> &);
    // TODO operator(): BSContainer::ForEachResult operator()(const DEPENDENT, const BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> *)
    T &Functor;
};

class FindClosestLandingZoneFunctor {
public:
    FindClosestLandingZoneFunctor(const NiPoint3 &arStartLocation);
    bool operator()(TESObjectREFR *apLandingMarker);
    bool IsLandingAreaClear(TESObjectREFR *apLandingMarker);
    TESObjectREFR *QClosestLandMarker() const;
    TESObjectREFR *QClosestCrashMarker() const;
    float QClosestLandMarkerDistanceSquared() const;
    float QClosestCrashMarkerDistanceSquared() const;
protected:
    NiPoint3 StartLocation;
    float fClosestLandMarkerDistanceSquared;
    TESObjectREFR *pClosestLandMarker;
    float fClosestCrashMarkerDistanceSquared;
    TESObjectREFR *pClosestCrashMarker;
};

template <class T>
struct CallFunctorForEachPerchInRefPtrArray {
    // TODO CallFunctorForEachPerchInRefPtrArray: DEPENDENT CallFunctorForEachPerchInRefPtrArray(T &)
    CallFunctorForEachPerchInRefPtrArray<T> &operator=(CallFunctorForEachPerchInRefPtrArray<T> &);
    // TODO operator(): BSContainer::ForEachResult operator()(const DEPENDENT, const BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> *)
    T &Functor;
};

class FindClosestPerchFunctor {
public:
    FindClosestPerchFunctor(const NiPoint3 &arStartLocation);
    bool operator()(TESObjectREFR *apPerch);
    TESObjectREFR *QClosestPerch() const;
protected:
    NiPoint3 StartLocation;
    float fClosestPerchDistanceSquared;
    TESObjectREFR *pClosestPerch;
};

namespace {

struct AddMapMarkersFunctor {
private:
    AddMapMarkersFunctor(const AddMapMarkersFunctor &);
public:
    AddMapMarkersFunctor(TESWorldSpace *, BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    AddMapMarkersFunctor &operator=(const AddMapMarkersFunctor &);
public:
    TESWorldSpace *pParent;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> &rBuiltList;
};

struct AddMapMarkersScrapFunctor {
private:
    AddMapMarkersScrapFunctor(const AddMapMarkersScrapFunctor &);
public:
    AddMapMarkersScrapFunctor(TESWorldSpace *, BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    AddMapMarkersScrapFunctor &operator=(const AddMapMarkersScrapFunctor &);
public:
    TESWorldSpace *pParent;
    BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > &rBuiltList;
};

struct ZoneData {
    SettingT<GameSettingCollection> *pMin;
    SettingT<GameSettingCollection> *pMax;
};

}
