#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/collidable/hkpcollidablequalitytype.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"
#include "havok/physics2012/dynamics/world/hkpworld.h"
#include "havok/physics2012/dynamics/world/hkpworldobject.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix3f;
class hkMotionState;
class hkQuaternionf;
class hkTransformf;
class hkVector4f;
class hkpMaxSizeMotion;
class hkpRigidBodyCinfo;
class hkpShape;
class hkpShapeModifier;
struct hkInternalClassMember;

class hkpRigidBody : public hkpEntity {
public:
    virtual hkpRigidBody *clone() const;
    HK_DECLARE_CLASS_ALLOCATOR(hkpRigidBody);
    static const hkClass &staticClass();
    hkpRigidBody(hkFinishLoadedObjectFlag);
    hkpRigidBody(const hkpRigidBodyCinfo &);
    virtual ~hkpRigidBody();
    void getCinfo(hkpRigidBodyCinfo &) const;
    float getMass() const { return m_motion.getMass(); }
    float getMassInv() const;
    void setMass(float);
    void setMassInv(float);
    void getInertiaLocal(hkMatrix3f &) const;
    void getInertiaWorld(hkMatrix3f &) const;
    void setInertiaLocal(const hkMatrix3f &);
    void setInertiaInvLocal(const hkMatrix3f &);
    void getInertiaInvLocal(hkMatrix3f &) const;
    void getInertiaInvWorld(hkMatrix3f &) const;
    void setCenterOfMassLocal(const hkVector4f &);
    const hkVector4f &getCenterOfMassLocal() const { return m_motion.m_motionState.getSweptTransform().m_centerOfMassLocal; }
    const hkVector4f &getCenterOfMassInWorld() const { return m_motion.m_motionState.getSweptTransform().m_centerOfMass1; }
    const hkVector4f &getPosition() const { return m_motion.m_motionState.getTransform().getTranslation(); }
    void setPosition(const hkVector4f &);
    const hkQuaternionf &getRotation() const { return m_motion.m_motionState.getSweptTransform().m_rotation1; }
    void setRotation(const hkQuaternionf &);
    void setPositionAndRotation(const hkVector4f &, const hkQuaternionf &);
    const hkTransformf &getTransform() const { return m_motion.m_motionState.getTransform(); }
    void setTransform(const hkTransformf &);
    void setPositionAndRotationAsCriticalOperation(const hkVector4f &, const hkQuaternionf &);
    void approxTransformAt(float, hkTransformf &) const;
    void approxCurrentTransform(hkTransformf &) const;
    const hkVector4f &getLinearVelocity() const { return m_motion.m_linearVelocity; }
    void setLinearVelocity(const hkVector4f &);
    const hkVector4f &getAngularVelocity() const { return m_motion.m_angularVelocity; }
    void setAngularVelocity(const hkVector4f &);
    void getPointVelocity(const hkVector4f &, hkVector4f &) const;
    void setLinearVelocityAsCriticalOperation(const hkVector4f &);
    void setAngularVelocityAsCriticalOperation(const hkVector4f &);
    void applyLinearImpulse(const hkVector4f &);
    void applyPointImpulse(const hkVector4f &, const hkVector4f &);
    void applyAngularImpulse(const hkVector4f &);
    void applyLinearImpulseAsCriticalOperation(const hkVector4f &);
    void applyPointImpulseAsCriticalOperation(const hkVector4f &, const hkVector4f &);
    void applyAngularImpulseAsCriticalOperation(const hkVector4f &);
    void applyForce(const float deltaTime, const hkVector4f &force, const hkVector4f &p);
    void applyForce(const float, const hkVector4f &);
    void applyTorque(const float, const hkVector4f &);
    float getLinearDamping() const;
    void setLinearDamping(float);
    float getAngularDamping() const;
    void setAngularDamping(float);
    float getTimeFactor() const;
    void setTimeFactor(float);
    float getGravityFactor() const;
    void setGravityFactor(float f);
    float getMaxLinearVelocity() const;
    void setMaxLinearVelocity(float);
    float getMaxAngularVelocity() const;
    void setMaxAngularVelocity(float);
    void enableDeactivation(bool);
    bool isDeactivationEnabled() const;
    unsigned int getCollisionFilterInfo() const { return m_collidable.m_broadPhaseHandle.m_collisionFilterInfo; }
    void setCollisionFilterInfo(unsigned int);
    hkpCollidableQualityType getQualityType() const;
    void setQualityType(hkpCollidableQualityType);
    float getAllowedPenetrationDepth() const;
    void setAllowedPenetrationDepth(float);
    void setMotionType(hkpMotion::MotionType, hkpEntityActivation, hkpUpdateCollisionFilterOnEntityMode);
    hkpMotion::MotionType getMotionType() const;
    const hkpMotion *getStoredDynamicMotion() const;
    hkpMotion *getStoredDynamicMotion();
    void updateCachedShapeInfo(const hkpShape *, hkVector4f &);
    float getFriction() const;
    float getRollingFrictionMultiplier() const;
    float getRestitution() const;
    void setFriction(float);
    void setRollingFrictionMultiplier(float);
    void setRestitution(float);
    virtual hkWorldOperation::Result setShape(const hkpShape *);
    virtual hkWorldOperation::Result updateShape(hkpShapeModifier *);
    hkpMotion *getRigidMotion() const;
    hkBool checkPerformance() const;
    static void createDynamicRigidMotion(hkpMotion::MotionType, const hkVector4f &, const hkQuaternionf &, float, const hkMatrix3f &, const hkVector4f &, float, float, hkpMaxSizeMotion *);
    static void updateBroadphaseAndResetCollisionInformationOfWarpedBody(hkpEntity *);
protected:
    virtual hkMotionState *getMotionState();
public:
    static const hkInternalClassMember Members[];
};
