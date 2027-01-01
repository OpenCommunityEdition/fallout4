// The inline functions and templates of headers that the original's compiler wrote out for hkpCompressedMeshShapeBuilder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkMatrix4f;
class __declspec(dllexport) hkVector4fComparison;
#endif

#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasedefs.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasedefs.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_hkToIntFast)(const float) = &hkMath::hkToIntFast;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template int * hkMemoryAllocator::_bufAlloc<int>(int &);
template hkGeometry::Triangle * hkMemoryAllocator::_bufAlloc<hkGeometry::Triangle>(int &);
template void hkMemoryAllocator::_bufFree<hkGeometry::Triangle>(void *, int);
template void hkArrayUtil::constructWithArray<hkGeometry::Triangle>(hkGeometry::Triangle *, int, hkGeometry::Triangle const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkGeometry::Triangle>(hkGeometry::Triangle *, int, hkGeometry::Triangle const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkQsTransformf>(hkQsTransformf *, int, hkQsTransformf const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkgpIndexedMesh::EdgeMatch>(hkgpIndexedMesh::EdgeMatch *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpIndexedMesh::SetInfos>(hkgpIndexedMesh::SetInfos *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<int, hkContainerHeapAllocator>>(hkArray<int, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>(hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template int hkVector4f::getIndexOfMaxAbsComponent<3>() const;
template int hkVector4f::getIndexOfMaxComponent<3>() const;
template void hkVector4f::setHorizontalMax<3>(hkVector4f const &);
template hkArray<int, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::hkArrayBase();
template hkDebugOnlyMember<hkGeometry>::hkDebugOnlyMember();
template hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::~HashTable();
template hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::~List();
template hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::~List();
template hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::~PoolAllocator();
template hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::~PoolAllocator();
template hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkgpIndexedMesh::SetInfos, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkgpIndexedMesh::EdgeMatch>::~hkArrayBase();
template hkArrayBase<hkgpIndexedMesh::SetInfos>::~hkArrayBase();
template hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::~hkArrayBase();
template hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::~hkArrayBase();
template hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::~hkPointerMap();
template hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::~hkgpAbstractMesh();
template void hkArrayBase<int>::operator delete(void *, unsigned __int64);
template void hkArrayBase<hkgpIndexedMesh::EdgeMatch>::operator delete(void *, unsigned __int64);
template void hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template hkArray<hkGeometry::Triangle, hkContainerHeapAllocator> & hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::operator=(hkArray<hkGeometry::Triangle, hkContainerHeapAllocator> const &);
template hkArray<int, hkContainerHeapAllocator> & hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::operator[](int);
template hkQsTransformf const & hkArrayBase<hkQsTransformf>::operator[](int) const;
template void hkArrayBase<hkGeometry::Triangle>::_append(hkMemoryAllocator &, hkGeometry::Triangle const *, int);
template void hkArrayBase<hkgpIndexedMesh::EdgeMatch>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkgpIndexedMesh::SetInfos>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkGeometry::Triangle>::_pushBack(hkMemoryAllocator &, hkGeometry::Triangle const &);
template void hkArrayBase<hkQsTransformf>::_pushBack(hkMemoryAllocator &, hkQsTransformf const &);
template void hkArrayBase<int>::_setDataUnchecked(int *, int, int);
template void hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::append(hkGeometry::Triangle const *, int);
template hkGeometry::Triangle * hkArrayBase<hkGeometry::Triangle>::begin();
template hkGeometry::Triangle const * hkArrayBase<hkGeometry::Triangle>::begin() const;
template hkQsTransformf const * hkArrayBase<hkQsTransformf>::begin() const;
template void hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::clear();
template void hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::clear();
template void hkArrayBase<hkgpIndexedMesh::EdgeMatch>::clear();
template void hkArrayBase<hkgpIndexedMesh::SetInfos>::clear();
template void hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::clear();
template void hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::clear();
template void hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkgpIndexedMesh::SetInfos, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkGeometry::Triangle>::copy(hkGeometry::Triangle *, hkGeometry::Triangle const *, int);
template hkArrayBase<hkGeometry::Triangle> & hkArrayBase<hkGeometry::Triangle>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkGeometry::Triangle> const &, hkTrait::TraitBool<1>);
template int hkArrayBase<hkgpIndexedMesh::EdgeMatch>::getCapacity() const;
template int hkArrayBase<hkgpIndexedMesh::SetInfos>::getCapacity() const;
template int hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::getCapacity() const;
template int hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::getCapacity() const;
template int hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::getSize() const;
template int hkArrayBase<hkQsTransformf>::getSize() const;
template bool hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::needRelease() const;
template bool hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::needRelease() const;
template hkgpIndexedMeshDefinitions::Triangle *& hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::BaseTriangle, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::Item::next();
template hkgpIndexedMeshDefinitions::Vertex *& hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item::next();
template hkgpIndexedMeshDefinitions::Triangle *& hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::BaseTriangle, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::Item::prev();
template hkgpIndexedMeshDefinitions::Vertex *& hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item::prev();
template void hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::pushBack(hkGeometry::Triangle const &);
template void hkArray<hkQsTransformf, hkContainerHeapAllocator>::pushBack(hkQsTransformf const &);
template void hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::release(hkgpIndexedMeshDefinitions::Triangle *);
template void hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::release(hkgpIndexedMeshDefinitions::Vertex *);
template void hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::release(hkgpIndexedMeshDefinitions::Triangle *);
template void hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::release(hkgpIndexedMeshDefinitions::Vertex *);
template void hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::releasePool(hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::Pool *);
template void hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::releasePool(hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::Pool *);
template void hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::reset();
template void hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::reset();
template void hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::reset();
#endif
