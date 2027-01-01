// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarSolid.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkcdPlanarSolid;

#include <new>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/primitives/hkcdplanargeometryprimitives.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
bool (*phkcdPlanarGeometryPrimitives_sameOrientationPlaneIds)(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>) = &hkcdPlanarGeometryPrimitives::sameOrientationPlaneIds;
unsigned int (*phkMath_max2_unsigned_int_int)(unsigned int, int) = &hkMath::max2<unsigned int, int>;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
template void hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>::append<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>(hkArrayBase<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>> const &);
template void hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::append<hkcdPlanarSolid::Node>(hkArrayBase<hkcdPlanarSolid::Node> const &);
template void hkArrayUtil::construct<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>>(hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdBspImpl::Job>(hkcdBspImpl::Job *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkcdBspImpl::MatPoly>(hkcdBspImpl::MatPoly *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkcdPlanarSolid::Node>(hkcdPlanarSolid::Node *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>>(hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *, int, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithArray<hkcdPlanarSolid::Node>(hkcdPlanarSolid::Node *, int, hkcdPlanarSolid::Node const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *, int, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>>(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> *, int, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkcdPlanarSolid::Node>(hkcdPlanarSolid::Node *, int, hkcdPlanarSolid::Node const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>>(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkcdBspImpl::Job>(hkcdBspImpl::Job *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdBspImpl::MatPoly>(hkcdBspImpl::MatPoly *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>>(hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template hkcdPlanarSolid::Node const * hkAddByteOffsetConst<hkcdPlanarSolid::Node>(hkcdPlanarSolid::Node const *, __int64);
template hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> const * hkAddByteOffsetConst<hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>>(hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> const *, __int64);
template void hkMemUtil::memCpyOneAligned<20, 4>(void *, void const *);
template void hkAlgorithm::quickSort<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *, int);
template void hkAlgorithm::quickSort<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkAlgorithm::less<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>>(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *, int, hkAlgorithm::less<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>);
template void hkAlgorithm::quickSort<hkcdBspImpl::MatPoly, unsigned int (*)(hkcdBspImpl::MatPoly const &, hkcdBspImpl::MatPoly const &)>(hkcdBspImpl::MatPoly *, int, unsigned int (*)(hkcdBspImpl::MatPoly const &, hkcdBspImpl::MatPoly const &));
template void hkAlgorithm::quickSortRecursive<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkAlgorithm::less<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>>(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *, int, int, hkAlgorithm::less<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>);
template void hkAlgorithm::quickSortRecursive<hkcdBspImpl::MatPoly, unsigned int (*)(hkcdBspImpl::MatPoly const &, hkcdBspImpl::MatPoly const &)>(hkcdBspImpl::MatPoly *, int, int, unsigned int (*)(hkcdBspImpl::MatPoly const &, hkcdBspImpl::MatPoly const &));
template hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>::hkArray(hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> const &);
template hkArray<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkcdBspImpl::Job, hkContainerHeapAllocator>::hkArray();
template hkArray<hkcdBspImpl::MatPoly, hkContainerHeapAllocator>::hkArray();
template hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>>::hkArrayBase();
template hkArrayBase<hkcdBspImpl::Job>::hkArrayBase();
template hkArrayBase<hkcdBspImpl::MatPoly>::hkArrayBase();
template hkArrayBase<hkcdPlanarSolid::Node>::hkArrayBase();
template hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>::hkHandle(int);
template hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>::hkHandle();
template hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>::hkHandle(int);
template hkRefPtr<hkcdPlanarGeometryPlanesCollection const>::hkRefPtr(hkRefPtr<hkcdPlanarGeometryPlanesCollection const> const &);
template hkRefPtr<hkcdPlanarGeometryPlanesCollection const>::hkRefPtr(hkcdPlanarGeometryPlanesCollection const *);
template hkRefPtr<hkcdPlanarGeometryPlanesCollection const>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkcdPlanarSolid::NodeStorage>::hkRefPtr(hkcdPlanarSolid::NodeStorage *);
template hkRefPtr<hkcdPlanarSolid::NodeStorage>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkcdPlanarSolid::NodeStorage>::hkRefPtr();
template hkArray<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkcdBspImpl::Job, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkcdBspImpl::MatPoly, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>>::~hkArrayBase();
template hkArrayBase<hkcdBspImpl::Job>::~hkArrayBase();
template hkArrayBase<hkcdBspImpl::MatPoly>::~hkArrayBase();
template hkArrayBase<hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>>::~hkArrayBase();
template hkRefPtr<hkcdPlanarGeometryPlanesCollection const>::~hkRefPtr();
template hkRefPtr<hkcdPlanarSolid::NodeStorage>::~hkRefPtr();
template void hkArrayBase<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::operator delete(void *, unsigned __int64);
template hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> & hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>::operator=(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>);
template hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> & hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>::operator=(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>);
template void hkRefPtr<hkcdPlanarGeometryPlanesCollection const>::operator=(hkcdPlanarGeometryPlanesCollection const *);
template bool hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>::operator==(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>) const;
template bool hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>::operator!=(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>) const;
template hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot> const & hkArrayBase<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>>::operator[](int) const;
template hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> & hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>>::operator[](int);
template hkcdBspImpl::Job & hkArrayBase<hkcdBspImpl::Job>::operator[](int);
template hkcdBspImpl::MatPoly & hkArrayBase<hkcdBspImpl::MatPoly>::operator[](int);
template hkcdPlanarSolid::Node & hkArrayBase<hkcdPlanarSolid::Node>::operator[](int);
template hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> & hkArrayBase<hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>>::operator[](int);
template hkcdPlanarSolid::ArraySlot & hkFreeListArray<hkcdPlanarSolid::ArraySlot, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>, 128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot>>::operator[](hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>);
template hkcdPlanarSolid::ArraySlot const & hkFreeListArray<hkcdPlanarSolid::ArraySlot, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>, 128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot>>::operator[](hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>) const;
template hkcdPlanarGeometryPlanesCollection const * hkRefPtr<hkcdPlanarGeometryPlanesCollection const>::operator->() const;
template bool hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>::operator<(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>) const;
template bool hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>::operator<(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>) const;
template unsigned int hkAlgorithm::less<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::operator()(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> const &, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> const &);
template unsigned int hkAlgorithm::less<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::operator()(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> const &, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> const &);
template void hkArrayBase<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::_append(hkMemoryAllocator &, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> const *, int);
template void hkArrayBase<hkcdPlanarSolid::Node>::_append(hkMemoryAllocator &, hkcdPlanarSolid::Node const *, int);
template void hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdBspImpl::Job>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdBspImpl::MatPoly>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkcdBspImpl::Job * hkArrayBase<hkcdBspImpl::Job>::_expandBy(hkMemoryAllocator &, int);
template hkcdBspImpl::Job & hkArrayBase<hkcdBspImpl::Job>::_expandOne(hkMemoryAllocator &);
template hkcdPlanarSolid::Node & hkArrayBase<hkcdPlanarSolid::Node>::_expandOne(hkMemoryAllocator &);
template hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> & hkArrayBase<hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkcdPlanarSolid::Node>::_optimizeCapacity(hkMemoryAllocator &, int, unsigned int);
template void hkArrayBase<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::_pushBack(hkMemoryAllocator &, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> const &);
template void hkArrayBase<hkcdPlanarSolid::Node>::_pushBack(hkMemoryAllocator &, hkcdPlanarSolid::Node const &);
template hkResult hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdBspImpl::Job>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdBspImpl::MatPoly>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdPlanarSolid::Node>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>>::_setSize(hkMemoryAllocator &, int, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> const &);
template void hkArrayBase<hkcdBspImpl::MatPoly>::_setSize(hkMemoryAllocator &, int);
template struct Emit<hkcdPlanarSolid::Node & (hkcdPlanarSolid::NodeStorage::*)(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>), &hkcdPlanarSolid::NodeStorage::accessNode>;
template struct Emit<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> (hkcdPlanarSolid::ArrayMgr::*)(), &hkcdPlanarSolid::ArrayMgr::allocArraySlot>;
template hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant> hkFreeListArray<hkcdPlanarSolid::ArraySlot, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>, 128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot>>::allocate();
template void hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>::append(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> const *, int);
template void hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::append(hkcdPlanarSolid::Node const *, int);
template hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> const * hkArrayBase<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::begin() const;
template hkcdBspImpl::MatPoly * hkArrayBase<hkcdBspImpl::MatPoly>::begin();
template hkcdPlanarSolid::Node const * hkArrayBase<hkcdPlanarSolid::Node>::begin() const;
template void hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>>::clear();
template void hkArrayBase<hkcdBspImpl::Job>::clear();
template void hkArrayBase<hkcdBspImpl::MatPoly>::clear();
template void hkArrayBase<hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>>::clear();
template struct Emit<void (hkcdPlanarSolid::Node::*)(), &hkcdPlanarSolid::Node::clear>;
template void hkArray<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkcdBspImpl::Job, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkcdBspImpl::MatPoly, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template struct Emit<void (hkcdPlanarSolid::NodeStorage::*)(), &hkcdPlanarSolid::NodeStorage::compact>;
template hkcdBspImpl::Job * hkArray<hkcdBspImpl::Job, hkContainerHeapAllocator>::expandBy(int);
template hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot> * hkArrayBase<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>>::expandByUnchecked(int);
template hkcdBspImpl::Job & hkArray<hkcdBspImpl::Job, hkContainerHeapAllocator>::expandOne();
template hkcdPlanarSolid::Node & hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::expandOne();
template hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> & hkArray<hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>, hkContainerHeapAllocator>::expandOne();
template struct Emit<void (hkcdPlanarSolid::ArrayMgr::*)(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>), &hkcdPlanarSolid::ArrayMgr::freeArray>;
template struct Emit<hkcdPlanarSolid::ArraySlot & (hkcdPlanarSolid::ArrayMgr::*)(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>), &hkcdPlanarSolid::ArrayMgr::getArraySlot>;
template int hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>>::getCapacity() const;
template int hkArrayBase<hkcdBspImpl::Job>::getCapacity() const;
template int hkArrayBase<hkcdBspImpl::MatPoly>::getCapacity() const;
template int hkArrayBase<hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>>::getCapacity() const;
template struct Emit<int (hkcdPlanarSolid::NodeStorage::*)() const, &hkcdPlanarSolid::NodeStorage::getCapacity>;
template struct Emit<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> (hkcdPlanarSolid::ArrayMgr::*)(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>, int), &hkcdPlanarSolid::ArrayMgr::getPolygonId>;
template int hkArrayBase<hkcdBspImpl::Job>::getSize() const;
template int hkArrayBase<hkcdBspImpl::MatPoly>::getSize() const;
template int hkArrayBase<hkcdPlanarSolid::Node>::getSize() const;
template int hkArrayBase<hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>>::getSize() const;
template hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>::invalid();
template struct Emit<bool (hkcdPlanarSolid::Node::*)() const, &hkcdPlanarSolid::Node::isAllocated>;
template void hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::optimizeCapacity(int, unsigned int);
template void hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>::pushBack(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> const &);
template void hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::pushBack(hkcdPlanarSolid::Node const &);
template void hkFreeListArray<hkcdPlanarSolid::ArraySlot, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>, 128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot>>::release(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>);
template struct Emit<void (hkcdPlanarSolid::NodeStorage::*)(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>), &hkcdPlanarSolid::NodeStorage::release>;
template void hkArrayBase<hkcdBspImpl::Job>::removeAt(int);
template hkResult hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkcdBspImpl::Job, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>, hkContainerHeapAllocator>::reserveExactly(int);
template void hkRefPtr<hkcdPlanarSolid::NodeStorage>::setAndDontIncrementRefCount(hkcdPlanarSolid::NodeStorage *);
template void hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot>::setEmpty(hkcdPlanarSolid::ArraySlot &, unsigned int);
template void hkArray<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>, hkContainerHeapAllocator>::setSize(int, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> const &);
template void hkArray<hkcdBspImpl::MatPoly, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>::swap(hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> &);
template void hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::swap(hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator> &);
template struct Emit<void (hkcdPlanarSolid::NodeStorage::*)(hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator> &), &hkcdPlanarSolid::NodeStorage::swapStorage>;
template unsigned int hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>::value() const;
template unsigned int hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>::valueUnchecked() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkcdPlanarSolid::ArraySlot(); }
void EmitCall2(void *p) { ::new (p) hkcdPlanarSolid::Node(); }
void EmitCall3(void *p, const hkcdPlanarSolid::NodeStorage & a0) { ::new (p) hkcdPlanarSolid::NodeStorage(a0); }
void EmitCall4(void *p) { ::new (p) hkcdPlanarSolid::NodeStorage(); }
#pragma inline_depth()
