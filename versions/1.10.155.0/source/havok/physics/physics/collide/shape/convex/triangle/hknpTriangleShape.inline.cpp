// The inline functions and templates of headers that the original's compiler wrote out for hknpTriangleShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkResult;
class __declspec(dllexport) hknpTriangleShape;

#include <xmmintrin.h>
#include "havok/common/base/container/relarray/hkrelarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"
#include "havok/physics/physics/hknpglobals.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"
#include "havok/source/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"
#include "havok/source/physics/physics/hknpglobals.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template unsigned char * hkRelArray<unsigned char>::begin();
template hknpConvexPolytopeShape::Face * hkRelArray<hknpConvexPolytopeShape::Face>::begin();
template hknpGlobals & hkSingleton<hknpGlobals>::getInstance();
