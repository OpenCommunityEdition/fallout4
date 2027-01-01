// The inline functions and templates of headers that the original's compiler wrote out for hknpConstraintSolver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverstepinfo.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/solver/hknpsolvervelocity.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"

template hknpCsJacRange * hknpConstraintSolver::iterateAllocateTemps<hknpCsJacRange, void (*)(void *, void *)>(void (*)(void *, void *), hknpCsJacRange *, hknpCsUint8Writer *);
template hknpCsJacRange const * hknpConstraintSolver::iterateSolveJacobians<hknpCsJacRange, void (*)(hknpSimulationThreadContext const &, hknpSolverStepInfo const &, hknpSolverStep const &, hknpCsJacRange const *, hknpSolverVelocity *__restrict, hknpSolverVelocity *__restrict, hknpIdxRange const &, hknpIdxRange const &)>(void (*)(hknpSimulationThreadContext const &, hknpSolverStepInfo const &, hknpSolverStep const &, hknpCsJacRange const *, hknpSolverVelocity *__restrict, hknpSolverVelocity *__restrict, hknpIdxRange const &, hknpIdxRange const &), hknpSimulationThreadContext const &, hknpSolverStepInfo const &, hknpSolverStep const &, hknpCsJacRange const *, hknpSolverVelocity *__restrict, hknpSolverVelocity *__restrict, hknpIdxRange const &, hknpIdxRange const &);
template void hkPadSpu<int>::operator|=(int);

template int hkPadSpu<int>::val() const;
