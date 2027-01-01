#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkpAction;
class hkpConstraintInstance;
class hkpPhantom;
class hkpRigidBody;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkpPhysicsSystem : public hkReferencedObject {
public:
    enum CloneConstraintMode {
        CLONE_SHALLOW_IF_NOT_CONSTRAINED_TO_WORLD,
        CLONE_DEEP_WITH_MOTORS,
        CLONE_FORCE_SHALLOW,
        CLONE_DEFAULT = 0,
    };
    virtual hkpPhysicsSystem *clone(CloneConstraintMode) const;
    virtual hkBool hasContacts();
    HK_DECLARE_CLASS_ALLOCATOR(hkpPhysicsSystem);
    static const hkClass &staticClass();
    hkpPhysicsSystem(hkFinishLoadedObjectFlag flag) :
        hkReferencedObject(flag),
        m_rigidBodies(flag),
        m_constraints(flag),
        m_actions(flag),
        m_phantoms(flag),
        m_name(flag) {
    }
    hkpPhysicsSystem();
    virtual ~hkpPhysicsSystem();
    void removeAll();
    void copy(const hkpPhysicsSystem &);
    void addRigidBody(hkpRigidBody *);
    void addPhantom(hkpPhantom *);
    void addConstraint(hkpConstraintInstance *);
    void addAction(hkpAction *);
    void removeRigidBody(int);
    void removePhantom(int);
    void removeConstraint(int);
    void removeAction(int);
    void removeNullPhantoms();
    const hkArray<hkpRigidBody *, hkContainerHeapAllocator> &getRigidBodies() const { return m_rigidBodies; }
    const hkArray<hkpPhantom *, hkContainerHeapAllocator> &getPhantoms() const { return m_phantoms; }
    const hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> &getConstraints() const { return m_constraints; }
    const hkArray<hkpAction *, hkContainerHeapAllocator> &getActions() const { return m_actions; }
    const char *getName() const;
    void setName(const char *);
    unsigned __int64 getUserData() const { return m_userData; }
    void setUserData(unsigned __int64);
    hkBool isActive() const { return m_active; }
    void setActive(hkBool);
    void transform(const hkTransformf &);
    static const hkInternalClassMember Members[];
protected:
    hkArray<hkpRigidBody *, hkContainerHeapAllocator> m_rigidBodies;
    hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> m_constraints;
    hkArray<hkpAction *, hkContainerHeapAllocator> m_actions;
    hkArray<hkpPhantom *, hkContainerHeapAllocator> m_phantoms;
    hkStringPtr m_name;
    unsigned __int64 m_userData;
    hkBool m_active;
};
