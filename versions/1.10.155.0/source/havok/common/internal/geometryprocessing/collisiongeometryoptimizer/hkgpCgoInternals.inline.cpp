// The inline functions and templates of headers that the original's compiler wrote out for hkgpCgoInternals.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/tree/hksortedtree.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpcgo.h"
#include "havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpcgointernals.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"
#include "havok/common/internal/geometryprocessing/jobqueue/hkgpjobqueue.h"
#include "havok/common/internal/geometryprocessing/topology/hkgptopology.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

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

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkgpJobQueue::appendJob<hkgpCgoInternal::UpdateJob>(hkgpCgoInternal::UpdateJob const &, int);
template void hkArrayUtil::construct<hkgpCgoInternal::EdgeInfo *>(hkgpCgoInternal::EdgeInfo **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkgpCgoInternal::EdgeInfo>(hkgpCgoInternal::EdgeInfo *, int, hkTrait::TraitBool<0>);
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
template void hkAlgorithm::quickSortRecursive<hkgpCgoInternal::Set, hkAlgorithm::greater<hkgpCgoInternal::Set>>(hkgpCgoInternal::Set *, int, int, hkAlgorithm::greater<hkgpCgoInternal::Set>);
template hkgpCgoInternal::ArrayCollector<int>::ArrayCollector(hkArray<int, hkContainerHeapAllocator> &);
template hkgpCgoInternal::ArrayCollector<hkgpCgoInternal::HTriangle>::ArrayCollector(hkArray<hkgpCgoInternal::HTriangle, hkContainerHeapAllocator> &);
template hkgpJobQueue::Box<hkgpCgoInternal::UpdateJob>::Box(hkgpCgoInternal::UpdateJob const &, int);
template hkgpJobQueue::ReferenceWrapper<hkgpCgoInternal::UpdateJob>::ReferenceWrapper(hkgpCgoInternal::UpdateJob &);
template hkArray<hkgpCgoInternal::HTriangle, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkgpCgoInternal::HTriangle>::hkArrayBase();
template hkInplaceArray<float, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::VertexIterator::VertexIterator(hkgpIndexedMeshDefinitions::Vertex *);
template hkgpJobQueue::Box<hkgpCgoInternal::UpdateJob>::~Box();
template hkInplaceArray<float, 128, hkContainerHeapAllocator>::~hkInplaceArray();
template void * hkgpJobQueue::Box<hkgpCgoInternal::UpdateJob>::operator new(unsigned __int64);
template void hkgpJobQueue::Box<hkgpCgoInternal::UpdateJob>::operator delete(void *, unsigned __int64);
template bool hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::operator==(hkgpIndexedMeshDefinitions::Edge const &) const;
template struct Emit<bool (hkgpCgoInternal::HTriangle::*)(const hkgpCgoInternal::HTriangle &) const, &hkgpCgoInternal::HTriangle::operator==>;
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
template struct EmitConversion<hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::VertexIterator, hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::VertexIterator const *>;
template hkgpCgoInternal::UpdateJob * hkgpJobQueue::ReferenceWrapper<hkgpCgoInternal::UpdateJob>::operator->();
template struct Emit<hkgpIndexedMeshDefinitions::Triangle * (hkgpCgoInternal::HTriangle::*)() const, &hkgpCgoInternal::HTriangle::operator->>;
template hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::VertexIterator & hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::VertexIterator::operator++();
template void hkgpCgoInternal::ArrayCollector<int>::operator()(int const &);
template void hkgpCgoInternal::ArrayCollector<hkgpCgoInternal::HTriangle>::operator()(hkgpCgoInternal::HTriangle const &);
template unsigned int hkAlgorithm::greater<hkgpCgoInternal::Set>::operator()(hkgpCgoInternal::Set const &, hkgpCgoInternal::Set const &);
template unsigned int hkAlgorithm::less<int>::operator()(int const &, int const &);
template unsigned int hkAlgorithm::less<float>::operator()(float const &, float const &);
template unsigned int hkAlgorithm::less<hkgpCgoInternal::HTriangle>::operator()(hkgpCgoInternal::HTriangle const &, hkgpCgoInternal::HTriangle const &);
template struct Emit<void (hkgpCgoInternal::ErrorCollector::*)(int, const hkgpCgoInternal::EdgeInfo *), &hkgpCgoInternal::ErrorCollector::operator()>;
template hkgpIndexedMeshDefinitions::Vertex * hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::VertexIterator::operator()() const;
template hkgpCgoInternal::TriangleInfo & hkArrayBase<hkgpCgoInternal::TriangleInfo>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkgpCgoInternal::EdgeInfo *>::_pushBack(hkMemoryAllocator &, hkgpCgoInternal::EdgeInfo *const &);
template void hkArrayBase<hkgpCgoInternal::HTriangle>::_pushBack(hkMemoryAllocator &, hkgpCgoInternal::HTriangle const &);
template hkResult hkArrayBase<hkgpCgoInternal::EdgeInfo *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkgpIndexedMeshDefinitions::Edge>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkgpCgoInternal::EdgeInfo>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkgpCgoInternal::HTriangle>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkgpCgoInternal::Set>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkgpCgoInternal::TriangleInfo>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkgpCgoInternal::VertexInfo>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkAabb>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkgpCgoInternal::EdgeInfo *>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkgpCgoInternal::EdgeInfo>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkgpCgoInternal::Set>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkgpCgoInternal::TriangleInfo>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkgpCgoInternal::VertexInfo>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkAabb>::_setSize(hkMemoryAllocator &, int, hkAabb const &);
template hkgpCgoInternal::EdgeInfo *& hkArrayBase<hkgpCgoInternal::EdgeInfo *>::back();
template hkgpCgoInternal::EdgeInfo ** hkArrayBase<hkgpCgoInternal::EdgeInfo *>::begin();
template hkgpCgo::ClusterData * hkArrayBase<hkgpCgo::ClusterData>::begin();
template hkgpCgoInternal::HTriangle * hkArrayBase<hkgpCgoInternal::HTriangle>::begin();
template hkgpCgoInternal::Set * hkArrayBase<hkgpCgoInternal::Set>::begin();
template struct Emit<int (*)(const hkgpCgoInternal::EdgeInfo *, const hkgpCgoInternal::EdgeInfo *), &hkgpCgoInternal::EdgeInfo::compare>;
template hkgpCgoInternal::TriangleInfo & hkArray<hkgpCgoInternal::TriangleInfo, hkContainerHeapAllocator>::expandOne();
template hkgpIndexedMeshDefinitions::Vertex * hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::getFirst() const;
template int hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::getFirst() const;
template int hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::getNext(int) const;
template hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::Node const & hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::getNode(int) const;
template int hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::getRoot() const;
template int hkArrayBase<hkgpCgoInternal::EdgeInfo *>::getSize() const;
template int hkArrayBase<hkgpCgo::ClusterData>::getSize() const;
template int hkArrayBase<hkgpCgoInternal::HTriangle>::getSize() const;
template int hkArrayBase<hkgpCgoInternal::Set>::getSize() const;
template int hkArrayBase<hkgpCgoInternal::VertexInfo>::getSize() const;
template hkgpCgoInternal::EdgeInfo *& hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::getValue(int);
template hkgpCgoInternal::EdgeInfo *const & hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::getValue(int) const;
template hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::VertexIterator hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::getVertexIterator() const;
template int hkArrayBase<hkgpCgoInternal::HTriangle>::indexOf(hkgpCgoInternal::HTriangle const &, int, int) const;
template void hkSortedTree<hkgpCgoInternal::EdgeInfo *, hkgpCgoInternal::EdgeInfo, int, 16>::insertNode(int);
template struct Emit<hkBool (hkgpCgoInternal::Action::*)() const, &hkgpCgoInternal::Action::isLocked>;
template void hkArray<hkgpCgoInternal::EdgeInfo *, hkContainerHeapAllocator>::pushBack(hkgpCgoInternal::EdgeInfo *const &);
template void hkArray<hkgpCgoInternal::HTriangle, hkContainerHeapAllocator>::pushBack(hkgpCgoInternal::HTriangle const &);
template void hkArrayBase<hkgpCgoInternal::EdgeInfo *>::removeAt(int);
template void hkArrayBase<hkgpCgo::ClusterData>::removeAtAndCopy(int);
template void hkArrayBase<hkgpCgoInternal::HTriangle>::removeAtAndCopy(int);
template hkResult hkArray<hkgpCgoInternal::EdgeInfo *, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkgpCgoInternal::HTriangle, hkContainerHeapAllocator>::reserve(int);
template struct Emit<void (hkgpCgoInternal::ProcessConfig::*)(), &hkgpCgoInternal::ProcessConfig::reset>;
template struct Emit<void (hkgpCgoInternal::UpdateJob::*)(), &hkgpCgoInternal::UpdateJob::run>;
template void hkArray<hkgpCgoInternal::EdgeInfo *, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkgpCgoInternal::EdgeInfo, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkgpCgoInternal::Set, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkgpCgoInternal::TriangleInfo, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkgpCgoInternal::VertexInfo, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkAabb, hkContainerHeapAllocator>::setSize(int, hkAabb const &);
template void hkArray<int, hkContainerHeapAllocator>::swap(hkArray<int, hkContainerHeapAllocator> &);
template void hkArray<hkgpCgoInternal::HTriangle, hkContainerHeapAllocator>::swap(hkArray<hkgpCgoInternal::HTriangle, hkContainerHeapAllocator> &);
template struct Emit<hkgpIndexedMeshDefinitions::Triangle * (hkgpCgoInternal::HTriangle::*)() const, &hkgpCgoInternal::HTriangle::triangle>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, unsigned int a0, unsigned int a1) { ::new (p) hkgpCgoInternal::Action(a0, a1); }
void EmitCall2(void *p, hkgpIndexedMeshDefinitions::Triangle * a0) { ::new (p) hkgpCgoInternal::HTriangle(a0); }
void EmitCall3(void *p, hkgpCgoInternal * a0, hkgpCgoInternal::EdgeInfo ** a1, int a2) { ::new (p) hkgpCgoInternal::UpdateJob(a0, a1, a2); }
void EmitCall4(hkgpIndexedMesh::EdgeBarrier *p) { p->hkgpIndexedMesh::EdgeBarrier::~EdgeBarrier(); }
void EmitCall5(const hkgpIndexedMesh::EdgeBarrier *p, hkgpIndexedMeshDefinitions::Edge a0) { p->hkgpIndexedMesh::EdgeBarrier::isBlocked(a0); }
void EmitCall6(hkgpCgoInternal::ICollapse *p, hkgpIndexedMeshDefinitions::Vertex * a0) { p->hkgpCgoInternal::ICollapse::removeVertex(a0); }
#pragma inline_depth()
