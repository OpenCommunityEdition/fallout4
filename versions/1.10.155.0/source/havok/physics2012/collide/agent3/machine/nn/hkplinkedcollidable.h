#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/agent/collidable/hkpcollidable.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMotionState;
class hkpShape;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkpAgentNnEntry;

class hkpLinkedCollidable : public hkpCollidable {
public:
    struct CollisionEntry {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CollisionEntry);
        hkpAgentNnEntry *m_agentEntry;
        hkpLinkedCollidable *m_partner;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpLinkedCollidable);
    static const hkClass &staticClass();
    hkpLinkedCollidable(hkFinishLoadedObjectFlag flag) : hkpCollidable(flag), m_collisionEntries(flag) {}
    hkpLinkedCollidable(const hkpShape *, const hkMotionState *, int);
    ~hkpLinkedCollidable() {}
    void getCollisionEntriesSorted(hkArray<CollisionEntry, hkContainerHeapAllocator> &) const;
    hkArray<CollisionEntry, hkContainerHeapAllocator> &getCollisionEntriesDeterministicUnchecked();
    const hkArray<CollisionEntry, hkContainerHeapAllocator> &getCollisionEntriesDeterministicUnchecked() const;
    const hkArray<CollisionEntry, hkContainerHeapAllocator> &getCollisionEntriesNonDeterministic() const { return m_collisionEntries; }
    hkArray<CollisionEntry, hkContainerHeapAllocator> &getCollisionEntriesNonDeterministic() { return m_collisionEntries; }
    void sortEntries();
    static const hkInternalClassMember Members[];
protected:
    hkArray<CollisionEntry, hkContainerHeapAllocator> m_collisionEntries;
};
