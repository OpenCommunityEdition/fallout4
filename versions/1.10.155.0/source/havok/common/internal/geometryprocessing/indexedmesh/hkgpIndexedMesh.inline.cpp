// The inline functions and templates of headers that the original's compiler wrote out for hkgpIndexedMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkgpIndexedMesh;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

template int hkPointerMap<hkgpIndexedMeshDefinitions::Vertex const *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template hkgpIndexedMeshDefinitions::Vertex * hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::LoadCast<hkgpIndexedMeshDefinitions::Vertex *>(unsigned __int64);
template unsigned __int64 hkPointerMap<hkgpIndexedMeshDefinitions::Vertex const *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::StoreCast<hkgpIndexedMeshDefinitions::Vertex *>(hkgpIndexedMeshDefinitions::Vertex *);
template unsigned __int64 hkPointerMap<hkgpIndexedMeshDefinitions::Vertex const *, int, hkContainerHeapAllocator>::StoreCast<hkgpIndexedMeshDefinitions::Vertex const *>(hkgpIndexedMeshDefinitions::Vertex const *);
template unsigned __int64 hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::StoreCast<unsigned __int64>(unsigned __int64);
template void hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>::append<hkgpIndexedMeshDefinitions::Triangle *>(hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *> const &);
template void hkArrayUtil::construct<hkgpIndexedMesh::SetInfos>(hkgpIndexedMesh::SetInfos *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>(hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkgpIndexedMeshDefinitions::Triangle *>(hkgpIndexedMeshDefinitions::Triangle **, int, hkgpIndexedMeshDefinitions::Triangle *const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkgpIndexedMeshDefinitions::Triangle *>(hkgpIndexedMeshDefinitions::Triangle **, int, hkgpIndexedMeshDefinitions::Triangle *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkgpIndexedMeshDefinitions::Vertex *>(hkgpIndexedMeshDefinitions::Vertex **, int, hkgpIndexedMeshDefinitions::Vertex *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkgpIndexedMeshDefinitions::Edge>(hkgpIndexedMeshDefinitions::Edge *, int, hkgpIndexedMeshDefinitions::Edge const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpIndexedMeshDefinitions::Triangle *>(hkgpIndexedMeshDefinitions::Triangle **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkgpIndexedMeshDefinitions::Edge>(hkgpIndexedMeshDefinitions::Edge *, int, hkTrait::TraitBool<0>);
template hkgpIndexedMeshDefinitions::Edge const * hkAddByteOffsetConst<hkgpIndexedMeshDefinitions::Edge>(hkgpIndexedMeshDefinitions::Edge const *, __int64);
template void hkAlgorithm::quickSort<hkgpIndexedMeshDefinitions::Triangle *, hkgpIndexedMesh::SortByAscendingReferences>(hkgpIndexedMeshDefinitions::Triangle **, int, hkgpIndexedMesh::SortByAscendingReferences);
template void hkAlgorithm::quickSort<hkgpIndexedMeshDefinitions::Triangle *, hkgpIndexedMeshInternals::TriangleSortLess>(hkgpIndexedMeshDefinitions::Triangle **, int, hkgpIndexedMeshInternals::TriangleSortLess);
template hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>();
template hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>();
template hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>::hkArray(hkgpIndexedMeshDefinitions::Triangle **, int, int);
template hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>::hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>();
template hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>::hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>();
template hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>();
template hkArray<hkgpIndexedMesh::SetInfos, hkContainerHeapAllocator>::hkArray<hkgpIndexedMesh::SetInfos, hkContainerHeapAllocator>();
template hkArray<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>, hkContainerHeapAllocator>();
template hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::hkArrayBase(hkgpIndexedMeshDefinitions::Triangle **, int, int);
template hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>();
template hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::hkArrayBase<hkgpIndexedMeshDefinitions::Edge>();
template hkArrayBase<hkgpIndexedMesh::EdgeMatch>::hkArrayBase<hkgpIndexedMesh::EdgeMatch>();
template hkArrayBase<hkgpIndexedMesh::SetInfos>::hkArrayBase<hkgpIndexedMesh::SetInfos>();
template hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>();
template hkInplaceArray<hkgpIndexedMeshDefinitions::Triangle *, 64, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkgpIndexedMeshDefinitions::Triangle *, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkPointerMap<hkgpIndexedMeshDefinitions::Vertex const *, int, hkContainerHeapAllocator>::hkPointerMap<hkgpIndexedMeshDefinitions::Vertex const *, int, hkContainerHeapAllocator>();
template hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>();
template hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>::~hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>();
template hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>::~hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>();
template hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::~hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>();
template hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::~hkArrayBase<hkgpIndexedMeshDefinitions::Edge>();
template hkInplaceArray<hkgpIndexedMeshDefinitions::Triangle *, 64, hkContainerHeapAllocator>::~hkInplaceArray<hkgpIndexedMeshDefinitions::Triangle *, 64, hkContainerHeapAllocator>();
template hkInplaceArray<hkgpIndexedMeshDefinitions::Triangle *, 128, hkContainerHeapAllocator>::~hkInplaceArray<hkgpIndexedMeshDefinitions::Triangle *, 128, hkContainerHeapAllocator>();
template hkPointerMap<hkgpIndexedMeshDefinitions::Vertex const *, int, hkContainerHeapAllocator>::~hkPointerMap<hkgpIndexedMeshDefinitions::Vertex const *, int, hkContainerHeapAllocator>();
template void * hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::Pool::operator new(unsigned __int64, void *);
template void * hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::Pool::operator new(unsigned __int64, void *);
template hkgpIndexedMeshDefinitions::Triangle *& hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::operator[](int);
template hkgpIndexedMeshDefinitions::Edge & hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::operator[](int);
template hkgpIndexedMesh::EdgeMatch & hkArrayBase<hkgpIndexedMesh::EdgeMatch>::operator[](int);
template hkgpIndexedMesh::SetInfos & hkArrayBase<hkgpIndexedMesh::SetInfos>::operator[](int);
template hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator> & hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::operator[](int);
template hkgpIndexedMeshDefinitions::Vertex * hkPointerMapCast<hkgpIndexedMeshDefinitions::Vertex *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hkgpIndexedMeshDefinitions::Vertex *, unsigned __int64>::StoreCast(hkgpIndexedMeshDefinitions::Vertex *);
template unsigned __int64 hkPointerMapCast<hkgpIndexedMeshDefinitions::Vertex const *, unsigned __int64>::StoreCast(hkgpIndexedMeshDefinitions::Vertex const *);
template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::_append(hkMemoryAllocator &, hkgpIndexedMeshDefinitions::Triangle *const *, int);
template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::_clearAndDeallocate(hkMemoryAllocator &);
template hkgpIndexedMesh::SetInfos & hkArrayBase<hkgpIndexedMesh::SetInfos>::_expandOne(hkMemoryAllocator &);
template hkArray<int, hkContainerHeapAllocator> & hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::_pushBack(hkMemoryAllocator &, hkgpIndexedMeshDefinitions::Triangle *const &);
template void hkArrayBase<hkgpIndexedMeshDefinitions::Vertex *>::_pushBack(hkMemoryAllocator &, hkgpIndexedMeshDefinitions::Vertex *const &);
template void hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::_pushBack(hkMemoryAllocator &, hkgpIndexedMeshDefinitions::Edge const &);
template hkResult hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);
template void hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>::append(hkgpIndexedMeshDefinitions::Triangle *const *, int);
template hkgpIndexedMeshDefinitions::Triangle *& hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::back();
template hkgpIndexedMeshDefinitions::Edge & hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::back();
template hkgpIndexedMeshDefinitions::Triangle ** hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::begin();
template hkgpIndexedMeshDefinitions::Triangle *const * hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::begin() const;
template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::clear();
template void hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::clear();
template void hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::clear();
template void hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>::clearAndDeallocate();
template hkgpIndexedMesh::SetInfos & hkArray<hkgpIndexedMesh::SetInfos, hkContainerHeapAllocator>::expandOne();
template hkArray<int, hkContainerHeapAllocator> & hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::getCapacity() const;
template int hkArrayBase<hkgpIndexedMeshDefinitions::Vertex *>::getCapacity() const;
template int hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::getCapacity() const;
template int hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::getSize() const;
template int hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::getSize() const;
template int hkArrayBase<hkgpIndexedMesh::EdgeMatch>::getSize() const;
template int hkArrayBase<hkgpIndexedMesh::SetInfos>::getSize() const;
template int hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::getSize() const;
template int hkPointerMap<hkgpIndexedMeshDefinitions::Vertex const *, int, hkContainerHeapAllocator>::getWithDefault(hkgpIndexedMeshDefinitions::Vertex const *, int) const;
template hkgpIndexedMeshDefinitions::Vertex * hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::getWithDefault(unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *) const;
template unsigned int hkPointerMap<hkgpIndexedMeshDefinitions::Vertex const *, int, hkContainerHeapAllocator>::insert(hkgpIndexedMeshDefinitions::Vertex const *, int);
template unsigned int hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::insert(unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *);
template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::popBack(int);
template void hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>::pushBack(hkgpIndexedMeshDefinitions::Triangle *const &);
template void hkArray<hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::pushBack(hkgpIndexedMeshDefinitions::Vertex *const &);
template void hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>::pushBack(hkgpIndexedMeshDefinitions::Edge const &);
template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::pushBackUnchecked(hkgpIndexedMeshDefinitions::Triangle *const &);
template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::removeAt(int);
template void hkArrayBase<hkgpIndexedMesh::EdgeMatch>::removeAt(int);
template hkResult hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>::reserve(int);
template void hkPointerMap<hkgpIndexedMeshDefinitions::Vertex const *, int, hkContainerHeapAllocator>::reserve(int);
template void hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkgpIndexedMeshDefinitions::Triangle *, hkContainerHeapAllocator>::reserveExactly(int);
template void hkArray<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
