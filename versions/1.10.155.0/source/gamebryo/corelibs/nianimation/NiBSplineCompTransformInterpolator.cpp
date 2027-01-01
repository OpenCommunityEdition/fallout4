#include <float.h>
#include "gamebryo/corelibs/nianimation/nibsplinebasisdata.h"
#include "gamebryo/corelibs/nianimation/nibsplinecomptransforminterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinedata.h"
#include "gamebryo/corelibs/nianimation/nibsplinetransforminterpolator.h"
#include "gamebryo/corelibs/nianimation/niquattransform.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiBSplineCompTransformInterpolator::NiBSplineCompTransformInterpolator(NiQuatTransform kPoseValue) : NiBSplineTransformInterpolator(kPoseValue) {
    for (unsigned int ui = 0; ui < 6; ++ui)
        m_afCompScalars[ui] = FLT_MAX;
}

void NiBSplineCompTransformInterpolator::SetOffset(float fOffset, unsigned short usChannel) {
    switch (usChannel) {
    case 2:
        m_afCompScalars[4] = fOffset;
        break;
    case 1:
        m_afCompScalars[2] = fOffset;
        break;
    case 0:
        m_afCompScalars[0] = fOffset;
        break;
    }
}

void NiBSplineCompTransformInterpolator::SetHalfRange(float fHalfRange, unsigned short usChannel) {
    switch (usChannel) {
    case 2:
        m_afCompScalars[5] = fHalfRange;
        break;
    case 1:
        m_afCompScalars[3] = fHalfRange;
        break;
    case 0:
        m_afCompScalars[1] = fHalfRange;
        break;
    }
}

float NiBSplineCompTransformInterpolator::GetOffset(unsigned short usChannel) const {
    switch (usChannel) {
    case 2:
        return m_afCompScalars[4];
    case 1:
        return m_afCompScalars[2];
    case 0:
        return m_afCompScalars[0];
    }
    return FLT_MAX;
}

float NiBSplineCompTransformInterpolator::GetHalfRange(unsigned short usChannel) const {
    switch (usChannel) {
    case 2:
        return m_afCompScalars[5];
    case 1:
        return m_afCompScalars[3];
    case 0:
        return m_afCompScalars[1];
    }
    return FLT_MAX;
}

bool NiBSplineCompTransformInterpolator::UsesCompressedControlPoints() const {
    return true;
}

void NiBSplineCompTransformInterpolator::CopyMembers(NiBSplineCompTransformInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiBSplineTransformInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_afCompScalars[0] = m_afCompScalars[0];
    pkDest->m_afCompScalars[1] = m_afCompScalars[1];
    pkDest->m_afCompScalars[2] = m_afCompScalars[2];
    pkDest->m_afCompScalars[3] = m_afCompScalars[3];
    pkDest->m_afCompScalars[4] = m_afCompScalars[4];
    pkDest->m_afCompScalars[5] = m_afCompScalars[5];
}

namespace CreateNS_NiBSplineCompTransformInterpolator {

NiObject *Create() {
    return NiBSplineCompTransformInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBSplineCompTransformInterpolator

void NiBSplineCompTransformInterpolator::LoadBinary(NiStream &kStream) {
    NiBSplineTransformInterpolator::LoadBinary(kStream);
    NiBinaryStream *spline = &kStream.Istr();
    spline->Read(m_afCompScalars, 24);
}

void NiBSplineCompTransformInterpolator::LinkObject(NiStream &kStream) {
    NiBSplineTransformInterpolator::LinkObject(kStream);
}

bool NiBSplineCompTransformInterpolator::RegisterStreamables(NiStream &kStream) {
    return NiBSplineTransformInterpolator::RegisterStreamables(kStream) != false;
}

void NiBSplineCompTransformInterpolator::SaveBinary(NiStream &kStream) {
    NiBSplineTransformInterpolator::SaveBinary(kStream);
    NiBinaryStream *file = &kStream.Ostr();
    file->Write(m_afCompScalars, 24);
}
