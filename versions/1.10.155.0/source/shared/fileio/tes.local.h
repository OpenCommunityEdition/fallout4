#pragma once
#ifdef BETAVERSION
#include "bssystem/bsfixedstring.h"
#endif
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BGSKeyword;
class BSTArrayHeapAllocator;
class TESBoundObject;
class TESForm;
class TESLandTexture;
class TESObjectREFR;
class TESObjectSTAT;
struct CellAttachDetachEvent;
template <class T, class U> class BSPointerHandle;
template <class T> class BSScrapArray;
template <class T> class NiPointer;
template <int T, int U> class BSUntypedPointerHandle;
namespace CellAttachDetachEventSource { struct CellAttachDetachEventSourceSingleton; }

namespace CellAttachDetachEventSource {

struct CellAttachDetachEventSourceSingleton : public BSTSingletonImplicit<CellAttachDetachEventSource::CellAttachDetachEventSourceSingleton> {
    BSTEventSource<CellAttachDetachEvent> Source;
};

}  // namespace CellAttachDetachEventSource

namespace {

struct OptimizationData {
    OptimizationData();
    void Reset();
    OptimizationData *pNext;
    TESLandTexture *pGetLandTexLastTex;
    int iGetLandTexLastX;
    int iGetLandTexLastY;
};

struct SetCullMarkersFunctor {
private:
    SetCullMarkersFunctor(const SetCullMarkersFunctor &);
public:
    SetCullMarkersFunctor(bool);
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &) const;
private:
    SetCullMarkersFunctor &operator=(const SetCullMarkersFunctor &);
    bool bCull;
};

struct SetCullMarkersMultiBoundFunctor {
private:
    SetCullMarkersMultiBoundFunctor(const SetCullMarkersFunctor &);
public:
    SetCullMarkersMultiBoundFunctor(bool, const TESObjectSTAT *);
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &) const;
private:
    const TESObjectSTAT *pBoundMarker;
    bool bCull;
};

struct GatherQueuedRefFunctor {
    BSContainer::ForEachResult operator()(TESObjectREFR *) const;
    BSTArray<TESObjectREFR *, BSTArrayHeapAllocator> Array;
};

struct RunCellTestFunctor {
    RunCellTestFunctor(unsigned __int64, unsigned int);
    BSContainer::ForEachResult operator()(TESForm *);
    unsigned __int64 uiCellTestStartTime;
    unsigned int uiOptions;
};

template <class T>
struct FilterReferencesOfBaseObject {
private:
    FilterReferencesOfBaseObject(const FilterReferencesOfBaseObject<T> &);
    // TODO FilterReferencesOfBaseObject: void FilterReferencesOfBaseObject(const TESBoundObject &, DEPENDENT &)
public:
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >) const;
    BSContainer::ForEachResult operator()(TESObjectREFR *) const;
private:
    const FilterReferencesOfBaseObject<T> &operator=(const FilterReferencesOfBaseObject<T> &);
    // TODO rFunc: its type differs between instantiations, such as ?
    const TESBoundObject &rBaseObject;
};

template <class T>
struct FilterReferencesOfAnyBaseObjectOfSet {
private:
    FilterReferencesOfAnyBaseObjectOfSet(const FilterReferencesOfAnyBaseObjectOfSet<T> &);
    // TODO FilterReferencesOfAnyBaseObjectOfSet: void FilterReferencesOfAnyBaseObjectOfSet(const BSScrapArray<TESBoundObject *> &, DEPENDENT &)
public:
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &) const;
private:
    const FilterReferencesOfAnyBaseObjectOfSet<T> &operator=(const FilterReferencesOfAnyBaseObjectOfSet<T> &);
    // TODO rFunc: its type differs between instantiations, such as ?
    const BSScrapArray<TESBoundObject *> &rBaseObjectsA;
};

template <class T>
struct FilterReferencesForAllKeywordsOfSet {
private:
    FilterReferencesForAllKeywordsOfSet(const FilterReferencesForAllKeywordsOfSet<T> &);
    // TODO FilterReferencesForAllKeywordsOfSet: void FilterReferencesForAllKeywordsOfSet(const BSScrapArray<BGSKeyword *> &, DEPENDENT &)
public:
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &) const;
private:
    const FilterReferencesForAllKeywordsOfSet<T> &operator=(const FilterReferencesForAllKeywordsOfSet<T> &);
    // TODO rFunc: its type differs between instantiations, such as ?
    const BSScrapArray<BGSKeyword *> &rKeywordsA;
};

struct CollectReferences {
private:
    CollectReferences(const CollectReferences &);
public:
    CollectReferences(BSScrapArray<NiPointer<TESObjectREFR> > &);
    BSContainer::ForEachResult operator()(const NiPointer<TESObjectREFR> &) const;
private:
    const CollectReferences &operator=(const CollectReferences &);
    BSScrapArray<NiPointer<TESObjectREFR> > &rOutArray;
};

struct FindClosestReference {
private:
    FindClosestReference(const FindClosestReference &);
public:
    FindClosestReference(const NiPoint3 &, NiPointer<TESObjectREFR> &);
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &) const;
private:
    FindClosestReference &operator=(const FindClosestReference &);
    NiPoint3 Center;
    float fClosestDistSqr;
    NiPointer<TESObjectREFR> &rspClosestRef;
};

}

#ifdef BETAVERSION
struct FileLoadData {
    FileLoadData(const BSFixedString &arName, const BSFixedString &arSourceName, unsigned __int64 auiOffset, unsigned int auiSize, unsigned int auiThreadID);
    BSFixedString Name;
    BSFixedString SourceName;
    unsigned __int64 uiOffset;
    unsigned int uiSize;
    unsigned int uiThreadID;
};
#endif
