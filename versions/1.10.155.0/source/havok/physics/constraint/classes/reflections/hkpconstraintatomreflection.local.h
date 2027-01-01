#pragma once

namespace `anonymous-namespace' {

struct hkpAngLimitConstraintAtom_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[5];  // 0x0
    float m_angularLimitsTauFactor;  // 0x14
};

struct hkpBallSocketConstraintAtom_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[6];  // 0x0
    unsigned char m_solvingMethod;  // 0x18
    float m_breachImpulse;  // 0x1c
};

struct hkpConeLimitConstraintAtom_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[9];  // 0x0
    unsigned char m_memOffsetToAngleOffset;  // 0x24
    float m_angularLimitsTauFactor;  // 0x28
};

struct hkpDeformableAngConstraintAtom_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[5];  // 0x0
    float m_offset[4];  // 0x14
};

struct hkpDeformableLinConstraintAtom_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[5];  // 0x0
    float m_offset[4];  // 0x14
};

struct hkpSetupStabilizationAtom_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[5];  // 0x0
    float m_maxLinImpulse;  // 0x14
    float m_maxAngImpulse;  // 0x18
    float m_maxAngle;  // 0x1c
};

struct hkpTwistLimitConstraintAtom_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[7];  // 0x0
    float m_angularLimitsTauFactor;  // 0x1c
};

}  // namespace `anonymous-namespace'
