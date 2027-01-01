// The inline functions and templates of headers that the original's compiler wrote out for hknpCpuSolverImpl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpDeactivationStepInfo;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
template hknpSolverData::ThreadData const & hkArrayBase<hknpSolverData::ThreadData>::operator[](int) const;
template hknpCsAbstractJacGrid * hkPadSpu<hknpCsAbstractJacGrid *>::operator->() const;
