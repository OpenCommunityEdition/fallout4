// The inline functions and templates of headers that the original's compiler wrote out for hkaSampleAndCombineUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSimdFloat32;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
template float const * hkArrayBase<float>::begin() const;
