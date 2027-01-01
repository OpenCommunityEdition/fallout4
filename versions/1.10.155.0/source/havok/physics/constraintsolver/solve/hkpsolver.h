#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

struct hkSolverStepTemp {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSolverStepTemp);
    hkPadSpu<int> m_currentStep;
    hkSimdFloat32 m_intregratePositionFactor;
};
