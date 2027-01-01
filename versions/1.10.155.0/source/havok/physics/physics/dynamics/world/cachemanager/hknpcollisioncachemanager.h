#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/physics/physics/dynamics/world/grid/hknpgrid.h"

class hkThreadLocalBlockStreamAllocator;
class hknpCollisionCacheRange;
class hknpSimulationThreadContext;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpBodyIdPair;
template <class T> class hkArrayBase;
template <class T> class hkBlockStream;
namespace hkBlockStreamBase { class Range; }

class hknpCollisionCacheManager {
public:
    static void filterBodyPairs(hknpWorld *, hkArray<hknpBodyIdPair, hkContainerHeapAllocator> &);
    static void appendBodyPairsToStream(hkThreadLocalBlockStreamAllocator *, const hkArrayBase<hknpBodyIdPair> &, hkBlockStream<hknpBodyIdPair> *);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCollisionCacheManager);
    hknpCollisionCacheManager(hkThreadLocalBlockStreamAllocator *, int);
    ~hknpCollisionCacheManager();
    void clear(hkThreadLocalBlockStreamAllocator *);
    void dispatchBodyPairs(const hknpWorld *, hkThreadLocalBlockStreamAllocator *, const hkBlockStreamBase::Range &, hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> *);
    void sortNewCaches(const hknpSimulationThreadContext &);
    hknpCollisionCacheStream m_cacheStream;
    hknpCollisionCacheStream m_childCacheStream;
    hknpCollisionCacheStream m_mergeCacheStream;
    hknpCollisionCacheStream m_mergeChildCacheStream;
    hknpCollisionCacheStream m_newCacheStream;
    hknpCollisionCacheStream m_newChildCacheStream;
    hknpCollisionCacheStream m_inactiveCacheStream;
    hknpCollisionCacheStream m_inactiveChildCacheStream;
    hknpCollisionCacheStream m_newUserCacheStream;
    hknpCollisionCacheStream m_newUserChildCacheStream;
    hknpCollisionCacheStream m_crossGridCacheStream;
    hknpCollisionCacheStream m_crossGridChildCacheStream;
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_forcedNewBodyPairs;
    hknpGrid<hkBlockStreamBase::Range> m_cacheGrid;
    hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;
    hknpGrid<hkBlockStreamBase::Range> m_inactiveCacheGrid;
};
