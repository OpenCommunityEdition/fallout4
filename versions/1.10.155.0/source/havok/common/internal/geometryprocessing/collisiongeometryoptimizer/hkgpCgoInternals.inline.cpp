// The inline functions and templates of headers that the original's compiler wrote out for hkgpCgoInternals.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/tree/hksortedtree.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpcgo.h"
#include "havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpcgointernals.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"
#include "havok/common/internal/geometryprocessing/jobqueue/hkgpjobqueue.h"
#include "havok/common/internal/geometryprocessing/topology/hkgptopology.h"
#include "havok/source/common/base/container/array/hkarray.h"
#ifdef BETAVERSION
#include "havok/common/base/types/hkbasetypes.h"
#endif

template void hkArrayUtil::construct<hkgpCgoInternal::EdgeInfo *>(hkgpCgoInternal::EdgeInfo **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkgpCgoInternal::Set>(hkgpCgoInternal::Set *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkgpCgoInternal::TriangleInfo>(hkgpCgoInternal::TriangleInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkgpCgoInternal::VertexInfo>(hkgpCgoInternal::VertexInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkgpCgoInternal::EdgeInfo *>(hkgpCgoInternal::EdgeInfo **, int, hkgpCgoInternal::EdgeInfo *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkgpCgoInternal::HTriangle>(hkgpCgoInternal::HTriangle *, int, hkgpCgoInternal::HTriangle const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpCgo::ClusterData>(hkgpCgo::ClusterData *, int, hkTrait::TraitBool<0>);
template hkgpCgoInternal::HTriangle const * hkAddByteOffsetConst<hkgpCgoInternal::HTriangle>(hkgpCgoInternal::HTriangle const *, __int64);
template void hkAlgorithm::quickSort<int>(int *, int);
template void hkAlgorithm::quickSort<int, hkAlgorithm::less<int>>(int *, int, hkAlgorithm::less<int>);
template void hkAlgorithm::quickSort<float>(float *, int);
template void hkAlgorithm::quickSort<float, hkAlgorithm::less<float>>(float *, int, hkAlgorithm::less<float>);
template void hkAlgorithm::quickSort<hkgpCgo::ClusterData>(hkgpCgo::ClusterData *, int);
template void hkAlgorithm::quickSort<hkgpCgo::ClusterData, hkAlgorithm::less<hkgpCgo::ClusterData>>(hkgpCgo::ClusterData *, int, hkAlgorithm::less<hkgpCgo::ClusterData>);
template void hkAlgorithm::quickSort<hkgpCgoInternal::Set, hkAlgorithm::greater<hkgpCgoInternal::Set>>(hkgpCgoInternal::Set *, int, hkAlgorithm::greater<hkgpCgoInternal::Set>);
template void hkAlgorithm::quickSortRecursive<int, hkAlgorithm::less<int>>(int *, int, int, hkAlgorithm::less<int>);
template void hkAlgorithm::quickSortRecursive<float, hkAlgorithm::less<float>>(float *, int, int, hkAlgorithm::less<float>);
template hkArray<hkgpCgoInternal::HTriangle, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkgpCgoInternal::HTriangle>::hkArrayBase();
template hkInplaceArray<float, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::VertexIterator::VertexIterator(hkgpIndexedMeshDefinitions::Vertex *);
template hkInplaceArray<float, 128, hkContainerHeapAllocator>::~hkInplaceArray();
template void * hkgpJobQueue::Box<hkgpCgoInternal::UpdateJob>::operator new(unsigned __int64);
template void hkgpJobQueue::Box<hkgpCgoInternal::UpdateJob>::operator delete(void *, unsigned __int64);
template bool hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::operator==(hkgpIndexedMeshDefinitions::Edge const &) const;
template hkgpCgoInternal::EdgeInfo *& hkArrayBase<hkgpCgoInternal::EdgeInfo *>::operator[](int);
template hkgpIndexedMeshDefinitions::Triangle *const & hkArrayBase<hkgpIndexedMeshDefinitions::Triangle *>::operator[](int) const;
template hkgpCgo::ClusterData & hkArrayBase<hkgpCgo::ClusterData>::operator[](int);
template hkgpCgoInternal::EdgeInfo & hkArrayBase<hkgpCgoInternal::EdgeInfo>::operator[](int);
template hkgpCgoInternal::HTriangle & hkArrayBase<hkgpCgoInternal::HTriangle>::operator[](int);
template hkgpCgoInternal::HTriangle const & hkArrayBase<hkgpCgoInternal::HTriangle>::operator[](int) const;
template hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node const & hkArrayBase<hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node>::operator[](int) const;
template hkgpCgoInternal::Set & hkArrayBase<hkgpCgoInternal::Set>::operator[](int);
template hkgpCgoInternal::TriangleInfo & hkArrayBase<hkgpCgoInternal::TriangleInfo>::operator[](int);
template hkgpCgoInternal::TriangleInfo const & hkArrayBase<hkgpCgoInternal::TriangleInfo>::operator[](int) const;
template hkgpCgoInternal::VertexInfo & hkArrayBase<hkgpCgoInternal::VertexInfo>::operator[](int);
template hkgpCgoInternal::VertexInfo const & hkArrayBase<hkgpCgoInternal::VertexInfo>::operator[](int) const;
template unsigned int hkAlgorithm::less<int>::operator()(int const &, int const &);
template unsigned int hkAlgorithm::less<float>::operator()(float const &, float const &);
template hkgpIndexedMeshDefinitions::Vertex * hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::VertexIterator::operator()() const;
template hkgpCgoInternal::TriangleInfo & hkArrayBase<hkgpCgoInternal::TriangleInfo>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkgpCgoInternal::EdgeInfo *>::_pushBack(hkMemoryAllocator &, hkgpCgoInternal::EdgeInfo *const &);
template void hkArrayBase<hkgpCgoInternal::HTriangle>::_pushBack(hkMemoryAllocator &, hkgpCgoInternal::HTriangle const &);

#ifdef BETAVERSION
template hkResult hkArrayBase<hkgpCgoInternal::EdgeInfo *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::_reserve(hkMemoryAllocator &, int);
#endif
