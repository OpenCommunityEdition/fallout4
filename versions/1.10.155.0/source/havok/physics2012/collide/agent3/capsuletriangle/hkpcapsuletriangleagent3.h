#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/util/hkpcollidetriangleutil.h"

struct hkpCapsuleTriangleCache3 {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCapsuleTriangleCache3);
    unsigned short m_contactPointId[3];
    hkpCollideTriangleUtil::PointTriangleDistanceCache m_triangleCache;
};
