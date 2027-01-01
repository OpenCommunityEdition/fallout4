#include <math.h>
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"

extern const float NI_HALF_PI;
float NiFastATan2(float fY, float fX);

void NiMatrix3::TransformVertices(const NiMatrix3 &rot, const NiPoint3 &trn, unsigned int uiVertexCount, const NiPoint3 *pInVertex,
    NiPoint3 *pOutVertex) {
    for (unsigned int i = 0; i < uiVertexCount; ++i) {
        pOutVertex[i].x = trn.x + rot.m_pEntry[0].v.x * pInVertex[i].x + rot.m_pEntry[1].v.x * pInVertex[i].y + rot.m_pEntry[2].v.x * pInVertex[i].z;
        pOutVertex[i].y = trn.y + rot.m_pEntry[0].v.y * pInVertex[i].x + rot.m_pEntry[1].v.y * pInVertex[i].y + rot.m_pEntry[2].v.y * pInVertex[i].z;
        pOutVertex[i].z = trn.z + rot.m_pEntry[0].v.z * pInVertex[i].x + rot.m_pEntry[1].v.z * pInVertex[i].y + rot.m_pEntry[2].v.z * pInVertex[i].z;
    }
}

void NiMatrix3::TransformVectors(unsigned short uiVerts, const NiPoint3 *pModel, NiPoint3 *pWorld) const {
    TransformNormals(*this, uiVerts, pModel, pWorld);
}

bool NiMatrix3::ToEulerAnglesXZY(float &rfXAngle, float &rfZAngle, float &rfYAngle) const {
    float fRmY = NI_HALF_PI;
    float fRpY = m_pEntry[1].X();
    float fZ;
    if (fRpY > -1.0f) {
        if (fRpY < 1.0f)
            fZ = asinf(fRpY);
        else
            fZ = fRmY;
    } else {
        fZ = -fRmY;
    }
    rfZAngle = fZ;
    float fX;
    if (fZ < fRmY) {
        if (fZ > -fRmY) {
            rfXAngle = -NiFastATan2(m_pEntry[1].Z(), m_pEntry[1].v.y);
            rfYAngle = -NiFastATan2(m_pEntry[2].X(), m_pEntry[0].X());
            return true;
        }
        float fB = m_pEntry[2].Z();
        float fA = -m_pEntry[0].Z();
        fX = NiFastATan2(fA, fB);
    } else {
        float fB2 = m_pEntry[2].Z();
        float fA2 = -m_pEntry[0].Z();
        fX = -NiFastATan2(fA2, fB2);
    }
    rfYAngle = 0.0f;
    rfXAngle = fX;
    return false;
}

bool NiMatrix3::ToEulerAnglesZYX(float &rfZAngle, float &rfYAngle, float &rfXAngle) const {
    float fRmY = NI_HALF_PI;
    float fRpY = m_pEntry[0].Z();
    float y;
    if (fRpY > -1.0f) {
        if (fRpY < 1.0f)
            y = asinf(fRpY);
        else
            y = fRmY;
    } else {
        y = -fRmY;
    }
    rfYAngle = y;
    float z;
    if (y < fRmY) {
        if (y > -fRmY) {
            rfZAngle = -NiFastATan2(m_pEntry[0].v.y, m_pEntry[0].X());
            rfXAngle = -NiFastATan2(m_pEntry[1].Z(), m_pEntry[2].Z());
            return true;
        }
        z = NiFastATan2(-m_pEntry[1].X(), m_pEntry[2].X());
    } else {
        z = -NiFastATan2(-m_pEntry[1].X(), m_pEntry[2].X());
    }
    rfXAngle = 0.0f;
    rfZAngle = z;
    return false;
}

bool NiMatrix3::SlowToEulerAngleXYZ(NiPoint3 &aOutAngle) const {
    float halfPi = NI_HALF_PI;
    float angle;
    if (m_pEntry[2].v.x > -1.0f) {
        if (!(m_pEntry[2].v.x >= 1.0f))
            angle = asinf(m_pEntry[2].v.x);
        else
            angle = halfPi;
    } else {
        angle = -halfPi;
    }
    aOutAngle.y = -angle;
    if (!(aOutAngle.y > halfPi)) {
        if (aOutAngle.y >= -halfPi) {
            aOutAngle.x = -atan2f(-m_pEntry[2].Y(), m_pEntry[2].v.z);
            aOutAngle.z = -atan2f(-m_pEntry[1].v.x, m_pEntry[0].v.x);
            return true;
        }
        float y = m_pEntry[1].Y();
        float fValue = m_pEntry[0].Y();
        aOutAngle.z = 0.0f;
        aOutAngle.x = atan2f(fValue, y);
    } else {
        float y2 = m_pEntry[1].Y();
        float fValue2 = m_pEntry[0].Y();
        aOutAngle.z = 0.0f;
        aOutAngle.x = -atan2f(fValue2, y2);
    }
    return false;
}
