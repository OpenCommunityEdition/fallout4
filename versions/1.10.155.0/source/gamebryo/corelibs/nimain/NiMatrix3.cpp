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
