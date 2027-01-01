// The inline functions and templates of headers that the original's compiler wrote out for hknpHeightFieldShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkcdRayCastResult;
struct __declspec(dllexport) hknpShapeCollector;
namespace hknpHeightFieldShapeUtils { struct __declspec(dllexport) NoCacheT; }
class __declspec(dllexport) hkIntVector;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkVector4fComparison;
class __declspec(dllexport) hkAabb;
class __declspec(dllexport) hkSimdFloat32;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/internal/algorithms/distance/hkcddistanceaabbaabb.h"
#include "havok/geometry/internal/algorithms/intersect/hkcdintersectrayaabb.inl"
#include "havok/geometry/internal/types/hkcdray.h"
#include "havok/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "havok/physics/physics/collide/query/hknpcollisionresult.h"
#include "havok/physics/physics/collide/shape/composite/heightfield/hknpheightfieldshapeutils.h"
#include "havok/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h"
#include "havok/physics/physics/collide/shape/convex/hknpconvexshapeutil.h"
#include "havok/physics/physics/collide/shape/convex/triangle/hknptriangleshape.h"
#include "havok/physics/physics/collide/shape/hknpshapecollector.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/geometry/internal/types/hkcdray.h"
#include "havok/source/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h"
#include "havok/source/physics/physics/collide/shape/hknpshapecollector.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
int (*phkMath_clamp_int_int_int)(int, int, int) = &hkMath::clamp<int, int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
template void hkArrayUtil::construct<hkGeometry::Triangle>(hkGeometry::Triangle *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<unsigned int>(unsigned int *, int, unsigned int const &, hkTrait::TraitBool<1>);
template struct Emit<int (*)(int), &hkMath::countLeadingZeros<int>>;
template struct Emit<int (*)(unsigned int), &hkMath::countLeadingZeros<unsigned int>>;
template int hkIntVector::getComponent<2>() const;
template int hkIntVector::getComponent<0>() const;
template hkVector4f const & hkVector4f::getConstant<42>();
template hkSimdFloat32 const hkVector4f::horizontalMax<4>() const;
template hkSimdFloat32 const hkVector4f::horizontalMin<4>() const;
template void hkIntVector::loadNotAligned<4>(unsigned int const *);
template struct Emit<void (hkVector4f::*)(const hkSimdFloat32 &), &hkVector4f::setComponent<1>>;
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)4656>(hkVector4f const &);
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)8961>(hkVector4f const &);
template void hkVector4f::setPermutation<(hkVectorPermutation::Permutation)12306>(hkVector4f const &);
template void hkVector4f::setReciprocal<(hkMathAccuracyMode)1, (hkMathDivByZeroMode)0>(hkVector4f const &);
template void hkVector4f::setReciprocal<(hkMathAccuracyMode)0, (hkMathDivByZeroMode)1>(hkVector4f const &);
template hkArray<hknpMinMaxQuadTree::MinMaxLevel, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::hkArrayBase();
template hknpMinMaxQuadTree::MinMaxLevel & hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::operator[](int);
template hknpMinMaxQuadTree::MinMaxLevel const & hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::operator[](int) const;
template hkGeometry::Triangle & hkArrayBase<hkGeometry::Triangle>::_expandOne(hkMemoryAllocator &);
template hkVector4f & hkArrayBase<hkVector4f>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<unsigned int>::_pushBack(hkMemoryAllocator &, unsigned int const &);
template hkGeometry::Triangle & hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::expandOne();
template hkVector4f & hkArray<hkVector4f, hkContainerHeapAllocator>::expandOne();
template struct Emit<unsigned int (*)(const hkcdRay &, const hkAabb &, hkSimdFloat32 *__restrict), &hkcdIntersectRayAabb>;
template void hkArray<unsigned int, hkContainerHeapAllocator>::pushBack(unsigned int const &);
template struct Emit<void (hkGeometry::Triangle::*)(int, int, int, int), &hkGeometry::Triangle::set>;
