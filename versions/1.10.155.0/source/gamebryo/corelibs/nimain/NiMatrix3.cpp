#include <math.h>
#include "gamebryo/corelibs/nimain/nimath.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nipoint4.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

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

bool NiMatrix3::ToEulerAnglesXYZ(float &rfXAngle, float &rfYAngle, float &rfZAngle) const {
    float fRmY = NI_HALF_PI;
    float fRpY = m_pEntry[2].X();
    rfYAngle = -(-1.0f < fRpY ? fRpY < 1.0f ? asinf(fRpY) : fRmY : -fRmY);
    if (rfYAngle < fRmY) {
        if (rfYAngle > -fRmY) {
            rfXAngle = -NiFastATan2(-m_pEntry[2].Y(), m_pEntry[2].v.z);
            rfZAngle = -NiFastATan2(-m_pEntry[1].X(), m_pEntry[0].X());
            return true;
        }
        float fValue = NiFastATan2(m_pEntry[0].Y(), m_pEntry[1].Y());
        rfZAngle = 0.0f;
        rfXAngle = fValue - rfZAngle;
        return false;
    }
    float fOtherRpY = NiFastATan2(m_pEntry[0].Y(), m_pEntry[1].Y());
    rfZAngle = 0.0f;
    rfXAngle = rfZAngle - fOtherRpY;
    return false;
}

bool NiMatrix3::ToEulerAnglesYXZ(float &rfYAngle, float &rfXAngle, float &rfZAngle) const {
    float fRmY = NI_HALF_PI;
    float fRpY = m_pEntry[2].Y();
    rfXAngle = -1.0f < fRpY ? fRpY < 1.0f ? asinf(fRpY) : NI_HALF_PI : -NI_HALF_PI;
    if (rfXAngle < fRmY) {
        if (rfXAngle > -fRmY) {
            rfYAngle = -NiFastATan2(m_pEntry[2].X(), m_pEntry[2].v.z);
            rfZAngle = -NiFastATan2(m_pEntry[0].Y(), m_pEntry[1].Y());
            return true;
        }
        float fValue = NiFastATan2(-m_pEntry[1].X(), m_pEntry[0].X());
        rfZAngle = 0.0f;
        rfYAngle = fValue;
        return false;
    }
    float fOtherRpY = NiFastATan2(-m_pEntry[1].X(), m_pEntry[0].X());
    rfZAngle = 0.0f;
    rfYAngle = -fOtherRpY;
    return false;
}

bool NiMatrix3::ToEulerAnglesYZX(float &rfYAngle, float &rfZAngle, float &rfXAngle) const {
    float fRmY = NI_HALF_PI;
    float fRpY = m_pEntry[0].Y();
    float y = -(fRpY > -1.0f ? fRpY < 1.0f ? asinf(fRpY) : fRmY : -fRmY);
    rfZAngle = y;
    if (y < fRmY) {
        if (y > -fRmY) {
            rfYAngle = -NiFastATan2(-m_pEntry[0].Z(), m_pEntry[0].v.x);
            rfXAngle = -NiFastATan2(-m_pEntry[2].Y(), m_pEntry[1].Y());
            return true;
        }
        float fValue = NiFastATan2(m_pEntry[1].Z(), m_pEntry[2].Z());
        rfXAngle = 0.0f;
        rfYAngle = fValue;
        return false;
    }
    float fOtherValue = -NiFastATan2(m_pEntry[1].Z(), m_pEntry[2].Z());
    rfXAngle = 0.0f;
    rfYAngle = fOtherValue;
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

void NiMatrix3::LoadBinary(NiStream &stream) {
    float p[9];
    for (unsigned int i = 0; i < 9; ++i)
        NiStreamLoadBinary(stream, p[i]);
    m_pEntry->Set(p[0], p[3], p[6], 0.0f);
    m_pEntry[1].Set(p[1], p[4], p[7], 0.0f);
    m_pEntry[2].Set(p[2], p[5], p[8], 0.0f);
}
