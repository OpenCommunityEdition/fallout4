// The inline functions and templates of headers that the original's compiler wrote out for hclExtendedUserSetupMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclExtendedUserSetupMesh;
class __declspec(dllexport) hclExtendedUserSetupMeshSection;

#include "havok/cloth/setup/setupmesh/extendeduser/hclextendedusersetupmesh.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::constructWithCopy<hclExtendedUserSetupMeshSection *>(hclExtendedUserSetupMeshSection **, int, hclExtendedUserSetupMeshSection *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkGeometryMatchingUtils::Geometry>(hkGeometryMatchingUtils::Geometry *, int, hkGeometryMatchingUtils::Geometry const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkGeometry>(hkGeometry *, int, hkGeometry const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclExtendedUserSetupMeshSection *>(hclExtendedUserSetupMeshSection **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkGeometryMatchingUtils::Geometry>(hkGeometryMatchingUtils::Geometry *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkGeometryMatchingUtils::TriangleMap::Hit>(hkGeometryMatchingUtils::TriangleMap::Hit *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkGeometryMatchingUtils::FullMap::VertexTriangleEntry>(hkGeometryMatchingUtils::FullMap::VertexTriangleEntry *, int, hkTrait::TraitBool<0>);
template hkGeometryMatchingUtils::Geometry const * hkAddByteOffsetConst<hkGeometryMatchingUtils::Geometry>(hkGeometryMatchingUtils::Geometry const *, __int64);
template hkGeometry const * hkAddByteOffsetConst<hkGeometry>(hkGeometry const *, __int64);
template hkArray<hclExtendedUserSetupMeshSection *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkGeometryMatchingUtils::Geometry, hkContainerHeapAllocator>::hkArray();
template hkArray<hkGeometryMatchingUtils::TriangleMap::Hit, hkContainerHeapAllocator>::hkArray(hkGeometryMatchingUtils::TriangleMap::Hit *, int, int);
template hkArray<hkGeometryMatchingUtils::FullMap::VertexTriangleEntry, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclExtendedUserSetupMeshSection *>::hkArrayBase();
template hkArrayBase<hkGeometryMatchingUtils::Geometry>::hkArrayBase();
template hkArrayBase<hkGeometryMatchingUtils::TriangleMap::Hit>::hkArrayBase(hkGeometryMatchingUtils::TriangleMap::Hit *, int, int);
template hkArrayBase<hkGeometryMatchingUtils::FullMap::VertexTriangleEntry>::hkArrayBase();
template hkInplaceArray<unsigned int, 16, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkGeometryMatchingUtils::TriangleMap::Hit, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkArray<hclExtendedUserSetupMeshSection *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkGeometryMatchingUtils::Geometry, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkGeometryMatchingUtils::TriangleMap::Hit, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkGeometryMatchingUtils::FullMap::VertexTriangleEntry, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclExtendedUserSetupMeshSection *>::~hkArrayBase();
template hkArrayBase<hkGeometryMatchingUtils::Geometry>::~hkArrayBase();
template hkArrayBase<hkGeometryMatchingUtils::TriangleMap::Hit>::~hkArrayBase();
template hkArrayBase<hkGeometryMatchingUtils::FullMap::VertexTriangleEntry>::~hkArrayBase();
template hkInplaceArray<unsigned int, 16, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hkGeometryMatchingUtils::TriangleMap::Hit, 128, hkContainerHeapAllocator>::~hkInplaceArray();
template hclExtendedUserSetupMeshSection *& hkArrayBase<hclExtendedUserSetupMeshSection *>::operator[](int);
template hclExtendedUserSetupMeshSection *const & hkArrayBase<hclExtendedUserSetupMeshSection *>::operator[](int) const;
template hkGeometryMatchingUtils::Geometry & hkArrayBase<hkGeometryMatchingUtils::Geometry>::operator[](int);
template hkGeometryMatchingUtils::Geometry const & hkArrayBase<hkGeometryMatchingUtils::Geometry>::operator[](int) const;
template hkGeometryMatchingUtils::TriangleMap::Hit & hkArrayBase<hkGeometryMatchingUtils::TriangleMap::Hit>::operator[](int);
template hkGeometryMatchingUtils::TriangleMap::Hit const & hkArrayBase<hkGeometryMatchingUtils::TriangleMap::Hit>::operator[](int) const;
template hkGeometryMatchingUtils::FullMap::VertexTriangleEntry const & hkArrayBase<hkGeometryMatchingUtils::FullMap::VertexTriangleEntry>::operator[](int) const;
template void hkArrayBase<hclExtendedUserSetupMeshSection *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkGeometryMatchingUtils::Geometry>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkGeometryMatchingUtils::TriangleMap::Hit>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkGeometryMatchingUtils::FullMap::VertexTriangleEntry>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclExtendedUserSetupMeshSection *>::_pushBack(hkMemoryAllocator &, hclExtendedUserSetupMeshSection *const &);
template void hkArrayBase<hkGeometryMatchingUtils::Geometry>::_pushBack(hkMemoryAllocator &, hkGeometryMatchingUtils::Geometry const &);
template void hkArrayBase<hkGeometry>::_pushBack(hkMemoryAllocator &, hkGeometry const &);
template void hkArrayBase<hclExtendedUserSetupMeshSection *>::clear();
template void hkArrayBase<hkGeometryMatchingUtils::Geometry>::clear();
template void hkArrayBase<hkGeometryMatchingUtils::TriangleMap::Hit>::clear();
template void hkArrayBase<hkGeometryMatchingUtils::FullMap::VertexTriangleEntry>::clear();
template void hkArray<hclExtendedUserSetupMeshSection *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkGeometryMatchingUtils::Geometry, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkGeometryMatchingUtils::TriangleMap::Hit, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkGeometryMatchingUtils::FullMap::VertexTriangleEntry, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hclExtendedUserSetupMeshSection *>::getCapacity() const;
template int hkArrayBase<hkGeometryMatchingUtils::Geometry>::getCapacity() const;
template int hkArrayBase<hkGeometryMatchingUtils::TriangleMap::Hit>::getCapacity() const;
template int hkArrayBase<hkGeometryMatchingUtils::FullMap::VertexTriangleEntry>::getCapacity() const;
template int hkArrayBase<hclExtendedUserSetupMeshSection *>::getSize() const;
template int hkArrayBase<hkGeometryMatchingUtils::Geometry>::getSize() const;
template int hkArrayBase<hkGeometryMatchingUtils::TriangleMap::Hit>::getSize() const;
template void hkArray<hclExtendedUserSetupMeshSection *, hkContainerHeapAllocator>::pushBack(hclExtendedUserSetupMeshSection *const &);
template void hkArray<hkGeometryMatchingUtils::Geometry, hkContainerHeapAllocator>::pushBack(hkGeometryMatchingUtils::Geometry const &);
template void hkArray<hkGeometry, hkContainerHeapAllocator>::pushBack(hkGeometry const &);
