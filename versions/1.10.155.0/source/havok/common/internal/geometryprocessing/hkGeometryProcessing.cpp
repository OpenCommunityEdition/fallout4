#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.local.h"
#include "havok/common/internal/geometryprocessing/indexedmesh/hkgpindexedmesh.h"
#include "havok/common/internal/geometryprocessing/mesh/hkgpmesh.h"
#include "havok/source/common/base/container/array/hkarray.h"

hkGeometryProcessingInternals::HashedEdgeValue::HashedEdgeValue() : m_a(-1), m_b(-1), m_c(-1) {}

hkGeometryProcessingInternals::HashedEdgeValue::HashedEdgeValue(int aiValue, int aiValue2) : m_a(aiValue < aiValue2 ? aiValue : aiValue2),
                                                                m_b(aiValue > aiValue2 ? aiValue : aiValue2), m_c(-1) {}

bool hkGeometryProcessingInternals::HashedEdgeValue::operator==(const hkGeometryProcessingInternals::HashedEdgeValue &arHashedEdgeValue) const {
    return arHashedEdgeValue.m_a == m_a && arHashedEdgeValue.m_b == m_b;
}

hkGeometryProcessingInternals::NearestFeaturePolicy::NearestFeaturePolicy() : m_leaf(0) {}

hkGeometryProcessingInternals::ClusterQueueNode::ClusterQueueNode() : m_index(0), m_value(0) {}

bool hkGeometryProcessingInternals::ClusterQueueNode::operator<(const hkGeometryProcessingInternals::ClusterQueueNode &arClusterQueueNode) const {
    return m_value < arClusterQueueNode.m_value;
}

void hkGeometryProcessing::SurfaceSampler::addGeometry(const hkGeometry &arGeometry, int aiValue) {
    if ((m_elements.getCapacityAndFlags() & 0x3FFFFFFF) < m_elements.getSize() + arGeometry.m_triangles.getSize())
        hkArrayUtil::_reserve(hkContainerHeapAllocator::s_alloc, this,
            m_elements.getSize() + arGeometry.m_triangles.getSize() < (m_elements.getCapacityAndFlags() & 0x3FFFFFFF) + (m_elements.getCapacityAndFlags() & 0x3FFFFFFF) ? (m_elements.getCapacityAndFlags() & 0x3FFFFFFF) + (m_elements.getCapacityAndFlags() & 0x3FFFFFFF) : m_elements.getSize() + arGeometry.m_triangles.getSize(), 8);
    for (int i = 0; i < arGeometry.m_triangles.getSize(); ++i)
        addElement(arGeometry.m_vertices[arGeometry.m_triangles[i].m_a], arGeometry.m_vertices[arGeometry.m_triangles[i].m_b],
            arGeometry.m_vertices[arGeometry.m_triangles[i].m_c], i + aiValue);
}

bool hkGeometryProcessing::generateRandomDistribution(const hkGeometry &arGeometry, int aiValue,
                                                      hkArray<hkVector4f, hkContainerHeapAllocator> &arArray, int aiValue2) {
    return generateUniformDistribution(arGeometry, aiValue, arArray, aiValue2, 0, 0);
}

void hkGeometryProcessing::wrapOctahedronCoordinates(hkVector4f &arVector4f) {}

void hkGeometryProcessing::weldVertices(hkGeometry &target) {
    hkgpMesh context;
    context.appendFromGeometry(target, *reinterpret_cast<const hkTransformf *>(&g_vectorfConstants[29]), -1, false, false);
    target.clear();
    context.appendToGeometry(target, false);
}

hkBool hkGeometryProcessing::isGeometryClosed(const hkGeometry &arGeometry) {
    hkgpIndexedMesh kHkgpIndexedMesh;
    kHkgpIndexedMesh.appendFromGeometry(arGeometry);
    return hkBool(kHkgpIndexedMesh.m_nakedEdges == 0);
}
