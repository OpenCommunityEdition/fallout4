#include <float.h>
#include "gamebryo/corelibs/nianimation/nibsplinecolorinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinecompcolorinterpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void NiBSplineCompColorInterpolator::SetOffset(float fOffset, unsigned short usChannel) {
    if (usChannel == 0)
        m_afCompScalars[0] = fOffset;
}

void NiBSplineCompColorInterpolator::SetHalfRange(float fHalfRange, unsigned short usChannel) {
    if (usChannel == 0)
        m_afCompScalars[1] = fHalfRange;
}

float NiBSplineCompColorInterpolator::GetOffset(unsigned short usChannel) const {
    if (usChannel != 0)
        return FLT_MAX;
    return m_afCompScalars[0];
}

float NiBSplineCompColorInterpolator::GetHalfRange(unsigned short usChannel) const {
    if (usChannel != 0)
        return FLT_MAX;
    return m_afCompScalars[1];
}

bool NiBSplineCompColorInterpolator::UsesCompressedControlPoints() const {
    return true;
}

void NiBSplineCompColorInterpolator::CopyMembers(NiBSplineCompColorInterpolator *pkDest, NiCloningProcess &kCloning) {
    NiBSplineColorInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_afCompScalars[0] = m_afCompScalars[0];
    float fValue = m_afCompScalars[1];
    pkDest->m_afCompScalars[1] = fValue;
}

namespace CreateNS_NiBSplineCompColorInterpolator {

NiObject *Create() {
    return NiBSplineCompColorInterpolator::CreateObject();
}

}  // namespace CreateNS_NiBSplineCompColorInterpolator

void NiBSplineCompColorInterpolator::LoadBinary(NiStream &kStream) {
    NiBSplineColorInterpolator::LoadBinary(kStream);
    NiBinaryStream *s = &kStream.Istr();
    s->Read(m_afCompScalars, 8);
}

void NiBSplineCompColorInterpolator::LinkObject(NiStream &kStream) {
    NiBSplineColorInterpolator::LinkObject(kStream);
}

bool NiBSplineCompColorInterpolator::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiBSplineColorInterpolator::RegisterStreamables(kStream);
    return bResult != false;
}

void NiBSplineCompColorInterpolator::SaveBinary(NiStream &kStream) {
    NiBSplineColorInterpolator::SaveBinary(kStream);
    NiBinaryStream *s = &kStream.Ostr();
    s->Write(m_afCompScalars, 8);
}
