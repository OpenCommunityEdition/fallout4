// The inline functions and templates of headers that the original's compiler wrote out for hknpExternMeshShapeUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpExternMeshShape;

#include <xmmintrin.h>
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h"
#include "havok/physics/internal/collide/shape/composite/mesh/extern/hknpexternmeshshapeinternals.h"
#include "havok/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryScaled>(hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryScaled &, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const &) const;
template unsigned int hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryBase::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const &);
template unsigned int hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const &, hkAabb const &, hkSimdFloat32 &);
template struct Emit<unsigned int (hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled::*)(unsigned int, const hkAabb &, hkSimdFloat32 &), &hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled::processSimdTreeLeaf>;
