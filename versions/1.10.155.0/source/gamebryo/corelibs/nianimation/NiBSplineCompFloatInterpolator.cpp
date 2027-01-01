#include <float.h>
#include "gamebryo/corelibs/nianimation/nibsplinecompfloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinedata.h"
#include "gamebryo/corelibs/nianimation/nibsplinefloatinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplineinterpolator.h"
#include "gamebryo/corelibs/nianimation/niinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

bool NiBSplineCompFloatInterpolator::Update(float fTime, NiObjectNET *, float &fValue) {
    if (m_fLastTime == fTime) {
        fValue = m_fFloatValue;
        return true;
    }
    if (m_kFloatCPHandle != 65535)
        m_spData->GetCompactedValueDegree3((fTime - m_fStartTime) / (m_fEndTime - m_fStartTime), &m_fFloatValue, 1, m_spBasisData,
            m_kFloatCPHandle, m_afCompScalars[0], m_afCompScalars[1]);
    fValue = m_fFloatValue;
    m_fLastTime = fTime;
    return true;
}

void NiBSplineCompFloatInterpolator::SetOffset(float fOffset, unsigned short usChannel) {
    if (usChannel == 0)
        m_afCompScalars[0] = fOffset;
}

void NiBSplineCompFloatInterpolator::SetHalfRange(float fHalfRange, unsigned short usChannel) {
    if (usChannel == 0)
        m_afCompScalars[1] = fHalfRange;
}

float NiBSplineCompFloatInterpolator::GetOffset(unsigned short usChannel) const {
    if (usChannel != 0)
        return FLT_MAX;
    return m_afCompScalars[0];
}

float NiBSplineCompFloatInterpolator::GetHalfRange(unsigned short usChannel) const {
    if (usChannel != 0)
        return FLT_MAX;
    return m_afCompScalars[1];
}

bool NiBSplineCompFloatInterpolator::UsesCompressedControlPoints() const {
    return true;
}

void NiBSplineCompFloatInterpolator::CopyMembers(NiBSplineCompFloatInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiBSplineFloatInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_afCompScalars[0] = m_afCompScalars[0];
    pkDest->m_afCompScalars[1] = m_afCompScalars[1];
}

namespace CreateNS_NiBSplineCompFloatInterpolator {

NiObject *Create() {
    return NiBSplineCompFloatInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBSplineCompFloatInterpolator

void NiBSplineCompFloatInterpolator::LoadBinary(NiStream &kStream) {
    NiBSplineFloatInterpolator::LoadBinary(kStream);
    NiBinaryStream *s = &kStream.Istr();
    s->Read(m_afCompScalars, 8);
}

void NiBSplineCompFloatInterpolator::LinkObject(NiStream &kStream) {
    NiBSplineFloatInterpolator::LinkObject(kStream);
}

bool NiBSplineCompFloatInterpolator::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiBSplineFloatInterpolator::RegisterStreamables(kStream);
    return bResult != false;
}

void NiBSplineCompFloatInterpolator::SaveBinary(NiStream &kStream) {
    NiBSplineFloatInterpolator::SaveBinary(kStream);
    NiBinaryStream *s = &kStream.Ostr();
    s->Write(m_afCompScalars, 8);
}

bool NiBSplineCompFloatInterpolator::IsEqual(NiObject *pkObject) {
    if (!NiBSplineFloatInterpolator::IsEqual(pkObject))
        return false;
    for (unsigned int ui = 0; ui < 2; ++ui) {
        if (m_afCompScalars[ui] != static_cast<NiBSplineCompFloatInterpolator *>(pkObject)->m_afCompScalars[ui])
            return false;
    }
    return true;
}
