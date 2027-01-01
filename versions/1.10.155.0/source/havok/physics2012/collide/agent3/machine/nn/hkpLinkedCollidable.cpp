#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/physics2012/collide/agent3/machine/nn/hkplinkedcollidable.h"
#include "havok/source/common/base/container/array/hkarray.h"

const hkArray<hkpLinkedCollidable::CollisionEntry,
    hkContainerHeapAllocator> &hkpLinkedCollidable::getCollisionEntriesDeterministicUnchecked() const {
    return m_collisionEntries;
}

hkArray<hkpLinkedCollidable::CollisionEntry, hkContainerHeapAllocator> &hkpLinkedCollidable::getCollisionEntriesDeterministicUnchecked() {
    return m_collisionEntries;
}
