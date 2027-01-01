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

namespace `anonymous-namespace' {

class FlightAvoidAreaCheckFunctor {
    FlightAvoidAreaCheckFunctor(const `anonymous-namespace'::FlightAvoidAreaCheckFunctor &);
public:
    FlightAvoidAreaCheckFunctor(const NiPoint3 &, const float, float &);
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &) const;
private:
    `anonymous-namespace'::FlightAvoidAreaCheckFunctor & operator=(const `anonymous-namespace'::FlightAvoidAreaCheckFunctor &);
    const NiPoint3 & rPos;  // 0x0
    const float Radius;  // 0x8
    float & rMaxHeight;  // 0x10
};

struct WorldSkyCellSaveData {
    WorldSkyCellSaveData();
    TESWorldSpace * pWorld;  // 0x0
    unsigned int uiSkyCellID;  // 0x8
};

struct PutWorldFullLODRefsInSkyFunc {
    BSContainer::ForEachResult operator()(TESForm *);
};

struct AddSkyCellDataToArrayFunctor {
private:
    AddSkyCellDataToArrayFunctor(const `anonymous-namespace'::AddSkyCellDataToArrayFunctor &);
public:
    AddSkyCellDataToArrayFunctor(BSScrapArray<WorldSkyCellSaveData> &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    `anonymous-namespace'::AddSkyCellDataToArrayFunctor & operator=(const `anonymous-namespace'::AddSkyCellDataToArrayFunctor &);
public:
    BSScrapArray<WorldSkyCellSaveData> & rSaveDataA;  // 0x0
};

}  // namespace `anonymous-namespace'

class LargeRefDataUpdateFunc {
public:
    LargeRefDataUpdateFunc(BGSLargeRefData * apData);
    BSContainer::ForEachResult operator()(TESObjectREFR * apRef) const;
private:
    BGSLargeRefData * pData;  // 0x0
};

template <class T>
struct CallFunctorForEachDragonMarkerInRefPtrArray {
    // TODO CallFunctorForEachDragonMarkerInRefPtrArray: DEPENDENT CallFunctorForEachDragonMarkerInRefPtrArray(T &)
    CallFunctorForEachDragonMarkerInRefPtrArray<T> & operator=(CallFunctorForEachDragonMarkerInRefPtrArray<T> &);
    // TODO operator(): BSContainer::ForEachResult operator()(const DEPENDENT, const BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> *)
    T & Functor;
};

class FindClosestLandingZoneFunctor {
public:
    FindClosestLandingZoneFunctor(const NiPoint3 & arStartLocation);
    bool operator()(TESObjectREFR * apLandingMarker);
    bool IsLandingAreaClear(TESObjectREFR * apLandingMarker);
    TESObjectREFR * QClosestLandMarker() const;
    TESObjectREFR * QClosestCrashMarker() const;
    float QClosestLandMarkerDistanceSquared() const;
    float QClosestCrashMarkerDistanceSquared() const;
protected:
    NiPoint3 StartLocation;  // 0x0
    float fClosestLandMarkerDistanceSquared;  // 0xc
    TESObjectREFR * pClosestLandMarker;  // 0x10
    float fClosestCrashMarkerDistanceSquared;  // 0x18
    TESObjectREFR * pClosestCrashMarker;  // 0x20
};

template <class T>
struct CallFunctorForEachPerchInRefPtrArray {
    // TODO CallFunctorForEachPerchInRefPtrArray: DEPENDENT CallFunctorForEachPerchInRefPtrArray(T &)
    CallFunctorForEachPerchInRefPtrArray<T> & operator=(CallFunctorForEachPerchInRefPtrArray<T> &);
    // TODO operator(): BSContainer::ForEachResult operator()(const DEPENDENT, const BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> *)
    T & Functor;
};

class FindClosestPerchFunctor {
public:
    FindClosestPerchFunctor(const NiPoint3 & arStartLocation);
    bool operator()(TESObjectREFR * apPerch);
    TESObjectREFR * QClosestPerch() const;
protected:
    NiPoint3 StartLocation;  // 0x0
    float fClosestPerchDistanceSquared;  // 0xc
    TESObjectREFR * pClosestPerch;  // 0x10
};

namespace `anonymous-namespace' {

struct AddMapMarkersFunctor {
private:
    AddMapMarkersFunctor(const `anonymous-namespace'::AddMapMarkersFunctor &);
public:
    AddMapMarkersFunctor(TESWorldSpace *, BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    `anonymous-namespace'::AddMapMarkersFunctor & operator=(const `anonymous-namespace'::AddMapMarkersFunctor &);
public:
    TESWorldSpace * pParent;  // 0x0
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> & rBuiltList;  // 0x8
};

struct AddMapMarkersScrapFunctor {
private:
    AddMapMarkersScrapFunctor(const `anonymous-namespace'::AddMapMarkersScrapFunctor &);
public:
    AddMapMarkersScrapFunctor(TESWorldSpace *, BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > &);
    BSContainer::ForEachResult operator()(TESForm *);
private:
    `anonymous-namespace'::AddMapMarkersScrapFunctor & operator=(const `anonymous-namespace'::AddMapMarkersScrapFunctor &);
public:
    TESWorldSpace * pParent;  // 0x0
    BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > & rBuiltList;  // 0x8
};

struct ZoneData {
    SettingT<GameSettingCollection> * pMin;  // 0x0
    SettingT<GameSettingCollection> * pMax;  // 0x8
};

}  // namespace `anonymous-namespace'
