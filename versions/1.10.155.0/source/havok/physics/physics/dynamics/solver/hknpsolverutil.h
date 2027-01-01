#pragma once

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static void initSolverJacGrids(hknpSolverData *, hknpCsAbstractJacGrid *, hknpCsJacGridSchedulerInfo *);
    static void solveSt(hknpSimulationContext &, hknpSimulationThreadContext &, const hknpCsJacGridSchedulerInfo *, hknpCsAbstractJacGrid *, hknpSolverVelocity *, hknpSolverSumVelocity *, int, hkBlockStream<unsigned char> *, hkBlockStream<unsigned char> *);
    static void allocateSolverTemps(const hknpSimulationThreadContext &, const hknpCsJacGridSchedulerInfo *, hknpCsAbstractJacGrid *, const int, hkBlockStream<unsigned char> *, hkBlockStream<unsigned char> *);
    static void calculateProjectedPointVelocitiesUsingIntegratedVelocities(const hkcdManifold4 &, const hknpMotion *, const hknpMotion *, hkVector4f *);
    static void calculateProjectedPointVelocities(const hkcdManifold4 &, const hknpMotion *, const hknpMotion *, hkVector4f *);
};
