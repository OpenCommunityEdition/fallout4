// The inline functions and templates of headers that the original's compiler wrote out for hkMatrix3f.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMatrix3f;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
float (*phkMath_sqrtInverse)(const float) = &hkMath::sqrtInverse;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
template hkSimdFloat32 const hkMatrix3f::getElement<1, 1>() const;
template hkSimdFloat32 const hkMatrix3f::getElement<1, 2>() const;
template hkSimdFloat32 const hkMatrix3f::getElement<2, 2>() const;
template hkSimdFloat32 const hkMatrix3f::getElement<0, 1>() const;
template hkSimdFloat32 const hkMatrix3f::getElement<0, 2>() const;
template hkSimdFloat32 const hkMatrix3f::getElement<0, 0>() const;
