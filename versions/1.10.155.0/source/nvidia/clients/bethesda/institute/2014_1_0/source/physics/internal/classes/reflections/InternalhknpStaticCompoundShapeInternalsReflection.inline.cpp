// The inline functions and templates of headers that the original's compiler wrote out for InternalhknpStaticCompoundShapeInternalsReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpStaticCompoundShapeInternals;
struct __declspec(dllexport) hknpStaticCompoundShapeKeyMask;
class __declspec(dllexport) hknpStaticCompoundShape;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/physics/internal/collide/shape/composite/compound/static/hknpstaticcompoundshapeinternals.h"
#include "havok/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
