#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

class hclShape;
struct hkContainerHeapAllocator;

class hclCollisionConvexes : public hkReferencedObject {
public:
    struct Convex {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        const hclShape * m_convex;  // 0x0
        hkTransformf m_transform;  // 0x10
        hkAabb m_aabb;  // 0x50
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclCollisionConvexes();
    virtual ~hclCollisionConvexes();
    void updateAabb();
    void addConvexCollidable(const hclShape *, const hkTransformf &);
    void clear();
    static hkAabb computeAabb(const hclShape *, const hkTransformf &);
    hkArray<hclCollisionConvexes::Convex, hkContainerHeapAllocator> m_convexes;  // 0x10
    hkAabb m_aabb;  // 0x20
};
