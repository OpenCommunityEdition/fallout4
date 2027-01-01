// The inline functions and templates of headers that the original's compiler wrote out for hknpCpuSolverImpl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpDeactivationStepInfo;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/internal/dynamics/motion/hknpinternalmotionutil.h"
#include "havok/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationstate.h"
#include "havok/source/physics/physics/dynamics/solver/hknpconstraintsolver.h"
#include "havok/source/physics/physics/dynamics/world/grid/hknpgrid.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
template hknpSolverData::ThreadData const & hkArrayBase<hknpSolverData::ThreadData>::operator[](int) const;
template struct EmitConversion<hkPadSpu<hknpDeactivationState *>, hknpDeactivationState *>;
template struct EmitConversion<hkPadSpu<hknpIdxRange *>, hknpIdxRange *>;
template struct EmitConversion<hkPadSpu<hknpBodyId const *>, hknpBodyId const *>;
template hknpCsAbstractJacGrid * hkPadSpu<hknpCsAbstractJacGrid *>::operator->() const;
