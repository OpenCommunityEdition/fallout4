#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bspointerhandle.h"
#include "havok/source/physics/physics/collide/query/collector/hknpanyhitcollector.h"

class TESObjectREFR;
class hknpBody;
struct BSTObjectArenaScrapAlloc;
struct hknpBodyId;
struct hknpCollisionResult;
template <class T, class U, int V> class BSTObjectArena;
template <int T, int U> class BSUntypedPointerHandle;
namespace ActiveTriggers { struct RemoveFoundTrigger; struct TrapTriggerInfo; }

namespace ActiveTriggers {

struct TrapTriggerInfo {
    TrapTriggerInfo(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTriggerRef, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahHitRef);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTriggerRef;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hHitRef;  // 0x4
    BSTSmallArray<hknpBodyId, 1> HitBodiesA;  // 0x8
    BSPrecisionTimeStamp kTriggerEventTimer;  // 0x20
};

struct RemoveFoundTrigger {
private:
    RemoveFoundTrigger(const ActiveTriggers::RemoveFoundTrigger & ahRemoveTrigger);
public:
    RemoveFoundTrigger(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRemoveTrigger);
    BSContainer::ForEachResult operator()(const ActiveTriggers::TrapTriggerInfo & arOne, bool & arbDelete);
private:
    ActiveTriggers::RemoveFoundTrigger & operator=(const ActiveTriggers::RemoveFoundTrigger &);
public:
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRemoveTrigger;  // 0x0
};

namespace `anonymous-namespace' {

class hknpBSSpecificBodiesCollector : public hknpAnyHitCollector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
private:
    hknpBSSpecificBodiesCollector(const ActiveTriggers::`anonymous-namespace'::hknpBSSpecificBodiesCollector &);
public:
    hknpBSSpecificBodiesCollector(BSTObjectArena<const hknpBody *, BSTObjectArenaScrapAlloc, 32> &);
    virtual ~hknpBSSpecificBodiesCollector();
    virtual void addHit(const hknpCollisionResult &);
private:
    ActiveTriggers::`anonymous-namespace'::hknpBSSpecificBodiesCollector & operator=(const ActiveTriggers::`anonymous-namespace'::hknpBSSpecificBodiesCollector &);
    BSTObjectArena<const hknpBody *, BSTObjectArenaScrapAlloc, 32> & rBodyA;  // 0x90
};

}  // namespace `anonymous-namespace'

}  // namespace ActiveTriggers
