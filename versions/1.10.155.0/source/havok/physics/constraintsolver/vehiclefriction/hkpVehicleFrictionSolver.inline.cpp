// The inline functions and templates of headers that the original's compiler wrote out for hkpVehicleFrictionSolver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkp1Lin2AngJacobian;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"
#include "havok/physics/constraintsolver/jacobian/hkpjacobianelement.h"
#include "havok/physics/constraintsolver/solve/fpu/hkpfpusolverinternal.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
float (*phkMath_pow)(const float, const float) = &hkMath::pow;
template hkSimdFloat32 hkSolver::getVelocity<hkpVelocityAccumulator>(hkp1Lin2AngJacobian const &, hkpVelocityAccumulator const *__restrict, hkpVelocityAccumulator const *__restrict);
template struct Emit<void (hkVector4f::*)(const hkVector4f &), &hkVector4f::setNeg<2>>;
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)12850>(hkVector4f const &);
template hkResult hkVector4UtilImpl<float>::invert2x2Matrix(hkVector4f const &, hkSimdFloat32 const &, hkVector4f &);
