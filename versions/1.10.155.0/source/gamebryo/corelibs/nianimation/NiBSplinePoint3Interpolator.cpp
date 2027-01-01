#include "gamebryo/corelibs/nianimation/nibsplinebasisdata.h"
#include "gamebryo/corelibs/nianimation/nibsplinedata.h"
#include "gamebryo/corelibs/nianimation/nibsplineinterpolator.h"
#include "gamebryo/corelibs/nianimation/nibsplinepoint3interpolator.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

NiBSplinePoint3Interpolator::NiBSplinePoint3Interpolator(NiBSplineData *pkData, unsigned int kPoint3CPHandle,
    NiBSplineBasisData *pkBasisData) : NiBSplineInterpolator(pkData, pkBasisData), m_kPoint3Value(0.0f, 0.0f, 0.0f) {
    m_kPoint3CPHandle = kPoint3CPHandle;
}

NiBSplinePoint3Interpolator::NiBSplinePoint3Interpolator(const NiPoint3 &kPoseValue) : NiBSplineInterpolator(0, 0),
    m_kPoint3Value(kPoseValue) {
    m_kPoint3CPHandle = 65535;
}

bool NiBSplinePoint3Interpolator::IsPoint3ValueSupported() const {
    return true;
}

unsigned short NiBSplinePoint3Interpolator::GetChannelCount() const {
    return 1;
}

unsigned int NiBSplinePoint3Interpolator::GetControlHandle(unsigned short usChannel) const {
    if (usChannel)
        return 65535;
    return m_kPoint3CPHandle;
}

void NiBSplinePoint3Interpolator::SetControlHandle(unsigned int kControlHandle, unsigned short usChannel) {
    if (!usChannel)
        m_kPoint3CPHandle = kControlHandle;
}

void NiBSplinePoint3Interpolator::CopyMembers(NiBSplinePoint3Interpolator *pkDest, NiCloningProcess &kCloning) {
    NiBSplineInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_kPoint3Value = m_kPoint3Value;
    pkDest->m_kPoint3CPHandle = m_kPoint3CPHandle;
}

namespace CreateNS_NiBSplinePoint3Interpolator {

NiObject *Create() {
    return NiBSplinePoint3Interpolator::CreateObject();
}

}  // namespace CreateNS_NiBSplinePoint3Interpolator

void NiBSplinePoint3Interpolator::LoadBinary(NiStream &kStream) {
    NiBSplineInterpolator::LoadBinary(kStream);
    m_kPoint3Value.LoadBinary(kStream);
    NiBinaryStream *basis = &kStream.Istr();
    basis->Read(&m_kPoint3CPHandle, 4);
}

void NiBSplinePoint3Interpolator::LinkObject(NiStream &kStream) {
    NiBSplineInterpolator::LinkObject(kStream);
}

bool NiBSplinePoint3Interpolator::RegisterStreamables(NiStream &kStream) {
    bool bResult = NiBSplineInterpolator::RegisterStreamables(kStream);
    return bResult != false;
}

void NiBSplinePoint3Interpolator::SaveBinary(NiStream &kStream) {
    NiBSplineInterpolator::SaveBinary(kStream);
    m_kPoint3Value.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_kPoint3CPHandle);
}
