// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarGeometrySimplifier.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkcdConvexCellsTree2D;

#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree2d.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/primitives/hkcdplanargeometryprimitives.h"
#include "havok/geometry/collide/datastructures/planar/utils/hkcdplanargeometrysimplifier.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkhandle.h"

bool (*phkcdPlanarGeometryPrimitives_coplanarPlaneIds)(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>) = &hkcdPlanarGeometryPrimitives::coplanarPlaneIds;
template void hkArrayUtil::construct<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>(hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkndPlanarSimplificationImpl::EdgePolyPair>(hkndPlanarSimplificationImpl::EdgePolyPair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkndPlanarSimplificationImpl::PolyMtlPair>(hkndPlanarSimplificationImpl::PolyMtlPair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkndPlanarSimplificationImpl::EdgePolyPair>(hkndPlanarSimplificationImpl::EdgePolyPair *, int, hkndPlanarSimplificationImpl::EdgePolyPair const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkndPlanarSimplificationImpl::EdgePolyPair>(hkndPlanarSimplificationImpl::EdgePolyPair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkndPlanarSimplificationImpl::PolyMtlPair>(hkndPlanarSimplificationImpl::PolyMtlPair *, int, hkTrait::TraitBool<0>);
template hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> hkcdVertexGeometry::Line::getPlaneId<1>() const;
template hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> hkcdVertexGeometry::Line::getPlaneId<0>() const;
template hkndPlanarSimplificationImpl::EdgePolyPair const * hkAddByteOffsetConst<hkndPlanarSimplificationImpl::EdgePolyPair>(hkndPlanarSimplificationImpl::EdgePolyPair const *, __int64);
template hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> * hkAllocateStack<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>(int, char const *);
template void hkDeallocateStack<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *, int);
template void hkAlgorithm::quickSort<hkndPlanarSimplificationImpl::EdgePolyPair, bool (*)(hkndPlanarSimplificationImpl::EdgePolyPair const &, hkndPlanarSimplificationImpl::EdgePolyPair const &)>(hkndPlanarSimplificationImpl::EdgePolyPair *, int, bool (*)(hkndPlanarSimplificationImpl::EdgePolyPair const &, hkndPlanarSimplificationImpl::EdgePolyPair const &));
template void hkAlgorithm::quickSort<hkndPlanarSimplificationImpl::PolyMtlPair, bool (*)(hkndPlanarSimplificationImpl::PolyMtlPair const &, hkndPlanarSimplificationImpl::PolyMtlPair const &)>(hkndPlanarSimplificationImpl::PolyMtlPair *, int, bool (*)(hkndPlanarSimplificationImpl::PolyMtlPair const &, hkndPlanarSimplificationImpl::PolyMtlPair const &));
template void hkAlgorithm::quickSortRecursive<hkndPlanarSimplificationImpl::EdgePolyPair, bool (*)(hkndPlanarSimplificationImpl::EdgePolyPair const &, hkndPlanarSimplificationImpl::EdgePolyPair const &)>(hkndPlanarSimplificationImpl::EdgePolyPair *, int, int, bool (*)(hkndPlanarSimplificationImpl::EdgePolyPair const &, hkndPlanarSimplificationImpl::EdgePolyPair const &));
template void hkAlgorithm::quickSortRecursive<hkndPlanarSimplificationImpl::PolyMtlPair, bool (*)(hkndPlanarSimplificationImpl::PolyMtlPair const &, hkndPlanarSimplificationImpl::PolyMtlPair const &)>(hkndPlanarSimplificationImpl::PolyMtlPair *, int, int, bool (*)(hkndPlanarSimplificationImpl::PolyMtlPair const &, hkndPlanarSimplificationImpl::PolyMtlPair const &));
template hkArray<hkndPlanarSimplificationImpl::EdgePolyPair, hkContainerHeapAllocator>::hkArray();
template hkArray<hkndPlanarSimplificationImpl::PolyMtlPair, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::hkArrayBase();
template hkArrayBase<hkndPlanarSimplificationImpl::PolyMtlPair>::hkArrayBase();
template hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>::hkHandle();
template hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>::hkHandle();
template hkLocalArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::hkLocalArray(int);
template hkArray<hkndPlanarSimplificationImpl::EdgePolyPair, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkndPlanarSimplificationImpl::PolyMtlPair, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::~hkArrayBase();
template hkArrayBase<hkndPlanarSimplificationImpl::PolyMtlPair>::~hkArrayBase();
template hkLocalArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::~hkLocalArray();
template hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkcdPlanarGeometry>::~hkcdConvexCellsTree();
template bool hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>::operator!=(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>) const;
template hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> const & hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::operator[](int) const;
template hkndPlanarSimplificationImpl::EdgePolyPair & hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::operator[](int);
template hkndPlanarSimplificationImpl::EdgePolyPair const & hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::operator[](int) const;
template hkndPlanarSimplificationImpl::PolyMtlPair & hkArrayBase<hkndPlanarSimplificationImpl::PolyMtlPair>::operator[](int);
template bool hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>::operator<(hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>) const;
template void hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkndPlanarSimplificationImpl::PolyMtlPair>::_clearAndDeallocate(hkMemoryAllocator &);
template hkndPlanarSimplificationImpl::EdgePolyPair & hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::_expandOne(hkMemoryAllocator &);
template hkndPlanarSimplificationImpl::PolyMtlPair & hkArrayBase<hkndPlanarSimplificationImpl::PolyMtlPair>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::_pushBack(hkMemoryAllocator &, hkndPlanarSimplificationImpl::EdgePolyPair const &);
template hkResult hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::_setSize(hkMemoryAllocator &, int);
template hkndPlanarSimplificationImpl::EdgePolyPair * hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::begin();
template hkndPlanarSimplificationImpl::PolyMtlPair * hkArrayBase<hkndPlanarSimplificationImpl::PolyMtlPair>::begin();
template void hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::clear();
template void hkArrayBase<hkndPlanarSimplificationImpl::PolyMtlPair>::clear();
template void hkArray<hkndPlanarSimplificationImpl::EdgePolyPair, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkndPlanarSimplificationImpl::PolyMtlPair, hkContainerHeapAllocator>::clearAndDeallocate();
template hkndPlanarSimplificationImpl::EdgePolyPair & hkArray<hkndPlanarSimplificationImpl::EdgePolyPair, hkContainerHeapAllocator>::expandOne();
template hkndPlanarSimplificationImpl::PolyMtlPair & hkArray<hkndPlanarSimplificationImpl::PolyMtlPair, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::getCapacity() const;
template int hkArrayBase<hkndPlanarSimplificationImpl::PolyMtlPair>::getCapacity() const;
template int hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::getSize() const;
template int hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::getSize() const;
template int hkArrayBase<hkndPlanarSimplificationImpl::PolyMtlPair>::getSize() const;
template hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>::invalid();
template hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant> hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>::invalid();
template bool hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>::isValid() const;
template void hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>::popBack(int);
template void hkArray<hkndPlanarSimplificationImpl::EdgePolyPair, hkContainerHeapAllocator>::pushBack(hkndPlanarSimplificationImpl::EdgePolyPair const &);
template hkResult hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkndPlanarSimplificationImpl::EdgePolyPair, hkContainerHeapAllocator>::setSize(int);
template hkBool hkLocalArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::wasReallocated() const;
