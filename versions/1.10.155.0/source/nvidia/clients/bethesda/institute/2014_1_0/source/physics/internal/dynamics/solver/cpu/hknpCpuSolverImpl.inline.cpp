// The inline functions and templates of headers that the original's compiler wrote out for hknpCpuSolverImpl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpDeactivationStepInfo;

#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"

template hknpSolverData::ThreadData const & hkArrayBase<hknpSolverData::ThreadData>::operator[](int) const;
template hknpCsAbstractJacGrid * hkPadSpu<hknpCsAbstractJacGrid *>::operator->() const;
