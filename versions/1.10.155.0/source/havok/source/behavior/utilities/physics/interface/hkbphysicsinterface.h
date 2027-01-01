#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"
#include "havok/source/behavior/utilities/physics/interface/hkbspatialqueryinterface.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkLocalFrame;
class hkQsTransformf;
class hkRootLevelContainer;
class hkVector4f;
class hkbCharacterController;
class hkbCharacterSetup;
class hkbRagdollController;
class hkbRagdollInterface;
struct hkInternalClassMember;
struct hkSimplePropertyValue;
struct hkbCharacterControllerInstanceSetup;
struct hkbCharacterControllerSetup;
struct hkbConstraintInstanceSetup;
struct hkbConstraintSetup;
struct hkbRagdollControllerInstanceSetup;
struct hkbRagdollControllerSetup;

class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {
public:
    virtual hkbRagdollInterface * createRagdollInterface(const hkbCharacterSetup *, const hkRootLevelContainer &) const = 0;
    virtual hkbCharacterController * createCharacterController(const hkbCharacterControllerSetup &, const hkbCharacterControllerInstanceSetup &) const = 0;
    virtual hkbRagdollController * createRagdollController(const hkbRagdollControllerSetup &, const hkbRagdollControllerInstanceSetup &) const = 0;
    virtual hkBool isRigidBodyInWorld(hkReferencedObject *) const = 0;
    virtual hkBool isCollisionEnabled(unsigned int, unsigned int) const = 0;
    virtual void getGravity(hkVector4f &) const = 0;
    virtual void step(float) = 0;
    virtual void endFrame() {}
protected:
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject *, hkVector4f &) const = 0;
    virtual void setRigidBodyTransformImpl(hkReferencedObject *, const hkQsTransformf &) const = 0;
    virtual void getRigidBodyTransformImpl(hkReferencedObject *, hkQsTransformf &) const = 0;
    virtual void getRigidBodyFutureTransformImpl(hkReferencedObject *apReferencedObject, float afValue, hkQsTransformf &arQsTransformf) const {
        getRigidBodyTransformImpl(apReferencedObject, arQsTransformf);
    }
    virtual const hkLocalFrame * getRigidBodyLocalFrameImpl(hkReferencedObject *) const { return 0; }
    virtual void setRigidBodyLinearVelocityImpl(hkReferencedObject *, const hkVector4f &) const = 0;
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject *, hkVector4f &) const = 0;
    virtual void setRigidBodyAngularVelocityImpl(hkReferencedObject *, const hkVector4f &) const = 0;
    virtual void getRigidBodyAngularVelocityImpl(hkReferencedObject *, hkVector4f &) const = 0;
    virtual hkbRigidBodySetup::Type getRigidBodyTypeImpl(hkReferencedObject *) const = 0;
    virtual void setRigidBodyTypeImpl(hkReferencedObject *, hkbRigidBodySetup::Type, hkbRagdollInterface *) const = 0;
    virtual unsigned int getRigidBodyCollisionFilterInfoImpl(hkReferencedObject *) const = 0;
    virtual void setRigidBodyCollisionFilterInfoImpl(hkReferencedObject *, unsigned int) const = 0;
    virtual void disableRigidBodyCollisionImpl(hkReferencedObject *, hkReferencedObject *, int) const = 0;
    virtual hkSimplePropertyValue getRigidBodyPropertyImpl(hkReferencedObject *, unsigned short) const = 0;
    virtual void setRigidBodyPropertyImpl(hkReferencedObject *, unsigned short, hkSimplePropertyValue) const = 0;
    virtual hkReferencedObject * createConstraintImpl(const hkbConstraintSetup &, const hkbConstraintInstanceSetup &) = 0;
    virtual void removeConstraintImpl(hkReferencedObject *) = 0;
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbPhysicsInterface);
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, unsigned int, float &, hkVector4f &) = 0;
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, float &, hkVector4f &) = 0;
    void getRigidBodyCenterOfMass(hkReferencedObject *apReferencedObject, hkVector4f &arVector4f) const {
        getRigidBodyCenterOfMassImpl(apReferencedObject, arVector4f);
    }
    void setRigidBodyTransform(hkReferencedObject *apReferencedObject, const hkQsTransformf &arQsTransformf) const {
        setRigidBodyTransformImpl(apReferencedObject, arQsTransformf);
    }
    void getRigidBodyTransform(hkReferencedObject *apReferencedObject, hkQsTransformf &arQsTransformf) const {
        getRigidBodyTransformImpl(apReferencedObject, arQsTransformf);
    }
    void getRigidBodyFutureTransform(hkReferencedObject *apReferencedObject, float afValue, hkQsTransformf &arQsTransformf) const {
        getRigidBodyFutureTransformImpl(apReferencedObject, afValue, arQsTransformf);
    }
    const hkLocalFrame *getRigidBodyLocalFrame(hkReferencedObject *apReferencedObject) const {
        return getRigidBodyLocalFrameImpl(apReferencedObject);
    }
    void setRigidBodyAngularVelocity(hkReferencedObject *apReferencedObject, const hkVector4f &arVector4f) const {
        setRigidBodyAngularVelocityImpl(apReferencedObject, arVector4f);
    }
    void getRigidBodyAngularVelocity(hkReferencedObject *apReferencedObject, hkVector4f &arVector4f) const {
        getRigidBodyAngularVelocityImpl(apReferencedObject, arVector4f);
    }
    void setRigidBodyLinearVelocity(hkReferencedObject *apReferencedObject, const hkVector4f &arVector4f) const {
        setRigidBodyLinearVelocityImpl(apReferencedObject, arVector4f);
    }
    void getRigidBodyLinearVelocity(hkReferencedObject *apReferencedObject, hkVector4f &arVector4f) const {
        getRigidBodyLinearVelocityImpl(apReferencedObject, arVector4f);
    }
    hkbRigidBodySetup::Type getRigidBodyType(hkReferencedObject *apReferencedObject) const {
        return getRigidBodyTypeImpl(apReferencedObject);
    }
    void setRigidBodyType(hkReferencedObject * rigidBody, hkbRigidBodySetup::Type type, hkbRagdollInterface * ragdollInterface) const {
        setRigidBodyTypeImpl(rigidBody, type, ragdollInterface);
    }
    unsigned int getRigidBodyCollisionFilterInfo(hkReferencedObject *apReferencedObject) const {
        return getRigidBodyCollisionFilterInfoImpl(apReferencedObject);
    }
    void setRigidBodyCollisionFilterInfo(hkReferencedObject *apReferencedObject, unsigned int auiValue) const {
        setRigidBodyCollisionFilterInfoImpl(apReferencedObject, auiValue);
    }
    void disableRigidBodyCollision(hkReferencedObject *apReferencedObject, hkReferencedObject *apReferencedObject2, int aiValue) const {
        disableRigidBodyCollisionImpl(apReferencedObject, apReferencedObject2, aiValue);
    }
    hkSimplePropertyValue getRigidBodyProperty(hkReferencedObject *, unsigned short) const;
    void setRigidBodyProperty(hkReferencedObject *, unsigned short, hkSimplePropertyValue) const;
    hkReferencedObject *createConstraint(const hkbConstraintSetup &arHkbConstraintSetup, const hkbConstraintInstanceSetup &arHkbConstraintInstanceSetup) {
        return createConstraintImpl(arHkbConstraintSetup, arHkbConstraintInstanceSetup);
    }
    void removeConstraint(hkReferencedObject *apReferencedObject) { removeConstraintImpl(apReferencedObject); }
    void markForWrite() {}
    void unmarkForWrite() {}
    void markForRead() const {}
    void unmarkForRead() const {}
    virtual void lock() = 0;
    virtual void unlock() = 0;
    hkbPhysicsInterface(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbPhysicsInterface() {}
    static const hkInternalClassMember Members[0];
};
