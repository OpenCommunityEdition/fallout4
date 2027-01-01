#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
struct hkInternalClassMember;

struct hknpShapeType {
    enum Enum {
        CONVEX,
        CONVEX_POLYTOPE,
        SPHERE,
        CAPSULE,
        TRIANGLE,
        COMPRESSED_MESH,
        EXTERN_MESH,
        STATIC_COMPOUND,
        DYNAMIC_COMPOUND,
        HEIGHT_FIELD,
        COMPRESSED_HEIGHT_FIELD,
        SCALED_CONVEX,
        MASKED,
        MASKED_COMPOUND,
        LOD,
        DUMMY,
        USER_0,
        USER_1,
        USER_2,
        USER_3,
        NUM_SHAPE_TYPES,
        INVALID,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpShapeType);
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
};

struct hknpCollisionDispatchType {
    enum Enum {
        NONE,
        CONVEX,
        COMPOSITE,
        DISTANCE_FIELD,
        USER,
        NUM_TYPES,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCollisionDispatchType);
    static const hkClass &staticClass();
    static const hkInternalClassMember Members[];
};
