#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/animation/animation/ik/footplacement/hkafootplacementiksolver.h"

class hkReferencedObject;
class hkVector4f;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkbSpatialQueryInterface : public hkaRaycastInterface {
public:
    virtual void getNearbyRigidBodies(const hkVector4f &, float, unsigned int, hkArray<hkReferencedObject *, hkContainerHeapAllocator> &) const = 0;
    virtual void lock() = 0;
    virtual void unlock() = 0;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbSpatialQueryInterface);
    void markForRead() const {}
    void unmarkForRead() const {}
};
