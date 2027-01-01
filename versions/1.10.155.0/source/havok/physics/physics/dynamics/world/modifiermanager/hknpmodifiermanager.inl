#pragma once
#include "havok/physics/physics/collide/hknpcdbody.h"
#include "havok/physics/physics/dynamics/body/hknpbody.h"
#include "havok/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/physics/physics/dynamics/motion/hknpmotion.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionproperties.h"

namespace {

// SAFE: some of the bodies and materials may be missing.
template <int SAFE>
inline hknpCollisionFlags _getCombinedBodyFlags(const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB) {
    int bodyFlags;
    if (SAFE) {
        bodyFlags = (cdBodyA.m_body ? cdBodyA.m_body->m_flags.get() : 0) | (cdBodyB.m_body ? cdBodyB.m_body->m_flags.get() : 0);
        bodyFlags |= (cdBodyA.m_material ? cdBodyA.m_material->m_flags.get() : 0) | (cdBodyB.m_material ? cdBodyB.m_material->m_flags.get() : 0);
    } else {
        bodyFlags = cdBodyA.m_material->m_flags.get() | cdBodyB.m_material->m_flags.get() | cdBodyA.m_body->m_flags.get() | cdBodyB.m_body->m_flags.get();
    }
    return hknpCollisionFlags(bodyFlags);
}

}  // namespace

inline hknpCollisionFlags hknpModifierManager::getCombinedBodyFlags(const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB) const {
    return hknpCollisionFlags(cdBodyA.m_material->m_flags.get() | cdBodyB.m_material->m_flags.get() | cdBodyA.m_body->m_flags.get() | cdBodyB.m_body->m_flags.get() | m_globalBodyFlags.get());
}

inline hknpCollisionFlags hknpModifierManager::getCombinedBodyFlagsSafe(const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB) const {
    return hknpCollisionFlags(_getCombinedBodyFlags<1>(cdBodyA, cdBodyB).get() | m_globalBodyFlags.get());
}

// With the materials of the bodies instead of those of the shapes that were hit.
inline hknpCollisionFlags hknpModifierManager::getCombinedBodyRootFlags(const hknpMaterial *materials, const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB) const {
    const hknpBody *bodyA = cdBodyA.m_body;
    const hknpBody *bodyB = cdBodyB.m_body;
    const hknpMaterial &materialA = materials[bodyA->m_materialId.value()];
    const hknpMaterial &materialB = materials[bodyB->m_materialId.value()];
    return hknpCollisionFlags(materialA.m_flags.get() | materialB.m_flags.get() | bodyA->m_flags.get() | bodyB->m_flags.get() | m_globalBodyFlags.get());
}

inline hknpCollisionFlags hknpModifierManager::getCombinedBodyFlags(const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB, const hknpMotionProperties *motionProperties) const {
    const int motionFlags = motionProperties[cdBodyA.m_motion->m_motionPropertiesId.value()].m_flags.get() | motionProperties[cdBodyB.m_motion->m_motionPropertiesId.value()].m_flags.get();
    return hknpCollisionFlags(motionFlags | cdBodyA.m_material->m_flags.get() | cdBodyB.m_material->m_flags.get() | cdBodyA.m_body->m_flags.get() | cdBodyB.m_body->m_flags.get() | m_globalBodyFlags.get());
}

inline hknpCollisionFlags hknpModifierManager::getCombinedBodyRootFlags(const hknpMaterial *materials, const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB, const hknpMotionProperties *motionProperties) const {
    const hknpMotionProperties &motionPropertiesA = motionProperties[cdBodyA.m_motion->m_motionPropertiesId.value()];
    const hknpMotionProperties &motionPropertiesB = motionProperties[cdBodyB.m_motion->m_motionPropertiesId.value()];
    const hknpBody *bodyA = cdBodyA.m_body;
    const hknpBody *bodyB = cdBodyB.m_body;
    const hknpMaterial &materialA = materials[bodyA->m_materialId.value()];
    const hknpMaterial &materialB = materials[bodyB->m_materialId.value()];
    return hknpCollisionFlags(motionPropertiesA.m_flags.get() | motionPropertiesB.m_flags.get() | materialA.m_flags.get() | materialB.m_flags.get() | bodyA->m_flags.get() | bodyB->m_flags.get() | m_globalBodyFlags.get());
}

inline void hknpModifierManager::fireWeldingModifier(const hknpSimulationThreadContext &tl, const hknpModifierSharedData &sharedData, hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> qualityFlags, const hknpCdBody &cdBodyA, hknpCdBody *cdBodyB, hknpManifold *manifolds, int numManifolds) {
    if (qualityFlags.anyIsSet(hknpBodyQuality::ANY_WELDING)) {
        hknpWeldingModifier *modifier = 0;
        if (qualityFlags.anyIsSet(hknpBodyQuality::ENABLE_NEIGHBOR_WELDING)) {
            modifier = m_neighborWeldingModifier;
        } else if (qualityFlags.anyIsSet(hknpBodyQuality::ENABLE_MOTION_WELDING)) {
            modifier = m_motionWeldingModifier;
        } else if (qualityFlags.anyIsSet(hknpBodyQuality::ENABLE_TRIANGLE_WELDING)) {
            modifier = m_triangleWeldingModifier;
        }
        hknpWeldingModifier::WeldingInfo info;
        info.m_qualityFlags = qualityFlags;
        modifier->postMeshCollideCallback(tl, sharedData, info, cdBodyA, *cdBodyB, manifolds, numManifolds);
    }
}
