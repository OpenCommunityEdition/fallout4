#pragma once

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    static const hkInternalClassMember Members[0];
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    static const hkInternalClassMember Members[0];
};
