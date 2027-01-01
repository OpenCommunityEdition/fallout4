// The inline functions and templates of headers that the original's compiler wrote out for hkAabbUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSweptTransformf;
class __declspec(dllexport) hkMotionState;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/swepttransform/hkswepttransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/physics/motionstate/hkmotionstate.h"
#include "havok/source/common/base/math/swepttransform/hkswepttransformf.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/physics/motionstate/hkmotionstate.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkSimdFloat32 const hkSimdFloat32::getConstant<52>();
template void hkPadSpu<hkMotionState const *>::operator=(hkMotionState const *);
