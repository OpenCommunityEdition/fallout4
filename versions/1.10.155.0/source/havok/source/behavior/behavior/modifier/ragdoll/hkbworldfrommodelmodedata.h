#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
struct hkInternalClassMember;

struct hkbWorldFromModelModeData {
    enum WorldFromModelMode {
        WORLD_FROM_MODEL_MODE_USE_OLD,
        WORLD_FROM_MODEL_MODE_USE_INPUT,
        WORLD_FROM_MODEL_MODE_COMPUTE,
        WORLD_FROM_MODEL_MODE_NONE,
    };
    static const hkClass & staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbWorldFromModelModeData);
    static const hkInternalClassMember Members[0];
    short m_poseMatchingBone0;  // 0x0
    short m_poseMatchingBone1;  // 0x2
    short m_poseMatchingBone2;  // 0x4
    hkEnum<hkbWorldFromModelModeData::WorldFromModelMode, signed char> m_mode;  // 0x6
};
