#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bspointerhandle.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/query/collector/hknpanyhitcollector.h"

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
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTriggerRef;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hHitRef;
    BSTSmallArray<hknpBodyId, 1> HitBodiesA;
    BSPrecisionTimeStamp kTriggerEventTimer;
};

struct RemoveFoundTrigger {
private:
    RemoveFoundTrigger(const ActiveTriggers::RemoveFoundTrigger &ahRemoveTrigger);
public:
    RemoveFoundTrigger(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRemoveTrigger);
    BSContainer::ForEachResult operator()(const ActiveTriggers::TrapTriggerInfo &arOne, bool &arbDelete);
private:
    ActiveTriggers::RemoveFoundTrigger &operator=(const ActiveTriggers::RemoveFoundTrigger &);
public:
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRemoveTrigger;
};

namespace {

class hknpBSSpecificBodiesCollector : public hknpAnyHitCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpBSSpecificBodiesCollector);
private:
    hknpBSSpecificBodiesCollector(const hknpBSSpecificBodiesCollector &);
public:
    hknpBSSpecificBodiesCollector(BSTObjectArena<const hknpBody *, BSTObjectArenaScrapAlloc, 32> &);
    virtual ~hknpBSSpecificBodiesCollector();
    virtual void addHit(const hknpCollisionResult &);
private:
    hknpBSSpecificBodiesCollector &operator=(const hknpBSSpecificBodiesCollector &);
    BSTObjectArena<const hknpBody *, BSTObjectArenaScrapAlloc, 32> &rBodyA;
};

}  // namespace

}  // namespace ActiveTriggers
