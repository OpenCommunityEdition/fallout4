// The inline functions and templates of headers that the original's compiler wrote out for hknpSignedDistanceFieldCollisionDetector.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hknpContactPointSolverProperties;
struct __declspec(dllexport) hknpManifoldCollisionCache;
class __declspec(dllexport) hkHalf;

#include <xmmintrin.h>
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/physics/physics/collide/narrowphase/detector/signeddistancefield/hknpsigneddistancecollisioncache.h"
#include "havok/physics/physics/collide/narrowphase/detector/signeddistancefield/hknpsigneddistancefieldcollisiondetector.local.h"
#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hknpSignedDistanceFieldChildCollisionCache * hknpGskCollisionCache::promoteTo<hknpSignedDistanceFieldChildCollisionCache>(int);
template void hkVector4f::setConstant<3>();
template hknpShape::SdfContactPoint const * hkBlockStream<hknpShape::SdfContactPoint>::Reader::access();
template hknpShape::SdfContactPoint const * hkBlockStream<hknpShape::SdfContactPoint>::Reader::advanceAndAccessNext(int);
