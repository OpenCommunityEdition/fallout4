// The inline functions and templates of headers that the original's compiler wrote out for hkgpConvexHull.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/header/hkmathheadermxclasses.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/sphere/hksphere.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/geometryprocessing/convexhull/hkgpconvexhullinternals.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/math/vector/hkfourtransposedpointsf.h"
#include "havok/source/common/internal/geometryprocessing/convexhull/hkgpconvexhull.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#endif

template int hkPointerMap<hkgpConvexHullImpl::Triangle *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template int hkPointerMap<hkgpConvexHullImpl::Vertex *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template hkgpConvexHullImpl::Vertex * hkPointerMap<hkgpConvexHullImpl::Vertex *, hkgpConvexHullImpl::Vertex *, hkContainerHeapAllocator>::LoadCast<hkgpConvexHullImpl::Vertex *>(unsigned __int64);
template unsigned __int64 hkPointerMap<hkgpConvexHullImpl::Triangle *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hkgpConvexHullImpl::Vertex *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hkgpConvexHullImpl::Triangle *, int, hkContainerHeapAllocator>::StoreCast<hkgpConvexHullImpl::Triangle *>(hkgpConvexHullImpl::Triangle *);
template unsigned __int64 hkPointerMap<hkgpConvexHullImpl::Vertex *, int, hkContainerHeapAllocator>::StoreCast<hkgpConvexHullImpl::Vertex *>(hkgpConvexHullImpl::Vertex *);
template unsigned __int64 hkPointerMap<hkgpConvexHullImpl::Vertex *, hkgpConvexHullImpl::Vertex *, hkContainerHeapAllocator>::StoreCast<hkgpConvexHullImpl::Vertex *>(hkgpConvexHullImpl::Vertex *);
template hkArray<hkVector4f, hkContainerHeapAllocator> * hkMemoryAllocator::_bufAlloc<hkArray<hkVector4f, hkContainerHeapAllocator>>(int &);
template hkSphere * hkMemoryAllocator::_bufAlloc<hkSphere>(int &);
template void hkMxVectorf_Implementation::addMXV_MXV_MXV<4>(hkVector4f *, hkVector4f const *);
template void hkArray<int, hkContainerHeapAllocator>::append<int>(hkArrayBase<int> const &);
template void hkArrayUtil::construct<hkgpConvexHullImpl::SortedEdge>(hkgpConvexHullImpl::SortedEdge *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkgpConvexHullImpl::SortedTriangle>(hkgpConvexHullImpl::SortedTriangle *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkgpConvexHullImpl::Vertex>(hkgpConvexHullImpl::Vertex *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkArray<int, hkContainerHeapAllocator>>(hkArray<int, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkArray<hkVector4f, hkContainerHeapAllocator>>(hkArray<hkVector4f, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkSphere>(hkSphere *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<int>(int *, int, int const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkgpConvexHullImpl::Triangle *>(hkgpConvexHullImpl::Triangle **, int, hkgpConvexHullImpl::Triangle *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkgpConvexHullImpl::Vertex *>(hkgpConvexHullImpl::Vertex **, int, hkgpConvexHullImpl::Vertex *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkgpConvexHull *>(hkgpConvexHull **, int, hkgpConvexHull *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkgpConvexHullImpl::Edge>(hkgpConvexHullImpl::Edge *, int, hkgpConvexHullImpl::Edge const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpConvexHullImpl::Triangle *>(hkgpConvexHullImpl::Triangle **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkgpConvexHullImpl::Vertex *>(hkgpConvexHullImpl::Vertex **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkgpConvexHull *>(hkgpConvexHull **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkgpConvexHullImpl::Edge>(hkgpConvexHullImpl::Edge *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpConvexHullImpl::SortedEdge>(hkgpConvexHullImpl::SortedEdge *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpConvexHullImpl::SortedTriangle>(hkgpConvexHullImpl::SortedTriangle *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpConvexHullImpl::Vertex>(hkgpConvexHullImpl::Vertex *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<int, hkContainerHeapAllocator>>(hkArray<int, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<hkVector4f, hkContainerHeapAllocator>>(hkArray<hkVector4f, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkFourTransposedPointsf>(hkFourTransposedPointsf *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkSphere>(hkSphere *, int, hkTrait::TraitBool<0>);
template void hkAlgorithm::explicitStackQuickSort<unsigned int>(unsigned int *, int);
template hkSimdFloat32 const hkSimdFloat32::getConstant<22>();
template int hkVector4f::getIndexOfMinAbsComponent<3>() const;
template int hkVector4f::getIndexOfMinComponent<3>() const;
template hkVector4f const & hkMxVectorf<3>::getVector<1>() const;
template hkVector4f const & hkMxVectorf<3>::getVector<2>() const;
template hkVector4f const & hkMxVectorf<3>::getVector<0>() const;
template hkgpConvexHullImpl::Edge const * hkAddByteOffsetConst<hkgpConvexHullImpl::Edge>(hkgpConvexHullImpl::Edge const *, __int64);
template hkMxVector<4> * hkAllocateStack<hkMxVector<4>>(int, char const *);
template void hkDeallocateStack<hkMxVector<4>>(hkMxVector<4> *, int);
template void hkMxVectorf<4>::horizontalAdd<4>(hkVector4f &) const;
template void hkMxVectorf<4>::horizontalMax<4>(hkVector4f &) const;

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
float (*phkMath_pow)(const float, const float) = &hkMath::pow;
#endif
