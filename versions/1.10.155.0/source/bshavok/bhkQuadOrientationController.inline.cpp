// The inline functions and templates of headers that the original's compiler wrote out for bhkQuadOrientationController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) bhkQuadOrientationController;
class __declspec(dllexport) bhkCharacterController;

#include <xmmintrin.h>
#include "bscore/bstarray.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkquadorientationcontroller.h"
#include "bshavok/bsconnectpoint.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkSimdFloat32 const hkVector4f::length<2, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>() const;
