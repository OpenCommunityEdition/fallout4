// The inline functions and templates of headers that the original's compiler wrote out for hkInertiaTensorComputer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/geometryutilities/inertia/hkinertiatensorcomputer.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
__m128 (*phkMath_quadAcos)(const __m128 &) = &hkMath::quadAcos;
template void hkArrayUtil::construct<hkSimdFloat32>(hkSimdFloat32 *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkMassElement>(hkMassElement *, int, hkMassElement const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkSimdFloat32>(hkSimdFloat32 *, int, hkTrait::TraitBool<0>);
template hkSimdFloat32 const hkSimdFloat32::getConstant<53>();
#endif
