#pragma once

namespace `anonymous-namespace' {

struct hkxMaterialTextureStage_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[3];  // 0x0
    int m_tcoordChannel;  // 0xc
};

struct hkxMaterial_DefaultStruct {
    typedef signed char _hkBool;
    typedef float _hkVector4[4];
    typedef float _hkQuaternion[4];
    typedef float _hkMatrix3[12];
    typedef float _hkRotation[12];
    typedef float _hkQsTransform[12];
    typedef float _hkMatrix4[16];
    typedef float _hkTransform[16];
    int s_defaultOffsets[17];  // 0x0
    float m_uvMapScale[2];  // 0x44
    float m_uvMapOffset[2];  // 0x4c
    float m_uvMapRotation;  // 0x54
    unsigned int m_uvMapAlgorithm;  // 0x58
};

}  // namespace `anonymous-namespace'
