#pragma once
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
    BSTEventSource<CellAttachDetachEvent> Source;  // 0x0
};

}  // namespace CellAttachDetachEventSource

namespace `anonymous-namespace' {

struct OptimizationData {
    OptimizationData();
    void Reset();
    `anonymous-namespace'::OptimizationData * pNext;  // 0x0
    TESLandTexture * pGetLandTexLastTex;  // 0x8
    int iGetLandTexLastX;  // 0x10
    int iGetLandTexLastY;  // 0x14
};

struct SetCullMarkersFunctor {
private:
    SetCullMarkersFunctor(const `anonymous-namespace'::SetCullMarkersFunctor &);
public:
    SetCullMarkersFunctor(bool);
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &) const;
private:
    `anonymous-namespace'::SetCullMarkersFunctor & operator=(const `anonymous-namespace'::SetCullMarkersFunctor &);
    bool bCull;  // 0x0
};

struct SetCullMarkersMultiBoundFunctor {
private:
    SetCullMarkersMultiBoundFunctor(const `anonymous-namespace'::SetCullMarkersFunctor &);
public:
    SetCullMarkersMultiBoundFunctor(bool, const TESObjectSTAT *);
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &) const;
private:
    const TESObjectSTAT * pBoundMarker;  // 0x0
    bool bCull;  // 0x8
};

struct GatherQueuedRefFunctor {
    BSContainer::ForEachResult operator()(TESObjectREFR *) const;
    BSTArray<TESObjectREFR *, BSTArrayHeapAllocator> Array;  // 0x0
};

struct RunCellTestFunctor {
    RunCellTestFunctor(unsigned __int64, unsigned int);
    BSContainer::ForEachResult operator()(TESForm *);
    unsigned __int64 uiCellTestStartTime;  // 0x0
    unsigned int uiOptions;  // 0x8
};

template <class T>
struct FilterReferencesOfBaseObject {
private:
    FilterReferencesOfBaseObject(const `anonymous-namespace'::FilterReferencesOfBaseObject<T> &);
    // TODO FilterReferencesOfBaseObject: void FilterReferencesOfBaseObject(const TESBoundObject &, DEPENDENT &)
public:
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >) const;
    BSContainer::ForEachResult operator()(TESObjectREFR *) const;
private:
    const `anonymous-namespace'::FilterReferencesOfBaseObject<T> & operator=(const `anonymous-namespace'::FilterReferencesOfBaseObject<T> &);
    // TODO rFunc: its type differs between instantiations, such as ?
    const TESBoundObject & rBaseObject;
};

template <class T>
struct FilterReferencesOfAnyBaseObjectOfSet {
private:
    FilterReferencesOfAnyBaseObjectOfSet(const `anonymous-namespace'::FilterReferencesOfAnyBaseObjectOfSet<T> &);
    // TODO FilterReferencesOfAnyBaseObjectOfSet: void FilterReferencesOfAnyBaseObjectOfSet(const BSScrapArray<TESBoundObject *> &, DEPENDENT &)
public:
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &) const;
private:
    const `anonymous-namespace'::FilterReferencesOfAnyBaseObjectOfSet<T> & operator=(const `anonymous-namespace'::FilterReferencesOfAnyBaseObjectOfSet<T> &);
    // TODO rFunc: its type differs between instantiations, such as ?
    const BSScrapArray<TESBoundObject *> & rBaseObjectsA;
};

template <class T>
struct FilterReferencesForAllKeywordsOfSet {
private:
    FilterReferencesForAllKeywordsOfSet(const `anonymous-namespace'::FilterReferencesForAllKeywordsOfSet<T> &);
    // TODO FilterReferencesForAllKeywordsOfSet: void FilterReferencesForAllKeywordsOfSet(const BSScrapArray<BGSKeyword *> &, DEPENDENT &)
public:
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &) const;
private:
    const `anonymous-namespace'::FilterReferencesForAllKeywordsOfSet<T> & operator=(const `anonymous-namespace'::FilterReferencesForAllKeywordsOfSet<T> &);
    // TODO rFunc: its type differs between instantiations, such as ?
    const BSScrapArray<BGSKeyword *> & rKeywordsA;
};

struct CollectReferences {
private:
    CollectReferences(const `anonymous-namespace'::CollectReferences &);
public:
    CollectReferences(BSScrapArray<NiPointer<TESObjectREFR> > &);
    BSContainer::ForEachResult operator()(const NiPointer<TESObjectREFR> &) const;
private:
    const `anonymous-namespace'::CollectReferences & operator=(const `anonymous-namespace'::CollectReferences &);
    BSScrapArray<NiPointer<TESObjectREFR> > & rOutArray;  // 0x0
};

struct FindClosestReference {
private:
    FindClosestReference(const `anonymous-namespace'::FindClosestReference &);
public:
    FindClosestReference(const NiPoint3 &, NiPointer<TESObjectREFR> &);
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> &) const;
private:
    `anonymous-namespace'::FindClosestReference & operator=(const `anonymous-namespace'::FindClosestReference &);
    NiPoint3 Center;  // 0x0
    float fClosestDistSqr;  // 0xc
    NiPointer<TESObjectREFR> & rspClosestRef;  // 0x10
};

}  // namespace `anonymous-namespace'
