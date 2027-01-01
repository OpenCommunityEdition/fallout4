// The inline functions and templates of headers that the original's compiler wrote out for hkgpIndexedMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkgpIndexedMesh;

#include <new>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.local.h"
#include "havok/common/internal/geometryprocessing/topology/hkgptopology.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template int hkPointerMap<hkgpIndexedMeshDefinitions::Vertex const *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template hkgpIndexedMeshDefinitions::Vertex * hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::LoadCast<hkgpIndexedMeshDefinitions::Vertex *>(unsigned __int64);
template unsigned __int64 hkPointerMap<hkgpIndexedMeshDefinitions::Vertex const *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::StoreCast<hkgpIndexedMeshDefinitions::Vertex *>(hkgpIndexedMeshDefinitions::Vertex *);
template unsigned __int64 hkPointerMap<hkgpIndexedMeshDefinitions::Vertex const *, int, hkContainerHeapAllocator>::StoreCast<hkgpIndexedMeshDefinitions::Vertex const *>(hkgpIndexedMeshDefinitions::Vertex const *);
template unsigned __int64 hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::StoreCast<unsigned __int64>(unsigned __int64);
template void hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>::append<hkgpIndexedMeshDefinitions::Triangle *>(hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *> const &);
template void hkArrayUtil::construct<hkgpIndexedMesh::EdgeMatch>(hkgpIndexedMesh::EdgeMatch *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkgpIndexedMesh::SetInfos>(hkgpIndexedMesh::SetInfos *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>(hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkgpIndexedMeshDefinitions::Triangle *>(hkgpIndexedMeshDefinitions::Triangle **, int, hkgpIndexedMeshDefinitions::Triangle *const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkgpIndexedMeshDefinitions::Triangle *>(hkgpIndexedMeshDefinitions::Triangle **, int, hkgpIndexedMeshDefinitions::Triangle *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkgpIndexedMeshDefinitions::Vertex *>(hkgpIndexedMeshDefinitions::Vertex **, int, hkgpIndexedMeshDefinitions::Vertex *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkgpIndexedMeshDefinitions::Edge>(hkgpIndexedMeshDefinitions::Edge *, int, hkgpIndexedMeshDefinitions::Edge const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpIndexedMeshDefinitions::Triangle *>(hkgpIndexedMeshDefinitions::Triangle **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkgpIndexedMeshDefinitions::Edge>(hkgpIndexedMeshDefinitions::Edge *, int, hkTrait::TraitBool<0>);
template hkgpIndexedMeshDefinitions::Edge const * hkAddByteOffsetConst<hkgpIndexedMeshDefinitions::Edge>(hkgpIndexedMeshDefinitions::Edge const *, __int64);
template unsigned __int64 hkGeometryProcessing::makeSymmetricHash<unsigned __int64, unsigned __int64>(unsigned __int64, unsigned __int64);
template void hkAlgorithm::quickSort<hkgpIndexedMeshDefinitions::Triangle *, hkgpIndexedMesh::SortByAscendingReferences>(hkgpIndexedMeshDefinitions::Triangle **, int, hkgpIndexedMesh::SortByAscendingReferences);
template void hkAlgorithm::quickSort<hkgpIndexedMeshDefinitions::Triangle *, hkgpIndexedMeshInternals::TriangleSortLess>(hkgpIndexedMeshDefinitions::Triangle **, int, hkgpIndexedMeshInternals::TriangleSortLess);
template void hkAlgorithm::quickSortRecursive<hkgpIndexedMeshDefinitions::Triangle *, hkgpIndexedMesh::SortByAscendingReferences>(hkgpIndexedMeshDefinitions::Triangle **, int, int, hkgpIndexedMesh::SortByAscendingReferences);
template hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::Edge();
template hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::HashTable();
template hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::List();
template hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::List();
template hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::PoolAllocator();
template hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::PoolAllocator();
template hkgpAbstractMeshDefinitions::Triangle<hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::BaseTriangle, hkgpIndexedMeshDefinitions::Vertex *>::Triangle();
template hkgpAbstractMeshDefinitions::Vertex<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase>::Vertex();
template hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>::hkArray(hkgpIndexedMeshDefinitions::Triangle **, int, int);
template hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>::hkArray();
template hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::hkArray();
template hkArray<hkgpIndexedMesh::SetInfos, hkContainerHeapAllocator>::hkArray();
template hkArray<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::hkArrayBase(hkgpIndexedMeshDefinitions::Triangle **, int, int);
template hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::hkArrayBase();
template hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::hkArrayBase();
template hkArrayBase<hkgpIndexedMesh::EdgeMatch>::hkArrayBase();
template hkArrayBase<hkgpIndexedMesh::SetInfos>::hkArrayBase();
template hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::hkArrayBase();
template hkInplaceArray<hkgpIndexedMeshDefinitions::Triangle *, 64, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkgpIndexedMeshDefinitions::Triangle *, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkPointerMap<hkgpIndexedMeshDefinitions::Vertex const *, int, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::hkPointerMap();
template hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::hkgpAbstractMesh();
template hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::BaseTriangle, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::Item::Item();
template hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item::Item();
template hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::TriangleIterator::TriangleIterator(hkgpIndexedMeshDefinitions::Triangle *);
template hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::~hkArrayBase();
template hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::~hkArrayBase();
template hkInplaceArray<hkgpIndexedMeshDefinitions::Triangle *, 64, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hkgpIndexedMeshDefinitions::Triangle *, 128, hkContainerHeapAllocator>::~hkInplaceArray();
template hkPointerMap<hkgpIndexedMeshDefinitions::Vertex const *, int, hkContainerHeapAllocator>::~hkPointerMap();
template void * hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::Pool::operator new(unsigned __int64, void *);
template void * hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::Pool::operator new(unsigned __int64, void *);
template struct Emit<bool (hkgpIndexedMesh::EdgeMatch::*)(const hkgpIndexedMesh::EdgeMatch &) const, &hkgpIndexedMesh::EdgeMatch::operator==>;
template bool hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::operator!=(hkgpIndexedMeshDefinitions::Edge const &) const;
template hkgpIndexedMeshDefinitions::Triangle *& hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::operator[](int);
template hkgpIndexedMeshDefinitions::Edge & hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::operator[](int);
template hkgpIndexedMesh::EdgeMatch & hkArrayBase<hkgpIndexedMesh::EdgeMatch>::operator[](int);
template hkgpIndexedMesh::SetInfos & hkArrayBase<hkgpIndexedMesh::SetInfos>::operator[](int);
template hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator> & hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::operator[](int);
template struct EmitConversion<hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::TriangleIterator, hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::TriangleIterator const *>;
template hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::TriangleIterator & hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::TriangleIterator::operator++();
template struct Emit<bool (hkgpIndexedMesh::SortByAscendingReferences::*)(const hkgpIndexedMeshDefinitions::Triangle *, const hkgpIndexedMeshDefinitions::Triangle *) const, &hkgpIndexedMesh::SortByAscendingReferences::operator()>;
template hkgpIndexedMeshDefinitions::Triangle * hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::TriangleIterator::operator()() const;
template hkgpIndexedMeshDefinitions::Vertex * hkPointerMapCast<hkgpIndexedMeshDefinitions::Vertex *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hkgpIndexedMeshDefinitions::Vertex *, unsigned __int64>::StoreCast(hkgpIndexedMeshDefinitions::Vertex *);
template unsigned __int64 hkPointerMapCast<hkgpIndexedMeshDefinitions::Vertex const *, unsigned __int64>::StoreCast(hkgpIndexedMeshDefinitions::Vertex const *);
template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::_append(hkMemoryAllocator &, hkgpIndexedMeshDefinitions::Triangle *const *, int);
template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::_clearAndDeallocate(hkMemoryAllocator &);
template hkgpIndexedMesh::EdgeMatch & hkArrayBase<hkgpIndexedMesh::EdgeMatch>::_expandOne(hkMemoryAllocator &);
template hkgpIndexedMesh::SetInfos & hkArrayBase<hkgpIndexedMesh::SetInfos>::_expandOne(hkMemoryAllocator &);
template hkArray<int, hkContainerHeapAllocator> & hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::_pushBack(hkMemoryAllocator &, hkgpIndexedMeshDefinitions::Triangle *const &);
template void hkArrayBase<hkgpIndexedMeshDefinitions::Vertex *>::_pushBack(hkMemoryAllocator &, hkgpIndexedMeshDefinitions::Vertex *const &);
template void hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::_pushBack(hkMemoryAllocator &, hkgpIndexedMeshDefinitions::Edge const &);
template hkResult hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);
template hkgpIndexedMeshDefinitions::Triangle * hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::allocate();
template hkgpIndexedMeshDefinitions::Vertex * hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::allocate();
template hkgpIndexedMeshDefinitions::Triangle * hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::allocate();
template hkgpIndexedMeshDefinitions::Vertex * hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::allocate();
template hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::Item * hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::allocateItem();
template hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::Item * hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::allocateItem();
template hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::Pool * hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::allocateNewPool();
template hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::Pool * hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::allocateNewPool();
template void hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>::append(hkgpIndexedMeshDefinitions::Triangle *const *, int);
template hkgpIndexedMeshDefinitions::Triangle *& hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::back();
template hkgpIndexedMeshDefinitions::Edge & hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::back();
template hkgpIndexedMeshDefinitions::Triangle ** hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::begin();
template hkgpIndexedMeshDefinitions::Triangle *const * hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::begin() const;
template void hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::bind(hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *> const &) const;
template bool hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::canBind(hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *> const &) const;
template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::clear();
template void hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::clear();
template void hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::clear();
template void hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>::clearAndDeallocate();
template hkgpIndexedMesh::EdgeMatch & hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::expandOne();
template hkgpIndexedMesh::SetInfos & hkArray<hkgpIndexedMesh::SetInfos, hkContainerHeapAllocator>::expandOne();
template hkArray<int, hkContainerHeapAllocator> & hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::expandOne();
template hkgpIndexedMesh::EdgeMatch * hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::find(hkgpIndexedMesh::EdgeMatch const &);
template hkgpIndexedMesh::EdgeMatch * hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::find(int, hkgpIndexedMesh::EdgeMatch const &);
template int hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::getCapacity() const;
template int hkArrayBase<hkgpIndexedMeshDefinitions::Vertex *>::getCapacity() const;
template int hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::getCapacity() const;
template struct Emit<unsigned __int64 (hkgpIndexedMesh::EdgeMatch::*)() const, &hkgpIndexedMesh::EdgeMatch::getHash>;
template struct Emit<int (hkgpIndexedMeshDefinitions::Triangle::*)() const, &hkgpIndexedMeshDefinitions::Triangle::getNumRefs>;
template int hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::getSize() const;
template int hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::getSize() const;
template int hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::getSize() const;
template int hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::getSize() const;
template int hkArrayBase<hkgpIndexedMesh::EdgeMatch>::getSize() const;
template int hkArrayBase<hkgpIndexedMesh::SetInfos>::getSize() const;
template int hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::getSize() const;
template hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::TriangleIterator hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::getTriangleIterator() const;
template int hkPointerMap<hkgpIndexedMeshDefinitions::Vertex const *, int, hkContainerHeapAllocator>::getWithDefault(hkgpIndexedMeshDefinitions::Vertex const *, int) const;
template hkgpIndexedMeshDefinitions::Vertex * hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::getWithDefault(unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *) const;
template int hkArrayBase<hkgpIndexedMesh::EdgeMatch>::indexOf(hkgpIndexedMesh::EdgeMatch const &, int, int) const;
template hkgpIndexedMesh::EdgeMatch * hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::insert(hkgpIndexedMesh::EdgeMatch const &);
template hkgpIndexedMesh::EdgeMatch * hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::insert(int, hkgpIndexedMesh::EdgeMatch const &);
template unsigned int hkPointerMap<hkgpIndexedMeshDefinitions::Vertex const *, int, hkContainerHeapAllocator>::insert(hkgpIndexedMeshDefinitions::Vertex const *, int);
template unsigned int hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::insert(unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *);
template hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator> & hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::lookupBucket(int);
template hkgpIndexedMeshDefinitions::Edge const & hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::null();
template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::popBack(int);
template hkgpIndexedMeshDefinitions::Edge hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::prev() const;
template void hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>::pushBack(hkgpIndexedMeshDefinitions::Triangle *const &);
template void hkArray<hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::pushBack(hkgpIndexedMeshDefinitions::Vertex *const &);
template void hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>::pushBack(hkgpIndexedMeshDefinitions::Edge const &);
template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::pushBackUnchecked(hkgpIndexedMeshDefinitions::Triangle *const &);
template void hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::remove(hkgpIndexedMesh::EdgeMatch const &);
template void hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::remove(int, hkgpIndexedMesh::EdgeMatch const &);
template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::removeAt(int);
template void hkArrayBase<hkgpIndexedMesh::EdgeMatch>::removeAt(int);
template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::removeAtAndCopy(int);
template hkResult hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>::reserve(int);
template void hkPointerMap<hkgpIndexedMeshDefinitions::Vertex const *, int, hkContainerHeapAllocator>::reserve(int);
template void hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>::reserveExactly(int);
template hkgpIndexedMeshDefinitions::Edge hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::self() const;
template void hkArray<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
template void hkgpAbstractMeshDefinitions::Triangle<hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::BaseTriangle, hkgpIndexedMeshDefinitions::Vertex *>::setVertices(hkgpIndexedMeshDefinitions::Vertex *const &, hkgpIndexedMeshDefinitions::Vertex *const &, hkgpIndexedMeshDefinitions::Vertex *const &);
template hkgpIndexedMeshDefinitions::Edge hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::turnCcw() const;
template hkgpIndexedMeshDefinitions::Edge hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::turnCw() const;
template unsigned __int64 hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::uid() const;
template hkgpIndexedMeshDefinitions::Vertex * hkgpAbstractMeshDefinitions::Triangle<hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::BaseTriangle, hkgpIndexedMeshDefinitions::Vertex *>::vertex(int) const;

template unsigned __int64 hkGeometryProcessing::makeHash<unsigned __int64, unsigned __int64>(unsigned __int64, unsigned __int64);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkgpIndexedMeshDefinitions::Edge(); }
void EmitCall2(void *p, const hkgpIndexedMeshDefinitions::Edge & a0) { ::new (p) hkgpIndexedMesh::EdgeMatch(a0); }
void EmitCall3(void *p) { ::new (p) hkgpIndexedMesh::EdgeMatch(); }
void EmitCall4(hkgpIndexedMesh::IEdgeCollapse *p) { p->hkgpIndexedMesh::IEdgeCollapse::~IEdgeCollapse(); }
void EmitCall5(hkgpIndexedMesh::ITriangleRemoval *p) { p->hkgpIndexedMesh::ITriangleRemoval::~ITriangleRemoval(); }
void EmitCall6(hkgpIndexedMesh::IVertexRemoval *p) { p->hkgpIndexedMesh::IVertexRemoval::~IVertexRemoval(); }
#pragma inline_depth()
