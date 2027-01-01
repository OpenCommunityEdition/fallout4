// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarGeometryPlanesCollection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/collide/datastructures/planar/predicates/hkcdplanargeometrypredicates.h"
#include "havok/geometry/collide/datastructures/planar/primitives/hkcdplanargeometryprimitives.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::append<hkcdPlanarGeometryPrimitives::Plane>(hkArrayBase<hkcdPlanarGeometryPrimitives::Plane> const &);
template void hkArrayUtil::constructWithArray<hkcdPlanarGeometryPrimitives::Plane>(hkcdPlanarGeometryPrimitives::Plane *, int, hkcdPlanarGeometryPrimitives::Plane const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdPlanarGeometryPrimitives::Plane>(hkcdPlanarGeometryPrimitives::Plane *, int, hkTrait::TraitBool<0>);
template hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>();
template hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>();
template hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::~hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>();
template hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::~hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>();
template void hkcdPlanarGeometryPredicates::OrientationCacheBase<12>::operator delete(void *, unsigned __int64);
template hkcdPlanarGeometryPrimitives::Plane & hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::operator[](int);
template void hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::_append(hkMemoryAllocator &, hkcdPlanarGeometryPrimitives::Plane const *, int);
template void hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::_clearAndDeallocate(hkMemoryAllocator &);
template int * hkArrayBase<int>::_expandAt(hkMemoryAllocator &, int, int);
template void hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::_optimizeCapacity(hkMemoryAllocator &, int, unsigned int);
template hkResult hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::_reserve(hkMemoryAllocator &, int);
template void hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::append(hkcdPlanarGeometryPrimitives::Plane const *, int);
template hkcdPlanarGeometryPrimitives::Plane const * hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::begin() const;
template void hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::clear();
template void hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::clearAndDeallocate();
template int * hkArray<int, hkContainerHeapAllocator>::expandAt(int, int);
template void hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::optimizeCapacity(int, unsigned int);
template hkResult hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator>::swap(hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> &);
