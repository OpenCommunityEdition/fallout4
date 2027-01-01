#include <xmmintrin.h>
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h"
#include "havok/common/internal/geometryprocessing/mesh/hkgpmesh.h"
#include "havok/common/internal/geometryprocessing/mesh/hkgpmesh.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/internal/geometryprocessing/convexhull/hkgpconvexhull.h"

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

bool IConvexOverlapImpl::checkOverlap(const hkgpMesh::IConvexOverlap::IConvexShape *apIConvexShape,
                                      const hkgpMesh::IConvexOverlap::IConvexShape *apIConvexShape2, float afValue) const {
    return afValue >= distance(apIConvexShape, apIConvexShape2, true);
}

int hkgpMesh::countParts() const {
    int iValue = -1;
    hkgpMeshBase::Triangle *pFirst = m_triangles.getFirst();
    while (pFirst) {
        int iValue2 = pFirst->m_partId > iValue ? pFirst->m_partId : iValue;
        iValue = iValue2;
        pFirst = pFirst->next();
    }
    return iValue + 1;
}

hkgpConvexHull *hkgpMesh::getConvexHull() const {
    return m_convexHull;
}

hkSimdFloat32 hkgpMesh::getConvexHullVolume() const {
    return getConvexHull()->getVolume();
}

void hkgpMesh::invalidateConvexHull() {
    delete m_convexHull;
    m_convexHull = 0;
}

void hkgpMesh::setPartId(int aiValue) {
    for (hkgpMeshBase::Triangle *pFirst = m_triangles.getFirst(); pFirst; pFirst = pFirst->next())
        pFirst->m_partId = aiValue;
}

void hkgpMesh::setVerticesData(int aiValue, float afValue) {
    for (hkgpMeshBase::Vertex *pFirst = m_vertices.getFirst(); pFirst; pFirst = pFirst->next())
        pFirst->m_data.m_quad.m128_f32[aiValue] = afValue;
}

void hkgpMesh::setVerticesTag(int aiValue) {
    for (hkgpMeshBase::Vertex *pFirst = m_vertices.getFirst(); pFirst; pFirst = pFirst->next())
        pFirst->m_tag = aiValue;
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

void hkgpMesh::reportBadAreaTriangle(const hkVector4f &arVector4f, const hkVector4f &arVector4f2, const hkVector4f &arVector4f3) {
    m_hasErrors = true;
}

void hkgpMesh::reportBadEdgeLength(const hkVector4f &arVector4f, const hkVector4f &arVector4f2) {
    m_hasErrors = true;
}

void hkgpMesh::reportDuplicatedEdge(const hkVector4f &arVector4f, const hkVector4f &arVector4f2) {
    m_hasErrors = true;
}

void hkgpMesh::reportInvalidEdgeWinding(const hkVector4f &arVector4f, const hkVector4f &arVector4f2) {
    m_hasErrors = true;
}
