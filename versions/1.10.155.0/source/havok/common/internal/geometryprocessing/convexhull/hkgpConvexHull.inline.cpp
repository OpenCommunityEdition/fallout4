// The inline functions and templates of headers that the original's compiler wrote out for hkgpConvexHull.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkgpConvexHull;
class __declspec(dllexport) hkgpConvexHullImpl;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hkgpTopology;
class __declspec(dllexport) hkMatrix4f;
class __declspec(dllexport) hkSphere;
struct __declspec(dllexport) hkGeometryProcessing;

#include <new>
#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/header/hkmathheadermxclasses.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/mx/hkmxrealf.h"
#include "havok/common/base/math/vector/mx/hkmxsinglef.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.inl"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/geometry/sphere/hksphere.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpcgo.h"
#include "havok/common/internal/geometryprocessing/convexhull/hkgpconvexhull.h"
#include "havok/common/internal/geometryprocessing/convexhull/hkgpconvexhull.local.h"
#include "havok/common/internal/geometryprocessing/convexhull/hkgpconvexhullinternals.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/common/internal/geometryprocessing/topology/hkgptopology.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/math/vector/hkfourtransposedpointsf.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/internal/geometryprocessing/convexhull/hkgpconvexhull.h"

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
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
float (*phkMath_pow)(const float, const float) = &hkMath::pow;
template int hkPointerMap<hkgpConvexHullImpl::Triangle *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template int hkPointerMap<hkgpConvexHullImpl::Vertex *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template hkgpConvexHullImpl::Vertex * hkPointerMap<hkgpConvexHullImpl::Vertex *, hkgpConvexHullImpl::Vertex *, hkContainerHeapAllocator>::LoadCast<hkgpConvexHullImpl::Vertex *>(unsigned __int64);
template unsigned __int64 hkPointerMap<hkgpConvexHullImpl::Triangle *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hkgpConvexHullImpl::Vertex *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hkgpConvexHullImpl::Triangle *, int, hkContainerHeapAllocator>::StoreCast<hkgpConvexHullImpl::Triangle *>(hkgpConvexHullImpl::Triangle *);
template unsigned __int64 hkPointerMap<hkgpConvexHullImpl::Vertex *, int, hkContainerHeapAllocator>::StoreCast<hkgpConvexHullImpl::Vertex *>(hkgpConvexHullImpl::Vertex *);
template unsigned __int64 hkPointerMap<hkgpConvexHullImpl::Vertex *, hkgpConvexHullImpl::Vertex *, hkContainerHeapAllocator>::StoreCast<hkgpConvexHullImpl::Vertex *>(hkgpConvexHullImpl::Vertex *);
template EdgeCollapseData * hkMemoryAllocator::_bufAlloc<EdgeCollapseData>(int &);
template hkArray<hkVector4f, hkContainerHeapAllocator> * hkMemoryAllocator::_bufAlloc<hkArray<hkVector4f, hkContainerHeapAllocator>>(int &);
template hkSphere * hkMemoryAllocator::_bufAlloc<hkSphere>(int &);
template void hkMxVectorf_Implementation::addMXV_MXV_MXV<4>(hkVector4f *, hkVector4f const *);
template void hkArray<int, hkContainerHeapAllocator>::append<int>(hkArrayBase<int> const &);
template bool hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::applyFan<hkgpConvexHullImpl::FanIncrementAndCheck>(hkgpConvexHullImpl::FanIncrementAndCheck &) const;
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
template void hkArrayUtil::destruct<EdgeCollapseData>(EdgeCollapseData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<EdgeData>(EdgeData *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpConvexHullImpl::SortedEdge>(hkgpConvexHullImpl::SortedEdge *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpConvexHullImpl::SortedTriangle>(hkgpConvexHullImpl::SortedTriangle *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpConvexHullImpl::Vertex>(hkgpConvexHullImpl::Vertex *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<VertexInfo>(VertexInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<int, hkContainerHeapAllocator>>(hkArray<int, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<hkVector4f, hkContainerHeapAllocator>>(hkArray<hkVector4f, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkFourTransposedPointsf>(hkFourTransposedPointsf *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkSphere>(hkSphere *, int, hkTrait::TraitBool<0>);
template void hkAlgorithm::explicitStackQuickSort<unsigned int>(unsigned int *, int);
template void hkgpConvexHullImpl::fetchWorldPositions<hkgpConvexHullImpl::PositionAsSource>(hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
template void hkgpConvexHullImpl::fetchWorldPositions<hkgpConvexHullImpl::PositionAsTransform>(hkArray<hkVector4f, hkContainerHeapAllocator> &) const;
template hkSimdFloat32 const hkSimdFloat32::getConstant<22>();
template void hkgpConvexHullImpl::getFarthestVertex<hkgpConvexHullImpl::PositionAsSource>(hkVector4f const &, hkVector4f &) const;
template int hkVector4f::getIndexOfMinAbsComponent<3>() const;
template int hkVector4f::getIndexOfMinComponent<3>() const;
template hkVector4f const & hkMxVectorf<3>::getVector<1>() const;
template hkVector4f const & hkMxVectorf<3>::getVector<2>() const;
template hkVector4f const & hkMxVectorf<3>::getVector<0>() const;
template hkgpConvexHullImpl::Edge const * hkAddByteOffsetConst<hkgpConvexHullImpl::Edge>(hkgpConvexHullImpl::Edge const *, __int64);
template VertexInfo * hkAllocateStack<VertexInfo>(int, char const *);
template hkMxVector<4> * hkAllocateStack<hkMxVector<4>>(int, char const *);
template void hkDeallocateStack<VertexInfo>(VertexInfo *, int);
template void hkDeallocateStack<hkMxVector<4>>(hkMxVector<4> *, int);
template void hkMxVectorf<4>::horizontalAdd<4>(hkVector4f &) const;
template void hkMxVectorf<4>::horizontalMax<4>(hkVector4f &) const;
template hkSimdFloat32 const hkVector4f::horizontalMul<4>() const;
template struct Emit<void (*)(hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::leftCH<1>>;
template void hkMxVectorf_Implementation::leftCH<2>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf<4>::length<3, (hkMathAccuracyMode)2, (hkMathNegSqrtMode)1>(hkMxRealf<4> &) const;
template void hkIntVector::load<3, (hkMathIoMode)1>(unsigned int const *);
template void hkMemUtil::memCpyOneAligned<32, 16>(void *, void const *);
template void hkMxVectorf_Implementation::mulMXV_MXV_MXV<2>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::mulMXV_MXV_MXV<3>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::mulSH<4>(hkVector4f *, hkVector4f const &);
template __int64 hkgpConvexHullImpl::mul_32x32<__int64>(int, int);
template void hkAlgorithm::quickSort<hkgpConvexHullImpl::Triangle *, hkgpConvexHullImpl::Triangle::SortByPlaneId>(hkgpConvexHullImpl::Triangle **, int, hkgpConvexHullImpl::Triangle::SortByPlaneId);
template void hkAlgorithm::quickSort<hkgpConvexHullImpl::SortedEdge>(hkgpConvexHullImpl::SortedEdge *, int);
template void hkAlgorithm::quickSort<hkgpConvexHullImpl::SortedEdge, hkAlgorithm::less<hkgpConvexHullImpl::SortedEdge>>(hkgpConvexHullImpl::SortedEdge *, int, hkAlgorithm::less<hkgpConvexHullImpl::SortedEdge>);
template void hkAlgorithm::quickSort<hkgpConvexHullImpl::SortedTriangle>(hkgpConvexHullImpl::SortedTriangle *, int);
template void hkAlgorithm::quickSort<hkgpConvexHullImpl::SortedTriangle, hkAlgorithm::less<hkgpConvexHullImpl::SortedTriangle>>(hkgpConvexHullImpl::SortedTriangle *, int, hkAlgorithm::less<hkgpConvexHullImpl::SortedTriangle>);
template void hkAlgorithm::quickSortRecursive<hkgpConvexHullImpl::Triangle *, hkgpConvexHullImpl::Triangle::SortByPlaneId>(hkgpConvexHullImpl::Triangle **, int, int, hkgpConvexHullImpl::Triangle::SortByPlaneId);
template void hkAlgorithm::quickSortRecursive<hkgpConvexHullImpl::SortedEdge, hkAlgorithm::less<hkgpConvexHullImpl::SortedEdge>>(hkgpConvexHullImpl::SortedEdge *, int, int, hkAlgorithm::less<hkgpConvexHullImpl::SortedEdge>);
template void hkAlgorithm::quickSortRecursive<hkgpConvexHullImpl::SortedTriangle, hkAlgorithm::less<hkgpConvexHullImpl::SortedTriangle>>(hkgpConvexHullImpl::SortedTriangle *, int, int, hkAlgorithm::less<hkgpConvexHullImpl::SortedTriangle>);
template void hkMxVectorf_Implementation::reduceAddH<2>(hkVector4f const *, hkVector4f &);
template void hkMxVectorf_Implementation::reduceAddH<3>(hkVector4f const *, hkVector4f &);
template struct Emit<void (*)(hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::rightCH<1>>;
template void hkMxVectorf_Implementation::rightCH<2>(hkVector4f *, hkVector4f const *);
template struct Emit<void (*)(hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::setAbsMXV_MXV_MXV<1>>;
template void hkMxVectorf_Implementation::setAbsMXV_MXV_MXV<2>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setAbsMXV_MXV_MXV<3>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setAbsMXV_MXV_MXV<4>(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::setAddH<2>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setAddH<3>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setAddH<4>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template struct Emit<void (*)(hkVector4f *, const hkVector4f &), &hkMxVectorf_Implementation::setAllH<1>>;
template void hkMxVectorf_Implementation::setAllH<2>(hkVector4f *, hkVector4f const &);
template void hkMxVectorf_Implementation::setAllH<3>(hkVector4f *, hkVector4f const &);
template void hkMxVectorf_Implementation::setAllH<4>(hkVector4f *, hkVector4f const &);
template void hkMxVectorf_Implementation::setCrossH<2>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setCrossH<3>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkVector4f::setDiv<(hkMathAccuracyMode)0, (hkMathDivByZeroMode)3>(hkVector4f const &, hkVector4f const &);
template void hkMatrix3f::setElement<0, 0>(hkSimdFloat32 const &);
template struct Emit<void (*)(hkVector4f *, const hkVector4f *, const hkVector4f *), &hkMxVectorf_Implementation::setMaxH<1>>;
template void hkMxVectorf_Implementation::setMaxH<2>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setMaxH<3>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template void hkMxVectorf_Implementation::setMaxH<4>(hkVector4f *, hkVector4f const *, hkVector4f const *);
template struct Emit<void (*)(hkVector4f *), &hkMxVectorf_Implementation::setZeroH<1>>;
template void hkMxVectorf_Implementation::setZeroH<2>(hkVector4f *);
template void hkMxVectorf_Implementation::setZeroH<3>(hkVector4f *);
template void hkMxVectorf_Implementation::setZeroH<4>(hkVector4f *);
template void hkIntVector::store<3, (hkMathIoMode)1>(unsigned int *) const;
template struct Emit<void (*)(hkVector4f *, const hkVector4f &), &hkMxVectorf_Implementation::subSH<1>>;
template void hkMxVectorf_Implementation::subSH<2>(hkVector4f *, hkVector4f const &);
template void hkMxVectorf_Implementation::subSH<3>(hkVector4f *, hkVector4f const &);
template void hkAlgorithm::swap<int>(int &, int &);
template void hkAlgorithm::swap<hkSimdFloat32>(hkSimdFloat32 &, hkSimdFloat32 &);
template void hkgpTopology::ulong2uid<hkgpConvexHullImpl::Triangle>(unsigned __int64, hkgpConvexHullImpl::Triangle *&, unsigned int &);
template void hkgpTopology::unpackUid<hkgpConvexHullImpl::Triangle>(unsigned __int64, hkgpConvexHullImpl::Triangle *&, unsigned int &);
template hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::Edge(unsigned __int64 const &);
template hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::Edge(hkgpConvexHullImpl::Triangle *, unsigned int);
template hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::Edge();
template hkgpConvexHullImpl::FanVolume<hkgpConvexHullImpl::PositionAsTransform>::FanVolume(hkgpConvexHullImpl *);
template hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle, hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>>::List();
template hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::List();
template hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::PoolAllocator();
template hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>::PoolAllocator();
template hkgpConvexHullImpl::SortedValue<hkgpConvexHullImpl::Edge, float, -1>::SortedValue();
template hkgpAbstractMeshDefinitions::Triangle<hkgpConvexHullImpl::Triangle, hkgpConvexHull::Triangle, hkgpConvexHullImpl::Vertex *>::Triangle(hkgpAbstractMeshDefinitions::Triangle<hkgpConvexHullImpl::Triangle, hkgpConvexHull::Triangle, hkgpConvexHullImpl::Vertex *> const &);
template hkgpAbstractMeshDefinitions::Vertex<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex>::Vertex(hkgpAbstractMeshDefinitions::Vertex<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex> const &);
template hkgpAbstractMeshDefinitions::Vertex<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex>::Vertex();
template hkArray<int, hkContainerTempAllocator>::hkArray(int);
template hkArray<int, hkContainerTempAllocator>::hkArray(int, int const &);
template hkArray<unsigned int, hkContainerTempAllocator>::hkArray();
template hkArray<hkgpConvexHullImpl::Triangle *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkgpConvexHullImpl::Vertex *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkgpConvexHullImpl::Edge, hkContainerHeapAllocator>::hkArray();
template hkArray<EdgeData, hkContainerTempAllocator>::hkArray();
template hkArray<hkgpConvexHullImpl::SortedEdge, hkContainerHeapAllocator>::hkArray();
template hkArray<hkgpConvexHullImpl::SortedTriangle, hkContainerHeapAllocator>::hkArray();
template hkArray<hkgpConvexHullImpl::Vertex, hkContainerHeapAllocator>::hkArray();
template hkArray<VertexInfo, hkContainerHeapAllocator>::hkArray();
template hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkArray<hkVector4f, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkAabb, hkContainerTempAllocator>::hkArray(int, hkAabb const &);
template hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>::hkArray();
template hkArray<hkSphere, hkContainerTempAllocator>::hkArray(int);
template hkArray<hkSphere, hkContainerTempAllocator>::hkArray();
template hkArrayBase<hkgpConvexHullImpl::Triangle *>::hkArrayBase();
template hkArrayBase<hkgpConvexHullImpl::Vertex *>::hkArrayBase();
template hkArrayBase<hkgpConvexHullImpl::Edge>::hkArrayBase();
template hkArrayBase<EdgeCollapseData>::hkArrayBase();
template hkArrayBase<EdgeData>::hkArrayBase();
template hkArrayBase<hkgpConvexHullImpl::SortedEdge>::hkArrayBase();
template hkArrayBase<hkgpConvexHullImpl::SortedTriangle>::hkArrayBase();
template hkArrayBase<hkgpConvexHullImpl::Vertex>::hkArrayBase();
template hkArrayBase<VertexInfo>::hkArrayBase();
template hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::hkArrayBase();
template hkArrayBase<hkArray<hkVector4f, hkContainerHeapAllocator>>::hkArrayBase();
template hkArrayBase<hkFourTransposedPointsf>::hkArrayBase();
template hkArrayBase<hkSphere>::hkArrayBase();
template hkFixedArray<hkMxVector<4>>::hkFixedArray();
template hkInplaceArray<unsigned short, 32, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkLocalArray<VertexInfo>::hkLocalArray(int);
template hkLocalBuffer<hkMxVector<4>>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkMxVector<4> *>::hkPadSpu();
template hkPointerMap<hkgpConvexHullImpl::Triangle *, int, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<hkgpConvexHullImpl::Vertex *, int, hkContainerHeapAllocator>::hkPointerMap();
template hkPointerMap<hkgpConvexHullImpl::Vertex *, hkgpConvexHullImpl::Vertex *, hkContainerHeapAllocator>::hkPointerMap();
template hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::EdgeIterator::EdgeIterator(hkgpConvexHullImpl::Edge);
template hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle, hkgpConvexHull::Triangle, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>>::Item::Item(hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle, hkgpConvexHull::Triangle, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>>::Item const &);
template hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item::Item(hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item const &);
template hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item::Item();
template hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::TriangleIterator::TriangleIterator(hkgpConvexHullImpl::Triangle *);
template hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::VertexIterator::VertexIterator(hkgpConvexHullImpl::Vertex *);
template hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle, hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>>::~List();
template hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::~List();
template hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::~PoolAllocator();
template hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>::~PoolAllocator();
template hkArray<hkgpConvexHullImpl::Triangle *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkgpConvexHullImpl::Vertex *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkgpConvexHullImpl::Edge, hkContainerHeapAllocator>::~hkArray();
template hkArray<EdgeCollapseData, hkContainerTempAllocator>::~hkArray();
template hkArray<EdgeData, hkContainerTempAllocator>::~hkArray();
template hkArray<hkgpConvexHullImpl::SortedEdge, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkgpConvexHullImpl::SortedTriangle, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkgpConvexHullImpl::Vertex, hkContainerHeapAllocator>::~hkArray();
template hkArray<VertexInfo, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkArray<hkVector4f, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkSphere, hkContainerTempAllocator>::~hkArray();
template hkArrayBase<hkgpConvexHullImpl::Triangle *>::~hkArrayBase();
template hkArrayBase<hkgpConvexHullImpl::Vertex *>::~hkArrayBase();
template hkArrayBase<hkgpConvexHullImpl::Edge>::~hkArrayBase();
template hkArrayBase<EdgeCollapseData>::~hkArrayBase();
template hkArrayBase<EdgeData>::~hkArrayBase();
template hkArrayBase<hkgpConvexHullImpl::SortedEdge>::~hkArrayBase();
template hkArrayBase<hkgpConvexHullImpl::SortedTriangle>::~hkArrayBase();
template hkArrayBase<hkgpConvexHullImpl::Vertex>::~hkArrayBase();
template hkArrayBase<VertexInfo>::~hkArrayBase();
template hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::~hkArrayBase();
template hkArrayBase<hkArray<hkVector4f, hkContainerHeapAllocator>>::~hkArrayBase();
template hkArrayBase<hkFourTransposedPointsf>::~hkArrayBase();
template hkArrayBase<hkSphere>::~hkArrayBase();
template hkInplaceArray<unsigned short, 32, hkContainerHeapAllocator>::~hkInplaceArray();
template hkLocalArray<VertexInfo>::~hkLocalArray();
template hkLocalBuffer<hkMxVector<4>>::~hkLocalBuffer();
template hkPointerMap<hkgpConvexHullImpl::Triangle *, int, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<hkgpConvexHullImpl::Vertex *, int, hkContainerHeapAllocator>::~hkPointerMap();
template hkPointerMap<hkgpConvexHullImpl::Vertex *, hkgpConvexHullImpl::Vertex *, hkContainerHeapAllocator>::~hkPointerMap();
template hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::~hkgpAbstractMesh();
template void * hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::Pool::operator new(unsigned __int64, void *);
template void * hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>::Pool::operator new(unsigned __int64, void *);
template void hkArrayBase<hkVector4f>::operator delete(void *, unsigned __int64);
template void hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::operator delete(void *, unsigned __int64);
template hkgpAbstractMeshDefinitions::Vertex<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex> & hkgpAbstractMeshDefinitions::Vertex<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex>::operator=(hkgpAbstractMeshDefinitions::Vertex<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex> const &);
template void hkPadSpu<hkMxVector<4> *>::operator=(hkMxVector<4> *);
template hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item & hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item::operator=(hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item const &);
template bool hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::operator!=(hkgpConvexHullImpl::Edge const &) const;
template hkgpConvexHullImpl::Triangle *& hkArrayBase<hkgpConvexHullImpl::Triangle *>::operator[](int);
template hkgpConvexHullImpl::Vertex *& hkArrayBase<hkgpConvexHullImpl::Vertex *>::operator[](int);
template hkgpConvexHull *& hkArrayBase<hkgpConvexHull *>::operator[](int);
template EdgeCollapseData & hkArrayBase<EdgeCollapseData>::operator[](int);
template EdgeData & hkArrayBase<EdgeData>::operator[](int);
template hkgpConvexHullImpl::SortedEdge & hkArrayBase<hkgpConvexHullImpl::SortedEdge>::operator[](int);
template hkgpConvexHullImpl::SortedTriangle & hkArrayBase<hkgpConvexHullImpl::SortedTriangle>::operator[](int);
template hkgpConvexHullImpl::Vertex & hkArrayBase<hkgpConvexHullImpl::Vertex>::operator[](int);
template hkgpConvexHullImpl::Vertex const & hkArrayBase<hkgpConvexHullImpl::Vertex>::operator[](int) const;
template VertexInfo & hkArrayBase<VertexInfo>::operator[](int);
template hkArray<int, hkContainerHeapAllocator> & hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::operator[](int);
template hkArray<hkVector4f, hkContainerHeapAllocator> & hkArrayBase<hkArray<hkVector4f, hkContainerHeapAllocator>>::operator[](int);
template hkSphere & hkArrayBase<hkSphere>::operator[](int);
template hkMxVector<4> & hkFixedArray<hkMxVector<4>>::operator[](int);
template struct EmitConversion<hkPadSpu<hkMxVector<4> *>, hkMxVector<4> *>;
template struct EmitConversion<hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::EdgeIterator, hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::EdgeIterator const *>;
template struct EmitConversion<hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::TriangleIterator, hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::TriangleIterator const *>;
template struct EmitConversion<hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::VertexIterator, hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::VertexIterator const *>;
template hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::EdgeIterator & hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::EdgeIterator::operator++();
template hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::TriangleIterator & hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::TriangleIterator::operator++();
template hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::VertexIterator & hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::VertexIterator::operator++();
template bool hkgpConvexHullImpl::SortedValue<hkgpConvexHullImpl::Triangle *, float, 1>::operator<(hkgpConvexHullImpl::SortedValue<hkgpConvexHullImpl::Triangle *, float, 1> const &) const;
template bool hkgpConvexHullImpl::SortedValue<hkgpConvexHullImpl::Edge, float, -1>::operator<(hkgpConvexHullImpl::SortedValue<hkgpConvexHullImpl::Edge, float, -1> const &) const;
template unsigned int hkAlgorithm::less<hkgpConvexHullImpl::SortedEdge>::operator()(hkgpConvexHullImpl::SortedEdge const &, hkgpConvexHullImpl::SortedEdge const &);
template unsigned int hkAlgorithm::less<hkgpConvexHullImpl::SortedTriangle>::operator()(hkgpConvexHullImpl::SortedTriangle const &, hkgpConvexHullImpl::SortedTriangle const &);
template hkgpConvexHullImpl::Edge hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::EdgeIterator::operator()() const;
template struct Emit<bool (hkgpConvexHullImpl::Triangle::SortByPlaneId::*)(const hkgpConvexHullImpl::Triangle *, const hkgpConvexHullImpl::Triangle *) const, &hkgpConvexHullImpl::Triangle::SortByPlaneId::operator()>;
template hkgpConvexHullImpl::Triangle * hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::TriangleIterator::operator()() const;
template hkgpConvexHullImpl::Vertex * hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::VertexIterator::operator()() const;
template hkgpConvexHullImpl::Vertex * hkPointerMapCast<hkgpConvexHullImpl::Vertex *, unsigned __int64>::LoadCast(unsigned __int64);
template unsigned __int64 hkPointerMapCast<hkgpConvexHullImpl::Triangle *, unsigned __int64>::StoreCast(hkgpConvexHullImpl::Triangle *);
template unsigned __int64 hkPointerMapCast<hkgpConvexHullImpl::Vertex *, unsigned __int64>::StoreCast(hkgpConvexHullImpl::Vertex *);
template void hkArrayBase<int>::_append(hkMemoryAllocator &, int const *, int);
template void hkArrayBase<hkgpConvexHullImpl::Triangle *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkgpConvexHullImpl::Vertex *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkgpConvexHullImpl::Edge>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<EdgeCollapseData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<EdgeData>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkgpConvexHullImpl::SortedEdge>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkgpConvexHullImpl::SortedTriangle>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkgpConvexHullImpl::Vertex>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<VertexInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkArray<hkVector4f, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkFourTransposedPointsf>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkSphere>::_clearAndDeallocate(hkMemoryAllocator &);
template hkgpConvexHullImpl::SortedEdge & hkArrayBase<hkgpConvexHullImpl::SortedEdge>::_expandOne(hkMemoryAllocator &);
template hkSphere & hkArrayBase<hkSphere>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkVector4f>::_optimizeCapacity(hkMemoryAllocator &, int, unsigned int);
template void hkArrayBase<hkgpConvexHullImpl::Vertex *>::_pushBack(hkMemoryAllocator &, hkgpConvexHullImpl::Vertex *const &);
template void hkArrayBase<hkgpConvexHull *>::_pushBack(hkMemoryAllocator &, hkgpConvexHull *const &);
template void hkArrayBase<hkgpConvexHullImpl::Edge>::_pushBack(hkMemoryAllocator &, hkgpConvexHullImpl::Edge const &);
template hkResult hkArrayBase<hkgpConvexHullImpl::Triangle *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkgpConvexHullImpl::Vertex *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<EdgeData>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkgpConvexHullImpl::Vertex>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<VertexInfo>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkSphere>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkgpConvexHullImpl::SortedEdge>::_reserveExactly(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkgpConvexHullImpl::SortedTriangle>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<EdgeCollapseData>::_setDataUnchecked(EdgeCollapseData *, int, int);
template void hkArrayBase<hkArray<hkVector4f, hkContainerHeapAllocator>>::_setDataUnchecked(hkArray<hkVector4f, hkContainerHeapAllocator> *, int, int);
template void hkArrayBase<hkSphere>::_setDataUnchecked(hkSphere *, int, int);
template void hkArrayBase<hkgpConvexHullImpl::Vertex>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);
template void hkMxVectorf<4>::add(hkMxVectorf<4> const &);
template hkgpConvexHullImpl::Triangle * hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle, hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>>::allocate(hkgpConvexHullImpl::Triangle const &);
template hkgpConvexHullImpl::Vertex * hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::allocate(hkgpConvexHullImpl::Vertex const &);
template hkgpConvexHullImpl::Triangle * hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::allocate(hkgpConvexHullImpl::Triangle const &);
template hkgpConvexHullImpl::Vertex * hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>::allocate(hkgpConvexHullImpl::Vertex const &);
template hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::Item * hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::allocateItem();
template hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>::Item * hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>::allocateItem();
template hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::Pool * hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::allocateNewPool();
template hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>::Pool * hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>::allocateNewPool();
template hkgpConvexHullImpl::Vertex *& hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::apex() const;
template void hkArray<int, hkContainerHeapAllocator>::append(int const *, int);
template void hkMxVectorf_Implementation::hAddH<4, 4>::apply(hkMxVectorf<4> const &, hkVector4f &);
template void hkMxVectorf_Implementation::hMaxH<4, 4>::apply(hkMxVectorf<4> const &, hkVector4f &);
template void hkMxVectorf_Implementation::revertH<1, 2>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::revertH<2, 1>::apply(hkVector4f *, hkVector4f const *);
template void hkMxVectorf_Implementation::revertH<3, 0>::apply(hkVector4f *, hkVector4f const *);
template hkgpConvexHullImpl::Edge & hkArrayBase<hkgpConvexHullImpl::Edge>::back();
template hkSphere * hkArrayBase<hkSphere>::begin();
template hkMxVector<4> * hkFixedArray<hkMxVector<4>>::begin();
template void hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::bind(hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *> const &) const;
template void hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::clear();
template void hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>::clear();
template void hkArrayBase<hkgpConvexHullImpl::Triangle *>::clear();
template void hkArrayBase<hkgpConvexHullImpl::Vertex *>::clear();
template void hkArrayBase<hkgpConvexHull *>::clear();
template void hkArrayBase<hkgpConvexHullImpl::Edge>::clear();
template void hkArrayBase<EdgeCollapseData>::clear();
template void hkArrayBase<EdgeData>::clear();
template void hkArrayBase<hkgpConvexHullImpl::SortedEdge>::clear();
template void hkArrayBase<hkgpConvexHullImpl::SortedTriangle>::clear();
template void hkArrayBase<hkgpConvexHullImpl::Vertex>::clear();
template void hkArrayBase<VertexInfo>::clear();
template void hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::clear();
template void hkArrayBase<hkArray<hkVector4f, hkContainerHeapAllocator>>::clear();
template void hkArrayBase<hkFourTransposedPointsf>::clear();
template void hkArrayBase<hkSphere>::clear();
template void hkArray<hkgpConvexHullImpl::Triangle *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkgpConvexHullImpl::Vertex *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkgpConvexHullImpl::Edge, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<EdgeCollapseData, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<EdgeData, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkgpConvexHullImpl::SortedEdge, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkgpConvexHullImpl::SortedTriangle, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkgpConvexHullImpl::Vertex, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<VertexInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkArray<hkVector4f, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkSphere, hkContainerTempAllocator>::clearAndDeallocate();
template struct Emit<int (hkgpConvexHullImpl::Vertex::*)(const hkgpConvexHullImpl::Vertex &) const, &hkgpConvexHullImpl::Vertex::compare>;
template hkgpConvexHullImpl::Vertex *& hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::end() const;
template hkgpConvexHullImpl::SortedTriangle * hkArrayBase<hkgpConvexHullImpl::SortedTriangle>::expandByUnchecked(int);
template hkgpConvexHullImpl::SortedEdge & hkArray<hkgpConvexHullImpl::SortedEdge, hkContainerHeapAllocator>::expandOne();
template hkSphere & hkArray<hkSphere, hkContainerTempAllocator>::expandOne();
template hkVector4f & hkArray<hkVector4f, hkContainerTempAllocator>::expandOne();
template struct Emit<const hkVector4f & (*)(const hkgpConvexHullImpl *, const hkgpConvexHullImpl::Vertex *), &hkgpConvexHullImpl::PositionAsSource::get>;
template struct Emit<hkVector4f (*)(const hkgpConvexHullImpl *, const hkgpConvexHullImpl::Vertex *), &hkgpConvexHullImpl::PositionAsTransform::get>;
template int hkArrayBase<hkgpConvexHullImpl::Triangle *>::getCapacity() const;
template int hkArrayBase<hkgpConvexHullImpl::Vertex *>::getCapacity() const;
template int hkArrayBase<hkgpConvexHull *>::getCapacity() const;
template int hkArrayBase<hkgpConvexHullImpl::Edge>::getCapacity() const;
template int hkArrayBase<EdgeCollapseData>::getCapacity() const;
template int hkArrayBase<EdgeData>::getCapacity() const;
template int hkArrayBase<hkgpConvexHullImpl::SortedEdge>::getCapacity() const;
template int hkArrayBase<hkgpConvexHullImpl::SortedTriangle>::getCapacity() const;
template int hkArrayBase<hkgpConvexHullImpl::Vertex>::getCapacity() const;
template int hkArrayBase<VertexInfo>::getCapacity() const;
template int hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::getCapacity() const;
template int hkArrayBase<hkArray<hkVector4f, hkContainerHeapAllocator>>::getCapacity() const;
template int hkArrayBase<hkSphere>::getCapacity() const;
template hkgpConvexHullImpl::Triangle * hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle, hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>>::getFirst() const;
template hkgpConvexHullImpl::Vertex * hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::getFirst() const;
template hkgpConvexHullImpl::Triangle * hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle, hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>>::getLast() const;
template hkgpConvexHullImpl::Vertex * hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::getLast() const;
template int hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle, hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>>::getSize() const;
template int hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::getSize() const;
template int hkArrayBase<hkgpConvexHullImpl::Triangle *>::getSize() const;
template int hkArrayBase<hkgpConvexHullImpl::Vertex *>::getSize() const;
template int hkArrayBase<hkgpConvexHull *>::getSize() const;
template int hkArrayBase<hkgpConvexHullImpl::Edge>::getSize() const;
template int hkArrayBase<hkgpConvexHullImpl::SortedEdge>::getSize() const;
template int hkArrayBase<hkgpConvexHullImpl::SortedTriangle>::getSize() const;
template int hkArrayBase<hkgpConvexHullImpl::Vertex>::getSize() const;
template int hkArrayBase<hkArray<int, hkContainerHeapAllocator>>::getSize() const;
template int hkLocalBuffer<hkVector4f>::getSize() const;
template int hkPointerMap<hkgpConvexHullImpl::Vertex *, int, hkContainerHeapAllocator>::getSize() const;
template hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::TriangleIterator hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::getTriangleIterator() const;
template hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::VertexIterator hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::getVertexIterator() const;
template int hkPointerMap<hkgpConvexHullImpl::Triangle *, int, hkContainerHeapAllocator>::getWithDefault(hkgpConvexHullImpl::Triangle *, int) const;
template int hkPointerMap<hkgpConvexHullImpl::Vertex *, int, hkContainerHeapAllocator>::getWithDefault(hkgpConvexHullImpl::Vertex *, int) const;
template hkgpConvexHullImpl::Vertex * hkPointerMap<hkgpConvexHullImpl::Vertex *, hkgpConvexHullImpl::Vertex *, hkContainerHeapAllocator>::getWithDefault(hkgpConvexHullImpl::Vertex *, hkgpConvexHullImpl::Vertex *) const;
template unsigned __int64 hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::getWithDefault(unsigned __int64, unsigned __int64) const;
template int hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::index() const;
template unsigned int hkPointerMap<hkgpConvexHullImpl::Triangle *, int, hkContainerHeapAllocator>::insert(hkgpConvexHullImpl::Triangle *, int);
template unsigned int hkPointerMap<hkgpConvexHullImpl::Vertex *, int, hkContainerHeapAllocator>::insert(hkgpConvexHullImpl::Vertex *, int);
template unsigned int hkPointerMap<hkgpConvexHullImpl::Vertex *, hkgpConvexHullImpl::Vertex *, hkContainerHeapAllocator>::insert(hkgpConvexHullImpl::Vertex *, hkgpConvexHullImpl::Vertex *);
template unsigned int hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::ip1mod3(unsigned int);
template unsigned int hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::ip2mod3(unsigned int);
template bool hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::isMaster() const;
template bool hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::isNaked() const;
template bool hkgpAbstractMeshDefinitions::Vertex<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex>::isOrdered(hkgpConvexHullImpl::Vertex const *, hkgpConvexHullImpl::Vertex const *);
template bool hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::isValid() const;
template int hkArrayBase<unsigned int>::lastIndexOf(unsigned int const &) const;
template hkgpConvexHullImpl::Edge hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::link() const;
template unsigned __int64 & hkgpAbstractMeshDefinitions::Triangle<hkgpConvexHullImpl::Triangle, hkgpConvexHull::Triangle, hkgpConvexHullImpl::Vertex *>::link(int);
template void hkMxVectorf<3>::mul(hkMxVectorf<3> const &);
template void hkMxVectorf<4>::mul(hkMxSinglef<4> const &);
template bool hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::needRelease() const;
template bool hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>::needRelease() const;
template hkgpConvexHullImpl::Edge hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::next() const;
template void hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::EdgeIterator::next();
template hkgpConvexHullImpl::Triangle *& hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle, hkgpConvexHull::Triangle, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>>::Item::next();
template hkgpConvexHullImpl::Triangle * hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle, hkgpConvexHull::Triangle, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>>::Item::next() const;
template hkgpConvexHullImpl::Vertex *& hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item::next();
template hkgpConvexHullImpl::Vertex * hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item::next() const;
template hkgpConvexHullImpl::Edge const & hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::null();
template void hkArray<hkVector4f, hkContainerHeapAllocator>::optimizeCapacity(int, unsigned int);
template void hkArrayBase<hkgpConvexHullImpl::Edge>::popBack(int);
template hkgpConvexHullImpl::Edge hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::prev() const;
template hkgpConvexHullImpl::Triangle *& hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle, hkgpConvexHull::Triangle, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>>::Item::prev();
template hkgpConvexHullImpl::Vertex *& hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item::prev();
template void hkArray<int, hkContainerTempAllocator>::pushBack(int const &);
template void hkArray<hkgpConvexHullImpl::Vertex *, hkContainerHeapAllocator>::pushBack(hkgpConvexHullImpl::Vertex *const &);
template void hkArray<hkgpConvexHull *, hkContainerHeapAllocator>::pushBack(hkgpConvexHull *const &);
template void hkArray<hkgpConvexHullImpl::Edge, hkContainerHeapAllocator>::pushBack(hkgpConvexHullImpl::Edge const &);
template void hkArray<hkVector4f, hkContainerTempAllocator>::pushBack(hkVector4f const &);
template void hkArrayBase<int>::pushBackUnchecked(int const &);
template void hkArrayBase<hkgpConvexHullImpl::Triangle *>::pushBackUnchecked(hkgpConvexHullImpl::Triangle *const &);
template void hkMxVectorf<3>::reduceAdd(hkVector4f &) const;
template void hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle, hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>>::release(hkgpConvexHullImpl::Triangle *);
template void hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::release(hkgpConvexHullImpl::Vertex *);
template void hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::release(hkgpConvexHullImpl::Triangle *);
template void hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>::release(hkgpConvexHullImpl::Vertex *);
template void hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::releasePool(hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>::Pool *);
template void hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>::releasePool(hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>::Pool *);
template hkResult hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator>::remove(unsigned __int64);
template void hkArrayBase<hkgpConvexHull *>::removeAt(int);
template void hkArrayBase<EdgeCollapseData>::removeAt(int);
template void hkArrayBase<EdgeData>::removeAt(int);
template hkResult hkArray<unsigned char, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<unsigned int, hkContainerTempAllocator>::reserve(int);
template hkResult hkArray<hkgpConvexHullImpl::Triangle *, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkgpConvexHullImpl::Vertex *, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<EdgeData, hkContainerTempAllocator>::reserve(int);
template hkResult hkArray<hkSphere, hkContainerTempAllocator>::reserve(int);
template void hkPointerMap<hkgpConvexHullImpl::Triangle *, int, hkContainerHeapAllocator>::reserve(int);
template void hkPointerMap<hkgpConvexHullImpl::Vertex *, int, hkContainerHeapAllocator>::reserve(int);
template void hkPointerMap<hkgpConvexHullImpl::Vertex *, hkgpConvexHullImpl::Vertex *, hkContainerHeapAllocator>::reserve(int);
template hkResult hkArray<hkgpConvexHullImpl::SortedEdge, hkContainerHeapAllocator>::reserveExactly(int);
template hkResult hkArray<hkgpConvexHullImpl::SortedTriangle, hkContainerHeapAllocator>::reserveExactly(int);
template void hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Triangle, hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Triangle, 32, hkContainerHeapAllocator>>::reset();
template void hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpAbstractMeshDefinitions::List<hkgpConvexHullImpl::Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::Item, hkGeometryProcessing::PoolAllocator<hkgpConvexHullImpl::Vertex, 32, hkContainerHeapAllocator>>::reset();
template void hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkContainerHeapAllocator>::reset();
template struct Emit<bool (hkgpConvexHullImpl::Edge::*)() const, &hkgpConvexHullImpl::Edge::samePlane>;
template hkgpConvexHullImpl::Edge hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::self() const;
template void hkMxVectorf<4>::setAbs(hkMxVectorf<4> const &);
template void hkMxVectorf<4>::setAdd(hkMxVectorf<4> const &, hkMxVectorf<4> const &);
template void hkMxVectorf<3>::setAsBroadcast(hkVector4f const &);
template void hkMxVectorf<4>::setAsBroadcast(hkVector4f const &);
template void hkMxVectorf<4>::setMax(hkMxVectorf<4> const &, hkMxVectorf<4> const &);
template void hkArray<hkgpConvexHullImpl::Vertex, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
template void hkMxVectorf<4>::setZero();
template hkgpConvexHullImpl::Vertex *& hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::start() const;
template void hkMxVectorf<3>::sub(hkMxSinglef<3> const &);
template hkgpConvexHullImpl::Triangle * hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::triangle() const;
template hkgpConvexHullImpl::Edge hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::turnCcw() const;
template hkgpConvexHullImpl::Edge hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::turnCw() const;
template unsigned __int64 hkgpTopology::Edge<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle, hkgpConvexHullImpl::Vertex *>::uid() const;
template hkMxVector<4> * hkPadSpu<hkMxVector<4> *>::val() const;
template hkgpConvexHullImpl::Vertex *& hkgpAbstractMeshDefinitions::Triangle<hkgpConvexHullImpl::Triangle, hkgpConvexHull::Triangle, hkgpConvexHullImpl::Vertex *>::vertex(int);
template hkgpConvexHullImpl::Vertex * hkgpAbstractMeshDefinitions::Triangle<hkgpConvexHullImpl::Triangle, hkgpConvexHull::Triangle, hkgpConvexHullImpl::Vertex *>::vertex(int) const;
template hkBool hkLocalArray<VertexInfo>::wasReallocated() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkgpCgo::Config(); }
void EmitCall2(void *p, hkgpConvexHullImpl::Triangle * a0, int a1) { ::new (p) hkgpConvexHullImpl::Edge(a0, a1); }
void EmitCall3(void *p) { ::new (p) hkgpConvexHullImpl::Edge(); }
void EmitCall4(void *p, unsigned __int64 a0) { ::new (p) hkgpConvexHullImpl::Edge(a0); }
void EmitCall5(void *p) { ::new (p) hkgpConvexHullImpl::FanIncrementAndCheck(); }
void EmitCall6(void *p) { ::new (p) hkgpConvexHullImpl::Plane(); }
void EmitCall7(void *p) { ::new (p) hkgpConvexHullImpl::Vertex(); }
#pragma inline_depth()
