#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.h"
#include "havok/common/internal/geometryprocessing/hkgeometryprocessing.local.h"

hkGeometryProcessingInternals::HashedEdgeValue::HashedEdgeValue() : m_a(-1), m_b(-1), m_c(-1) {}

hkGeometryProcessingInternals::HashedEdgeValue::HashedEdgeValue(int aiValue, int aiValue2) : m_a(aiValue < aiValue2 ? aiValue : aiValue2), m_b(aiValue > aiValue2 ? aiValue : aiValue2), m_c(-1) {}

bool hkGeometryProcessingInternals::HashedEdgeValue::operator==(const hkGeometryProcessingInternals::HashedEdgeValue &arHashedEdgeValue) const {
    return arHashedEdgeValue.m_a == m_a && arHashedEdgeValue.m_b == m_b;
}

hkGeometryProcessingInternals::NearestFeaturePolicy::NearestFeaturePolicy() : m_leaf(0) {}

hkGeometryProcessingInternals::ClusterQueueNode::ClusterQueueNode() : m_index(0), m_value(0) {}

void hkGeometryProcessing::wrapOctahedronCoordinates(hkVector4f &arVector4f) {}
