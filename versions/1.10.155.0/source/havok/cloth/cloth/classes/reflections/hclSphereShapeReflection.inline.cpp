// The inline functions and templates of headers that the original's compiler wrote out for hclSphereShapeReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclSphereShape;

#include <xmmintrin.h>
#include "havok/cloth/cloth/collide/shape/sphere/hclsphereshape.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/cloth/cloth/collide/shape/hclshape.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
