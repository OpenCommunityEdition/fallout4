// The inline functions and templates of headers that the original's compiler wrote out for hknpMxContactSolver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolver.h"
#include "havok/physics/physics/dynamics/solver/mxjacobiansorter/hknpmxjacobiansorter.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template hknpContactSolverTemp * hkAddByteOffset<hknpContactSolverTemp>(hknpContactSolverTemp *, __int64);
template hkHalf * hkAddByteOffset<hkHalf>(hkHalf *, __int64);
template struct Emit<void (hknpMxJacobianSorter::MxJacobianElement::*)(hknpCsContactJacWriter *), &hknpMxJacobianSorter::MxJacobianElement::flush>;
