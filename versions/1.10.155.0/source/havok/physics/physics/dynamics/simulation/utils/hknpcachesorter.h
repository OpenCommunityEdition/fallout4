#pragma once

class hknpCollisionCacheStream;
class hknpDeactivatedIsland;
class hknpModifierSharedData;
class hknpSimulationThreadContext;
template <class TYPE> class hknpGrid;
namespace hkBlockStreamBase { class Range; }

class hknpCollisionCacheSorter {
public:
    static void sortCaches(const hknpSimulationThreadContext &, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpGrid<hkBlockStreamBase::Range> *, hknpGrid<hkBlockStreamBase::Range> *);
    static void mergeCacheRanges(const hknpSimulationThreadContext &, hknpGrid<hkBlockStreamBase::Range> &, hknpCollisionCacheStream &);
    static void deactivateCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCacheStream &, hknpCollisionCacheStream &, hknpDeactivatedIsland **, int, hknpCollisionCacheStream &, hknpCollisionCacheStream &);
    static void deactivateCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpGrid<hkBlockStreamBase::Range> **, int, hknpDeactivatedIsland **, int, hknpCollisionCacheStream &, hknpCollisionCacheStream &, hknpCollisionCacheStream &);
};
