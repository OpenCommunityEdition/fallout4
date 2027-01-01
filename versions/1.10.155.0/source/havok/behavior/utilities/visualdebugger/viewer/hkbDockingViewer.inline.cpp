// The inline functions and templates of headers that the original's compiler wrote out for hkbDockingViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbDockingViewer;
class __declspec(dllexport) hkbDockingDriver;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/source/behavior/behavior/driver/docking/hkbdockingdriver.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
