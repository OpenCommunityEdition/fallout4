#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkStepInfo {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkStepInfo);
    hkStepInfo(float, float);
    hkStepInfo();
    void set(float, float);
    hkPadSpu<float> m_startTime;
    hkPadSpu<float> m_endTime;
    hkPadSpu<float> m_deltaTime;
    hkPadSpu<float> m_invDeltaTime;
};
