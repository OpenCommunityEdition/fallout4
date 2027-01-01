// The inline functions and templates of headers that the original's compiler wrote out for hkGeometryProcessing.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkIntVector;
struct __declspec(dllexport) hkGeometryProcessing;

#include <new>
#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/tree/hksortedtree.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.local.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"
#include "havok/common/internal/geometryprocessing/topology/hkgptopology.h"
#include "havok/common/internal/math/hkvector4utilinternal.h"
#include "havok/geometry/internal/algorithms/distance/hkcddistancepointtriangle.h"
#include "havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.h"
#include "havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesstacks.inl"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreecodecs.h"
#include "havok/geometry/internal/datastructures/dynamictree/hkcddynamictreestorages.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/math/vector/hkfourtransposedpointsf.h"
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
template int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfBeginFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> const &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfEndFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> const &);
template int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfBeginFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> const &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfEndFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> const &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfGetFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery> &, int, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> const &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfGetFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery> &, int, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> const &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext &);
template int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfBeginFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> const &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfEndFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> const &);
template int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfBeginFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> const &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfEndFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> const &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfGetFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> &, int, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> const &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfGetFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> &, int, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> const &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext &);
template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfFilterNode<hkGeometryProcessingInternals::TJunctionsQuery, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkGeometryProcessingInternals::TJunctionsQuery &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfPopNode<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfPushFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &, bool);
template int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfSelect<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const *);
template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfFilterNode<hkGeometryProcessingInternals::TJunctionsQuery, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkGeometryProcessingInternals::TJunctionsQuery &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfPopNode<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &);
template int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfProcessChildren<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery>, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const *);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfPushFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &, bool);
template int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfSelect<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const *);
template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfFilterNode<hkGeometryProcessingInternals::NearestFeaturePolicy, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(hkGeometryProcessingInternals::NearestFeaturePolicy &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfPopNode<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfPushFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const &, bool);
template int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfSelect<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>>::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const *);
template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfFilterNode<hkGeometryProcessingInternals::NearestFeaturePolicy, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(hkGeometryProcessingInternals::NearestFeaturePolicy &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfPopNode<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfPushFront<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>>::Default::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const &, bool);
template int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfSelect<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>>::Member::call<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const *);
template void hkArrayUtil::construct<hkGeometryProcessing::SurfaceSampler::Element>(hkGeometryProcessing::SurfaceSampler::Element *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>(hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpIndexedMesh::EdgeMatch>(hkgpIndexedMesh::EdgeMatch *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkGeometryProcessing::SurfaceSampler::Element>(hkGeometryProcessing::SurfaceSampler::Element *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkGeometryProcessingInternals::HashedEdgeValue>(hkGeometryProcessingInternals::HashedEdgeValue *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>(hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpIndexedMesh::SetInfos>(hkgpIndexedMesh::SetInfos *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>(hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>(hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::BaseWrapper<hkGeometryProcessingInternals::TJunctionsQuery>::filterNode<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &) const;
template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::BaseWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>::filterNode<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const &) const;
template hkIntVector const & hkIntVector::getConstant<1>();
template hkIntVector const & hkIntVector::getConstant<2>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<51>();
template unsigned __int64 * hkAllocateStack<unsigned __int64>(int, char const *);
template unsigned __int64 hkClearBits<unsigned __int64, int>(unsigned __int64, int);
template void hkDeallocateStack<unsigned __int64>(unsigned __int64 *, int);
template void hkIntVector::load<1, (hkMathIoMode)1>(unsigned int const *);
template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery>::processNode<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &) const;
template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>::processNode<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const &) const;
template int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>::select<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const *) const;
template struct Emit<void (hkIntVector::*)(), &hkIntVector::splatImmediate32<-1>>;
template void hkIntVector::store<1, (hkMathIoMode)1>(unsigned int *) const;
template void hkAlgorithm::swap<hkGeometryProcessing::IsoVertex>(hkGeometryProcessing::IsoVertex &, hkGeometryProcessing::IsoVertex &);
template hkVector4f *const & hkcdDynamicTree::CodecRaw<unsigned __int64>::typedData<hkVector4f *>() const;
template void hkgpTopology::ulong2uid<hkgpIndexedMeshDefinitions::Triangle>(unsigned __int64, hkgpIndexedMeshDefinitions::Triangle *&, unsigned int &);
template void hkgpTopology::unpackUid<hkgpIndexedMeshDefinitions::Triangle>(unsigned __int64, hkgpIndexedMeshDefinitions::Triangle *&, unsigned int &);
template hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery>::AabbOverlapsWithEarlyExitWrapper(hkGeometryProcessingInternals::TJunctionsQuery &);
template hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::BaseWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>::BaseWrapper(hkGeometryProcessingInternals::NearestFeaturePolicy &);
template hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::BaseWrapper<hkGeometryProcessingInternals::TJunctionsQuery>::BaseWrapper(hkGeometryProcessingInternals::TJunctionsQuery &);
template hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>::ClosestFromPointWrapper(hkGeometryProcessingInternals::NearestFeaturePolicy &);
template hkGeometryProcessing::ConstFunction<hkGeometryProcessing::IFunction<hkVector4f, float>>::ConstFunction(float const &);
template hkcdTreeQueriesStacks::Dynamic<64, unsigned int>::Dynamic(int);
template hkcdTreeQueriesStacks::Dynamic<64, unsigned __int64>::Dynamic(int);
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
template hkcdTreeQueriesStacks::Dynamic<64, unsigned int>::~Dynamic();
template hkcdTreeQueriesStacks::Dynamic<64, unsigned __int64>::~Dynamic();
template hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::~HashTable();
template hkGeometryProcessing::HashTable<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>::~HashTable();
template hkGeometryProcessing::IFunction<hkVector4f, float>::~IFunction();
template hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::~List();
template hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::~List();
template hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::~PoolAllocator();
template hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::~PoolAllocator();
template hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkgpIndexedMesh::SetInfos, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkgpIndexedMesh::EdgeMatch>::~hkArrayBase();
template hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::~hkArrayBase();
template hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>::~hkArrayBase();
template hkArrayBase<hkgpIndexedMesh::SetInfos>::~hkArrayBase();
template hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::~hkArrayBase();
template hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>::~hkArrayBase();
template hkLocalArray<unsigned __int64>::~hkLocalArray();
template hkPointerMap<unsigned __int64, hkgpIndexedMeshDefinitions::Vertex *, hkContainerHeapAllocator>::~hkPointerMap();
template hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::~hkgpAbstractMesh();
template void hkArrayBase<hkgpIndexedMesh::EdgeMatch>::operator delete(void *, unsigned __int64);
template void hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::operator delete(void *, unsigned __int64);
template void hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext & hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext::operator=(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &);
template hkGeometryProcessing::SurfaceSampler::Element const & hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::operator[](int) const;
template hkGeometryProcessingInternals::HashedEdgeValue & hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::operator[](int);
template hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node & hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>::operator[](int);
template hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node const & hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>::operator[](int) const;
template hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator> & hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>::operator[](int);
template hkSimdFloat32 const & hkArrayBase<hkSimdFloat32>::operator[](int) const;
template struct EmitConversion<hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::EdgeIterator, hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::EdgeIterator const *>;
template hkcdDynamicTree::CodecRawUint const * hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext::operator->() const;
template hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::EdgeIterator hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::EdgeIterator::operator++(int);
template hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::EdgeIterator & hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::EdgeIterator::operator++();
template hkgpIndexedMeshDefinitions::Edge hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::EdgeIterator::operator()() const;
template void hkArrayBase<hkgpIndexedMesh::EdgeMatch>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkgpIndexedMesh::SetInfos>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkGeometry::Triangle * hkArrayBase<hkGeometry::Triangle>::_expandBy(hkMemoryAllocator &, int);
template hkGeometryProcessing::SurfaceSampler::Element & hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::_expandOne(hkMemoryAllocator &);
template hkResult hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkVector4f>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkVector4f>::_setSize(hkMemoryAllocator &, int, hkVector4f const &);
template hkgpIndexedMeshDefinitions::Vertex *& hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::apex() const;
template hkFourTransposedPointsf const * hkArrayBase<hkFourTransposedPointsf>::begin() const;
template hkSimdFloat32 * hkArrayBase<hkSimdFloat32>::begin();
template void hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::clear();
template void hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::clear();
template void hkArrayBase<hkgpIndexedMesh::EdgeMatch>::clear();
template void hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::clear();
template void hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::clear();
template void hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>::clear();
template void hkArrayBase<hkgpIndexedMesh::SetInfos>::clear();
template void hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::clear();
template void hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>::clear();
template void hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkgpIndexedMesh::SetInfos, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::collectLeaves(unsigned int, hkArray<unsigned int, hkContainerHeapAllocator> &) const;
template struct Emit<int (hkgpIndexedMeshDefinitions::Vertex::*)(const hkgpIndexedMeshDefinitions::Vertex &) const, &hkgpIndexedMeshDefinitions::Vertex::compare>;
template int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::countLeaves(unsigned int) const;
template hkgpIndexedMeshDefinitions::Vertex *& hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::end() const;
template float hkGeometryProcessing::ConstFunction<hkGeometryProcessing::IFunction<hkVector4f, float>>::evaluate(hkVector4f const &) const;
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unaryStackless<0, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery>>::evaluate(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> const &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery> &);
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unaryStackless<0, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>>::evaluate(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> const &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const &, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> &);
template hkGeometry::Triangle * hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::expandBy(int);
template hkGeometryProcessing::SurfaceSampler::Element & hkArray<hkGeometryProcessing::SurfaceSampler::Element, hkContainerHeapAllocator>::expandOne();
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::fetchChildren(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext *, bool) const;
template int hkArrayBase<hkgpIndexedMesh::EdgeMatch>::getCapacity() const;
template int hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::getCapacity() const;
template int hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::getCapacity() const;
template int hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>::getCapacity() const;
template int hkArrayBase<hkgpIndexedMesh::SetInfos>::getCapacity() const;
template int hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>>::getCapacity() const;
template int hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>::getCapacity() const;
template unsigned int hkcdDynamicTree::CodecRaw<unsigned int>::getData() const;
template hkgpIndexedMeshDefinitions::Triangle * hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::getFirst() const;
template int hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::getFirst() const;
template int hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::getNext(int) const;
template unsigned int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::getRoot() const;
template int hkcdTreeQueriesStacks::Dynamic<64, unsigned int>::getSize() const;
template int hkcdTreeQueriesStacks::Dynamic<64, unsigned __int64>::getSize() const;
template int hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::getSize() const;
template int hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::getSize() const;
template int hkArrayBase<hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node>::getSize() const;
template int hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>>::getSize() const;
template int hkArrayBase<hkFourTransposedPointsf>::getSize() const;
template int hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::getSize() const;
template hkGeometryProcessingInternals::ClusterQueueNode & hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::getValue(int);
template int hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::index() const;
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::initializeRootContext(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext &, bool) const;
template unsigned int hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::ip1mod3(unsigned int);
template unsigned int hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::ip2mod3(unsigned int);
template bool hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::isBound() const;
template bool hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::isEmpty() const;
template bool hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::isNaked() const;
template bool hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::isValid() const;
template hkgpIndexedMeshDefinitions::Edge hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::link() const;
template unsigned __int64 & hkgpAbstractMeshDefinitions::Triangle<hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::BaseTriangle, hkgpIndexedMeshDefinitions::Vertex *>::link(int);
template hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator> & hkGeometryProcessing::HashTable<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>::lookupBucket(int);
template bool hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::needRelease() const;
template bool hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::needRelease() const;
template hkgpIndexedMeshDefinitions::Edge hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::next() const;
template hkgpIndexedMeshDefinitions::Triangle *& hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::BaseTriangle, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::Item::next();
template hkgpIndexedMeshDefinitions::Vertex *& hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item::next();
template struct Emit<int (hkSortedTreeBase::Prng::*)(), &hkSortedTreeBase::Prng::nextInt32>;
template struct Emit<float (hkGeometryProcessing::Prng::*)(), &hkGeometryProcessing::Prng::nextReal>;
template struct Emit<unsigned int (hkGeometryProcessing::Prng::*)(), &hkGeometryProcessing::Prng::nextUint32>;
template struct Emit<unsigned int (hkSortedTreeBase::Prng::*)(), &hkSortedTreeBase::Prng::nextUint32>;
template hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>::pointAabbDistanceSquared(hkVector4f const &, hkAabb const &);
template unsigned int const & hkcdTreeQueriesStacks::Dynamic<64, unsigned int>::pop();
template unsigned __int64 const & hkcdTreeQueriesStacks::Dynamic<64, unsigned __int64>::pop();
template hkgpIndexedMeshDefinitions::Triangle *& hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::BaseTriangle, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::Item::prev();
template hkgpIndexedMeshDefinitions::Vertex *& hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item::prev();
template unsigned int & hkcdTreeQueriesStacks::Dynamic<64, unsigned int>::push();
template unsigned __int64 & hkcdTreeQueriesStacks::Dynamic<64, unsigned __int64>::push();
template void hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::release(hkgpIndexedMeshDefinitions::Triangle *);
template void hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::release(hkgpIndexedMeshDefinitions::Vertex *);
template void hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::release(hkgpIndexedMeshDefinitions::Triangle *);
template void hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::release(hkgpIndexedMeshDefinitions::Vertex *);
template void hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::releasePool(hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>::Pool *);
template void hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::releasePool(hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>::Pool *);
template hkResult hkArray<hkGeometryProcessing::SurfaceSampler::Element, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkVector4f, hkContainerHeapAllocator>::reserveExactly(int);
template void hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Triangle, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>>::reset();
template void hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpAbstractMeshDefinitions::List<hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::VertexBase, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator>>::reset();
template void hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>::reset();
template struct Emit<void (hkSortedTreeBase::Prng::*)(), &hkSortedTreeBase::Prng::reset>;
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::setContextFromSlot(unsigned int const &, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext &, bool) const;
template void hkArray<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkVector4f, hkContainerHeapAllocator>::setSize(int, hkVector4f const &);
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::setSlotFromContext(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext const &, unsigned int &) const;
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::setSlotFromContext(hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const &, unsigned __int64 &) const;
template hkgpIndexedMeshDefinitions::Vertex *& hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::start() const;
template hkgpIndexedMeshDefinitions::Triangle * hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex *>::triangle() const;
template unsigned int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::updateAabbFromChildrenAndCheckContainement(unsigned __int64, hkAabb const &);
template hkgpIndexedMeshDefinitions::Vertex *& hkgpAbstractMeshDefinitions::Triangle<hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::BaseTriangle, hkgpIndexedMeshDefinitions::Vertex *>::vertex(int);
template hkBool hkLocalArray<unsigned __int64>::wasReallocated() const;

template hkFourTransposedPointsf * hkArrayBase<hkFourTransposedPointsf>::_expandBy(hkMemoryAllocator &, int);
template hkFourTransposedPointsf * hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>::expandBy(int);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkgpIndexedMeshDefinitions::Triangle * a0, unsigned int a1) { ::new (p) hkgpIndexedMeshDefinitions::Edge(a0, a1); }
void EmitCall2(void *p, unsigned __int64 a0) { ::new (p) hkgpIndexedMeshDefinitions::Edge(a0); }
void EmitCall3(void *p, int a0, float a1) { ::new (p) hkGeometryProcessing::IsoVertex(a0, a1); }
void EmitCall4(void *p) { ::new (p) hkSortedTreeBase::Prng(); }
#pragma inline_depth()
