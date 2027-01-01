#include <math.h>
#include "gamebryo/corelibs/nimain/nibound.h"
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

void NiBound::Merge(const NiBound *pBound) {
    NiPoint3 diff = m_kCenter - pBound->m_kCenter;
    float fDeltaRad = diff * diff;
    float fDeltaRadSqr = pBound->m_fRadius - m_fRadius;
    float fLengthSqr = fDeltaRadSqr * fDeltaRadSqr;
    if (fDeltaRadSqr >= 0.0f) {
        if (fLengthSqr >= fDeltaRad) {
            m_kCenter = pBound->m_kCenter;
            m_fRadius = pBound->m_fRadius;
        } else {
            float distance = NiSqrt(fDeltaRad);
            if (distance > ms_fTolerance) {
                float shift = (distance - fDeltaRadSqr) / (2.0f * distance);
                m_kCenter = pBound->m_kCenter + diff * shift;
            }
            m_fRadius = 0.5f * (pBound->m_fRadius + distance + m_fRadius);
        }
    } else if (fLengthSqr < fDeltaRad) {
        float fValue = NiSqrt(fDeltaRad);
        if (fValue > ms_fTolerance) {
            float otherShift = (fValue - fDeltaRadSqr) / (2.0f * fValue);
            m_kCenter = pBound->m_kCenter + diff * otherShift;
        }
        m_fRadius = 0.5f * (pBound->m_fRadius + fValue + m_fRadius);
    }
}
