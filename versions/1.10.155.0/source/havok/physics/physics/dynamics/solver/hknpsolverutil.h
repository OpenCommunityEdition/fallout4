#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkVector4f;
class hknpCsAbstractJacGrid;
class hknpCsJacGridSchedulerInfo;
class hknpMotion;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
struct hkcdManifold4;
template <class T> class hkBlockStream;

class hknpSolverUtil {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSolverUtil);
    template <class T>
    static void sortJacGrids(const hknpCsJacGridSchedulerInfo *gridInfos, int numGrids, T &sortedGridIndices);
    static void initSolverJacGrids(hknpSolverData *, hknpCsAbstractJacGrid *, hknpCsJacGridSchedulerInfo *);
    static void solveSt(hknpSimulationContext &, hknpSimulationThreadContext &, const hknpCsJacGridSchedulerInfo *, hknpCsAbstractJacGrid *, hknpSolverVelocity *, hknpSolverSumVelocity *, int, hkBlockStream<unsigned char> *, hkBlockStream<unsigned char> *);
    static void allocateSolverTemps(const hknpSimulationThreadContext &, const hknpCsJacGridSchedulerInfo *, hknpCsAbstractJacGrid *, const int, hkBlockStream<unsigned char> *, hkBlockStream<unsigned char> *);
    static void calculateProjectedPointVelocitiesUsingIntegratedVelocities(const hkcdManifold4 &, const hknpMotion *, const hknpMotion *, hkVector4f *);
    static void calculateProjectedPointVelocities(const hkcdManifold4 &, const hknpMotion *, const hknpMotion *, hkVector4f *);
};
