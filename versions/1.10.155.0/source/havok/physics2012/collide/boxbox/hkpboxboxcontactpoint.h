#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkpFeatureContactPoint {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpFeatureContactPoint);
    hkpFeatureContactPoint() : m_contactPointId(0) {}
    unsigned char m_featureIdA;
    unsigned char m_featureIdB;
    unsigned short m_contactPointId;
};
