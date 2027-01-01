// The inline functions and templates of headers that the original's compiler wrote out for hknpConvexPolytopeShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/relarray/hkrelarray.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
float (*phkMath_asin)(const float) = &hkMath::asin;
int (*phkMath_clamp_int_int_int)(int, int, int) = &hkMath::clamp<int, int, int>;
