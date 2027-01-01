#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/world/hkpphysicssystem.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpSerializedAgentNnEntry;

class hkpPhysicsSystemWithContacts : public hkpPhysicsSystem {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpPhysicsSystemWithContacts);
    static const hkClass &staticClass();
    hkpPhysicsSystemWithContacts(hkFinishLoadedObjectFlag);
    hkpPhysicsSystemWithContacts();
    virtual ~hkpPhysicsSystemWithContacts();
    virtual hkpPhysicsSystem *clone(hkpPhysicsSystem::CloneConstraintMode) const;
    void copy(const hkpPhysicsSystemWithContacts &);
    void addContact(hkpSerializedAgentNnEntry *);
    void removeContact(int);
    const hkArray<hkpSerializedAgentNnEntry *, hkContainerHeapAllocator> &getContacts() const;
    hkArray<hkpSerializedAgentNnEntry *, hkContainerHeapAllocator> &getContactsRw();
    virtual hkBool hasContacts();
    static const hkInternalClassMember Members[];
protected:
    hkArray<hkpSerializedAgentNnEntry *, hkContainerHeapAllocator> m_contacts;
};
