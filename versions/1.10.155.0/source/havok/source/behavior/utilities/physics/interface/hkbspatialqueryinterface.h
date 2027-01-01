#pragma once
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void markForRead() const;
    void unmarkForRead() const;
};
