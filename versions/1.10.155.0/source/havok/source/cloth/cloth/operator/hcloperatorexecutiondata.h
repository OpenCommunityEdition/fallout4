#pragma once
#include "havok/common/base/types/hkbasetypes.h"

class hclClothInstance;
class hclWorld;

class hclOperatorExecutionData {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hclOperatorExecutionData();
    float m_timeStep;  // 0x0
    hclWorld * m_world;  // 0x8
    hclClothInstance * m_clothInstance;  // 0x10
    void * m_runtimeBuffer;  // 0x18
    hkBool m_onTheFlyNotifications;  // 0x20
    float m_stateTiming;  // 0x24
};
