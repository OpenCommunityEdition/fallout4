#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hclClothInstance;
class hclWorld;

class hclOperatorExecutionData {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclOperatorExecutionData);
    hclOperatorExecutionData() : m_stateTiming(0.0f) {}
    float m_timeStep;  // 0x0
    hclWorld * m_world;  // 0x8
    hclClothInstance * m_clothInstance;  // 0x10
    void * m_runtimeBuffer;  // 0x18
    hkBool m_onTheFlyNotifications;  // 0x20
    float m_stateTiming;  // 0x24
};
