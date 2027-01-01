#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkMatrix3f;
class hkQuaternionf;
class hkRotationf;

class hkpVelocityAccumulator {
public:
    enum hkpAccumulatorType {
        HK_RIGID_BODY,
        HK_KEYFRAMED_RIGID_BODY,
        HK_NO_GRAVITY_RIGID_BODY,
        HK_END,
    };
    enum hkpAccumulatorContext {
        ACCUMULATOR_CONTEXT_BUILD_JACOBIANS,
        ACCUMULATOR_CONTEXT_SOLVER,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpVelocityAccumulator);
    void setCenterOfMassInWorld(const hkVector4f &worldCenterOfMass) { m_scratch3 = worldCenterOfMass; }
    const hkVector4f &getCenterOfMassInWorld() const { return m_scratch3; }
    void setCoreFromWorldMatrix(const hkMatrix3f &rot);
    void setCoreFromWorldMatrixToIdentity();
    const hkRotationf &getCoreFromWorldMatrix() const;
    const hkVector4f &getSumLinearVel() const { return m_scratch0; }
    hkVector4f &getSumLinearVel() { return m_scratch0; }
    const hkVector4f &getSumAngularVel() const { return m_scratch1; }
    hkVector4f &getSumAngularVel() { return m_scratch1; }
    const hkQuaternionf &getCoreFromWorldQuaternion() const;
    hkQuaternionf &getCoreFromWorldQuaternion();
    void convertToSolverType();
    void setFixed();
    hkEnum<hkpAccumulatorType, unsigned char> m_type;
    hkEnum<hkpAccumulatorContext, unsigned char> m_context;
    unsigned int m_deactivationClass;
    float m_gravityFactor;
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invMasses;
    hkVector4f m_scratch0;
    hkVector4f m_scratch1;
    hkVector4f m_scratch2;
    hkVector4f m_scratch3;
};

class hkpVelocityAccumulator2 : public hkpVelocityAccumulator {
public:
    hkQuaternionf m_coreQworld;
    hkVector4f m_prevIntegrationLinearVelocity;
    hkVector4f m_prevIntegrationAngularVelocity;
};
