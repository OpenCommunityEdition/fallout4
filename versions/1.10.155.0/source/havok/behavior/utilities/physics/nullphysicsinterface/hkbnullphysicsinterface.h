#pragma once
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkLocalFrame;
class hkQsTransformf;
class hkReferencedObject;
class hkRootLevelContainer;
class hkVector4f;
class hkbCharacterController;
class hkbCharacterSetup;
class hkbRagdollController;
class hkbRagdollInterface;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkSimplePropertyValue;
struct hkbCharacterControllerInstanceSetup;
struct hkbCharacterControllerSetup;
struct hkbConstraintInstanceSetup;
struct hkbConstraintSetup;
struct hkbRagdollControllerInstanceSetup;
struct hkbRagdollControllerSetup;
template <class T, class U> class hkArray;

class hkbNullPhysicsInterface : public hkbPhysicsInterface {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual hkbRagdollInterface * createRagdollInterface(const hkbCharacterSetup *, const hkRootLevelContainer &) const;
    virtual hkbCharacterController * createCharacterController(const hkbCharacterControllerSetup &, const hkbCharacterControllerInstanceSetup &) const;
    virtual hkbRagdollController * createRagdollController(const hkbRagdollControllerSetup &, const hkbRagdollControllerInstanceSetup &) const;
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, unsigned int, float &, hkVector4f &);
    virtual hkBool castRay(const hkVector4f &, const hkVector4f &, float &, hkVector4f &);
    virtual void getNearbyRigidBodies(const hkVector4f &, float, unsigned int, hkArray<hkReferencedObject *, hkContainerHeapAllocator> &) const;
    virtual hkBool isRigidBodyInWorld(hkReferencedObject *) const;
    virtual hkBool isCollisionEnabled(unsigned int, unsigned int) const;
    virtual void getGravity(hkVector4f &) const;
    virtual void step(float);
protected:
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject *, hkVector4f &) const;
    virtual void setRigidBodyTransformImpl(hkReferencedObject *, const hkQsTransformf &) const;
    virtual void getRigidBodyTransformImpl(hkReferencedObject *, hkQsTransformf &) const;
    virtual void getRigidBodyFutureTransformImpl(hkReferencedObject *, float, hkQsTransformf &) const;
    virtual const hkLocalFrame * getRigidBodyLocalFrameImpl(hkReferencedObject *) const;
    virtual void setRigidBodyAngularVelocityImpl(hkReferencedObject *, const hkVector4f &) const;
    virtual void getRigidBodyAngularVelocityImpl(hkReferencedObject *, hkVector4f &) const;
    virtual void setRigidBodyLinearVelocityImpl(hkReferencedObject *, const hkVector4f &) const;
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject *, hkVector4f &) const;
    virtual hkbRigidBodySetup::Type getRigidBodyTypeImpl(hkReferencedObject *) const;
    virtual void setRigidBodyTypeImpl(hkReferencedObject *, hkbRigidBodySetup::Type, hkbRagdollInterface *) const;
    virtual unsigned int getRigidBodyCollisionFilterInfoImpl(hkReferencedObject *) const;
    virtual void setRigidBodyCollisionFilterInfoImpl(hkReferencedObject *, unsigned int) const;
    virtual void disableRigidBodyCollisionImpl(hkReferencedObject *, hkReferencedObject *, int) const;
    virtual hkSimplePropertyValue getRigidBodyPropertyImpl(hkReferencedObject *, unsigned short) const;
    virtual void setRigidBodyPropertyImpl(hkReferencedObject *, unsigned short, hkSimplePropertyValue) const;
    virtual hkReferencedObject * createConstraintImpl(const hkbConstraintSetup &, const hkbConstraintInstanceSetup &);
    virtual void removeConstraintImpl(hkReferencedObject *);
public:
    virtual void lock();
    virtual void unlock();
    hkbNullPhysicsInterface(hkFinishLoadedObjectFlag);
    hkbNullPhysicsInterface();
    static const hkInternalClassMember Members[0];
};
