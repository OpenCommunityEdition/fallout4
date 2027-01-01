#include <math.h>
#include "gamebryo/corelibs/nimain/niquaternion.h"

NiQuaternion NiQuaternion::Exp(const NiQuaternion &q) {
    float coeff = sqrtf(q.m_fX * q.m_fX + q.m_fY * q.m_fY + q.m_fZ * q.m_fZ);
    float fSin = sinf(coeff);
    float fCos = cosf(coeff);
    float fCoeff;
    if (fabsf(fSin) < 0.001f)
        fCoeff = 1.0f;
    else
        fCoeff = fSin / coeff;
    return NiQuaternion(fCos, fCoeff * q.m_fX, fCoeff * q.m_fY, fCoeff * q.m_fZ);
}
