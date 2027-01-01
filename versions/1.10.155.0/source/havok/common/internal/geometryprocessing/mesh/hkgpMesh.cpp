#include <xmmintrin.h>
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/mesh/hkgpmesh.h"
#include "havok/common/internal/geometryprocessing/mesh/hkgpmesh.local.h"
#include "havok/source/common/base/container/array/hkarray.h"

TrianglePairCollector::TrianglePairCollector(hkArray<hkgpMesh::TrianglePair, hkContainerHeapAllocator> &arArray) : m_pairs(arArray) {}

hkgpMeshInternals::VertexPointer::VertexPointer() {}

hkgpMeshInternals::VertexPointer::VertexPointer(const hkVector4f *apVector4f, void *apBuffer) : m_vertex(apVector4f), m_data(apBuffer) {}

hkgpMeshInternals::Segment::Segment() {}

hkgpMeshInternals::TriangleOverlap::TriangleOverlap() : m_found(0) {}

unsigned int hkgpMeshInternals::CompareSetSize::operator()(const hkgpMesh *apHkgpMesh, const hkgpMesh *apHkgpMesh2) const {
    return apHkgpMesh->m_triangles.getSize() < apHkgpMesh2->m_triangles.getSize();
}

hkgpMeshInternals::ConcaveEdgeJob::Handle::Handle(hkgpMeshInternals::ConcaveEdgeJob *apConcaveEdgeJob) : m_job(apConcaveEdgeJob) {}

void hkgpMeshInternals::ConcaveEdgeJob::Handle::run() const {
    m_job->run();
}

hkgpMeshInternals::ConcaveEdgeJob::ConcaveEdgeJob(const hkgpMesh *apHkgpMesh) : m_mesh(apHkgpMesh) {}

IConvexOverlapImpl::IConvexOverlapImpl() {}

void hkgpMesh::setPartId(int aiValue) {
    for (hkgpMeshBase::Triangle *pFirst = m_triangles.getFirst(); pFirst; pFirst = pFirst->next())
        pFirst->m_partId = aiValue;
}

void hkgpMesh::setVerticesData(int aiValue, float afValue) {
    for (hkgpMeshBase::Vertex *pFirst = m_vertices.getFirst(); pFirst; pFirst = pFirst->next())
        pFirst->m_data.m_quad.m128_f32[aiValue] = afValue;
}

void hkgpMesh::setPartIdsAsPlaneIndices() {
    if (m_planes.getSize() != 0 && m_triangles.getFirst()) {
        hkgpMeshBase::Triangle *pFirst = m_triangles.getFirst();
        do {
            pFirst->m_partId = pFirst->m_planeId;
            pFirst = pFirst->next();
        } while (pFirst);
    }
}
