#include <float.h>
#include "gamebryo/corelibs/nianimation/nibsplinecomppoint3interpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinepoint3interpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

void NiBSplineCompPoint3Interpolator::SetOffset(float fOffset, unsigned short usChannel) {
    if (usChannel == 0)
        m_afCompScalars[0] = fOffset;
}

void NiBSplineCompPoint3Interpolator::SetHalfRange(float fHalfRange, unsigned short usChannel) {
    if (usChannel == 0)
        m_afCompScalars[1] = fHalfRange;
}

float NiBSplineCompPoint3Interpolator::GetOffset(unsigned short usChannel) const {
    if (usChannel != 0)
        return FLT_MAX;
    return m_afCompScalars[0];
}

float NiBSplineCompPoint3Interpolator::GetHalfRange(unsigned short usChannel) const {
    if (usChannel != 0)
        return FLT_MAX;
    return m_afCompScalars[1];
}

bool NiBSplineCompPoint3Interpolator::UsesCompressedControlPoints() const {
    return true;
}

void NiBSplineCompPoint3Interpolator::CopyMembers(NiBSplineCompPoint3Interpolator *pkDest, NiCloningProcess &kCloning) {
    NiBSplinePoint3Interpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_afCompScalars[0] = m_afCompScalars[0];
    pkDest->m_afCompScalars[1] = m_afCompScalars[1];
}

namespace CreateNS_NiBSplineCompPoint3Interpolator {

NiObject *Create() {
    return NiBSplineCompPoint3Interpolator::CreateObject();
}

}  // namespace CreateNS_NiBSplineCompPoint3Interpolator

void NiBSplineCompPoint3Interpolator::LoadBinary(NiStream &kStream) {
    NiBSplinePoint3Interpolator::LoadBinary(kStream);
    NiBinaryStream *s = &kStream.Istr();
    s->Read(m_afCompScalars, 8);
}

void NiBSplineCompPoint3Interpolator::LinkObject(NiStream &kStream) {
    NiBSplinePoint3Interpolator::LinkObject(kStream);
}

bool NiBSplineCompPoint3Interpolator::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiBSplinePoint3Interpolator::RegisterStreamables(kStream);
    return bResult != false;
}

void NiBSplineCompPoint3Interpolator::SaveBinary(NiStream &kStream) {
    NiBSplinePoint3Interpolator::SaveBinary(kStream);
    NiBinaryStream *s = &kStream.Ostr();
    s->Write(m_afCompScalars, 8);
}

bool NiBSplineCompPoint3Interpolator::IsEqual(NiObject *pkObject) {
    if (!NiBSplinePoint3Interpolator::IsEqual(pkObject))
        return false;
    for (unsigned int ui = 0; ui < 2; ++ui) {
        if (m_afCompScalars[ui] != static_cast<NiBSplineCompPoint3Interpolator *>(pkObject)->m_afCompScalars[ui])
            return false;
    }
    return true;
}
