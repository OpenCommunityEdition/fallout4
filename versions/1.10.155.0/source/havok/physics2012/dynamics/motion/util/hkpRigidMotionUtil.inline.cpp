// The inline functions and templates of headers that the original's compiler wrote out for hkpRigidMotionUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkSweptTransformf;
class __declspec(dllexport) hkpVelocityAccumulator;
class __declspec(dllexport) hkIntVector;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/swepttransform/hkswepttransformf.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h"
#include "havok/source/common/base/math/swepttransform/hkswepttransformf.h"
#include "havok/source/common/base/types/hkbasetypes.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;

template void hkVector4f::setConstant<29>();
template void hkVector4f::setConstant<30>();
template void hkVector4f::setConstant<31>();
template void hkEnum<hkpVelocityAccumulator::hkpAccumulatorContext, unsigned char>::operator=(hkpVelocityAccumulator::hkpAccumulatorContext);
template void hkEnum<hkpVelocityAccumulator::hkpAccumulatorType, unsigned char>::operator=(hkpVelocityAccumulator::hkpAccumulatorType);

