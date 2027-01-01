#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

class hclShape;
struct hkContainerHeapAllocator;

class hclCollisionConvexes : public hkReferencedObject {
public:
    struct Convex {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Convex);
        const hclShape * m_convex;  // 0x0
        hkTransformf m_transform;  // 0x10
        hkAabb m_aabb;  // 0x50
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclCollisionConvexes);
    hclCollisionConvexes();
    virtual ~hclCollisionConvexes();
    void updateAabb();
    void addConvexCollidable(const hclShape *, const hkTransformf &);
    void clear();
    static hkAabb computeAabb(const hclShape *, const hkTransformf &);
    hkArray<hclCollisionConvexes::Convex, hkContainerHeapAllocator> m_convexes;  // 0x10
    hkAabb m_aabb;  // 0x20
};
