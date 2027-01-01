#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

struct hkbKeyFrameControlData {
    static const hkClass & staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbKeyFrameControlData);
    hkbKeyFrameControlData(hkFinishLoadedObjectFlag flag) {}

    hkbKeyFrameControlData()
        : m_hierarchyGain(0.17f), m_velocityDamping(0.0f), m_accelerationGain(1.0f), m_velocityGain(0.6f), m_positionGain(0.05f),
          m_positionMaxLinearVelocity(1.4f), m_positionMaxAngularVelocity(1.8f), m_snapGain(0.1f), m_snapMaxLinearVelocity(0.3f),
          m_snapMaxAngularVelocity(0.3f), m_snapMaxLinearDistance(0.03f), m_snapMaxAngularDistance(0.1f) {}

    static const hkInternalClassMember Members[0];
    float m_hierarchyGain;  // 0x0
    float m_velocityDamping;  // 0x4
    float m_accelerationGain;  // 0x8
    float m_velocityGain;  // 0xc
    float m_positionGain;  // 0x10
    float m_positionMaxLinearVelocity;  // 0x14
    float m_positionMaxAngularVelocity;  // 0x18
    float m_snapGain;  // 0x1c
    float m_snapMaxLinearVelocity;  // 0x20
    float m_snapMaxAngularVelocity;  // 0x24
    float m_snapMaxLinearDistance;  // 0x28
    float m_snapMaxAngularDistance;  // 0x2c
};

struct __declspec(align(16)) hkbRigidBodyRagdollControlData {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkbRigidBodyRagdollControlData);
    static const hkClass & staticClass();
    hkbRigidBodyRagdollControlData(hkFinishLoadedObjectFlag flag) : m_keyFrameControlData(flag) {}
    hkbRigidBodyRagdollControlData() : m_durationToBlend(0.0f) {}
    static const hkInternalClassMember Members[0];
    hkbKeyFrameControlData m_keyFrameControlData;  // 0x0
    float m_durationToBlend;  // 0x30
};
