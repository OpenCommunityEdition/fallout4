#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"

struct hkbDockingControlData {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbDockingControlData);
    hkbDockingControlData();
    float m_dockingBlend;  // 0x0
    float m_previousDockingBlend;  // 0x4
    float m_timeOffset;  // 0x8
    float m_dockingBone;  // 0xc
    hkQsTransformf m_modelSpaceTarget;  // 0x10
};
