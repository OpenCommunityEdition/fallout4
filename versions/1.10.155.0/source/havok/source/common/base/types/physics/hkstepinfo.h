#pragma once
#include "havok/source/common/base/types/hkbasetypes.h"

class hkStepInfo {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkStepInfo(float, float);
    hkStepInfo();
    void set(float, float);
    hkPadSpu<float> m_startTime;  // 0x0
    hkPadSpu<float> m_endTime;  // 0x4
    hkPadSpu<float> m_deltaTime;  // 0x8
    hkPadSpu<float> m_invDeltaTime;  // 0xc
};
