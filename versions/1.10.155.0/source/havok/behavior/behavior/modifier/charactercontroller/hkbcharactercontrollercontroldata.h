#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

struct hkbCharacterControllerControlData {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbCharacterControllerControlData();
    hkVector4f m_initialVelocity;  // 0x0
    float m_verticalGain;  // 0x10
    float m_horizontalCatchUpGain;  // 0x14
    float m_maxVerticalSeparation;  // 0x18
    float m_maxHorizontalSeparation;  // 0x1c
    float m_motionMode;  // 0x20
    float m_setInitialVelocity;  // 0x24
    float m_initialVelocityCoordinates;  // 0x28
    float m_forceDownwardMomentum;  // 0x2c
    float m_applyGravity;  // 0x30
};
