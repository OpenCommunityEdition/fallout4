#include <math.h>
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nicollision/niboundingvolume.h"
#include "gamebryo/corelibs/nicollision/nihalfspacebv.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"

void NiHalfSpaceBV::SetPlane(const NiPlane &kPlane) {
    float fConstant = kPlane.m_kNormal.x;
    float fLength = kPlane.m_kNormal.y;
    float fRecip = kPlane.m_kNormal.z;
    float distance = kPlane.m_fConstant;
    float length = sqrtf(fConstant * fConstant + fLength * fLength + fRecip * fRecip);
    if (length > 1e-06f) {
        float reciprocal = 1.0f / length;
        fConstant *= reciprocal;
        fLength *= reciprocal;
        fRecip *= reciprocal;
    } else {
        fConstant = 0.0f;
        fLength = 0.0f;
        fRecip = 0.0f;
        length = 0.0f;
    }
    m_kPlane.m_kNormal.x = fConstant;
    m_kPlane.m_kNormal.y = fLength;
    m_kPlane.m_kNormal.z = fRecip;
    m_kPlane.m_fConstant = distance / length;
}

bool NiHalfSpaceBV::operator!=(const NiBoundingVolume &kABV) const {
    return !(*this == kABV);
}

NiBoundingVolume *NiHalfSpaceBV::CreateFromStream(NiStream &kStream) {
    NiHalfSpaceBV *pHalfSpaceBV = new NiHalfSpaceBV(NiPoint3::ZERO, NiPoint3::UNIT_Y);
    pHalfSpaceBV->LoadBinary(kStream);
    return pHalfSpaceBV;
}

void NiHalfSpaceBV::LoadBinary(NiStream &kStream) {
    NiBoundingVolume::LoadBinary(kStream);
    m_kPlane.LoadBinary(kStream);
    m_kCenter.LoadBinary(kStream);
}

void NiHalfSpaceBV::SaveBinary(NiStream &kStream) {
    NiBoundingVolume::SaveBinary(kStream);
    m_kPlane.SaveBinary(kStream);
    m_kCenter.SaveBinary(kStream);
}
