// The inline functions and templates of headers that the original's compiler wrote out for hkpCompressedMeshShapeBuilder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpCompressedMeshShape;
class __declspec(dllexport) hkMatrix4f;
class __declspec(dllexport) hkVector4fComparison;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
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
#include "havok/physics2012/collide/shape/compound/collection/mesh/hkpnamedmeshmaterial.h"
#include "havok/physics2012/collide/shape/deprecated/compressedmesh/hkpcompressedmeshshape.h"
#include "havok/physics2012/collide/shape/deprecated/compressedmesh/hkpcompressedmeshshapebuilder.h"
#include "havok/physics2012/collide/util/hkptriangleutil.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasedefs.h"
#include "havok/source/common/base/types/hkbasetypes.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_hkToIntFast)(const float) = &hkMath::hkToIntFast;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template int * hkMemoryAllocator::_bufAlloc<int>(int &);
template hkGeometry::Triangle * hkMemoryAllocator::_bufAlloc<hkGeometry::Triangle>(int &);
template void hkMemoryAllocator::_bufFree<hkGeometry::Triangle>(void *, int);
template void hkArrayUtil::constructWithArray<hkGeometry::Triangle>(hkGeometry::Triangle *, int, hkGeometry::Triangle const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithArray<hkpCompressedMeshShapeBuilder::TriangleMapping>(hkpCompressedMeshShapeBuilder::TriangleMapping *, int, hkpCompressedMeshShapeBuilder::TriangleMapping const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkpCompressedMeshShape::BigTriangle>(hkpCompressedMeshShape::BigTriangle *, int, hkpCompressedMeshShape::BigTriangle const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkpCompressedMeshShapeBuilder::Subpart>(hkpCompressedMeshShapeBuilder::Subpart *, int, hkpCompressedMeshShapeBuilder::Subpart const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkGeometry::Triangle>(hkGeometry::Triangle *, int, hkGeometry::Triangle const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkpCompressedMeshShapeBuilder::TriangleMapping>(hkpCompressedMeshShapeBuilder::TriangleMapping *, int, hkpCompressedMeshShapeBuilder::TriangleMapping const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkQsTransformf>(hkQsTransformf *, int, hkQsTransformf const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkgpIndexedMesh::EdgeMatch>(hkgpIndexedMesh::EdgeMatch *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkTjunctionDetector::ProximityInfo>(hkTjunctionDetector::ProximityInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpIndexedMesh::SetInfos>(hkgpIndexedMesh::SetInfos *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkpCompressedMeshShapeBuilder::Subpart>(hkpCompressedMeshShapeBuilder::Subpart *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkpCompressedMeshShapeBuilder::TriangleMapping>(hkpCompressedMeshShapeBuilder::TriangleMapping *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<int, hkContainerHeapAllocator>>(hkArray<int, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>(hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template int hkVector4f::getIndexOfMaxAbsComponent<3>() const;
template int hkVector4f::getIndexOfMaxComponent<3>() const;
template hkpCompressedMeshShape::BigTriangle const * hkAddByteOffsetConst<hkpCompressedMeshShape::BigTriangle>(hkpCompressedMeshShape::BigTriangle const *, __int64);
template hkpCompressedMeshShape::ConvexPiece const * hkAddByteOffsetConst<hkpCompressedMeshShape::ConvexPiece>(hkpCompressedMeshShape::ConvexPiece const *, __int64);
template hkpCompressedMeshShapeBuilder::Subpart const * hkAddByteOffsetConst<hkpCompressedMeshShapeBuilder::Subpart>(hkpCompressedMeshShapeBuilder::Subpart const *, __int64);
template hkpCompressedMeshShapeBuilder::TriangleMapping const * hkAddByteOffsetConst<hkpCompressedMeshShapeBuilder::TriangleMapping>(hkpCompressedMeshShapeBuilder::TriangleMapping const *, __int64);
template hkpCompressedMeshShape::Chunk const * hkAddByteOffsetConst<hkpCompressedMeshShape::Chunk>(hkpCompressedMeshShape::Chunk const *, __int64);
template void hkVector4f::setHorizontalMax<3>(hkVector4f const &);
template hkArray<int, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkTjunctionDetector::ProximityInfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hkpCompressedMeshShapeBuilder::Subpart, hkContainerHeapAllocator>::hkArray();
template hkArray<hkpCompressedMeshShapeBuilder::TriangleMapping, hkContainerHeapAllocator>::hkArray();
template hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkTjunctionDetector::ProximityInfo>::hkArrayBase();
template hkArrayBase<hkpCompressedMeshShapeBuilder::Subpart>::hkArrayBase();
template hkArrayBase<hkpCompressedMeshShapeBuilder::TriangleMapping>::hkArrayBase();
template hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::hkArrayBase();
template hkDebugOnlyMember<hkGeometry>::hkDebugOnlyMember();
template hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::~HashTable();
template hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::~List();
template hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::~List();
template hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::~PoolAllocator();
template hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::~PoolAllocator();
template hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkTjunctionDetector::ProximityInfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkgpIndexedMesh::SetInfos, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkpCompressedMeshShapeBuilder::Subpart, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkpCompressedMeshShapeBuilder::TriangleMapping, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkgpIndexedMesh::EdgeMatch>::~hkArrayBase();
template hkArrayBase<hkTjunctionDetector::ProximityInfo>::~hkArrayBase();
template hkArrayBase<hkgpIndexedMesh::SetInfos>::~hkArrayBase();
template hkArrayBase<hkpCompressedMeshShapeBuilder::Subpart>::~hkArrayBase();
template hkArrayBase<hkpCompressedMeshShapeBuilder::TriangleMapping>::~hkArrayBase();
template hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::~hkArrayBase();
template hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::~hkArrayBase();
template hkDebugOnlyMember<hkGeometry>::~hkDebugOnlyMember();
template hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::~hkPointerMap();
template hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::~hkgpAbstractMesh();
template void hkArrayBase<int>::operator delete(void *, unsigned __int64);
template void hkArrayBase<hkgpIndexedMesh::EdgeMatch>::operator delete(void *, unsigned __int64);
template void hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template hkArray<hkGeometry::Triangle, hkContainerHeapAllocator> & hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::operator=(hkArray<hkGeometry::Triangle, hkContainerHeapAllocator> const &);
template hkArray<hkpCompressedMeshShapeBuilder::TriangleMapping, hkContainerHeapAllocator> & hkArray<hkpCompressedMeshShapeBuilder::TriangleMapping, hkContainerHeapAllocator>::operator=(hkArray<hkpCompressedMeshShapeBuilder::TriangleMapping, hkContainerHeapAllocator> const &);
template void hkEnum<hkpCompressedMeshShape::MaterialType, unsigned char>::operator=(hkpCompressedMeshShape::MaterialType);
template hkBool hkEnum<hkpCompressedMeshShape::MaterialType, unsigned char>::operator==(hkpCompressedMeshShape::MaterialType) const;
template hkpCompressedMeshShape::BigTriangle & hkArrayBase<hkpCompressedMeshShape::BigTriangle>::operator[](int);
template hkpCompressedMeshShape::ConvexPiece & hkArrayBase<hkpCompressedMeshShape::ConvexPiece>::operator[](int);
template hkpCompressedMeshShape::ConvexPiece const & hkArrayBase<hkpCompressedMeshShape::ConvexPiece>::operator[](int) const;
template hkTjunctionDetector::ProximityInfo & hkArrayBase<hkTjunctionDetector::ProximityInfo>::operator[](int);
template hkpCompressedMeshShapeBuilder::Subpart & hkArrayBase<hkpCompressedMeshShapeBuilder::Subpart>::operator[](int);
template hkpCompressedMeshShapeBuilder::TriangleMapping & hkArrayBase<hkpCompressedMeshShapeBuilder::TriangleMapping>::operator[](int);
template hkArray<int, hkContainerHeapAllocator> & hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::operator[](int);
template hkpCompressedMeshShape::Chunk & hkArrayBase<hkpCompressedMeshShape::Chunk>::operator[](int);
template hkQsTransformf const & hkArrayBase<hkQsTransformf>::operator[](int) const;
template void hkArrayBase<hkGeometry::Triangle>::_append(hkMemoryAllocator &, hkGeometry::Triangle const *, int);
template void hkArrayBase<hkpCompressedMeshShapeBuilder::TriangleMapping>::_append(hkMemoryAllocator &, hkpCompressedMeshShapeBuilder::TriangleMapping const *, int);
template void hkArrayBase<hkgpIndexedMesh::EdgeMatch>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTjunctionDetector::ProximityInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkgpIndexedMesh::SetInfos>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpCompressedMeshShapeBuilder::Subpart>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpCompressedMeshShapeBuilder::TriangleMapping>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpCompressedMeshShape::BigTriangle>::_pushBack(hkMemoryAllocator &, hkpCompressedMeshShape::BigTriangle const &);
template void hkArrayBase<hkpCompressedMeshShape::ConvexPiece>::_pushBack(hkMemoryAllocator &, hkpCompressedMeshShape::ConvexPiece const &);
template void hkArrayBase<hkpCompressedMeshShapeBuilder::Subpart>::_pushBack(hkMemoryAllocator &, hkpCompressedMeshShapeBuilder::Subpart const &);
template void hkArrayBase<hkGeometry::Triangle>::_pushBack(hkMemoryAllocator &, hkGeometry::Triangle const &);
template void hkArrayBase<hkpCompressedMeshShapeBuilder::TriangleMapping>::_pushBack(hkMemoryAllocator &, hkpCompressedMeshShapeBuilder::TriangleMapping const &);
template void hkArrayBase<hkpCompressedMeshShape::Chunk>::_pushBack(hkMemoryAllocator &, hkpCompressedMeshShape::Chunk const &);
template void hkArrayBase<hkQsTransformf>::_pushBack(hkMemoryAllocator &, hkQsTransformf const &);
template hkResult hkArrayBase<hkpCompressedMeshShape::BigTriangle>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkpCompressedMeshShapeBuilder::TriangleMapping>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<int>::_setDataUnchecked(int *, int, int);
template void hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::append(hkGeometry::Triangle const *, int);
template void hkArray<hkpCompressedMeshShapeBuilder::TriangleMapping, hkContainerHeapAllocator>::append(hkpCompressedMeshShapeBuilder::TriangleMapping const *, int);
template hkpCompressedMeshShape::BigTriangle const * hkArrayBase<hkpCompressedMeshShape::BigTriangle>::begin() const;
template hkGeometry::Triangle * hkArrayBase<hkGeometry::Triangle>::begin();
template hkGeometry::Triangle const * hkArrayBase<hkGeometry::Triangle>::begin() const;
template hkpCompressedMeshShapeBuilder::TriangleMapping * hkArrayBase<hkpCompressedMeshShapeBuilder::TriangleMapping>::begin();
template hkQsTransformf const * hkArrayBase<hkQsTransformf>::begin() const;
template void hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::clear();
template void hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::clear();
template void hkArrayBase<hkgpIndexedMesh::EdgeMatch>::clear();
template void hkArrayBase<hkTjunctionDetector::ProximityInfo>::clear();
template void hkArrayBase<hkgpIndexedMesh::SetInfos>::clear();
template void hkArrayBase<hkpCompressedMeshShapeBuilder::Subpart>::clear();
template void hkArrayBase<hkpCompressedMeshShapeBuilder::TriangleMapping>::clear();
template void hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::clear();
template void hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::clear();
template void hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkTjunctionDetector::ProximityInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkgpIndexedMesh::SetInfos, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpCompressedMeshShapeBuilder::Subpart, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpCompressedMeshShapeBuilder::TriangleMapping, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkGeometry::Triangle>::copy(hkGeometry::Triangle *, hkGeometry::Triangle const *, int);
template void hkArrayBase<hkpCompressedMeshShapeBuilder::TriangleMapping>::copy(hkpCompressedMeshShapeBuilder::TriangleMapping *, hkpCompressedMeshShapeBuilder::TriangleMapping const *, int);
template hkArrayBase<hkGeometry::Triangle> & hkArrayBase<hkGeometry::Triangle>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkGeometry::Triangle> const &, hkTrait::TraitBool<1>);
template hkArrayBase<hkpCompressedMeshShapeBuilder::TriangleMapping> & hkArrayBase<hkpCompressedMeshShapeBuilder::TriangleMapping>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkpCompressedMeshShapeBuilder::TriangleMapping> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<hkpCompressedMeshShape::BigTriangle>::getCapacity() const;
template int hkArrayBase<hkpCompressedMeshShape::ConvexPiece>::getCapacity() const;
template int hkArrayBase<hkgpIndexedMesh::EdgeMatch>::getCapacity() const;
template int hkArrayBase<hkTjunctionDetector::ProximityInfo>::getCapacity() const;
template int hkArrayBase<hkgpIndexedMesh::SetInfos>::getCapacity() const;
template int hkArrayBase<hkpCompressedMeshShapeBuilder::Subpart>::getCapacity() const;
template int hkArrayBase<hkpCompressedMeshShapeBuilder::TriangleMapping>::getCapacity() const;
template int hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::getCapacity() const;
template int hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::getCapacity() const;
template int hkArrayBase<hkpCompressedMeshShape::Chunk>::getCapacity() const;
template int hkArrayBase<hkTjunctionDetector::ProximityInfo>::getSize() const;
template int hkArrayBase<hkpCompressedMeshShapeBuilder::Subpart>::getSize() const;
template int hkArrayBase<hkpCompressedMeshShapeBuilder::TriangleMapping>::getSize() const;
template int hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::getSize() const;
template int hkArrayBase<hkQsTransformf>::getSize() const;
template bool hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::needRelease() const;
template bool hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::needRelease() const;
template hkgpIndexedMeshDefinitions::Triangle *& hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::BaseTriangle, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::Item::next();
template hkgpIndexedMeshDefinitions::Vertex *& hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item::next();
template hkgpIndexedMeshDefinitions::Triangle *& hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::BaseTriangle, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::Item::prev();
template hkgpIndexedMeshDefinitions::Vertex *& hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item::prev();
template void hkArray<hkpCompressedMeshShape::BigTriangle, hkContainerHeapAllocator>::pushBack(hkpCompressedMeshShape::BigTriangle const &);
template void hkArray<hkpCompressedMeshShape::ConvexPiece, hkContainerHeapAllocator>::pushBack(hkpCompressedMeshShape::ConvexPiece const &);
template void hkArray<hkpCompressedMeshShapeBuilder::Subpart, hkContainerHeapAllocator>::pushBack(hkpCompressedMeshShapeBuilder::Subpart const &);
template void hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::pushBack(hkGeometry::Triangle const &);
template void hkArray<hkpCompressedMeshShapeBuilder::TriangleMapping, hkContainerHeapAllocator>::pushBack(hkpCompressedMeshShapeBuilder::TriangleMapping const &);
template void hkArray<hkpCompressedMeshShape::Chunk, hkContainerHeapAllocator>::pushBack(hkpCompressedMeshShape::Chunk const &);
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
template void hkArray<hkpCompressedMeshShapeBuilder::TriangleMapping, hkContainerHeapAllocator>::swap(hkArray<hkpCompressedMeshShapeBuilder::TriangleMapping, hkContainerHeapAllocator> &);
