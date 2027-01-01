// The inline functions and templates of headers that the original's compiler wrote out for hkaAngularReferenceFrame.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaAnimatedReferenceFrame;
class __declspec(dllexport) hkaDefaultAnimatedReferenceFrame;
class __declspec(dllexport) hkaParameterizedReferenceFrame;
class __declspec(dllexport) hkaAngularReferenceFrame;

#include <xmmintrin.h>
#include "havok/animation/animation/motion/default/hkadefaultanimatedreferenceframe.h"
#include "havok/animation/animation/motion/parameterized/hkaangularreferenceframe.h"
#include "havok/animation/animation/motion/parameterized/hkaparameterizedreferenceframe.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/motion/hkaanimatedreferenceframe.h"
#include "havok/source/common/base/types/hkbasetypes.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
template void hkEnum<hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum, signed char>::operator=(hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum);
