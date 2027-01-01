// The inline functions and templates of headers that the original's compiler wrote out for hkbLineDockingTarget.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbDockingTarget;
class __declspec(dllexport) hkbLineDockingTarget;

#include <xmmintrin.h>
#include "havok/behavior/behavior/driver/docking/target/line/hkblinedockingtarget.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/source/behavior/behavior/driver/docking/target/hkbdockingtarget.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
