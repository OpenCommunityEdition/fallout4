// The inline functions and templates of headers that the original's compiler wrote out for hkgpCgo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkgpCgo;
struct __declspec(dllexport) hkgpCgoInternal;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/tree/hksortedtree.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpcgo.h"
#include "havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpcgointernals.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::construct<hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node>(hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpCgoInternal::EdgeInfo *>(hkgpCgoInternal::EdgeInfo **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkgpCgoInternal::EdgeInfo>(hkgpCgoInternal::EdgeInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpCgoInternal::HTriangle>(hkgpCgoInternal::HTriangle *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node>(hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpCgoInternal::Set>(hkgpCgoInternal::Set *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpCgoInternal::TriangleInfo>(hkgpCgoInternal::TriangleInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpCgoInternal::VertexInfo>(hkgpCgoInternal::VertexInfo *, int, hkTrait::TraitBool<0>);
template hkArray<hkgpCgoInternal::EdgeInfo *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkgpCgoInternal::EdgeInfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node, hkContainerHeapAllocator>::hkArray();
template hkArray<hkgpCgoInternal::Set, hkContainerHeapAllocator>::hkArray();
template hkArray<hkgpCgoInternal::TriangleInfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hkgpCgoInternal::VertexInfo, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkgpCgoInternal::EdgeInfo *>::hkArrayBase();
template hkArrayBase<hkgpCgoInternal::EdgeInfo>::hkArrayBase();
template hkArrayBase<hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node>::hkArrayBase();
template hkArrayBase<hkgpCgoInternal::Set>::hkArrayBase();
template hkArrayBase<hkgpCgoInternal::TriangleInfo>::hkArrayBase();
template hkArrayBase<hkgpCgoInternal::VertexInfo>::hkArrayBase();
template hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::hkSortedTree(int);
template hkArray<hkgpCgoInternal::EdgeInfo *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkgpCgoInternal::EdgeInfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkgpCgoInternal::HTriangle, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkgpCgoInternal::Set, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkgpCgoInternal::TriangleInfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkgpCgoInternal::VertexInfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkgpCgoInternal::EdgeInfo *>::~hkArrayBase();
template hkArrayBase<hkgpCgoInternal::EdgeInfo>::~hkArrayBase();
template hkArrayBase<hkgpCgoInternal::HTriangle>::~hkArrayBase();
template hkArrayBase<hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node>::~hkArrayBase();
template hkArrayBase<hkgpCgoInternal::Set>::~hkArrayBase();
template hkArrayBase<hkgpCgoInternal::TriangleInfo>::~hkArrayBase();
template hkArrayBase<hkgpCgoInternal::VertexInfo>::~hkArrayBase();
template hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::~hkSortedTree();
template hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node & hkArrayBase<hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node>::operator[](int);
template void hkArrayBase<hkgpCgoInternal::EdgeInfo *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkgpCgoInternal::EdgeInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkgpCgoInternal::HTriangle>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkgpCgoInternal::Set>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkgpCgoInternal::TriangleInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkgpCgoInternal::VertexInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node * hkArrayBase<hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node>::_expandBy(hkMemoryAllocator &, int);
template hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node & hkArrayBase<hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node>::_expandOne(hkMemoryAllocator &);
template hkResult hkArrayBase<hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkgpCgoInternal::EdgeInfo *>::clear();
template void hkArrayBase<hkgpCgoInternal::EdgeInfo>::clear();
template void hkArrayBase<hkgpCgoInternal::HTriangle>::clear();
template void hkArrayBase<hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node>::clear();
template void hkArrayBase<hkgpCgoInternal::Set>::clear();
template void hkArrayBase<hkgpCgoInternal::TriangleInfo>::clear();
template void hkArrayBase<hkgpCgoInternal::VertexInfo>::clear();
template void hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::clear(int);
template void hkArray<hkgpCgoInternal::EdgeInfo *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkgpCgoInternal::EdgeInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkgpCgoInternal::HTriangle, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkgpCgoInternal::Set, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkgpCgoInternal::TriangleInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkgpCgoInternal::VertexInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node * hkArray<hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node, hkContainerHeapAllocator>::expandBy(int);
template hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node & hkArray<hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkgpCgoInternal::EdgeInfo *>::getCapacity() const;
template int hkArrayBase<hkgpCgoInternal::EdgeInfo>::getCapacity() const;
template int hkArrayBase<hkgpCgoInternal::HTriangle>::getCapacity() const;
template int hkArrayBase<hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node>::getCapacity() const;
template int hkArrayBase<hkgpCgoInternal::Set>::getCapacity() const;
template int hkArrayBase<hkgpCgoInternal::TriangleInfo>::getCapacity() const;
template int hkArrayBase<hkgpCgoInternal::VertexInfo>::getCapacity() const;
template int hkArrayBase<hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node>::getSize() const;
template int hkArrayBase<hkgpCgoInternal::TriangleInfo>::getSize() const;
template void hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::preAllocateNodes(int);
