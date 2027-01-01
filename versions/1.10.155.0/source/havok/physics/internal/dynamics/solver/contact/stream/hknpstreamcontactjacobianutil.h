#pragma once
#include "havok/geometry/internal/types/hkcdmanifold4.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolver.local.h"
#include "havok/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolvertypes.h"
#include "havok/physics/physics/collide/narrowphase/hknpmanifold.h"
#include "havok/physics/physics/dynamics/simulation/hknpsimulationthreadcontext.h"
#include "havok/physics/physics/dynamics/solver/hknpsolverinfo.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/physics/physics/dynamics/world/modifiermanager/hknpmodifiermanager.h"

// In memory the header is followed by a JacAngular for every point, the friction, and with any modifier by a JacModHdr and the data of the
// modifiers in the order surface velocity, inertia factor, manifold data.
namespace StreamContactSolver {

inline int sizeoOfJacFriction(unsigned char frictionType) {
    static const int frictionDataSize[JH_NUM_FRICTION_TYPES] = {0, 0, 0, sizeof(Jac3dFriction), sizeof(Jac3dFriction)};
    return frictionDataSize[frictionType];
}

inline unsigned char getModifierTypes(const hknpStreamContactSolverTypes::BuildConfig &buildConfig, const hknpManifold *manifold,
                                      const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB,
                                      hknpStreamContactSolverTypes::ConstraintState &constraintState) {
    unsigned char modTypes = MODIFIER_NONE;
    if (buildConfig.m_modManager->isFunctionRegistered(hknpModifier::FUNCTION_POST_CONTACT_IMPULSE_CLIPPED, buildConfig.m_bodyFlags)) {
        modTypes |= MODIFIER_FUNC_CLIPPED;
    }
    if (buildConfig.m_modManager->isFunctionRegistered(hknpModifier::FUNCTION_POST_CONTACT_SOLVE, buildConfig.m_bodyFlags)) {
        modTypes |= MODIFIER_FUNC_POSTSOLVE;
    }
    if (buildConfig.m_bodyFlags.anyIsSet(hknpCollisionFlags::ENABLE_SURFACE_VELOCITY)) {
        modTypes |= MODIFIER_SURFACEVEL;
    }
    const hkVector4f one = hkVector4f::getConstant<HK_QUADREAL_1>();
    if (manifold->m_invInertiaAndMassFactorA.notEqual(one).anyIsSet() || manifold->m_invInertiaAndMassFactorB.notEqual(one).anyIsSet()) {
        modTypes |= MODIFIER_MASSCHANGER;
    }
    if (manifold->m_manifoldType == hknpManifoldBase::TYPE_TOI) {
        modTypes |= MODIFIER_FUNC_TOI;
    }
    return modTypes;
}

inline float getSumImpulses(const float *__restrict impulses, int numImpulses) {
    float sum = 0.0f;
    if ((numImpulses & 3) == 0) {
        for (int i = 0; i < numImpulses; i += 4) {
            hkVector4f v;
            v.load<4, HK_IO_NATIVE_ALIGNED>(impulses + i);
            sum += v.horizontalAdd<4>().getReal();
        }
    } else {
        for (int i = 0; i < numImpulses; ++i) {
            sum += impulses[i];
        }
    }
    return sum;
}

inline unsigned char getFrictionType(float friction, unsigned short qualityFlags, const hknpStreamContactSolverTypes::BuildState &buildState,
                                     const hknpManifold *manifold, float staticFriction) {
    const bool useStaticFriction = staticFriction != 0.0f;
    if (friction != 0.0f) {
        if (useStaticFriction) {
            return JH_FRICTION_3D;
        }
        return static_cast<unsigned char>((qualityFlags & 0x2000) ? JH_FRICTION_3D_ITER : JH_NO_FRICTION);
    }
    return JH_NO_FRICTION;
}

inline void buildModifierData(const hknpManifold *manifold, unsigned char modTypes, unsigned int bodyFlags,
                              hknpStreamContactSolverTypes::JacModHdr *__restrict jmh) {
    jmh->m_bodyFlags = bodyFlags;
    jmh->m_modTypes = modTypes;
    if (modTypes & MODIFIER_SURFACEVEL) {
        hknpStreamContactJacobianUtil::getJacModSurfaceVel(jmh)->m_deltaRhs.setZero();
    }
    if (modTypes & MODIFIER_MASSCHANGER) {
        hknpStreamContactSolverTypes::JacModInertiaFactor *factor = hknpStreamContactJacobianUtil::getJacModInertiaFactor(jmh);
        manifold->m_invInertiaAndMassFactorA.store<4>(factor->m_inertiaFactorA);
        manifold->m_invInertiaAndMassFactorB.store<4>(factor->m_inertiaFactorB);
    }
    if (modTypes & MODIFIER_MFOLD_DATA) {
        hknpStreamContactSolverTypes::JacModMfoldData *data = hknpStreamContactJacobianUtil::getJacModMfoldData(jmh);
        data->m_shapeKeyA = manifold->m_shapeKeyA;
        data->m_shapeKeyB = manifold->m_shapeKeyB;
    }
}

inline void modify(const hknpStreamContactJacobian *jh, VelocityAccumulator *__restrict accumulator) {
    if (jh->m_modTypes & MODIFIER_MASSCHANGER) {
        const hknpStreamContactSolverTypes::JacModHdr *jmh = hknpStreamContactJacobianUtil::getJacModHdr(jh);
        const hknpStreamContactSolverTypes::JacModInertiaFactor *factor = hknpStreamContactJacobianUtil::getJacModInertiaFactor(jmh);
        hkVector4f factorA;
        factorA.load<4>(factor->m_inertiaFactorA);
        hkVector4f factorB;
        factorB.load<4>(factor->m_inertiaFactorB);
        accumulator->m_invMassA.mul(factorA);
        accumulator->m_invMassB.mul(factorB);
    }
}

inline void firePostBuildModifiers(const hknpSimulationThreadContext *tc, const hknpModifierManager *modManager, const hknpSolverInfo &solverInfo,
                                   const hknpManifold *manifold, const hknpCdBodyBase &cdBodyA, const hknpCdBodyBase &cdBodyB,
                                   hknpStreamContactJacobian *jh, hknpManifoldCollisionCache *cache, unsigned int bodyFlags) {
    if (modManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP].m_allEnablingFlags & bodyFlags) {
        const hknpModifierManager::ModifierEntries &entries =
            tc->m_modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_CONTACT_JACOBIAN_SETUP];
        int i = 0;
        do {
            if (entries.m_entries[i].m_enablingFlags.anyIsSet(bodyFlags)) {
                entries.m_entries[i].m_modifier->postContactJacobianSetup(*tc, solverInfo, cdBodyA, cdBodyB, cache, manifold,
                                                                          reinterpret_cast<hknpContactJacobian *>(jh), 0);
            }
            ++i;
        } while (i < entries.m_numModifiers);
        if (jh->m_clipMaxImpulse <= 1.8446726e+19f) {
            jh->m_type &= ~JH_PURE;
        }
    }
}

}  // namespace StreamContactSolver

inline hknpStreamContactSolverTypes::JacModHdr *hknpStreamContactJacobianUtil::getJacModHdr(const hknpStreamContactJacobian *jh) {
    const int offset = static_cast<int>(sizeof(hknpStreamContactJacobian)) + jh->m_numPoints * static_cast<int>(sizeof(StreamContactSolver::JacAngular)) +
                       StreamContactSolver::sizeoOfJacFriction(jh->m_frictionType);
    return const_cast<hknpStreamContactSolverTypes::JacModHdr *>(hkAddByteOffsetConst(reinterpret_cast<const hknpStreamContactSolverTypes::JacModHdr *>(jh), offset));
}

inline hknpStreamContactSolverTypes::JacModMfoldData *hknpStreamContactJacobianUtil::getJacModMfoldData(const hknpStreamContactSolverTypes::JacModHdr *jmh) {
    int offset = jmh->m_modTypes ? sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0;
    offset += (jmh->m_modTypes & StreamContactSolver::MODIFIER_SURFACEVEL) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0;
    offset += (jmh->m_modTypes & StreamContactSolver::MODIFIER_MASSCHANGER) ? sizeof(hknpStreamContactSolverTypes::JacModInertiaFactor) : 0;
    return const_cast<hknpStreamContactSolverTypes::JacModMfoldData *>(hkAddByteOffsetConst(reinterpret_cast<const hknpStreamContactSolverTypes::JacModMfoldData *>(jmh), offset));
}

inline hknpStreamContactSolverTypes::JacModInertiaFactor *hknpStreamContactJacobianUtil::getJacModInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr *jmh) {
    int offset = jmh->m_modTypes ? sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0;
    offset += (jmh->m_modTypes & StreamContactSolver::MODIFIER_SURFACEVEL) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0;
    return const_cast<hknpStreamContactSolverTypes::JacModInertiaFactor *>(hkAddByteOffsetConst(reinterpret_cast<const hknpStreamContactSolverTypes::JacModInertiaFactor *>(jmh), offset));
}

inline hknpStreamContactSolverTypes::JacModSurfaceVel *hknpStreamContactJacobianUtil::getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr *jmh) {
    const int offset = jmh->m_modTypes ? sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0;
    return const_cast<hknpStreamContactSolverTypes::JacModSurfaceVel *>(hkAddByteOffsetConst(reinterpret_cast<const hknpStreamContactSolverTypes::JacModSurfaceVel *>(jmh), offset));
}

inline unsigned char hknpStreamContactJacobianUtil::getCellIndexA(const hknpWorld *world, const hknpStreamContactJacobian *jh) {
    return world->m_motionManager.getMotion(world->m_bodyManager.getBody(jh->m_bodyA).m_motionId).m_cellIndex;
}

inline unsigned char hknpStreamContactJacobianUtil::getCellIndexB(const hknpWorld *world, const hknpStreamContactJacobian *jh) {
    return world->m_motionManager.getMotion(world->m_bodyManager.getBody(jh->m_bodyB).m_motionId).m_cellIndex;
}

inline int hknpStreamContactJacobianUtil::getTotalSize(const hknpStreamContactJacobian *jac) {
    int modSize = 0;
    if (jac->m_modTypes) {
        modSize = sizeof(hknpStreamContactSolverTypes::JacModHdr);
        modSize += (jac->m_modTypes & StreamContactSolver::MODIFIER_SURFACEVEL) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0;
        modSize += (jac->m_modTypes & StreamContactSolver::MODIFIER_MASSCHANGER) ? sizeof(hknpStreamContactSolverTypes::JacModInertiaFactor) : 0;
        modSize += (jac->m_modTypes & StreamContactSolver::MODIFIER_MFOLD_DATA) ? sizeof(hknpStreamContactSolverTypes::JacModMfoldData) : 0;
    }
    return static_cast<int>(sizeof(hknpStreamContactJacobian)) + jac->m_numPoints * static_cast<int>(sizeof(StreamContactSolver::JacAngular)) +
           StreamContactSolver::sizeoOfJacFriction(jac->m_frictionType) + modSize;
}

inline float *hknpStreamContactJacobianUtil::getPointEffMass(hknpStreamContactJacobian *jh, int point) {
    const int offset = static_cast<int>(sizeof(hknpStreamContactJacobian)) + point * static_cast<int>(sizeof(StreamContactSolver::JacAngular));
    return hkAddByteOffset(reinterpret_cast<StreamContactSolver::JacAngular *>(jh), offset)->getEffMassPtr();
}

inline float *hknpStreamContactJacobianUtil::getPointRhs(hknpStreamContactJacobian *jh, int point) {
    const int offset = static_cast<int>(sizeof(hknpStreamContactJacobian)) + point * static_cast<int>(sizeof(StreamContactSolver::JacAngular));
    return hkAddByteOffset(reinterpret_cast<StreamContactSolver::JacAngular *>(jh), offset)->getRhsPtr();
}

inline void hknpStreamContactJacobianUtil::scaleFriction(hknpStreamContactJacobian *jh, float effMassFactor, float rhsFactor) {
    if (jh->m_frictionType >= StreamContactSolver::JH_FRICTION_3D) {
        const int offset = static_cast<int>(sizeof(hknpStreamContactJacobian)) + jh->m_numPoints * static_cast<int>(sizeof(StreamContactSolver::JacAngular));
        StreamContactSolver::Jac3dFriction *friction = hkAddByteOffset(reinterpret_cast<StreamContactSolver::Jac3dFriction *>(jh), offset);
        friction->m_jacDir0.setEffMass(friction->m_jacDir0.getEffMass() * effMassFactor);
        friction->m_jacDir1.setEffMass(friction->m_jacDir1.getEffMass() * effMassFactor);
        friction->m_jacAng.setEffMass(friction->m_jacAng.getEffMass() * effMassFactor);
        friction->m_jacDir0.setRHS(friction->m_jacDir0.getRHS() * rhsFactor);
        friction->m_jacDir1.setRHS(friction->m_jacDir1.getRHS() * rhsFactor);
        friction->m_jacAng.setAngularRhs(friction->m_jacAng.getAngularRhs() * rhsFactor);
    }
}

inline void hknpStreamContactJacobianUtil::scaleEffectiveMass(hknpStreamContactJacobian *jh, float factor) {
    const int numPoints = jh->m_numPoints;
    StreamContactSolver::JacAngular *jac = reinterpret_cast<StreamContactSolver::JacAngular *>(jh + 1);
    for (int i = 0; i < numPoints; ++i) {
        *jac->getEffMassPtr() *= factor;
        ++jac;
    }
}

inline void hknpStreamContactJacobianUtil::scalePenetrations(hknpStreamContactJacobian *jh, float factor) {
    const int numPoints = jh->m_numPoints;
    StreamContactSolver::JacAngular *jac = reinterpret_cast<StreamContactSolver::JacAngular *>(jh + 1);
    for (int i = 0; i < numPoints; ++i) {
        float *rhs = jac->getRhsPtr();
        if (*rhs > 0.0f) {
            *rhs *= factor;
        }
        ++jac;
    }
}

inline void hknpStreamContactJacobianUtil::scaleAngularPart(hknpStreamContactJacobian *jh, hknpBodyId bodyId, float effMassFactor, float frictionFactor) {
    const int bodyIndex = bodyId == jh->m_bodyA ? 0 : 1;
    const int numPoints = jh->m_numPoints;
    hkVector4f scale;
    scale(0) = effMassFactor;
    scale(1) = effMassFactor;
    scale(2) = effMassFactor;
    scale(3) = 1.0f;
    StreamContactSolver::JacAngular *jac = reinterpret_cast<StreamContactSolver::JacAngular *>(jh + 1);
    for (int i = 0; i < numPoints; ++i) {
        jac[i].m_angular[bodyIndex].mul(scale);
    }
    hkVector4f frictionScale;
    frictionScale(0) = frictionFactor;
    frictionScale(1) = frictionFactor;
    frictionScale(2) = frictionFactor;
    frictionScale(3) = 1.0f;
    if (jh->m_frictionType >= StreamContactSolver::JH_FRICTION_3D) {
        const int offset = static_cast<int>(sizeof(hknpStreamContactJacobian)) + numPoints * static_cast<int>(sizeof(StreamContactSolver::JacAngular));
        StreamContactSolver::Jac3dFriction *friction = hkAddByteOffset(reinterpret_cast<StreamContactSolver::Jac3dFriction *>(jh), offset);
        friction->m_jacDir0.m_angular[bodyIndex].mul(frictionScale);
        friction->m_jacDir1.m_angular[bodyIndex].mul(frictionScale);
        friction->m_jacAng.m_angular[bodyIndex].mul(frictionScale);
    }
}

inline void hknpStreamContactJacobianUtil::enableSticky(hknpStreamContactJacobian *jac, bool enable) {
    if (enable) {
        jac->m_flags |= StreamContactSolver::JH_ENABLE_STICKY;
    } else {
        jac->m_flags &= ~StreamContactSolver::JH_ENABLE_STICKY;
    }
}

inline void hknpStreamContactJacobianUtil::calcDistances(const hknpStreamContactJacobian *jh, const hknpSolverInfo &si, float *__restrict distancesOut) {
    const hkSimdFloat32 factor = -si.getRhsFactorInv();
    const int numPoints = hkMath::min2<unsigned char>(jh->m_numPoints, 4);
    const StreamContactSolver::JacAngular *jac = reinterpret_cast<const StreamContactSolver::JacAngular *>(jh + 1);
    for (int i = 0; i < numPoints; ++i) {
        const hkSimdFloat32 distance = jac->getRhs() * factor;
        distance.store<1>(distancesOut);
        ++jac;
        ++distancesOut;
    }
}

inline void hknpStreamContactJacobianUtil::setDistances(const hknpSolverInfo &si, const float *distances, hknpStreamContactJacobian *__restrict jh) {
    const float factor = -si.m_rhsFactor.getReal();
    const int numPoints = hkMath::min2<unsigned char>(jh->m_numPoints, 4);
    StreamContactSolver::JacAngular *jac = reinterpret_cast<StreamContactSolver::JacAngular *>(jh + 1);
    for (int i = 0; i < numPoints; ++i) {
        *jac->getRhsPtr() = factor * distances[i];
        ++jac;
    }
}
