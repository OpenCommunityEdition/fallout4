// The inline functions and templates of headers that the original's compiler wrote out for hkgpConvexHullInternals.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkgpConvexHullImpl;

#include <new>
#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/convexhull/hkgpconvexhullinternals.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/common/internal/geometryprocessing/topology/hkgptopology.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/internal/geometryprocessing/convexhull/hkgpconvexhull.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkArrayUtil::constructWithArray<hkgpConvexHullImpl::Vertex>(hkgpConvexHullImpl::Vertex *, int, hkgpConvexHullImpl::Vertex const *, hkTrait::TraitBool<0>);
template float const * hkVector4f::getComponentAddress<0>() const;
template void hkAlgorithm::quickSort<hkgpConvexHullImpl::Vertex>(hkgpConvexHullImpl::Vertex *, int);
template void hkAlgorithm::quickSort<hkgpConvexHullImpl::Vertex, hkAlgorithm::less<hkgpConvexHullImpl::Vertex>>(hkgpConvexHullImpl::Vertex *, int, hkAlgorithm::less<hkgpConvexHullImpl::Vertex>);
template void hkAlgorithm::quickSortRecursive<hkgpConvexHullImpl::Vertex, hkAlgorithm::less<hkgpConvexHullImpl::Vertex>>(hkgpConvexHullImpl::Vertex *, int, int, hkAlgorithm::less<hkgpConvexHullImpl::Vertex>);
template void hkMath::swap<hkgpConvexHullImpl::Vertex *>(hkgpConvexHullImpl::Vertex *&, hkgpConvexHullImpl::Vertex *&);
template void hkgpConvexHullImpl::swapCoordinates<1, 2>();
template void hkgpConvexHullImpl::swapCoordinates<0, 2>();
template hkgpAbstractMeshDefinitions::Triangle<hkgpConvexHullImpl::Triangle, hkgpConvexHull::Triangle, hkgpConvexHullImpl::Vertex *>::Triangle();
template hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle, hkgpConvexHull::Triangle, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>>::Item::Item();
template hkArray<hkgpConvexHullImpl::Vertex, hkContainerHeapAllocator> & hkArray<hkgpConvexHullImpl::Vertex, hkContainerHeapAllocator>::operator=(hkArray<hkgpConvexHullImpl::Vertex, hkContainerHeapAllocator> const &);
template unsigned int hkAlgorithm::less<hkgpConvexHullImpl::Vertex>::operator()(hkgpConvexHullImpl::Vertex const &, hkgpConvexHullImpl::Vertex const &);
template hkgpConvexHullImpl::Triangle * hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle, hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>>::allocate();
template hkgpConvexHullImpl::Vertex * hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::allocate();
template hkgpConvexHullImpl::Triangle * hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::allocate();
template hkgpConvexHullImpl::Vertex * hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>::allocate();
template void hkArrayBase<hkgpConvexHullImpl::Vertex>::copy(hkgpConvexHullImpl::Vertex *, hkgpConvexHullImpl::Vertex const *, int);
template hkArrayBase<hkgpConvexHullImpl::Vertex> & hkArrayBase<hkgpConvexHullImpl::Vertex>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkgpConvexHullImpl::Vertex> const &, hkTrait::TraitBool<0>);
template hkgpConvexHullImpl::Edge hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::nextCcw() const;
template struct Emit<const hkgpConvexHullImpl::Plane & (hkgpConvexHullImpl::Edge::*)() const, &hkgpConvexHullImpl::Edge::plane>;
template void hkArrayBase<hkgpConvexHullImpl::Vertex>::popBack(int);
template void hkArrayBase<hkgpConvexHullImpl::Vertex>::removeAt(int);
template void hkArray<hkgpConvexHullImpl::Vertex, hkContainerHeapAllocator>::swap(hkArray<hkgpConvexHullImpl::Vertex, hkContainerHeapAllocator> &);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkgpConvexHullImpl::Triangle(); }
#pragma inline_depth()
