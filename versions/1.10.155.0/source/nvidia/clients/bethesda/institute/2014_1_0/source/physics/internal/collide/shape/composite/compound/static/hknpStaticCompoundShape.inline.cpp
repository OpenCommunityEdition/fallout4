// The inline functions and templates of headers that the original's compiler wrote out for hknpStaticCompoundShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictree.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreecodecs.h"
#include "havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/physics/physics/collide/shape/hknpshapekeymask.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#endif

template hkAabb * hkMemoryAllocator::_bufAlloc<hkAabb>(int &);
template unsigned __int64 * hkMemoryAllocator::_bufAlloc<unsigned __int64>(int &);
template void hkMemoryAllocator::_bufFree<unsigned __int64>(void *, int);
template void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::collectLeavesWithCollector<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::LeafIndexCollector>(int, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::LeafIndexCollector &) const;
template void hkArrayUtil::construct<hkcdStaticTree::Codec3Axis6>(hkcdStaticTree::Codec3Axis6 *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdDynamicTree::CodecRawUlong>(hkcdDynamicTree::CodecRawUlong *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkAabb>(hkAabb *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<unsigned __int64>(unsigned __int64 *, int, unsigned __int64 const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpShapeKeyMask *>(hknpShapeKeyMask **, int, hknpShapeKeyMask *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<unsigned __int64>(unsigned __int64 *, int, unsigned __int64 const &, hkTrait::TraitBool<1>);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
template void hkArrayUtil::destruct<hknpShapeKeyMask *>(hknpShapeKeyMask **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkcdStaticTree::Codec3Axis6>(hkcdStaticTree::Codec3Axis6 *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext *, int, hkTrait::TraitBool<1>);
#endif
