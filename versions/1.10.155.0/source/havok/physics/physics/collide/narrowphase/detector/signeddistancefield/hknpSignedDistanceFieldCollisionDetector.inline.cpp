// The inline functions and templates of headers that the original's compiler wrote out for hknpSignedDistanceFieldCollisionDetector.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkHalf;
struct __declspec(dllexport) hknpManifoldCollisionCache;

#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template void hkVector4f::setConstant<3>();
template hknpShape::SdfContactPoint const * hkBlockStream<hknpShape::SdfContactPoint>::Reader::access();
template hknpShape::SdfContactPoint const * hkBlockStream<hknpShape::SdfContactPoint>::Reader::advanceAndAccessNext(int);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
#endif
