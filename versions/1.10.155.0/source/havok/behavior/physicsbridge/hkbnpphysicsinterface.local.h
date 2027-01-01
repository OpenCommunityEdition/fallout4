#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

namespace {

struct hkbnpStoredMotionInfo {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbnpStoredMotionInfo);
    signed char m_motionType;  // 0x0
    hkHalf m_inverseInertia[4];  // 0x2
    hknpMotionPropertiesId m_motionPropId;  // 0xa
};

}  // namespace
