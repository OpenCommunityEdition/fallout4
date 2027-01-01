#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionid.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

class hkSimdFloat32;
class hkVector4f;

class hknpSolverVelocity {
public:
    typedef float AngularVelocityDataType;
    typedef hkHalf InvInertiasDataType;
    template <class VECTOR>
    static void setVelocities(const VECTOR &linVels, const VECTOR &angVels, hknpSolverVelocity **velocitiesOut);
    template <class VECTOR>
    static void getAll(const hknpSolverVelocity **const velocities, VECTOR &linVelsOut, VECTOR &angVelsOut, VECTOR &invInertiasOut);
    template <class VECTOR>
    static void getAngularVelocities(const hknpSolverVelocity *velocities, VECTOR &angVelsOut);
    template <class VECTOR>
    static void getLinearVelocities(const hknpSolverVelocity *velocities, VECTOR &linVelsOut);
    void init();
    void getLinearVelocity(hkVector4f &velOut) const;
    void setLinearVelocity(const hkVector4f &);
    void getAngularVelocity(hkVector4f &velOut) const;
    void getAngularVelocityUndefinedW(hkVector4f &) const;
    void setAngularVelocity(const hkVector4f &);
    void setVelocity(const hkVector4f &linVel, const hkVector4f &angVel);
    void setInvInertias(const hkHalf *h);
    void getInvInertias(hkVector4f &inertias) const;
    hkVector4f *linearVelocity();
    const hkVector4f *linearVelocity() const;
private:
    const float *angularVelocity() const;
    float *angularVelocity();
    const hkVector4f *vector0() const;
    hkVector4f *vector0();
    const hkVector4f *vector1() const;
    hkVector4f *vector1();
    float m_linearVelocity[3];
    float m_angularVelocity[3];
    hkHalf m_invInertiaTensor[3];
    hkHalf m_invMassIntertia;
};

class hknpSolverSumVelocity {
public:
    typedef float AngularVelocityDataType;
    template <class VECTOR>
    static void getVelocities(const hknpSolverSumVelocity **const velocities, VECTOR &linVelsOut, VECTOR &angVelsOut);
    template <class VECTOR>
    static void getAngularVelocities(const hknpSolverSumVelocity *velocities, VECTOR &angVelsOut);
    template <class VECTOR>
    static void getLinearVelocities(const hknpSolverSumVelocity *velocities, VECTOR &linVelsOut);
    void init();
    void getLinearVelocity(hkVector4f &velOut) const;
    void setLinearVelocity(const hkVector4f &);
    void getAngularVelocity(hkVector4f &velOut) const;
    void getAngularVelocityUndefinedW(hkVector4f &) const;
    void setAngularVelocity(const hkVector4f &v);
    void setVelocity(const hkVector4f &linVel, const hkVector4f &angVel);
    const hkHalf &getAngularSpeedLimit() const { return m_angularSpeedLimit; }
    void setAngularSpeedLimit(const hkSimdFloat32 &value);
    void setAngularSpeedLimit(hkHalf value);
    const hknpMotionId &getOriginalMotionId() const { return m_originalMotionId; }
    void setOriginalMotionId(hknpMotionId value);
    const hknpMotionPropertiesId &getMotionPropertiesId() const { return m_motionPropertiesId; }
    void setMotionPropertiesId(hknpMotionPropertiesId value);
    const hkVector4f *linearVelocity() const;
    hkVector4f *linearVelocity();
    const float *angularVelocity() const;
    float *angularVelocity() { return m_angularVelocity; }
    const hkVector4f *vector0() const;
    hkVector4f *vector0();
    const hkVector4f *vector1() const;
    hkVector4f *vector1();
private:
    float m_linearVelocity[3];
    float m_angularVelocity[3];
    hknpMotionId m_originalMotionId;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_angularSpeedLimit;
};

#include "havok/physics/physics/dynamics/solver/hknpsolvervelocity.inl"
