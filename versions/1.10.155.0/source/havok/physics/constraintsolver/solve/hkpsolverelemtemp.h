#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkpSolverElemTemp {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpSolverElemTemp);
    union {
        float m_impulseApplied;
        float m_usedImpulseFactor;
    };
};
