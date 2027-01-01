// The inline functions and templates of headers that the original's compiler wrote out for hkbLayerGeneratorUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkQsTransformf;
class __declspec(dllexport) hkbLayer;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/monitor/hkmonitorstream.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayer.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fselectGreaterEqualZero)(float, float, float) = &hkMath::fselectGreaterEqualZero;
short (*phkMath_min2_short_short)(short, short) = &hkMath::min2<short, short>;
