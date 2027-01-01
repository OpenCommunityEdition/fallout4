// The inline functions and templates of headers that the original's compiler wrote out for hkGeometryProcessing.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkIntVector;
struct __declspec(dllexport) hkGeometryProcessing;
#endif

#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/tree/hksortedtree.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.local.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#ifdef BETAVERSION
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/topology/hkgptopology.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/math/vector/hkfourtransposedpointsf.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
__m128 (*phkMath_quadAcos)(const __m128 &) = &hkMath::quadAcos;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
hkSimdFloat32 (*phkVector4UtilInternal_surfaceArea)(const hkAabb &) = &hkVector4UtilInternal::surfaceArea;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
float (*phkMath_clamp_float_int_int)(float, int, int) = &hkMath::clamp<float, int, int>;
int (*phkMath_clamp_int_int_int)(int, int, int) = &hkMath::clamp<int, int, int>;
template unsigned int hkVector4fComparison::anyIsSet<1>() const;
template void hkArray<hkVector4f, hkContainerHeapAllocator>::append<hkVector4f>(hkArrayBase<hkVector4f> const &);
template void hkArrayUtil::construct<hkGeometryProcessing::SurfaceSampler::Element>(hkGeometryProcessing::SurfaceSampler::Element *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>(hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpIndexedMesh::EdgeMatch>(hkgpIndexedMesh::EdgeMatch *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkGeometryProcessing::SurfaceSampler::Element>(hkGeometryProcessing::SurfaceSampler::Element *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkGeometryProcessingInternals::HashedEdgeValue>(hkGeometryProcessingInternals::HashedEdgeValue *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>(hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpIndexedMesh::SetInfos>(hkgpIndexedMesh::SetInfos *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>(hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>(hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);

#ifdef BETAVERSION
template hkIntVector const & hkIntVector::getConstant<1>();
template unsigned __int64 * hkAllocateStack<unsigned __int64>(int, char const *);
template void hkDeallocateStack<unsigned __int64>(unsigned __int64 *, int);
template struct Emit<void (hkIntVector::*)(), &hkIntVector::splatImmediate32<-1>>;
template void hkAlgorithm::swap<hkGeometryProcessing::IsoVertex>(hkGeometryProcessing::IsoVertex &, hkGeometryProcessing::IsoVertex &);
template hkVector4f *const & hkcdDynamicTree::CodecRaw<unsigned __int64>::typedData<hkVector4f *>() const;
template void hkgpTopology::ulong2uid<hkgpIndexedMeshDefinitions::Triangle>(unsigned __int64, hkgpIndexedMeshDefinitions::Triangle *&, unsigned int &);
template void hkgpTopology::unpackUid<hkgpIndexedMeshDefinitions::Triangle>(unsigned __int64, hkgpIndexedMeshDefinitions::Triangle *&, unsigned int &);
template hkGeometryProcessing::ConstFunction<hkGeometryProcessing::IFunction<hkVector4f, float>>::ConstFunction(float const &);
template hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::Edge(unsigned __int64 const &);
template hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::Edge(hkgpIndexedMeshDefinitions::Triangle *, unsigned int);
template hkGeometryProcessing::IFunction<hkVector4f, float>::IFunction();
template hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>::hkArray();
template hkArray<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node, hkContainerHeapAllocator>::hkArray();
template hkArray<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::hkArrayBase();
template hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>::hkArrayBase();
template hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>::hkArrayBase();
template hkLocalArray<unsigned __int64>::hkLocalArray(int);
template hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::hkSortedTree(int);
template hkGeometryProcessing::ConstFunction<hkGeometryProcessing::IFunction<hkVector4f, float>>::~ConstFunction();
template hkGeometryProcessing::HashTable<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>::~HashTable();
template hkGeometryProcessing::IFunction<hkVector4f, float>::~IFunction();
template hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::~hkArrayBase();
template hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>::~hkArrayBase();
template hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>::~hkArrayBase();
template hkLocalArray<unsigned __int64>::~hkLocalArray();
template void hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::operator delete(void *, unsigned __int64);
template hkGeometryProcessing::SurfaceSampler::Element const & hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::operator[](int) const;
template hkGeometryProcessingInternals::HashedEdgeValue & hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::operator[](int);
template hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node & hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>::operator[](int);
template hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node const & hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>::operator[](int) const;
template hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator> & hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>::operator[](int);
template hkSimdFloat32 const & hkArrayBase<hkSimdFloat32>::operator[](int) const;
template hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::EdgeIterator hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::EdgeIterator::operator++(int);
template hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::EdgeIterator & hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::EdgeIterator::operator++();
template hkgpIndexedMeshDefinitions::Edge hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::EdgeIterator::operator()() const;
template void hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkFourTransposedPointsf * hkArrayBase<hkFourTransposedPointsf>::_expandBy(hkMemoryAllocator &, int);
template hkGeometryProcessing::SurfaceSampler::Element & hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::_expandOne(hkMemoryAllocator &);
template hkResult hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkVector4f>::_setSize(hkMemoryAllocator &, int, hkVector4f const &);
template hkgpIndexedMeshDefinitions::Vertex *& hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::apex() const;
template hkSimdFloat32 * hkArrayBase<hkSimdFloat32>::begin();
template void hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::clear();
template void hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::clear();
template void hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>::clear();
template void hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>::clear();
template void hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::collectLeaves(unsigned int, hkArray<unsigned int, hkContainerHeapAllocator> &) const;
template struct Emit<int (hkgpIndexedMeshDefinitions::Vertex::*)(const hkgpIndexedMeshDefinitions::Vertex &) const, &hkgpIndexedMeshDefinitions::Vertex::compare>;
template int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::countLeaves(unsigned int) const;
template hkgpIndexedMeshDefinitions::Vertex *& hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::end() const;
template float hkGeometryProcessing::ConstFunction<hkGeometryProcessing::IFunction<hkVector4f, float>>::evaluate(hkVector4f const &) const;
template hkFourTransposedPointsf * hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>::expandBy(int);
template hkGeometryProcessing::SurfaceSampler::Element & hkArray<hkGeometryProcessing::SurfaceSampler::Element, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::getCapacity() const;
template int hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::getCapacity() const;
template int hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>::getCapacity() const;
template int hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>::getCapacity() const;
template hkgpIndexedMeshDefinitions::Triangle * hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::getFirst() const;
template int hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::getFirst() const;
template int hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::getNext(int) const;
template unsigned int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::getRoot() const;
template int hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::getSize() const;
template int hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::getSize() const;
template int hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>::getSize() const;
template int hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>::getSize() const;
template int hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::getSize() const;
template hkGeometryProcessingInternals::ClusterQueueNode & hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::getValue(int);
template int hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::index() const;
template unsigned int hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::ip1mod3(unsigned int);
template unsigned int hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::ip2mod3(unsigned int);
template bool hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::isBound() const;
template bool hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::isNaked() const;
template bool hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::isValid() const;
template hkgpIndexedMeshDefinitions::Edge hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::link() const;
template unsigned __int64 & hkgpAbstractMeshDefinitions::Triangle<hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::BaseTriangle, hkgpIndexedMeshDefinitions::Vertex *>::link(int);
template hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator> & hkGeometryProcessing::HashTable<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>::lookupBucket(int);
template hkgpIndexedMeshDefinitions::Edge hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::next() const;
template struct Emit<int (hkSortedTreeBase::Prng::*)(), &hkSortedTreeBase::Prng::nextInt32>;
template struct Emit<float (hkGeometryProcessing::Prng::*)(), &hkGeometryProcessing::Prng::nextReal>;
template struct Emit<unsigned int (hkGeometryProcessing::Prng::*)(), &hkGeometryProcessing::Prng::nextUint32>;
template struct Emit<unsigned int (hkSortedTreeBase::Prng::*)(), &hkSortedTreeBase::Prng::nextUint32>;
template hkResult hkArray<hkGeometryProcessing::SurfaceSampler::Element, hkContainerHeapAllocator>::reserve(int);
template struct Emit<void (hkSortedTreeBase::Prng::*)(), &hkSortedTreeBase::Prng::reset>;
template void hkArray<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkVector4f, hkContainerHeapAllocator>::setSize(int, hkVector4f const &);
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::setSlotFromContext(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const &, unsigned __int64 &) const;
template hkgpIndexedMeshDefinitions::Vertex *& hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::start() const;
template hkgpIndexedMeshDefinitions::Triangle * hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::triangle() const;
template unsigned int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::updateAabbFromChildrenAndCheckContainement(unsigned __int64, hkAabb const &);
template hkgpIndexedMeshDefinitions::Vertex *& hkgpAbstractMeshDefinitions::Triangle<hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::BaseTriangle, hkgpIndexedMeshDefinitions::Vertex *>::vertex(int);
template hkBool hkLocalArray<unsigned __int64>::wasReallocated() const;
#endif
