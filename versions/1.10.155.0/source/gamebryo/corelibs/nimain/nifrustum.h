#pragma once

class NiFrustum {
public:
    NiFrustum(float fLeft, float fRight, float fTop, float fBottom, float fNear, float fFar, bool bOrtho);
    NiFrustum(bool bOrtho);
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
#ifdef BETAVERSION
public:
    char *GetViewerString(const char *pcPrefix) const;
#endif
};
