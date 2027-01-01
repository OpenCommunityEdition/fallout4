#pragma once
#include "havok/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/thread/pool/hkthreadpool.h"
#include "havok/common/base/thread/task/hktaskqueue.h"
#include "havok/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/debugutil/multithreadcheck/hkmultithreadcheck.h"
#include "havok/source/common/base/types/hkrefptr.h"

template <class T>
struct hkbnpRefCountedId : public hkReferencedObject {
    HK_DECLARE_CLASS_ALLOCATOR(hkbnpRefCountedId);
    hkbnpRefCountedId(T id) : m_id(id) {}
    virtual ~hkbnpRefCountedId() {}
    T m_id;
};

class hkBlockStreamAllocator;
class hkBool;
class hkClass;
class hkCriticalSection;
class hkFinishLoadedObjectFlag;
class hkLocalFrame;
class hkQsTransformf;
class hkReferencedObject;
class hkRootLevelContainer;
class hkTaskQueue;
class hkThreadPool;
class hkVector4f;
class hkVisualDebugger;
class hkbCharacterController;
class hkbCharacterSetup;
class hkbRagdollController;
class hkbRagdollInterface;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkSimplePropertyValue;
struct hkbCharacterControllerInstanceSetup;
struct hkbCharacterControllerSetup;
struct hkbConstraintInstanceSetup;
struct hkbConstraintSetup;
struct hkbRagdollControllerInstanceSetup;
struct hkbRagdollControllerSetup;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpConstraintIdDiscriminant;
struct hknpWorldCinfo;
template <class T, int U, class V> struct hkHandle;
template <class T> struct hkbnpRefCountedId;

class hkbnpPhysicsInterface : public hkbPhysicsInterface {
public:
    virtual void addEntity(hkReferencedObject *);
    virtual void removeEntity(hkReferencedObject *);
    virtual void destroyEntity(hkReferencedObject *);
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbnpPhysicsInterface);

    hkbnpPhysicsInterface(hkFinishLoadedObjectFlag flag);

    hkbnpPhysicsInterface(hknpWorldCinfo &, hkTaskQueue *, hkThreadPool *, hkBlockStreamAllocator *);
    hkbnpPhysicsInterface(hknpWorld *, hkTaskQueue *, hkThreadPool *, hkBlockStreamAllocator *);
    virtual ~hkbnpPhysicsInterface();
    hknpWorld * getWorld() const { return m_world; }
    static void addDefaultViewers(hkVisualDebugger *);
    hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> > * createHandle(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>) const;
    hkbnpRefCountedId<hknpBodyId> * createHandle(hknpBodyId) const;
    void onBodyDestroyedSignal(hknpWorld *, hknpBodyId);
    void onConstraintDestroyedSignal(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
    void onBodyCreatedSignal(hknpWorld *, const hknpBodyCinfo *, hknpBodyId);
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
    virtual void endFrame();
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
protected:
    void init(hknpWorld *, hkTaskQueue *, hkThreadPool *, hkBlockStreamAllocator *);
    void cleanUpHandles();
public:
    static const hkInternalClassMember Members[0];
protected:
    hkRefPtr<hknpWorld> m_world;  // 0x18
    hkRefPtr<hkTaskQueue> m_taskQueue;  // 0x20
    hkRefPtr<hkThreadPool> m_threadPool;  // 0x28
    hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;  // 0x30
    hkMultiThreadCheck m_multiThreadCheck;  // 0x38
    hkCriticalSection * m_criticalSection;  // 0x48
    hkArray<hkbnpRefCountedId<hknpBodyId> *, hkContainerHeapAllocator> m_newRbHandles;  // 0x50
    hkArray<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> > *, hkContainerHeapAllocator> m_newConstraintHandles;  // 0x60
    hkArray<hkbnpRefCountedId<hknpBodyId> *, hkContainerHeapAllocator> m_referencedRbHandles;  // 0x70
    hkArray<hkbnpRefCountedId<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> > *, hkContainerHeapAllocator> m_referencedConstraintHandles;  // 0x80
    hkArray<hkRefPtr<const hkReferencedObject>, hkContainerHeapAllocator> m_referencedBodiesLocalFrames;  // 0x90
};
