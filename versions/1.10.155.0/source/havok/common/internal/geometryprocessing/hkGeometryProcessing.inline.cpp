// The inline functions and templates of headers that the original's compiler wrote out for hkGeometryProcessing.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template unsigned int hkVector4fComparison::anyIsSet<1>() const;
template void hkArrayUtil::construct<hkGeometryProcessing::SurfaceSampler::Element>(hkGeometryProcessing::SurfaceSampler::Element *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkgpIndexedMesh::EdgeMatch>(hkgpIndexedMesh::EdgeMatch *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkGeometryProcessing::SurfaceSampler::Element>(hkGeometryProcessing::SurfaceSampler::Element *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkgpIndexedMesh::SetInfos>(hkgpIndexedMesh::SetInfos *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>(hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template hkSimdFloat32 const hkSimdFloat32::getConstant<51>();
template unsigned __int64 * hkAllocateStack<unsigned __int64>(int, char const *);
template void hkDeallocateStack<unsigned __int64>(unsigned __int64 *, int);
template void hkAlgorithm::swap<hkGeometryProcessing::IsoVertex>(hkGeometryProcessing::IsoVertex &, hkGeometryProcessing::IsoVertex &);
template hkLocalArray<unsigned __int64>::hkLocalArray(int);
template hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::~hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>();
template hkArray<hkgpIndexedMesh::SetInfos, hkContainerHeapAllocator>::~hkArray<hkgpIndexedMesh::SetInfos, hkContainerHeapAllocator>();
template hkArray<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>, hkContainerHeapAllocator>();
template hkArrayBase<hkgpIndexedMesh::EdgeMatch>::~hkArrayBase<hkgpIndexedMesh::EdgeMatch>();
template hkArrayBase<hkgpIndexedMesh::SetInfos>::~hkArrayBase<hkgpIndexedMesh::SetInfos>();
template hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::~hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>();
template hkLocalArray<unsigned __int64>::~hkLocalArray<unsigned __int64>();
template hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::~hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>();
template void hkArrayBase<hkgpIndexedMesh::EdgeMatch>::operator delete(void *, unsigned __int64);
template void hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template hkGeometryProcessing::SurfaceSampler::Element const & hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::operator[](int) const;
template hkSimdFloat32 const & hkArrayBase<hkSimdFloat32>::operator[](int) const;
template void hkArrayBase<hkgpIndexedMesh::EdgeMatch>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkgpIndexedMesh::SetInfos>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkGeometry::Triangle * hkArrayBase<hkGeometry::Triangle>::_expandBy(hkMemoryAllocator &, int);
template hkGeometryProcessing::SurfaceSampler::Element & hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::_expandOne(hkMemoryAllocator &);
template hkResult hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::_reserve(hkMemoryAllocator &, int);
template hkSimdFloat32 * hkArrayBase<hkSimdFloat32>::begin();
template void hkArrayBase<hkgpIndexedMesh::EdgeMatch>::clear();
template void hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::clear();
template void hkArrayBase<hkgpIndexedMesh::SetInfos>::clear();
template void hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::clear();
template void hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkgpIndexedMesh::SetInfos, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template hkGeometry::Triangle * hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::expandBy(int);
template hkGeometryProcessing::SurfaceSampler::Element & hkArray<hkGeometryProcessing::SurfaceSampler::Element, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkgpIndexedMesh::EdgeMatch>::getCapacity() const;
template int hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::getCapacity() const;
template int hkArrayBase<hkgpIndexedMesh::SetInfos>::getCapacity() const;
template int hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::getCapacity() const;
template int hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::getSize() const;
template hkResult hkArray<hkGeometryProcessing::SurfaceSampler::Element, hkContainerHeapAllocator>::reserve(int);
template hkBool hkLocalArray<unsigned __int64>::wasReallocated() const;
