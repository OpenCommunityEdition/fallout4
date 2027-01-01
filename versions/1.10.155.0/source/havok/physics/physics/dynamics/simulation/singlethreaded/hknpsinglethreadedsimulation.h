#pragma once
#include "havok/physics/physics/dynamics/simulation/hknpsimulation.h"

class hknpSimulationContext;
class hknpSolverData;

class hknpSingleThreadedSimulation : public hknpSimulation {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual void collide(hknpSimulationContext &, hknpSolverData *&);
    virtual void solve(hknpSimulationContext &, hknpSolverData *);
};
