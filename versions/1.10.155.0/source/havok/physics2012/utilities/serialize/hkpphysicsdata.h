#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkpPhysicsSystem;
class hkpRigidBody;
class hkpWorld;
class hkpWorldCinfo;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkpPhysicsData : public hkReferencedObject {
public:
    struct SplitPhysicsSystemsOutput {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(SplitPhysicsSystemsOutput);
        hkpPhysicsSystem *m_unconstrainedFixedBodies;
        hkpPhysicsSystem *m_unconstrainedKeyframedBodies;
        hkpPhysicsSystem *m_unconstrainedMovingBodies;
        hkpPhysicsSystem *m_phantoms;
        hkArray<hkpPhysicsSystem *, hkContainerHeapAllocator> m_constrainedSystems;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpPhysicsData);
    static const hkClass &staticClass();
    hkpPhysicsData(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_systems(flag) {}
    hkpPhysicsData();
    virtual ~hkpPhysicsData();
    hkpWorldCinfo *getWorldCinfo();
    void setWorldCinfo(hkpWorldCinfo *);
    void addPhysicsSystem(hkpPhysicsSystem *);
    void removePhysicsSystem(int);
    const hkArray<hkpPhysicsSystem *, hkContainerHeapAllocator> &getPhysicsSystems() const { return m_systems; }
    hkpPhysicsSystem *findPhysicsSystemByName(const char *) const;
    hkpRigidBody *findRigidBodyByName(const char *) const;
    void populateFromWorld(const hkpWorld *, bool);
    hkpWorld *createWorld(hkBool);
    static void splitPhysicsSystems(const hkpPhysicsSystem *, SplitPhysicsSystemsOutput &);
    static const hkInternalClassMember Members[];
protected:
    hkpWorldCinfo *m_worldCinfo;
    hkArray<hkpPhysicsSystem *, hkContainerHeapAllocator> m_systems;
};
