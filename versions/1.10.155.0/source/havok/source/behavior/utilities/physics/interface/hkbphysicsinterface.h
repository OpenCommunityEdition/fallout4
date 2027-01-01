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
    virtual void endFrame();
protected:
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject *, hkVector4f &) const = 0;
    virtual void setRigidBodyTransformImpl(hkReferencedObject *, const hkQsTransformf &) const = 0;
    virtual void getRigidBodyTransformImpl(hkReferencedObject *, hkQsTransformf &) const = 0;
    virtual void getRigidBodyFutureTransformImpl(hkReferencedObject *, float, hkQsTransformf &) const;
    virtual const hkLocalFrame * getRigidBodyLocalFrameImpl(hkReferencedObject *) const;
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, unsigned int, float &, hkVector4f &) = 0;
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, float &, hkVector4f &) = 0;
    void getRigidBodyCenterOfMass(hkReferencedObject *, hkVector4f &) const;
    void setRigidBodyTransform(hkReferencedObject *, const hkQsTransformf &) const;
    void getRigidBodyTransform(hkReferencedObject *, hkQsTransformf &) const;
    void getRigidBodyFutureTransform(hkReferencedObject *, float, hkQsTransformf &) const;
    const hkLocalFrame * getRigidBodyLocalFrame(hkReferencedObject *) const;
    void setRigidBodyAngularVelocity(hkReferencedObject *, const hkVector4f &) const;
    void getRigidBodyAngularVelocity(hkReferencedObject *, hkVector4f &) const;
    void setRigidBodyLinearVelocity(hkReferencedObject *, const hkVector4f &) const;
    void getRigidBodyLinearVelocity(hkReferencedObject *, hkVector4f &) const;
    hkbRigidBodySetup::Type getRigidBodyType(hkReferencedObject *) const;
    void setRigidBodyType(hkReferencedObject * rigidBody, hkbRigidBodySetup::Type type, hkbRagdollInterface * ragdollInterface) const;
    unsigned int getRigidBodyCollisionFilterInfo(hkReferencedObject *) const;
    void setRigidBodyCollisionFilterInfo(hkReferencedObject *, unsigned int) const;
    void disableRigidBodyCollision(hkReferencedObject *, hkReferencedObject *, int) const;
    hkSimplePropertyValue getRigidBodyProperty(hkReferencedObject *, unsigned short) const;
    void setRigidBodyProperty(hkReferencedObject *, unsigned short, hkSimplePropertyValue) const;
    hkReferencedObject * createConstraint(const hkbConstraintSetup &, const hkbConstraintInstanceSetup &);
    void removeConstraint(hkReferencedObject *);
    void markForWrite();
    void unmarkForWrite();
    void markForRead() const;
    void unmarkForRead() const;
    virtual void lock() = 0;
    virtual void unlock() = 0;
    hkbPhysicsInterface(hkFinishLoadedObjectFlag);
    hkbPhysicsInterface();
    static const hkInternalClassMember Members[0];
};
