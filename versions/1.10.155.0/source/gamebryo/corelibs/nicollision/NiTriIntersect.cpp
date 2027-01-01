#include "gamebryo/corelibs/nicollision/nitriintersect.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

void NiTriIntersect::Sort(float fR0, float fR1, float &rfMin, float &rfMax) {
    if (fR1 >= fR0) {
        rfMin = fR0;
        rfMax = fR1;
    } else {
        rfMin = fR1;
        rfMax = fR0;
    }
}

bool NiTriIntersect::TestE0xF0() {
    m_kE0xF0 = m_kE0.Cross(m_kF0);
    m_fE0xF0dD = m_kE0xF0.Dot(m_kD);
    m_fE0xF0dW = m_kE0xF0.Dot(m_kW);
    float fQMax;
    float fPMin;
    float fQMin = -m_fNdF0;
    if (fQMin >= 0.0f) {
        fQMax = 0.0f;
        fPMin = fQMin;
    } else {
        fQMax = fQMin;
        fPMin = 0.0f;
    }
    float fPMax;
    float fMax;
    float fQ = m_fE0xF0dD;
    float fValue = m_fE0xF0dD;
    float fOtherQ = m_fE0xF0dD + m_fMdE0;
    if (fOtherQ >= fQ) {
        if (fQ >= fValue) {
            fPMax = fValue;
            fMax = fOtherQ;
        } else {
            fPMax = fQ;
            fMax = fOtherQ >= fValue ? fOtherQ : fValue;
        }
    } else if (fOtherQ >= fValue) {
        fPMax = fValue;
        fMax = fQ;
    } else {
        fPMax = fOtherQ;
        fMax = fValue >= fQ ? fValue : fQ;
    }
    if (fPMax > fPMin) {
        if (m_fE0xF0dW * m_fTime + fPMax > fPMin)
            return false;
    } else if (fMax < fQMax) {
        if (m_fE0xF0dW * m_fTime + fMax < fQMax)
            return false;
    }
    return true;
}

bool NiTriIntersect::TestE0xF1() {
    m_kE0xF1 = m_kE0.Cross(m_kF1);
    m_fE0xF1dD = m_kE0xF1.Dot(m_kD);
    m_fE0xF1dW = m_kE0xF1.Dot(m_kW);
    float fQMax;
    float fPMin;
    float fQMin = -m_fNdF1;
    if (fQMin >= 0.0f) {
        fQMax = 0.0f;
        fPMin = fQMin;
    } else {
        fQMax = fQMin;
        fPMin = 0.0f;
    }
    float fPMax;
    float fMax;
    float fA = m_fE0xF1dD - m_fMdE0;
    if (fA >= m_fE0xF1dD) {
        fPMax = m_fE0xF1dD;
        fMax = fA;
    } else {
        fPMax = fA;
        fMax = m_fE0xF1dD;
    }
    if (fPMax > fPMin) {
        if (m_fE0xF1dW * m_fTime + fPMax > fPMin)
            return false;
    } else if (fMax < fQMax) {
        if (m_fE0xF1dW * m_fTime + fMax < fQMax)
            return false;
    }
    return true;
}

bool NiTriIntersect::TestE1xF0() {
    m_kE1xF0 = m_kE1.Cross(m_kF0);
    m_fE1xF0dD = m_kE1xF0.Dot(m_kD);
    m_fE1xF0dW = m_kE1xF0.Dot(m_kW);
    float fQMax;
    float fPMin;
    if (m_fNdF0 >= 0.0f) {
        fQMax = 0.0f;
        fPMin = m_fNdF0;
    } else {
        fQMax = m_fNdF0;
        fPMin = 0.0f;
    }
    float fQMin = m_fE1xF0dD;
    float fPMax = m_fMdE1 + m_fE0xF0dD;
    float fMin;
    float fMax;
    if (fPMax >= fQMin) {
        fMin = fQMin;
        fMax = fPMax;
    } else {
        fMin = fPMax;
        fMax = fQMin;
    }
    if (fMin > fPMin) {
        if (m_fE1xF0dW * m_fTime + fMin > fPMin)
            return false;
    } else if (fMax < fQMax) {
        if (m_fE1xF0dW * m_fTime + fMax < fQMax)
            return false;
    }
    return true;
}

bool NiTriIntersect::TestE1xF1() {
    NiPoint3 kE1xF;
    kE1xF.x = m_kE1.y * m_kF1.z - m_kE1.z * m_kF1.y;
    kE1xF.y = m_kE1.z * m_kF1.x - m_kE1.x * m_kF1.z;
    kE1xF.z = m_kE1.x * m_kF1.y - m_kE1.y * m_kF1.x;
    m_kE1xF1 = kE1xF;
    m_fE1xF1dD = kE1xF.Dot(m_kD);
    m_fE1xF1dW = m_kE1xF1.Dot(m_kW);
    float fQMax;
    float fPMin;
    if (m_fNdF1 >= 0.0f) {
        fQMax = 0.0f;
        fPMin = m_fNdF1;
    } else {
        fQMax = m_fNdF1;
        fPMin = 0.0f;
    }
    float fQMin;
    float fPMax;
    float fTemp = m_fE1xF1dD - m_fMdE1;
    if (fTemp >= m_fE1xF1dD) {
        fQMin = m_fE1xF1dD;
        fPMax = fTemp;
    } else {
        fQMin = fTemp;
        fPMax = m_fE1xF1dD;
    }
    if (fQMin > fPMin) {
        if (m_fE1xF1dW * m_fTime + fQMin > fPMin)
            return false;
    } else if (fPMax < fQMax) {
        if (m_fE1xF1dW * m_fTime + fPMax < fQMax)
            return false;
    }
    return true;
}

bool NiTriIntersect::TestE1xF2() {
    float fQMax = m_fE1xF1dD;
    float fPMin = m_fE1xF1dW;
    float fQMin = m_fNdF2;
    float fPMax = 0.0f;
    fQMax -= m_fE1xF0dD;
    fPMin -= m_fE1xF0dW;
    m_fE1xF2dD = fQMax;
    m_fE1xF2dW = fPMin;
    float xmm;
    if (fQMin >= fPMax) {
        xmm = fPMax;
    } else {
        xmm = fQMin;
        fQMin = fPMax;
    }
    fPMax = fQMax - m_fMdE1;
    float fValue;
    if (fPMax >= fQMax) {
        fValue = fQMax;
    } else {
        fValue = fPMax;
        fPMax = fQMax;
    }
    if (fValue > fQMin) {
        fPMin *= m_fTime;
        fPMin += fValue;
        if (fPMin > fQMin)
            return false;
    } else {
        if (fPMax >= xmm)
            return true;
        fPMin *= m_fTime;
        fPMin += fPMax;
        if (fPMin < xmm)
            return false;
    }
    return true;
}

bool NiTriIntersect::TestE2xF1() {
    m_fE2xF1dD = m_fE1xF1dD - m_fE0xF1dD;
    m_fE2xF1dW = m_fE1xF1dW - m_fE0xF1dW;
    float fQMax;
    float fPMin;
    if (m_fNdF1 >= 0.0f) {
        fQMax = 0.0f;
        fPMin = m_fNdF1;
    } else {
        fQMax = m_fNdF1;
        fPMin = 0.0f;
    }
    float fQMin = m_fE2xF1dD;
    float fPMax = m_fE2xF1dD - m_fMdE2;
    float nearest;
    float farthest;
    if (fPMax >= fQMin) {
        nearest = fQMin;
        farthest = fPMax;
    } else {
        nearest = fPMax;
        farthest = fQMin;
    }
    if (nearest > fPMin) {
        if (m_fE2xF1dW * m_fTime + nearest > fPMin)
            return false;
    } else if (farthest < fQMax) {
        if (m_fE2xF1dW * m_fTime + farthest < fQMax)
            return false;
    }
    return true;
}

bool NiTriIntersect::TestE2xF2() {
    m_fE2xF2dD = m_fE2xF1dD - m_fE2xF0dD;
    m_fE2xF2dW = m_fE2xF1dW - m_fE2xF0dW;
    float fQMax;
    float fPMin;
    if (m_fNdF2 >= 0.0f) {
        fQMax = 0.0f;
        fPMin = m_fNdF2;
    } else {
        fQMax = m_fNdF2;
        fPMin = 0.0f;
    }
    float fQMin;
    float fPMax;
    float fDiff = m_fE2xF2dD - m_fMdE2;
    if (fDiff >= m_fE2xF2dD) {
        fQMin = m_fE2xF2dD;
        fPMax = fDiff;
    } else {
        fQMin = fDiff;
        fPMax = m_fE2xF2dD;
    }
    if (fQMin > fPMin) {
        if (m_fE2xF2dW * m_fTime + fQMin > fPMin)
            return false;
    } else if (fPMax < fQMax) {
        if (m_fE2xF2dW * m_fTime + fPMax < fQMax)
            return false;
    }
    return true;
}

bool NiTriIntersect::TestNxE2() {
    float fQMax = m_fNxE1dW - m_fNxE0dW;
    float fQMin = m_fNxE1dF0 - m_fNxE0dF0;
    float fF = m_fNxE1dF1 - m_fNxE0dF1;
    m_fNxE2dF0 = fQMin;
    m_fNxE2dF1 = fF;
    m_fNxE2dD = m_fNxE1dD - m_fNxE0dD;
    float fD = m_fNxE2dD;
    float fB = fD + fF;
    float fA = fD + fQMin;
    m_fNxE2dW = fQMax;
    float fMin;
    float fMax;
    if (fB >= fA) {
        if (fA >= fD) {
            fMin = fD;
            fMax = fB;
        } else {
            fMin = fA;
            fMax = fB >= fD ? fB : fD;
        }
    } else if (fB >= fD) {
        fMin = fD;
        fMax = fA;
    } else {
        fMin = fB;
        fMax = fA >= fD ? fA : fD;
    }
    float fNegNdN = -m_fNdN;
    if (fMin > 0.0f) {
        if (fMin + fQMax * m_fTime > 0.0f)
            return false;
    } else if (fMax < fNegNdN) {
        if (fMax + fQMax * m_fTime < fNegNdN)
            return false;
    }
    return true;
}
