// The inline functions and templates of headers that the original's compiler wrote out for hkaFootPlacementIkSolver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaFootPlacementIkSolver;
class __declspec(dllexport) hkaPose;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hkQsTransformf;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/source/animation/animation/ik/footplacement/hkafootplacementiksolver.h"
#include "havok/source/animation/animation/rig/hkapose.h"
#include "havok/source/common/base/container/array/hkarray.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template hkQsTransformf & hkArrayBase<hkQsTransformf>::operator[](int);
