// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarGeometrySimplifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkhandle.h"

template void hkArrayUtil::construct<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>(hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> * hkAllocateStack<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>(int, char const *);
template void hkDeallocateStack<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *, int);
template hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>::hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>();
template hkLocalArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::hkLocalArray(int);
template hkLocalArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::~hkLocalArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>();
template hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> const & hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::operator[](int) const;
template bool hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>::operator<(hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>) const;
template hkResult hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::_setSize(hkMemoryAllocator &, int);
template int hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::getSize() const;
template hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>::invalid();
template hkResult hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator>::setSize(int);
template hkBool hkLocalArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::wasReallocated() const;
