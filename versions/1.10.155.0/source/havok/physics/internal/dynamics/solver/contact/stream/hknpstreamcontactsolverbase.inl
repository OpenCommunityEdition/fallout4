#pragma once
#include "havok/physics/physics/collide/narrowphase/hknpmanifold.h"
#include "havok/physics/physics/dynamics/motion/hknpmotion.h"

inline hknpStreamContactSolverTypes::BuildConfig::BuildConfig() {
}

inline void hknpStreamContactSolverTypes::BuildConfig::initConfig(const hknpManifold &manifold, float linRecVel, float expRecVel, const hkHalf &maxImpulse, const unsigned char &clipImpulseFraction, const hkHalf &friction, const hkHalf &staticFrictionExtra, const hkHalf &frictionRhsMultiplier, hknpCollisionFlags bodyFlags, unsigned short qualityFlags, const hknpModifierManager *modManager) {
    switch (manifold.m_manifoldType) {
    case hknpManifoldBase::TYPE_NORMAL:
        m_maxImpulse = maxImpulse;
        m_clipImpulseFraction = clipImpulseFraction;
        m_friction = friction;
        m_staticFrictionExtra = staticFrictionExtra;
        m_frictionRhsMultiplier = frictionRhsMultiplier;
        m_bodyFlags = bodyFlags;
        m_qualityFlags = qualityFlags;
        break;

    case hknpManifoldBase::TYPE_TRIGGER:
        m_maxImpulse.setZero();
        m_clipImpulseFraction = 255;
        m_friction.setZero();
        m_staticFrictionExtra.setZero();
        m_frictionRhsMultiplier.setZero();
        m_bodyFlags = bodyFlags;
        m_qualityFlags = qualityFlags;
        break;

    case hknpManifoldBase::TYPE_TOI:
        m_maxImpulse.setZero();
        m_clipImpulseFraction = 255;
        m_friction = friction;
        m_staticFrictionExtra = staticFrictionExtra;
        m_frictionRhsMultiplier = frictionRhsMultiplier;
        m_bodyFlags = bodyFlags;
        m_qualityFlags = qualityFlags;
        break;

    case hknpManifoldBase::TYPE_DISABLED:
        m_maxImpulse.setZero();
        m_clipImpulseFraction = 255;
        m_friction.setZero();
        m_staticFrictionExtra.setZero();
        m_frictionRhsMultiplier.setZero();
        m_bodyFlags = 0;
        m_qualityFlags = 0;
        break;
    }

    m_comA.add(manifold.m_comAOffset);
    m_comB.add(manifold.m_comBOffset);
    m_linearRecoveryVel.load<1>(&linRecVel);
    m_exponentialRecoveryVel.load<1>(&expRecVel);

    m_modManager = modManager;
    m_tc = 0;
}

inline hknpStreamContactSolverTypes::BuildState::BuildState() {
    m_mergeFrict.m_enable = false;
}

inline hknpStreamContactSolverTypes::ConstraintState::ConstraintState() {
}

inline void hknpStreamContactSolverTypes::ConstraintState::initMass(const hknpMotion *motionA, const hknpMotion *motionB) {
    motionA->getInverseInertiaLocal(m_invInertiaA);
    motionB->getInverseInertiaLocal(m_invInertiaB);
}

inline void hknpStreamContactSolverTypes::ConstraintState::initState(hkVector4f &integratedFrictionRhs, float *distanceOffsets, float *prevFrameRhss, float *appliedImpulses) {
    m_integratedFrictionRhs = &integratedFrictionRhs;
    m_distanceOffsets = distanceOffsets;
    m_appliedImpulses = appliedImpulses;
    m_prevFrameRhss = prevFrameRhss;
}
