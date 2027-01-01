#pragma once

inline unsigned int hknpCompressedMeshShapeInternals::KeyMask::get(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext &node) const {
    return static_cast<const hknpCompressedMeshShapeInternals *>(m_shape)->m_data->m_meshTree.getNodeFilter(m_filter, node);
}

inline void hknpCompressedMeshShapeInternals::BaseUnaryQuery::initialize(const hknpCompressedMeshShapeTree *mesh, const hknpShapeKeyMask *mask) {
    m_decoder.initialize(mesh);
    m_bitsShift = 32 - mesh->m_bitsPerKey;
    m_mask = static_cast<const KeyMask *>(mask);
}

inline void hknpCompressedMeshShapeInternals::BaseBinaryQuery::initialize(const hknpCompressedMeshShapeTree *meshA, const hknpCompressedMeshShapeTree *meshB) {
    m_decoders[0].initialize(meshA);
    m_decoders[1].initialize(meshB);
    m_bitsShiftA = 32 - meshA->m_bitsPerKey;
    m_bitsShiftB = 32 - meshB->m_bitsPerKey;
}

template <class NODE>
inline unsigned int hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled::processLeaf(const NODE &leaf, const hkAabb &aabb, hkSimdFloat32 &distanceSquared) {
    const unsigned int hit = GetClosestPointsToConvexQueryBase::processLeaf(leaf->getData());
    hkSimdFloat32 distance;
    distance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->getEarlyOutThreshold());
    distanceSquared = distance * distance;
    return hit;
}

template <class T, class U>
inline hkSimdFloat32 hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryScaled::aabbAabbDistanceSquared(const hkAabb &aabbA, const hkAabb &aabbB) const {
    hkVector4f center;
    aabbA.getCenter(center);
    hkVector4f halfExtents;
    aabbA.getHalfExtents(halfExtents);
    hkVector4f a;
    a.setSub(aabbB.m_min, halfExtents);
    hkVector4f b;
    b.setAdd(aabbB.m_max, halfExtents);
    hkVector4f mx;
    mx.setMax(a, center);
    hkVector4f mi;
    mi.setMin(b, mx);
    return center.distanceToSquared(mi);
}
