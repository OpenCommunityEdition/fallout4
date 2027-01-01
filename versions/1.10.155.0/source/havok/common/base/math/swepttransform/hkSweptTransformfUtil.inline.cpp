// The inline functions and templates of headers that the original's compiler wrote out for hkSweptTransformfUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/math/swepttransform/hkswepttransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkSimdFloat32 const hkSimdFloat32::getConstant<24>();
#endif
