#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/types/hkbasetypes.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void setCenterOfMassInWorld(const hkVector4f & worldCenterOfMass);
    const hkVector4f & getCenterOfMassInWorld() const;
    void setCoreFromWorldMatrix(const hkMatrix3f & rot);
    void setCoreFromWorldMatrixToIdentity();
    const hkRotationf & getCoreFromWorldMatrix() const;
    const hkVector4f & getSumLinearVel() const;
    hkVector4f & getSumLinearVel();
    const hkVector4f & getSumAngularVel() const;
    hkVector4f & getSumAngularVel();
    const hkQuaternionf & getCoreFromWorldQuaternion() const;
    hkQuaternionf & getCoreFromWorldQuaternion();
    void convertToSolverType();
    void setFixed();
    hkEnum<hkpVelocityAccumulator::hkpAccumulatorType, unsigned char> m_type;  // 0x0
    hkEnum<hkpVelocityAccumulator::hkpAccumulatorContext, unsigned char> m_context;  // 0x1
    unsigned int m_deactivationClass;  // 0x4
    float m_gravityFactor;  // 0x8
    hkVector4f m_linearVel;  // 0x10
    hkVector4f m_angularVel;  // 0x20
    hkVector4f m_invMasses;  // 0x30
    hkVector4f m_scratch0;  // 0x40
    hkVector4f m_scratch1;  // 0x50
    hkVector4f m_scratch2;  // 0x60
    hkVector4f m_scratch3;  // 0x70
};

class hkpVelocityAccumulator2 : public hkpVelocityAccumulator {
public:
    hkQuaternionf m_coreQworld;  // 0x80
    hkVector4f m_prevIntegrationLinearVelocity;  // 0x90
    hkVector4f m_prevIntegrationAngularVelocity;  // 0xa0
};
