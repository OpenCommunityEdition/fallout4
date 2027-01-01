#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkReferencedObject;
class hkaSkeleton;
class hkbPhysicsInterface;
class hkbnpPhysicsInterface;
class hknpPhysicsSystemData;
class hknpRagdoll;
class hknpRagdollData;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
struct hknpBodyId;

class hkbnpRagdollInterface : public hkbRagdollInterface {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbnpRagdollInterface(hkFinishLoadedObjectFlag);
protected:
    hkbnpRagdollInterface();
public:
    hkbnpRagdollInterface(hkbnpPhysicsInterface *, hknpRagdoll *);
    hkbnpRagdollInterface(hkbnpPhysicsInterface *, hknpRagdollData *);
    virtual ~hkbnpRagdollInterface();
    hknpRagdoll * getRagdoll() const;
    virtual bool isInWorld() const;
    virtual hkbRagdollInterface * clone() const;
    virtual void scaleBy(float);
    virtual hkReferencedObject * getRigidBodyOfBone(int) const;
    virtual hkReferencedObject * getConstraintOfBone(int) const;
    virtual void updateConstraints();
    virtual const hkaSkeleton * getSkeleton() const;
    virtual void setSkeleton(hkaSkeleton *);
    virtual void getPoseWorldSpace(hkQsTransformf *) const;
    virtual void setPoseWorldSpace(const hkQsTransformf *);
    virtual void addToWorld(hkbPhysicsInterface *) const;
    virtual void removeFromWorld() const;
    hkbnpPhysicsInterface * getPhysicsInterface() const;
    hknpRagdollData * getRagdollData() const;
    void setRigidBodyDisabled(hknpBodyId, bool);
    virtual void setRigidBodyDisabled(hkReferencedObject *, bool);
    bool isRigidBodyDisabled(hknpBodyId) const;
    virtual bool isRigidBodyDisabled(hkReferencedObject *) const;
    virtual bool isBoneDisabled(int) const;
    virtual bool isAnyRigidBodyDisabled() const;
    virtual hkResult addRagdollToWorld(hkbPhysicsInterface *);
    virtual void setDisabledRigidBodiesSize(short);
    virtual int getDisabledRigidBodySize() const;
    float getOriginalMassOfBody(hknpBodyId) const;
    void setAddedToWorld(bool);
protected:
    void scalePhysicsData(hknpPhysicsSystemData *, float);
    void cacheRigidBodyHandles();
public:
    static const hkInternalClassMember Members[0];
protected:
    hkRefPtr<hkbnpPhysicsInterface> m_physicsInterface;  // 0x10
    hkRefPtr<hknpRagdoll> m_ragdoll;  // 0x18
    hkArray<hkReferencedObject *, hkContainerHeapAllocator> m_scaledObjects;  // 0x20
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_rigidBodyHandles;  // 0x30
    hkBitField m_disabledRigidBodies;  // 0x40
    hkBool m_addedToWorld;  // 0x58
};
