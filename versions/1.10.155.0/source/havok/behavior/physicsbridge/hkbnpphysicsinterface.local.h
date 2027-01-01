#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

namespace `anonymous-namespace' {

struct hkbnpStoredMotionInfo {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    signed char m_motionType;  // 0x0
    hkHalf m_inverseInertia[4];  // 0x2
    hknpMotionPropertiesId m_motionPropId;  // 0xa
};

}  // namespace `anonymous-namespace'
