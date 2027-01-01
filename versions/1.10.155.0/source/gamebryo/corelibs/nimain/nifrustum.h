#pragma once

class NiFrustum {
public:
    NiFrustum(float fLeft, float fRight, float fTop, float fBottom, float fNear, float fFar, bool bOrtho);
    NiFrustum(bool bOrtho);
    float m_fLeft;  // 0x0
    float m_fRight;  // 0x4
    float m_fTop;  // 0x8
    float m_fBottom;  // 0xc
    float m_fNear;  // 0x10
    float m_fFar;  // 0x14
    bool m_bOrtho;  // 0x18
};
