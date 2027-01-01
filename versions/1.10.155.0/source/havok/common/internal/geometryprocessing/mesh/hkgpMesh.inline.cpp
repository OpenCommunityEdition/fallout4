// The inline functions and templates of headers that the original's compiler wrote out for hkgpMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/geometryprocessing/mesh/hkgpmesh.h"
#include "havok/common/internal/geometryprocessing/mesh/hkgpmesh.local.h"
#include "havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#endif

template int hkPointerMap<hkgpMeshBase::Vertex *, int, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template hkgpMeshBase::Vertex * hkPointerMap<hkgpMeshBase::Vertex *, hkgpMeshBase::Vertex *, hkContainerHeapAllocator>::LoadCast<hkgpMeshBase::Vertex *>(unsigned __int64);
template unsigned __int64 hkPointerMap<hkgpMeshBase::Vertex *, int, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<hkgpMeshBase::Triangle *, hkgpMeshBase::Triangle *, hkContainerHeapAllocator>::StoreCast<hkgpMeshBase::Triangle *>(hkgpMeshBase::Triangle *);
template unsigned __int64 hkPointerMap<hkgpMeshBase::Vertex *, int, hkContainerHeapAllocator>::StoreCast<hkgpMeshBase::Vertex *>(hkgpMeshBase::Vertex *);
template unsigned __int64 hkPointerMap<hkgpMeshBase::Vertex *, hkgpMeshBase::Vertex *, hkContainerHeapAllocator>::StoreCast<hkgpMeshBase::Vertex *>(hkgpMeshBase::Vertex *);
template void hkVector4f::broadcast<1>();
template void hkArrayUtil::construct<unsigned __int64[2]>(unsigned __int64 (*)[2], int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkgpMeshBase::Vertex *>(hkgpMeshBase::Vertex **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkPointerMap<hkgpMeshBase::Vertex *, hkgpMeshBase::Vertex *, hkContainerHeapAllocator> *>(hkPointerMap<hkgpMeshBase::Vertex *, hkgpMeshBase::Vertex *, hkContainerHeapAllocator> **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkgpMesh *>(hkgpMesh **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Edge>(hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Edge *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkgpMeshInternals::Ring::Segment>(hkgpMeshInternals::Ring::Segment *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkgpMesh::TrianglePair>(hkgpMesh::TrianglePair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>>(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkArray<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>::EdgeDataBox, hkContainerHeapAllocator>>(hkArray<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>::EdgeDataBox, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>>(hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkArray<hkgpMeshInternals::VertexPointer, hkContainerHeapAllocator>>(hkArray<hkgpMeshInternals::VertexPointer, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> *>(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> **, int, hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> *const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithArray<hkgpMeshBase::Edge>(hkgpMeshBase::Edge *, int, hkgpMeshBase::Edge const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkgpMeshInternals::ConcaveEdgeJob *>(hkgpMeshInternals::ConcaveEdgeJob **, int, hkgpMeshInternals::ConcaveEdgeJob *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkgpMeshBase::Triangle *>(hkgpMeshBase::Triangle **, int, hkgpMeshBase::Triangle *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkgpMeshBase::Vertex *>(hkgpMeshBase::Vertex **, int, hkgpMeshBase::Vertex *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> *>(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> **, int, hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Edge>(hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Edge *, int, hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Edge const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkgpMeshBase::Edge>(hkgpMeshBase::Edge *, int, hkgpMeshBase::Edge const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkgpMeshInternals::Segment>(hkgpMeshInternals::Segment *, int, hkgpMeshInternals::Segment const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<unsigned __int64[2]>(unsigned __int64 (*)[2], int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkgpMeshInternals::ConcaveEdgeJob *>(hkgpMeshInternals::ConcaveEdgeJob **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkgpMeshBase::Triangle *>(hkgpMeshBase::Triangle **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkgpMeshBase::Vertex *>(hkgpMeshBase::Vertex **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> *>(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkPointerMap<hkgpMeshBase::Vertex *, hkgpMeshBase::Vertex *, hkContainerHeapAllocator> *>(hkPointerMap<hkgpMeshBase::Vertex *, hkgpMeshBase::Vertex *, hkContainerHeapAllocator> **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkgpMesh *>(hkgpMesh **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Edge>(hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Edge *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpMeshBase::Edge>(hkgpMeshBase::Edge *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>::EdgeDataBox>(hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>::EdgeDataBox *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkgpMeshInternals::Ring::Segment>(hkgpMeshInternals::Ring::Segment *, int, hkTrait::TraitBool<0>);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
__m128 (*phkMath_quadAcos)(const __m128 &) = &hkMath::quadAcos;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_clamp_int_int_int)(int, int, int) = &hkMath::clamp<int, int, int>;
#endif
