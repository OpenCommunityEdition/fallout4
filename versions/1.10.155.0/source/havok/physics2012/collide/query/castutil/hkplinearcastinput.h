#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

struct hkpLinearCastInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpLinearCastInput);
    hkpLinearCastInput();
    hkVector4f m_to;
    float m_maxExtraPenetration;
    float m_startPointTolerance;
};
