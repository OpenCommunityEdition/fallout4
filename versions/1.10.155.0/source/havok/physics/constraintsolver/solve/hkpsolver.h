#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/source/common/base/types/hkbasetypes.h"

struct hkSolverStepTemp {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkPadSpu<int> m_currentStep;  // 0x0
    hkSimdFloat32 m_intregratePositionFactor;  // 0x10
};
