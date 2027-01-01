// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarGeometry.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkcdPlanarGeometryPrimitives { struct __declspec(dllexport) Plane; }

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/utils/finduniquepositionsutil/hkfinduniquepositionsutil.h"
#include "havok/geometry/collide/datastructures/planar/predicates/hkcdplanargeometrypredicates.h"
#include "havok/geometry/collide/datastructures/planar/primitives/hkcdplanargeometryprimitives.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::construct<hkVector4d>(hkVector4d *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdPlanarGeometryPredicates::Orientation>(hkcdPlanarGeometryPredicates::Orientation *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkcdPlanarGeometryPrimitives::Plane>(hkcdPlanarGeometryPrimitives::Plane *, int, hkcdPlanarGeometryPrimitives::Plane const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkIntVector>(hkIntVector *, int, hkIntVector const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkFindUniquePositionsUtil::Entry>(hkFindUniquePositionsUtil::Entry *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkIntVector>(hkIntVector *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkVector4d>(hkVector4d *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkcdPlanarGeometryPredicates::Orientation>(hkcdPlanarGeometryPredicates::Orientation *, int, hkTrait::TraitBool<0>);
template hkcdPlanarGeometryPrimitives::Plane const * hkAddByteOffsetConst<hkcdPlanarGeometryPrimitives::Plane>(hkcdPlanarGeometryPrimitives::Plane const *, __int64);
template hkcdPlanarGeometryPredicates::Orientation * hkAllocateStack<hkcdPlanarGeometryPredicates::Orientation>(int, char const *);
template void hkDeallocateStack<hkcdPlanarGeometryPredicates::Orientation>(hkcdPlanarGeometryPredicates::Orientation *, int);
template hkArray<hkFindUniquePositionsUtil::Entry, hkContainerHeapAllocator>::hkArray<hkFindUniquePositionsUtil::Entry, hkContainerHeapAllocator>();
template hkArray<hkIntVector, hkContainerHeapAllocator>::hkArray<hkIntVector, hkContainerHeapAllocator>();
template hkArray<hkVector4d, hkContainerHeapAllocator>::hkArray<hkVector4d, hkContainerHeapAllocator>();
template hkArray<hkcdPlanarGeometryPredicates::Orientation, hkContainerHeapAllocator>::hkArray(hkcdPlanarGeometryPredicates::Orientation *, int, int);
template hkArrayBase<hkFindUniquePositionsUtil::Entry>::hkArrayBase<hkFindUniquePositionsUtil::Entry>();
template hkArrayBase<hkIntVector>::hkArrayBase<hkIntVector>();
template hkArrayBase<hkVector4d>::hkArrayBase<hkVector4d>();
template hkArrayBase<hkcdPlanarGeometryPredicates::Orientation>::hkArrayBase(hkcdPlanarGeometryPredicates::Orientation *, int, int);
template hkFixedArray<hkcdPlanarGeometryPredicates::Orientation>::hkFixedArray<hkcdPlanarGeometryPredicates::Orientation>();
template hkInplaceArray<hkcdPlanarGeometryPredicates::Orientation, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkLocalBuffer<hkcdPlanarGeometryPredicates::Orientation>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkcdPlanarGeometryPredicates::Orientation *>::hkPadSpu<hkcdPlanarGeometryPredicates::Orientation *>();
template hkPointerMap<unsigned int, int, hkContainerHeapAllocator>::hkPointerMap<unsigned int, int, hkContainerHeapAllocator>();
template hkArray<hkFindUniquePositionsUtil::Entry, hkContainerHeapAllocator>::~hkArray<hkFindUniquePositionsUtil::Entry, hkContainerHeapAllocator>();
template hkArray<hkIntVector, hkContainerHeapAllocator>::~hkArray<hkIntVector, hkContainerHeapAllocator>();
template hkArray<hkVector4d, hkContainerHeapAllocator>::~hkArray<hkVector4d, hkContainerHeapAllocator>();
template hkArray<hkcdPlanarGeometryPredicates::Orientation, hkContainerHeapAllocator>::~hkArray<hkcdPlanarGeometryPredicates::Orientation, hkContainerHeapAllocator>();
template hkArrayBase<hkFindUniquePositionsUtil::Entry>::~hkArrayBase<hkFindUniquePositionsUtil::Entry>();
template hkArrayBase<hkIntVector>::~hkArrayBase<hkIntVector>();
template hkArrayBase<hkVector4d>::~hkArrayBase<hkVector4d>();
template hkArrayBase<hkcdPlanarGeometryPredicates::Orientation>::~hkArrayBase<hkcdPlanarGeometryPredicates::Orientation>();
template hkInplaceArray<hkcdPlanarGeometryPredicates::Orientation, 128, hkContainerHeapAllocator>::~hkInplaceArray<hkcdPlanarGeometryPredicates::Orientation, 128, hkContainerHeapAllocator>();
template hkLocalBuffer<hkcdPlanarGeometryPredicates::Orientation>::~hkLocalBuffer<hkcdPlanarGeometryPredicates::Orientation>();
template hkPointerMap<unsigned int, int, hkContainerHeapAllocator>::~hkPointerMap<unsigned int, int, hkContainerHeapAllocator>();
template void * hkcdPlanarGeometryPredicates::OrientationCacheBase<12>::operator new(unsigned __int64);
template void hkPadSpu<hkcdPlanarGeometryPredicates::Orientation *>::operator=(hkcdPlanarGeometryPredicates::Orientation *);
template hkcdPlanarGeometryPrimitives::Plane const & hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::operator[](int) const;
template hkIntVector & hkArrayBase<hkIntVector>::operator[](int);
template hkVector4d & hkArrayBase<hkVector4d>::operator[](int);
template hkcdPlanarGeometryPredicates::Orientation & hkArrayBase<hkcdPlanarGeometryPredicates::Orientation>::operator[](int);
template hkcdPlanarGeometryPredicates::Orientation & hkFixedArray<hkcdPlanarGeometryPredicates::Orientation>::operator[](int);
template hkPadSpu<hkcdPlanarGeometryPredicates::Orientation *>::operator hkcdPlanarGeometryPredicates::Orientation *() const;
template void hkArrayBase<hkFindUniquePositionsUtil::Entry>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkIntVector>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkVector4d>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdPlanarGeometryPredicates::Orientation>::_clearAndDeallocate(hkMemoryAllocator &);
template hkVector4d & hkArrayBase<hkVector4d>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::_pushBack(hkMemoryAllocator &, hkcdPlanarGeometryPrimitives::Plane const &);
template hkResult hkArrayBase<hkIntVector>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkVector4d>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdPlanarGeometryPredicates::Orientation>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkIntVector>::_setSize(hkMemoryAllocator &, int, hkIntVector const &);
template void hkArrayBase<hkVector4d>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkcdPlanarGeometryPredicates::Orientation>::_setSize(hkMemoryAllocator &, int);
template hkVector4d * hkArrayBase<hkVector4d>::begin();
template hkVector4d const * hkArrayBase<hkVector4d>::begin() const;
template void hkArrayBase<hkFindUniquePositionsUtil::Entry>::clear();
template void hkArrayBase<hkIntVector>::clear();
template void hkArrayBase<hkVector4d>::clear();
template void hkArrayBase<hkcdPlanarGeometryPredicates::Orientation>::clear();
template void hkArray<hkFindUniquePositionsUtil::Entry, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkIntVector, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkVector4d, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkcdPlanarGeometryPredicates::Orientation, hkContainerHeapAllocator>::clearAndDeallocate();
template hkVector4d & hkArray<hkVector4d, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkFindUniquePositionsUtil::Entry>::getCapacity() const;
template int hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::getCapacity() const;
template int hkArrayBase<hkIntVector>::getCapacity() const;
template int hkArrayBase<hkVector4d>::getCapacity() const;
template int hkArrayBase<hkcdPlanarGeometryPredicates::Orientation>::getCapacity() const;
template int hkArrayBase<hkVector4d>::getSize() const;
template void hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::pushBack(hkcdPlanarGeometryPrimitives::Plane const &);
template hkResult hkArray<hkVector4d, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hkIntVector, hkContainerHeapAllocator>::setSize(int, hkIntVector const &);
template void hkArray<hkVector4d, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkcdPlanarGeometryPredicates::Orientation, hkContainerHeapAllocator>::setSize(int);
template hkcdPlanarGeometryPredicates::Orientation * hkPadSpu<hkcdPlanarGeometryPredicates::Orientation *>::val() const;
