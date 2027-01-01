#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkTransformf;
class hkpConvexShape;
class hkpTriangleShape;

class hkpGskCache {
public:
    enum MaxDim {
        MAX_DIM_MAX = 15,
    };
    enum GskFlagValues {
        GSK_FLAGS_SHAPE_A_IS_CYLINDER = 1,
        GSK_FLAGS_SHAPE_B_IS_CYLINDER,
        GSK_FLAGS_REPLACE_SHAPE_A_WITH_CAPSULE = 4,
        GSK_FLAGS_REPLACE_SHAPE_B_WITH_CAPSULE = 8,
        GSK_FLAGS_CYLINDER_AGENT_FLAGS = 15,
        GSK_FLAGS_DISABLE_CONTACT_TIMS,
        GSK_FLAGS_CONVEX_LIST_IN_GSK_MODE = 32,
        GSK_FLAGS_PROCESS_FUNCTION_CALLED = 64,
        GSK_FLAGS_ALLOW_QUICKER_CONTACT_POINT_RECREATION = 128,
    };
    typedef unsigned char GskFlags;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpGskCache);
    void init(const hkpConvexShape *, const hkpConvexShape *, const hkTransformf &);
    void initTriangle(const hkpConvexShape *, const hkpTriangleShape *, const hkTransformf &);
    void flip();
    unsigned short m_vertices[4];
    unsigned char m_dimA;
    unsigned char m_dimB;
    unsigned char m_maxDimA : 4;
    unsigned char m_maxDimB : 4;
    unsigned char m_gskFlags;
};

class __declspec(align(16)) hkGskCache16 : public hkpGskCache {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkGskCache16);
    void set(const hkGskCache16 &);
};
