#pragma once

namespace `anonymous-namespace' {

struct hkbKeyFrameControlData_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[12];  // 0x0
    float m_hierarchyGain;  // 0x30
    float m_accelerationGain;  // 0x34
    float m_velocityGain;  // 0x38
    float m_positionGain;  // 0x3c
    float m_positionMaxLinearVelocity;  // 0x40
    float m_positionMaxAngularVelocity;  // 0x44
    float m_snapGain;  // 0x48
    float m_snapMaxLinearVelocity;  // 0x4c
    float m_snapMaxAngularVelocity;  // 0x50
    float m_snapMaxLinearDistance;  // 0x54
    float m_snapMaxAngularDistance;  // 0x58
};

struct hkbRigidBodyRagdollControlData_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[2];  // 0x0
};

}  // namespace `anonymous-namespace'
