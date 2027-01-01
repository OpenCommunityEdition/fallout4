#pragma once

namespace hkcdPlanarGeometryPrimitives {

inline unsigned int Plane::isEqual(const Plane &other) const {
    return m_iEqn.equal(other.m_iEqn).allAreSet();
}

inline hkHandle<unsigned int, 268435455, PlaneIdDiscriminant> getOppositePlaneId(hkHandle<unsigned int, 268435455, PlaneIdDiscriminant> planeId) {
    return hkHandle<unsigned int, 268435455, PlaneIdDiscriminant>((planeId.value() & ~FLIPPED_PLANE_FLAG) | (~planeId.value() & FLIPPED_PLANE_FLAG));
}

static inline bool coplanarPlaneIds(hkHandle<unsigned int, 268435455, PlaneIdDiscriminant> planeIdA, hkHandle<unsigned int, 268435455, PlaneIdDiscriminant> planeIdB) {
    return ((planeIdA.value() ^ planeIdB.value()) & ~FLIPPED_PLANE_FLAG) == 0;
}

static inline bool sameOrientationPlaneIds(hkHandle<unsigned int, 268435455, PlaneIdDiscriminant> planeIdA, hkHandle<unsigned int, 268435455, PlaneIdDiscriminant> planeIdB) {
    return planeIdA == planeIdB;
}

}  // namespace hkcdPlanarGeometryPrimitives
