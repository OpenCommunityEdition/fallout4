#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

class hkSimdFloat32;
class hkVector4f;

class hknpSolverVelocity {
public:
    typedef float AngularVelocityDataType;
    typedef hkHalf InvInertiasDataType;
    void init();
    void getLinearVelocity(hkVector4f & velOut) const;
    void setLinearVelocity(const hkVector4f &);
    void getAngularVelocity(hkVector4f & velOut) const;
    void getAngularVelocityUndefinedW(hkVector4f &) const;
    void setAngularVelocity(const hkVector4f &);
    void setVelocity(const hkVector4f & linVel, const hkVector4f & angVel);
    void setInvInertias(const hkHalf * h);
    void getInvInertias(hkVector4f & inertias) const;
    hkVector4f * linearVelocity();
    const hkVector4f * linearVelocity() const;
private:
    const float * angularVelocity() const;
    float * angularVelocity();
    const hkVector4f * vector0() const;
    hkVector4f * vector0();
    const hkVector4f * vector1() const;
    hkVector4f * vector1();
    float m_linearVelocity[3];  // 0x0
    float m_angularVelocity[3];  // 0xc
    hkHalf m_invInertiaTensor[3];  // 0x18
    hkHalf m_invMassIntertia;  // 0x1e
};

class hknpSolverSumVelocity {
public:
    typedef float AngularVelocityDataType;
    void init();
    void getLinearVelocity(hkVector4f & velOut) const;
    void setLinearVelocity(const hkVector4f &);
    void getAngularVelocity(hkVector4f & velOut) const;
    void getAngularVelocityUndefinedW(hkVector4f &) const;
    void setAngularVelocity(const hkVector4f & v);
    void setVelocity(const hkVector4f & linVel, const hkVector4f & angVel);
    const hkHalf & getAngularSpeedLimit() const;
    void setAngularSpeedLimit(const hkSimdFloat32 & value);
    void setAngularSpeedLimit(hkHalf value);
    const hknpMotionId & getOriginalMotionId() const;
    void setOriginalMotionId(hknpMotionId value);
    const hknpMotionPropertiesId & getMotionPropertiesId() const;
    void setMotionPropertiesId(hknpMotionPropertiesId value);
    const hkVector4f * linearVelocity() const;
    hkVector4f * linearVelocity();
    const float * angularVelocity() const;
    float * angularVelocity();
    const hkVector4f * vector0() const;
    hkVector4f * vector0();
    const hkVector4f * vector1() const;
    hkVector4f * vector1();
private:
    float m_linearVelocity[3];  // 0x0
    float m_angularVelocity[3];  // 0xc
    hknpMotionId m_originalMotionId;  // 0x18
    hknpMotionPropertiesId m_motionPropertiesId;  // 0x1c
    hkHalf m_angularSpeedLimit;  // 0x1e
};
