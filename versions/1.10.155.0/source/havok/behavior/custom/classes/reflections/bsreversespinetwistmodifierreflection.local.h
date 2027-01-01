#pragma once

namespace `anonymous-namespace' {

struct BSReverseSpineTwistModifier_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[18];  // 0x0
    signed char m_isAdditive;  // 0x48
    short m_COMIndex;  // 0x4a
    short m_Bone0Index;  // 0x4c
    float m_Bone0Translate[4];  // 0x50
    float m_Bone0Rotate[4];  // 0x60
    short m_Bone1Index;  // 0x70
    float m_Bone1Translate[4];  // 0x74
    float m_Bone1Rotate[4];  // 0x84
    short m_Bone2Index;  // 0x94
    float m_RunSpeed;  // 0x98
    float m_WalkSpeed;  // 0x9c
    float m_MaxZRotationRun;  // 0xa0
    float m_MaxZRotationWalk;  // 0xa4
    float m_MaxTurnDeltaRun;  // 0xa8
    float m_MaxTurnDeltaWalk;  // 0xac
};

struct BSSpringState_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[5];  // 0x0
    float m_SpringConstant;  // 0x14
};

}  // namespace `anonymous-namespace'
