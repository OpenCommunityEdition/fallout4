#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"

struct hkContainerHeapAllocator;

class hclCollisionTriangles : public hkReferencedObject {
public:
    struct Triangle {
        hkVector4f m_vertices[3];  // 0x0
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclCollisionTriangles);
    hclCollisionTriangles();
    void updateAabb();
    void clear();
    hkArray<hclCollisionTriangles::Triangle, hkContainerHeapAllocator> m_triangles;  // 0x10
    hkAabb m_aabb;  // 0x20
};
