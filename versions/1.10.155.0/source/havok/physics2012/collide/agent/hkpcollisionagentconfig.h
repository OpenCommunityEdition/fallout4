#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkpCollisionAgentConfig {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpCollisionAgentConfig);
    hkpCollisionAgentConfig();
    float m_iterativeLinearCastEarlyOutDistance;
    int m_iterativeLinearCastMaxIterations;
};
