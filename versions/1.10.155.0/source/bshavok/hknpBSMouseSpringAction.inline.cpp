// The inline functions and templates of headers that the original's compiler wrote out for hknpBSMouseSpringAction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpBSMouseSpringAction;
class __declspec(dllexport) hkVector4f;

#include <xmmintrin.h>
#include "bshavok/bhkconvert.h"
#include "bshavok/hknpbsmousespringaction.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkSimdFloat32::setReciprocal<(hkMathAccuracyMode)1, (hkMathDivByZeroMode)4>(hkSimdFloat32 const &);
