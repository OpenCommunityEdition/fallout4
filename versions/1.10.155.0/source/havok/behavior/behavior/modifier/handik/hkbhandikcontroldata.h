#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbHandle;
struct hkInternalClassMember;

struct hkbHandIkControlData {
    enum HandleChangeMode {
        HANDLE_CHANGE_MODE_ABRUPT,
        HANDLE_CHANGE_MODE_CONSTANT_VELOCITY,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbHandIkControlData);
    static const hkClass & staticClass();
    hkbHandIkControlData(hkFinishLoadedObjectFlag flag) {}
    hkbHandIkControlData();
    static const hkInternalClassMember Members[0];
    hkVector4f m_targetPosition;  // 0x0
    hkQuaternionf m_targetRotation;  // 0x10
    hkVector4f m_targetNormal;  // 0x20
    hkbHandle * m_targetHandle;  // 0x30
    float m_transformOnFraction;  // 0x38
    float m_normalOnFraction;  // 0x3c
    float m_fadeInDuration;  // 0x40
    float m_fadeOutDuration;  // 0x44
    float m_extrapolationTimeStep;  // 0x48
    float m_handleChangeSpeed;  // 0x4c
    hkEnum<hkbHandIkControlData::HandleChangeMode, signed char> m_handleChangeMode;  // 0x50
    hkBool m_fixUp;  // 0x51
};
