// The inline functions and templates of headers that the original's compiler wrote out for hknpExternMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"
#include "havok/geometry/internal/datastructures/simdtree/hkcdsimdtree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h"
#include "havok/physics/internal/collide/shape/composite/mesh/extern/hknpexternmeshshapeinternals.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
hkSimdFloat32 (*phkVector4UtilInternal_surfaceArea)(const hkAabb &) = &hkVector4UtilInternal::surfaceArea;
template void hkMemoryAllocator::_bufFree<unsigned int>(void *, int);
template void hkArray<hkcdSimdTree::Node, hkContainerHeapAllocator>::append<hkcdSimdTree::Node>(hkArrayBase<hkcdSimdTree::Node> const &);
template void hkArrayUtil::construct<hkcdDynamicTree::CodecRawUint>(hkcdDynamicTree::CodecRawUint *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<unsigned int>(unsigned int *, int, unsigned int const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithArray<hkcdSimdTree::Node>(hkcdSimdTree::Node *, int, hkcdSimdTree::Node const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext *, int, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const &, hkTrait::TraitBool<1>);
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::copyTo<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> &) const;
template void hkArrayUtil::destruct<hkcdDynamicTree::CodecRawUint>(hkcdDynamicTree::CodecRawUint *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHBin *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::SAHTask *, int, hkTrait::TraitBool<0>);
template int hkIntVector::getComponent<1>() const;
template int hkIntVector::getComponent<3>() const;
template hkVector4f const & hkVector4f::getConstant<46>();
template unsigned int hkIntVector::getU32<1>() const;
template unsigned int hkIntVector::getU32<2>() const;
template unsigned int hkIntVector::getU32<3>() const;
template unsigned int hkIntVector::getU32<0>() const;
template void hkMemUtil::memCpyOneAligned<4, 4>(void *, void const *);
template int hknpExternMeshShapeInternals::ShapeCastQueryScaled::select<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext const *) const;
template void hkVector4fComparison::set<1>();
template void hkVector4fComparison::set<3>();
template void hkVector4fComparison::set<8>();
template void hkVector4fComparison::set<9>();
template void hkVector4fComparison::set<10>();
template void hkVector4fComparison::set<11>();
template void hkVector4fComparison::set<12>();
template void hkVector4fComparison::set<13>();
template void hkVector4fComparison::set<14>();
template struct Emit<void (hkVector4f::*)(const hkVector4f &), &hkVector4f::setPermutation<257>>;
template void hkIntVector::setPermutation<4146>(hkIntVector const &);
