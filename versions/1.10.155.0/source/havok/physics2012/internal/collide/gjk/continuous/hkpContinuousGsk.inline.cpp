// The inline functions and templates of headers that the original's compiler wrote out for hkpContinuousGsk.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSimdFloat32;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/physics/hkstepinfo.h"
#include "havok/source/common/base/types/physics/motionstate/hkmotionstate.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkSimdFloat32 const hkSimdFloat32::sqrt<(hkMathAccuracyMode)0, (hkMathNegSqrtMode)0>() const;
template hkPadSpu<hkVector4f *>::hkPadSpu();
template hkPadSpu<hkStepInfo const *>::hkPadSpu();
template void hkPadSpu<hkVector4f *>::operator=(hkVector4f *);
template void hkPadSpu<hkMotionState const *>::operator=(hkMotionState const *);
template void hkPadSpu<hkStepInfo const *>::operator=(hkStepInfo const *);
template struct EmitConversion<hkPadSpu<hkVector4f *>, hkVector4f *>;
template struct EmitConversion<hkPadSpu<hkStepInfo const *>, hkStepInfo const *>;

template hkVector4f * hkPadSpu<hkVector4f *>::val() const;
