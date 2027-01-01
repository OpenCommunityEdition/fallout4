#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/physics/motionstate/hkmotionstate.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix3f;
class hkQuaternionf;
class hkSimdFloat32;
class hkTransformf;
class hkpMaxSizeMotion;
struct hkInternalClassMember;

class hkpMotion : public hkReferencedObject {
public:
    enum MotionType {
        MOTION_INVALID,
        MOTION_DYNAMIC,
        MOTION_SPHERE_INERTIA,
        MOTION_BOX_INERTIA,
        MOTION_KEYFRAMED,
        MOTION_FIXED,
        MOTION_THIN_BOX_INERTIA,
        MOTION_CHARACTER,
        MOTION_MAX_ID,
    };
    virtual void setMass(float);
    virtual void setMass(const hkSimdFloat32 &);
    virtual void setMassInv(float);
    virtual void setMassInv(const hkSimdFloat32 &);
    virtual void getInertiaLocal(hkMatrix3f &) const = 0;
    virtual void getInertiaWorld(hkMatrix3f &) const = 0;
    virtual void setInertiaLocal(const hkMatrix3f &) = 0;
    virtual void setInertiaInvLocal(const hkMatrix3f &) = 0;
    virtual void getInertiaInvLocal(hkMatrix3f &) const = 0;
    virtual void getInertiaInvWorld(hkMatrix3f &) const = 0;
    virtual void setCenterOfMassInLocal(const hkVector4f &);
    virtual void setPosition(const hkVector4f &);
    virtual void setRotation(const hkQuaternionf &);
    virtual void setPositionAndRotation(const hkVector4f &, const hkQuaternionf &);
    virtual void setTransform(const hkTransformf &);
    virtual void setLinearVelocity(const hkVector4f &);
    virtual void setAngularVelocity(const hkVector4f &);
    virtual void getProjectedPointVelocity(const hkVector4f &, const hkVector4f &, float &, float &) const = 0;
    virtual void getProjectedPointVelocitySimd(const hkVector4f &, const hkVector4f &, hkSimdFloat32 &, hkSimdFloat32 &) const = 0;
    virtual void applyLinearImpulse(const hkVector4f &);
    virtual void applyPointImpulse(const hkVector4f &, const hkVector4f &) = 0;
    virtual void applyAngularImpulse(const hkVector4f &) = 0;
    virtual void applyForce(const float, const hkVector4f &) = 0;
    virtual void applyForce(const float, const hkVector4f &, const hkVector4f &) = 0;
    virtual void applyTorque(const float, const hkVector4f &) = 0;
    virtual void getMotionStateAndVelocitiesAndDeactivationType(hkpMotion *);
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpMotion);
    MotionType getType() const;
    hkpMotion(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkpMotion(const hkVector4f &, const hkQuaternionf &, bool);
    hkpMotion();
    float getMass() const;
    hkSimdFloat32 getMassInv() const;
    const hkVector4f &getCenterOfMassLocal() const { return m_motionState.getSweptTransform().m_centerOfMassLocal; }
    const hkVector4f &getCenterOfMassInWorld() const { return m_motionState.getSweptTransform().m_centerOfMass1; }
    const hkMotionState *getMotionState() const { return &m_motionState; }
    hkMotionState *getMotionState() { return &m_motionState; }
    const hkVector4f &getPosition() const { return m_motionState.getTransform().getTranslation(); }
    const hkQuaternionf &getRotation() const { return m_motionState.getSweptTransform().m_rotation1; }
    const hkTransformf &getTransform() const { return m_motionState.getTransform(); }
    void approxTransformAt(float, hkTransformf &);
    const hkVector4f &getLinearVelocity() const { return m_linearVelocity; }
    const hkVector4f &getAngularVelocity() const { return m_angularVelocity; }
    void getPointVelocity(const hkVector4f &, hkVector4f &) const;
    float getLinearDamping();
    void setLinearDamping(float);
    float getAngularDamping();
    void setAngularDamping(float);
    float getTimeFactor();
    void setTimeFactor(float);
    float getGravityFactor();
    void setGravityFactor(float);
    int getDeactivationClass() { return m_motionState.m_deactivationClass; }
    void setDeactivationClass(int);
    void enableDeactivation(bool, int, int, int, int);
    bool isDeactivationEnabled() const { return m_deactivationIntegrateCounter != 255; }
    int getNumInactiveFrames(int);
    int getNumInactiveFramesMt(int, int);
    void setWorldSelectFlagsNeg(int, int, int);
    void incrementNumInactiveFramesMt(int, int);
    void zeroNumInactiveFramesMt(int, int);
    void requestDeactivation();
private:
    void init(const hkVector4f &, const hkQuaternionf &, bool);
public:
    static const hkInternalClassMember Members[];
    hkEnum<MotionType, unsigned char> m_type;
    unsigned char m_deactivationIntegrateCounter;
    unsigned short m_deactivationNumInactiveFrames[2];
    hkMotionState m_motionState;
    hkVector4f m_inertiaAndMassInv;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_deactivationRefPosition[2];
    unsigned int m_deactivationRefOrientation[2];
    hkpMaxSizeMotion *m_savedMotion;
    unsigned short m_savedQualityTypeIndex;
    hkHalf m_gravityFactor;
};

class hkpRigidMotion : public hkpMotion {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpRigidMotion);
    hkpRigidMotion(hkFinishLoadedObjectFlag);
};
