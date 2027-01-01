#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

struct __declspec(align(16)) hkbPoweredRagdollControlData {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbPoweredRagdollControlData);
    static const hkClass & staticClass();
    hkbPoweredRagdollControlData(hkFinishLoadedObjectFlag flag) {}

    hkbPoweredRagdollControlData()
        : m_maxForce(5e+01f), m_tau(0.8f), m_damping(1.0f), m_proportionalRecoveryVelocity(2.0f), m_constantRecoveryVelocity(1.0f) {}

    static const hkInternalClassMember Members[0];
    float m_maxForce;  // 0x0
    float m_tau;  // 0x4
    float m_damping;  // 0x8
    float m_proportionalRecoveryVelocity;  // 0xc
    float m_constantRecoveryVelocity;  // 0x10
};
