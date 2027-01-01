#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkpCollisionDispatcher;
class hkpCollisionFilter;
class hkpConvexListFilter;

struct hkpCollisionInput {
    struct Aabb32Info {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Aabb32Info);
        hkVector4f m_bitOffsetLow;
        hkVector4f m_bitOffsetHigh;
        hkVector4f m_bitScale;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCollisionInput);
    float getTolerance() const;
    void setTolerance(float);
    hkpCollisionInput();
    hkPadSpu<hkpCollisionDispatcher *> m_dispatcher;
    hkPadSpu<unsigned int> m_weldClosestPoints;
    hkPadSpu<unsigned int> m_forceAcceptContactPoints;
    hkPadSpu<float> m_tolerance;
    hkPadSpu<const hkpCollisionFilter *> m_filter;
    hkPadSpu<const hkpConvexListFilter *> m_convexListFilter;
    hkPadSpu<unsigned int> m_createPredictiveAgents;
    Aabb32Info m_aabb32Info;
};
