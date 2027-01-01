#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulation.h"

class hknpSimulationContext;
class hknpSolverData;

class hknpSingleThreadedSimulation : public hknpSimulation {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSingleThreadedSimulation);
    virtual void collide(hknpSimulationContext &, hknpSolverData *&);
    virtual void solve(hknpSimulationContext &, hknpSolverData *);
};
