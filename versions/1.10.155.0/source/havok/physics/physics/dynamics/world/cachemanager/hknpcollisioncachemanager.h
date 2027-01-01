#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCollisionCacheManager(hkThreadLocalBlockStreamAllocator *, int);
    ~hknpCollisionCacheManager();
    void clear(hkThreadLocalBlockStreamAllocator *);
    void dispatchBodyPairs(const hknpWorld *, hkThreadLocalBlockStreamAllocator *, const hkBlockStreamBase::Range &, hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> *);
    void sortNewCaches(const hknpSimulationThreadContext &);
    hknpCollisionCacheStream m_cacheStream;  // 0x0
    hknpCollisionCacheStream m_childCacheStream;  // 0x100
    hknpCollisionCacheStream m_mergeCacheStream;  // 0x200
    hknpCollisionCacheStream m_mergeChildCacheStream;  // 0x300
    hknpCollisionCacheStream m_newCacheStream;  // 0x400
    hknpCollisionCacheStream m_newChildCacheStream;  // 0x500
    hknpCollisionCacheStream m_inactiveCacheStream;  // 0x600
    hknpCollisionCacheStream m_inactiveChildCacheStream;  // 0x700
    hknpCollisionCacheStream m_newUserCacheStream;  // 0x800
    hknpCollisionCacheStream m_newUserChildCacheStream;  // 0x900
    hknpCollisionCacheStream m_crossGridCacheStream;  // 0xa00
    hknpCollisionCacheStream m_crossGridChildCacheStream;  // 0xb00
    hkArray<hknpBodyIdPair, hkContainerHeapAllocator> m_forcedNewBodyPairs;  // 0xc00
    hknpGrid<hkBlockStreamBase::Range> m_cacheGrid;  // 0xc10
    hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;  // 0xc20
    hknpGrid<hkBlockStreamBase::Range> m_inactiveCacheGrid;  // 0xc30
};
