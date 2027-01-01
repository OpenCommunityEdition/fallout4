#pragma once

namespace `anonymous-namespace' {

struct hkbAttachmentSetup_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[8];  // 0x0
    float m_gain;  // 0x20
    float m_maxLinearDistance;  // 0x24
    float m_maxAngularDistance;  // 0x28
    signed char m_attachmentType;  // 0x2c
};

}  // namespace `anonymous-namespace'
