#pragma once
#include "bscore/bscoretypes.h"
#include "bsmain/bspointerhandle.h"
#include "havok/source/behavior/utilities/physics/interface/hkbspatialqueryinterface.h"
#include "havok/source/physics/physics/collide/query/collector/hknpclosesthitcollector.h"

class BSTArrayHeapAllocator;
class BShkbAnimationGraph;
class CachedRaycastData;
class TESObjectREFR;
class bhkWorld;
class hkBool;
class hkReferencedObject;
class hkVector4f;
class hkbCharacter;
struct hkContainerHeapAllocator;
struct hknpCollisionResult;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> class BSPointerHandle;
template <class T, class U> class BSTArray;
template <class T, class U> class hkArray;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <int T, int U> class BSUntypedPointerHandle;

class CachedRaycastData : public hkbSpatialQueryInterface {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 p);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    CachedRaycastData();
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, unsigned int, float &, hkVector4f &);
    virtual hkBool castRay(const hkVector4f & arFromWS, const hkVector4f & arToWS, float & arHitFractionOut, hkVector4f & arNormalWSOut);
    void MarkFree(bool abFree);
    void Clear();
    bool QFree() const;
    void ExtractCastInfo(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRefr);
    bool QGraphCastResults() const;
    void SetGraphCastResults(bool abResults);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QRefr() const;
    void SetGraphData(bool abSynced, bool abCastResults, bool abFootIKEnable);
    void GetGraphData(bool & arbSync, bool & arbCastResults, bool & arbFootIKEnable) const;
    virtual void getNearbyRigidBodies(const hkVector4f &, float, unsigned int, hkArray<hkReferencedObject *, hkContainerHeapAllocator> &) const;
    virtual void lock();
    virtual void unlock();
private:
    bool ShouldUseWorldCast();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefr;  // 0x8
    bhkWorld * pWorld;  // 0x10
    unsigned int uiGroup;  // 0x18
    bool bUseWorldRaycast;  // 0x1c
    bool bFree;  // 0x1d
    bool bGraphSynced;  // 0x1e
    bool bGraphCastResults;  // 0x1f
    bool bGraphFootIKEnable;  // 0x20
};

namespace `anonymous-namespace' {

struct RegisterFootIKDataFunctor {
private:
    RegisterFootIKDataFunctor(const `anonymous-namespace'::RegisterFootIKDataFunctor &);
public:
    RegisterFootIKDataFunctor(BSTHashMap<const hkbCharacter *, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTDefaultScatterTable> &, TESObjectREFR &);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
private:
    `anonymous-namespace'::RegisterFootIKDataFunctor & operator=(const `anonymous-namespace'::RegisterFootIKDataFunctor &);
public:
    BSTHashMap<const hkbCharacter *, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTDefaultScatterTable> & rCharacterCastM;  // 0x0
    TESObjectREFR & rRefr;  // 0x8
};

struct ReleaseFootIKDataFunctor {
private:
    ReleaseFootIKDataFunctor(const `anonymous-namespace'::ReleaseFootIKDataFunctor &);
public:
    ReleaseFootIKDataFunctor(BSTHashMap<const hkbCharacter *, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTDefaultScatterTable> &, BSTArray<CachedRaycastData, BSTArrayHeapAllocator> &);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
private:
    `anonymous-namespace'::ReleaseFootIKDataFunctor & operator=(const `anonymous-namespace'::ReleaseFootIKDataFunctor &);
    BSTHashMap<const hkbCharacter *, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTDefaultScatterTable> & rCharacterCastM;  // 0x0
    BSTArray<CachedRaycastData, BSTArrayHeapAllocator> & rCachedRaycastA;  // 0x8
};

class hknpBSFootIKCollector : public hknpClosestHitCollector {
    hknpBSFootIKCollector(const `anonymous-namespace'::hknpBSFootIKCollector &);
public:
    hknpBSFootIKCollector(const bhkWorld &);
    virtual void addHit(const hknpCollisionResult &);
private:
    `anonymous-namespace'::hknpBSFootIKCollector & operator=(const `anonymous-namespace'::hknpBSFootIKCollector &);
    const bhkWorld & rWorld;  // 0x90
};

struct ExtractFootIKGraphVarFunctor {
private:
    ExtractFootIKGraphVarFunctor(const `anonymous-namespace'::ExtractFootIKGraphVarFunctor &);
public:
    ExtractFootIKGraphVarFunctor(BSTHashMap<const hkbCharacter *, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTDefaultScatterTable> &, BSTArray<CachedRaycastData, BSTArrayHeapAllocator> &, TESObjectREFR &);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
private:
    `anonymous-namespace'::ExtractFootIKGraphVarFunctor & operator=(const `anonymous-namespace'::ExtractFootIKGraphVarFunctor &);
    BSTHashMap<const hkbCharacter *, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTDefaultScatterTable> & rCharacterCastM;  // 0x0
    BSTArray<CachedRaycastData, BSTArrayHeapAllocator> & rCachedRaycastA;  // 0x8
    TESObjectREFR & rRefr;  // 0x10
};

struct QueryFootIKGraphVarFunctor {
private:
    QueryFootIKGraphVarFunctor(const `anonymous-namespace'::QueryFootIKGraphVarFunctor &);
public:
    QueryFootIKGraphVarFunctor(BSTHashMap<const hkbCharacter *, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTDefaultScatterTable> &, BSTArray<CachedRaycastData, BSTArrayHeapAllocator> &, bool &, bool &, bool &);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
private:
    `anonymous-namespace'::QueryFootIKGraphVarFunctor & operator=(const `anonymous-namespace'::QueryFootIKGraphVarFunctor &);
    BSTHashMap<const hkbCharacter *, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTDefaultScatterTable> & rCharacterCastM;  // 0x0
    BSTArray<CachedRaycastData, BSTArrayHeapAllocator> & rCachedRaycastA;  // 0x8
    bool & rbSync;  // 0x10
    bool & rbCastResults;  // 0x18
    bool & rbFootIKEnable;  // 0x20
};

}  // namespace `anonymous-namespace'
