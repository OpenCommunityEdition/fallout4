#pragma once

namespace `anonymous-namespace' {

struct hkbStateMachineStateInfo_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[10];  // 0x0
    float m_probability;  // 0x28
    signed char m_enable;  // 0x2c
};

struct hkbStateMachine_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[29];  // 0x0
    int m_transitionToNextHigherStateEventId;  // 0x74
    int m_transitionToNextLowerStateEventId;  // 0x78
    int m_syncVariableIndex;  // 0x7c
    signed char m_wrapAroundStateId;  // 0x80
    signed char m_maxSimultaneousTransitions;  // 0x81
    signed char m_selfTransitionMode;  // 0x82
};

}  // namespace `anonymous-namespace'
