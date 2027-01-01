#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkpBroadPhaseHandle;

class hkpBroadPhaseHandlePair {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBroadPhaseHandlePair);
    hkpBroadPhaseHandle *m_a;
    hkpBroadPhaseHandle *m_b;
};
