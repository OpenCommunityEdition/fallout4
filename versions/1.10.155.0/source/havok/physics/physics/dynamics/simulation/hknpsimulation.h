#pragma once

class hknpCollisionCacheStream;
class hknpCsContactJacGrid;
class hknpSimulationContext;
class hknpSolverData;
class hknpWorld;
struct hknpCollisionCache;
template <class T> class hkBlockStream;
template <class T> class hknpGrid;
namespace hkBlockStreamBase { class Range; }

class hknpSimulation {
public:
    enum CheckConsistencyFlags {
        CHECK_CACHES = 1,
        CHECK_CACHE_CELL_INDEX,
        CHECK_FORCE_BODIES_IN_SIMULATION = 4,
        CHECK_ALL = -1,
    };
    virtual ~hknpSimulation();
    virtual void collide(hknpSimulationContext &, hknpSolverData *&) = 0;
    virtual void solve(hknpSimulationContext &, hknpSolverData *) = 0;
    virtual void checkConsistency(hknpWorld *, int);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void checkConsistencyOfJacobians(hknpWorld *, int, hknpCsContactJacGrid *);
    static void checkConsistencyOfCacheStream(hknpWorld *, int, hkBlockStream<hknpCollisionCache> &, hknpCollisionCacheStream &, bool);
    static void checkConsistencyOfCacheStream(hknpWorld *, int, hknpCollisionCacheStream &);
    static void checkConsistencyOfCacheGrids(hknpWorld *, int, hkBlockStream<hknpCollisionCache> &, hknpCollisionCacheStream &, hknpGrid<hkBlockStreamBase::Range> *, hknpGrid<hkBlockStreamBase::Range> *, bool);
};
