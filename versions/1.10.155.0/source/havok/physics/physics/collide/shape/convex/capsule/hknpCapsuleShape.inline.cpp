// The inline functions and templates of headers that the original's compiler wrote out for hknpCapsuleShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkContactPoint;
class __declspec(dllexport) hkSimdFloat32;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/quaternion/hkquaternionutil.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkSimdFloat32 const hkVector4f::dot<2>(hkVector4f const &) const;
template hkSimdFloat32 const hkVector4f::lengthSquared<2>() const;
template struct Emit<void (hkVector4f::*)(const hkVector4f &), &hkVector4f::setNeg<1>>;
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)4147>(hkVector4f const &);
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)8963>(hkVector4f const &);
template void hkQuaternionUtilImpl<float>::_computeShortestRotation(hkVector4f const &, hkVector4f const &, hkQuaternionf &);
template void hkVector4UtilImpl<float>::transformPlaneEquations(hkTransformf const &, hkVector4f const *, int, hkVector4f *);
