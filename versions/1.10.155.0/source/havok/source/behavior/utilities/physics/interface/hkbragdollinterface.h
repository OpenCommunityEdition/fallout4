#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkaSkeleton;
class hkbPhysicsInterface;
class hkbRagdollInterface;
struct hkInternalClassMember;
struct hkResult;

class hkbRagdollInterface : public hkReferencedObject {
public:
    virtual bool isInWorld() const = 0;
    virtual hkbRagdollInterface * clone() const = 0;
    virtual void scaleBy(float) = 0;
    virtual hkReferencedObject * getRigidBodyOfBone(int) const = 0;
    virtual hkReferencedObject * getConstraintOfBone(int) const = 0;
    virtual void updateConstraints() = 0;
    virtual const hkaSkeleton * getSkeleton() const = 0;
    virtual void setSkeleton(hkaSkeleton *) = 0;
    virtual void getPoseWorldSpace(hkQsTransformf *) const = 0;
    virtual void setPoseWorldSpace(const hkQsTransformf *) = 0;
    virtual void addToWorld(hkbPhysicsInterface *) const = 0;
    virtual void removeFromWorld() const = 0;
    virtual void setRigidBodyDisabled(hkReferencedObject *, bool) = 0;
    virtual bool isRigidBodyDisabled(hkReferencedObject *) const = 0;
    virtual bool isAnyRigidBodyDisabled() const = 0;
    virtual bool isBoneDisabled(int) const = 0;
    virtual hkResult addRagdollToWorld(hkbPhysicsInterface *) = 0;
    virtual void setDisabledRigidBodiesSize(short) = 0;
    virtual int getDisabledRigidBodySize() const = 0;
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    short getNumBones() const;
    int getBoneIndexOfRigidBody(hkReferencedObject *) const;
    void getPoseModelSpace(hkQsTransformf *, const hkQsTransformf &) const;
    void setPoseModelSpace(hkQsTransformf *, const hkQsTransformf &);
    hkbRagdollInterface(hkFinishLoadedObjectFlag);
    hkbRagdollInterface();
    static const hkInternalClassMember Members[0];
};
