#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBlockStreamAllocator;
class hkThreadPool;

struct hknpStepInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpStepInput);
    hknpStepInput();
    void calcNumberOfThreads(const hkThreadPool *);
    float m_deltaTime;
    hkBlockStreamAllocator *m_stepLocalStreamAllocator;
    int m_numCpuThreads;
    int m_numSpuThreads;
};

#include "havok/physics/physics/dynamics/world/hknpstepinput.inl"
