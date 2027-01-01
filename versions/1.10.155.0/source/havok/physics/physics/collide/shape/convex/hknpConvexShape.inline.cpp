// The inline functions and templates of headers that the original's compiler wrote out for hknpConvexShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/relarray/hkrelarray.h"
#include "havok/common/base/types/geometry/hkstridedvertices.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/shape/convex/hknpconvexshapeutil.h"
#include "havok/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#ifdef BETAVERSION
#include "havok/geometry/internal/algorithms/gsk/hkcdgskdata.h"
#endif

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
