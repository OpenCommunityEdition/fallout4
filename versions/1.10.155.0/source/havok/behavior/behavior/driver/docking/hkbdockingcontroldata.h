#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"

struct hkbDockingControlData {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbDockingControlData();
    float m_dockingBlend;  // 0x0
    float m_previousDockingBlend;  // 0x4
    float m_timeOffset;  // 0x8
    float m_dockingBone;  // 0xc
    hkQsTransformf m_modelSpaceTarget;  // 0x10
};
